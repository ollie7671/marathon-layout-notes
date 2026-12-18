// Independently authored conceptual model. No game-derived data or layouts.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace reference_model {

struct EntityId {
    std::uint64_t value = 0; // Unique only within one Registry lifetime.
    friend bool operator==(EntityId a, EntityId b) { return a.value == b.value; }
    friend bool operator!=(EntityId a, EntityId b) { return !(a == b); }
};

struct Translation {
    int x = 0, y = 0, z = 0; // Invented integer translations, not a rig solver.
    friend bool operator==(const Translation& a, const Translation& b) {
        return a.x == b.x && a.y == b.y && a.z == b.z;
    }
};

struct Skeleton {
    std::string name;
    std::array<Translation, 2> reference;
};
using SkeletonRef = std::shared_ptr<const Skeleton>;

struct AnimationInstance {
    EntityId entity;
    SkeletonRef skeleton;
    int step = 0;
};

struct Pose {
    EntityId entity;
    int step = 0;
    SkeletonRef skeleton; // Interpretive resource remains alive with the output.
    std::array<Translation, 2> translations{};
};
using PoseRef = std::shared_ptr<const Pose>;

// Borrowed Pose references must not outlive the caller's owning lease.
// This model is SINGLE-THREADED; reference counting is not a scheduling fence.
class Consumer {
public:
    Consumer() = default;
    explicit Consumer(PoseRef pose) : pose_(std::move(pose)) {
        if (!pose_) throw std::invalid_argument("consumer needs a published pose");
    }
    Consumer(const Consumer&) = delete;
    Consumer& operator=(const Consumer&) = delete;
    Consumer(Consumer&&) noexcept = default;
    Consumer& operator=(Consumer&&) noexcept = default;

    const Pose& read() const {
        if (!pose_) throw std::logic_error("consumer already completed");
        return *pose_;
    }
    void finish() noexcept { pose_.reset(); }
private:
    PoseRef pose_;
};

class PoolExhausted : public std::runtime_error {
public:
    PoolExhausted() : std::runtime_error("all pose storage is leased") {}
};

// Fixed-size storage never relocates. The last strong lease clears the slot.
// A lease also retains State, so a destroyed PosePool facade cannot dangle it.
class PosePool {
    struct Slot {
        Pose pose;
        bool leased = false;
    };
    struct State {
        explicit State(std::size_t capacity) : slots(capacity) {}
        std::vector<Slot> slots; // Never resized.
    };
    std::shared_ptr<State> state_;
public:
    explicit PosePool(std::size_t capacity) : state_(std::make_shared<State>(capacity)) {
        if (capacity == 0) throw std::invalid_argument("empty pool");
    }
    PosePool(const PosePool&) = delete;
    PosePool& operator=(const PosePool&) = delete;

    PoseRef acquire(const Pose& value) {
        if (!value.skeleton) throw std::invalid_argument("pose needs a definition");
        for (std::size_t i = 0; i < state_->slots.size(); ++i) {
            auto& slot = state_->slots[i];
            if (slot.leased) continue;
            slot.pose = value;
            slot.leased = true;
            return PoseRef(&slot.pose, [state = state_, i](const Pose*) noexcept {
                state->slots[i].pose = Pose{};
                state->slots[i].leased = false;
            });
        }
        throw PoolExhausted{};
    }
    std::size_t active_slots() const {
        std::size_t count = 0;
        for (const auto& slot : state_->slots) if (slot.leased) ++count;
        return count;
    }
    // Diagnostic storage identity only; never an entity lookup key.
    const void* storage_address(std::size_t slot) const {
        return &state_->slots.at(slot).pose;
    }
};

// Architecture A: continuity owner explicitly retains the latest publication.
struct PersistentOwner {
    static constexpr const char* label = "A";
    static constexpr bool retains_output = true;
    AnimationInstance animation;
    PoseRef current_pose;

