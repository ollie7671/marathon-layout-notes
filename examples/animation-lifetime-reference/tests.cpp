#include "model.hpp"

#include <iostream>
#include <string>
#include <type_traits>

using namespace reference_model;

namespace {
int checks = 0;
void require(bool condition, const char* message) {
    ++checks;
    if (!condition) throw std::runtime_error(message); // Active under NDEBUG.
}
template<class Exception, class F>
void rejects(F&& operation, const char* message) {
    bool rejected = false;
    try { operation(); } catch (const Exception&) { rejected = true; }
    require(rejected, message);
}
SkeletonRef definition() {
    return std::make_shared<const Skeleton>(
        Skeleton{"paper-bird", {{{10, 0, 0}, {20, 1, 0}}}});
}
template<class Owner>
void trace(const char* test, const std::string& text) {
    std::cout << Owner::label << "/" << test << " " << text << '\n';
}
bool equivalent(const Pose& a, const Pose& b) {
    return a.entity == b.entity && a.step == b.step &&
           a.skeleton == b.skeleton && a.translations == b.translations;
}

// 1: Same entity slot is reused while an old consumer still owns its output.
// Once every output lease finishes, the same physical pose slot is reused too.
template<class Owner>
void identity() {
    Registry<Owner> world;
    PosePool pool(1);
    const auto skeleton = definition();
    const auto old_id = world.create(0, skeleton);
    const void* entity_storage = world.storage_address(0);
    const void* pose_storage = pool.storage_address(0);
    Consumer old_reader;
    {
        EvaluationJob job(world.get(old_id), pool, 1);
        old_reader = Consumer(job.output(0));
    }
    world.erase(old_id);
    const auto new_id = world.create(0, skeleton);
    require(old_id != new_id, "new entity must have a different identity");
    require(world.storage_address(0) == entity_storage, "entity slot was not reused");
    require(world.find(old_id) == nullptr, "stale identity resolved to new occupant");
    rejects<std::out_of_range>([&] { (void)world.get(old_id); }, "stale get accepted");
    require(old_reader.read().entity == old_id, "old result changed identity");
    require(old_reader.read().step == 1, "old result changed evaluation");
    rejects<PoolExhausted>([&] {
        EvaluationJob blocked(world.get(new_id), pool, 1);
    }, "live old output overwritten");
    require(world.get(new_id).animation.step == 0, "failed evaluation advanced state");
    trace<Owner>("identity",
        "entity-slot=0 reused: id=1 -> id=2; stale lookup rejected; old output still id=1");
    trace<Owner>("identity", "old consumer pins pose-slot=0; new evaluation blocked");

    old_reader.finish();
    rejects<std::logic_error>([&] { (void)old_reader.read(); }, "completed reader usable");
    require(pool.active_slots() == 0, "old output not released");
    Consumer new_reader;
    {
        EvaluationJob job(world.get(new_id), pool, 1);
        new_reader = Consumer(job.output(0));
        require(static_cast<const void*>(&new_reader.read()) == pose_storage,
                "same physical pose slot was not reused");
    }
    require(new_reader.read().entity == new_id, "new result has stale identity");
    require(new_reader.read().translations[0].x == 11, "new continuity not independent");
    trace<Owner>("identity", "old consumer finished; same pose-slot=0 now publishes id=2");
    new_reader.finish();
    world.get(new_id).clear_current();
    require(pool.active_slots() == 0, "identity test leaked output");
}

// 2: Definitions are shared, continuity and output are not. Outputs retain the
// resource even after both entity owners and the external resource ref vanish.
template<class Owner>
void sharing() {
    Registry<Owner> world;
    PosePool pool(2);
    auto skeleton = definition();
    std::weak_ptr<const Skeleton> weak = skeleton;
    const auto a = world.create(0, skeleton, 0);
    const auto b = world.create(1, skeleton, 10);
    require(world.get(a).animation.skeleton == world.get(b).animation.skeleton,
            "definition was not shared");
    Consumer first, second;
    {
        EvaluationJob one(world.get(a), pool, 1);
        first = Consumer(one.output(0));
        require(world.get(b).animation.step == 10, "first evaluation changed peer state");
        EvaluationJob two(world.get(b), pool, 1);
        second = Consumer(two.output(0));
    }
    require(world.get(a).animation.step == 1 && world.get(b).animation.step == 11,
            "continuity did not advance independently");
    require(first.read().skeleton == second.read().skeleton, "resource identity differs");
    require(first.read().translations[0].x == 11, "first invented translation wrong");
    require(second.read().translations[0].x == 21, "second invented translation wrong");
    require(!equivalent(first.read(), second.read()), "independent poses collapsed");
    trace<Owner>("sharing", "shared-definition=paper-bird; steps=(0,10) -> (1,11); first-x=(11,21)");

    skeleton.reset();
    world.erase(a);
    world.erase(b);
    require(!weak.expired(), "resource died while outputs were leased");
    require(first.read().skeleton->name == "paper-bird", "first output lost resource");
    require(second.read().skeleton->name == "paper-bird", "second output lost resource");
    trace<Owner>("sharing", "external definition and both owners released; consumers keep resource valid");
    first.finish();
    require(!weak.expired(), "resource died before last consumer");
    second.finish();
    require(weak.expired(), "resource retained after last lease");
    require(pool.active_slots() == 0, "sharing test leaked slots");
    trace<Owner>("sharing", "last consumer finished; resource expired; leased-slots=0");
}

// 3: Two physically distinct but equivalent copies, three declared consumers.
// One copy has two consumers. Dropping the producer must not end their leases.
template<class Owner>
void copies() {
    Registry<Owner> world;
    PosePool pool(2);
    const auto id = world.create(0, definition());
    auto& owner = world.get(id);
    const void* first_storage = pool.storage_address(0);
    Consumer first, also_first, second;
    {
        EvaluationJob job(owner, pool, 2);
        first = Consumer(job.output(0));
        also_first = Consumer(job.output(0));
        second = Consumer(job.output(1));
        require(&first.read() != &second.read(), "copies share physical payload storage");
        require(&first.read() == &also_first.read(), "same-copy consumers disagree");
        require(equivalent(first.read(), second.read()), "copies differ semantically");
        require(owner.animation.step == 1, "copies advanced continuity more than once");
    } // The producing job and all its output leases are destroyed here.
    require(pool.active_slots() == 2, "job destruction invalidated consumer output");
    require(owner.retained_outputs() == (Owner::retains_output ? 1u : 0u),
            "architecture retained the wrong number of outputs");
    trace<Owner>("copies", "2 equivalent copies in distinct slots; 3 consumers; producer destroyed");
    trace<Owner>("copies", "owner-retained=" + std::to_string(owner.retained_outputs()) +
                          "; leased-slots=2; consumers read step=1");

    rejects<PoolExhausted>([&] { EvaluationJob blocked(owner, pool, 1); },
                           "reuse while consumers active was accepted");
    require(owner.animation.step == 1, "failed publication changed continuity");
    require(first.read().translations[0].x == 11 && second.read().translations[0].x == 11,
            "blocked writer changed consumer data");
    first.finish();
    require(pool.active_slots() == 2, "one of two readers prematurely freed a slot");
    rejects<PoolExhausted>([&] { EvaluationJob blocked(owner, pool, 1); },
                           "second same-copy reader was ignored");
    require(also_first.read().step == 1, "remaining same-copy reader invalid");
    also_first.finish();
    require(pool.active_slots() == (Owner::retains_output ? 2u : 1u),
            "owner lease distinction missing");
    require(second.read().step == 1, "other copy invalidated");

    // B has one free slot; requesting two must roll back its partial allocation.
    // A has no free slot. Neither failure may replace its current publication.
    rejects<PoolExhausted>([&] { EvaluationJob blocked(owner, pool, 2); },
                           "over-capacity request accepted");
    require(owner.animation.step == 1, "partial allocation advanced continuity");
    require(pool.active_slots() == (Owner::retains_output ? 2u : 1u),
            "failed batch leaked partial allocation");
    trace<Owner>("copies", "same-copy consumers finished; leased-slots=" +
                          std::to_string(pool.active_slots()) + "; other copy still valid");

    second.finish();
    require(pool.active_slots() == (Owner::retains_output ? 1u : 0u),
            "final consumer completion released wrong storage");
    if constexpr (Owner::retains_output) {
        require(owner.current_pose && owner.current_pose->step == 1,
                "A lost retained current pose");
    }
    trace<Owner>("copies", "all consumers finished; leased-slots=" +
                          std::to_string(pool.active_slots()));
    owner.clear_current();
    require(pool.active_slots() == 0, "explicit owner release did not free output");
    rejects<std::logic_error>([&] { (void)second.read(); }, "finished consumer can still read");
    {
        EvaluationJob next(owner, pool, 1);
        require(static_cast<const void*>(next.output(0).get()) == first_storage,
                "reusable slot was not reused");
        require(next.output(0)->step == 2 && next.output(0)->translations[0].x == 12,
                "next evaluation incorrect");
    }
    owner.clear_current();
    require(pool.active_slots() == 0, "copies test leaked output");
    trace<Owner>("copies", "owner released if needed; same pose-slot=0 reused for step=2");
}

template<class Owner>
void run(const std::string& test) {
    if (test == "identity") identity<Owner>();
    else if (test == "sharing") sharing<Owner>();
    else if (test == "copies") copies<Owner>();
    else throw std::invalid_argument("unknown experiment");
    std::cout << "PASS " << Owner::label << "/" << test << '\n';
}
} // namespace

int main(int argc, char** argv) {
    static_assert(!std::is_copy_constructible<Consumer>::value, "consumer must be move-only");
    try {
        if (argc == 1) {
            for (const auto& test : {"identity", "sharing", "copies"}) {
                run<PersistentOwner>(test);
                run<JobManagedOwner>(test);
            }
        } else if (argc == 3) {
            const std::string architecture = argv[1];
            if (architecture == "A") run<PersistentOwner>(argv[2]);
            else if (architecture == "B") run<JobManagedOwner>(argv[2]);
            else throw std::invalid_argument("architecture must be A or B");
        } else {
            throw std::invalid_argument("usage: animation_lifetime_tests [A|B identity|sharing|copies]");
        }
        std::cout << "checks=" << checks << "; failures=0\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "FAIL after " << checks << " checks: " << e.what() << '\n';
        return 1;
    }
}