    explicit PersistentOwner(AnimationInstance state) : animation(std::move(state)) {}
    void publish(const PoseRef& pose) {
        if (!pose || pose->entity != animation.entity)
            throw std::invalid_argument("publication identity mismatch");
        current_pose = pose;
    }
    void clear_current() noexcept { current_pose.reset(); }
    std::size_t retained_outputs() const { return current_pose ? 1u : 0u; }
};

// Architecture B: no completed-output member. Delivery belongs to the job.
struct JobManagedOwner {
    static constexpr const char* label = "B";
    static constexpr bool retains_output = false;
    AnimationInstance animation;

    explicit JobManagedOwner(AnimationInstance state) : animation(std::move(state)) {}
    void publish(const PoseRef& pose) const {
        if (!pose || pose->entity != animation.entity)
            throw std::invalid_argument("publication identity mismatch");
        // Validation only: do not retain the result.
    }
    void clear_current() const noexcept {}
    std::size_t retained_outputs() const { return 0; }
};

// Two reusable physical slots; monotonically assigned identities are separate.
template<class Owner>
class Registry {
    std::array<std::optional<Owner>, 2> slots_;
    std::uint64_t next_id_ = 1;
public:
    EntityId create(std::size_t slot, SkeletonRef skeleton, int initial_step = 0) {
        auto& destination = slots_.at(slot);
        if (destination) throw std::logic_error("entity storage occupied");
        if (!skeleton || initial_step < 0 || initial_step >= 1000)
            throw std::invalid_argument("invalid animation initialization");
        if (next_id_ == std::numeric_limits<std::uint64_t>::max())
            throw std::overflow_error("identity space exhausted");
        EntityId id{next_id_++};
        destination.emplace(AnimationInstance{id, std::move(skeleton), initial_step});
        return id;
    }
    Owner* find(EntityId id) {
        for (auto& slot : slots_)
            if (slot && slot->animation.entity == id) return &*slot;
        return nullptr;
    }
    Owner& get(EntityId id) {
        auto* owner = find(id);
        if (!owner) throw std::out_of_range("unknown entity identity");
        return *owner;
    }
    void erase(EntityId id) {
        for (auto& slot : slots_) {
            if (slot && slot->animation.entity == id) {
                slot.reset();
                return;
            }
        }
        throw std::out_of_range("unknown entity identity");
    }
    const void* storage_address(std::size_t slot) const { return &slots_.at(slot); }
};

// One evaluation advances continuity once, even when producing several copies.
// Allocation is all-or-nothing: failure releases partial leases and leaves the
// owner's continuity/current publication unchanged.
class EvaluationJob {
    std::vector<PoseRef> outputs_;
public:
    template<class Owner>
    EvaluationJob(Owner& owner, PosePool& pool, std::size_t copies) {
        if (copies == 0) throw std::invalid_argument("no outputs requested");
        const auto& animation = owner.animation;
        if (!animation.skeleton || animation.step < 0 || animation.step >= 1000)
            throw std::invalid_argument("animation outside demonstration bounds");
        Pose result{animation.entity, animation.step + 1, animation.skeleton,
                    animation.skeleton->reference};
        for (auto& t : result.translations) {
            // Keep invented arithmetic defined even for arbitrary caller input.
            if (t.x > std::numeric_limits<int>::max() - result.step)
                throw std::overflow_error("translation overflow");
            t.x += result.step;
        }
        std::vector<PoseRef> pending;
        for (std::size_t i = 0; i < copies; ++i) pending.push_back(pool.acquire(result));
        owner.publish(pending.front());
        owner.animation.step = result.step;
        outputs_ = std::move(pending);
    }
    EvaluationJob(const EvaluationJob&) = delete;
    EvaluationJob& operator=(const EvaluationJob&) = delete;
    const PoseRef& output(std::size_t index) const { return outputs_.at(index); }
};

} // namespace reference_model
