# 16 - Animation lifetime reference model

Date: 2026-12-18 UTC

Baseline: [report 15 at f7bd289](https://github.com/ollie7671/marathon-layout-notes/blob/f7bd2897ff58e14df10498f5637e598702aa3a0c/docs/15-research-baseline-and-next-decisions.md).

**Result: both architectures passed all three deterministic experiments: six tests, 101 checks, zero failures.** This is an independently authored C++17 conceptual model, not a reconstruction of Tiger Engine or Marathon.

Implementation: [dedicated folder](../examples/animation-lifetime-reference/README.md), [model.hpp](../examples/animation-lifetime-reference/model.hpp), [tests.cpp](../examples/animation-lifetime-reference/tests.cpp). The [recorded test output](../examples/animation-lifetime-reference/test-results.txt) contains the complete application traces from the CTest run.

## 1. Model and ownership contracts

All entities, resource names and translations are invented. A definition named paper-bird contains two reference translations. Each evaluation increments an instance's integer step once, then adds that step to each reference X coordinate. This is deliberately simple arithmetic, not skeletal solving, skinning, blending or an animation format.

| Concern | Model contract |
| --- | --- |
| Logical identity | A Registry issues monotonically increasing EntityId values, unique within that registry lifetime. IDs are independent of its two reusable storage slots. Exhaustion is rejected rather than wrapping. |
| Skeleton definition | Shared, immutable through SkeletonRef; multiple animation instances can reference the same definition. |
| Continuity | Each AnimationInstance has its own step counter and entity identity. Sharing the definition does not share that counter. |
| Evaluated pose | A separately stored immutable publication containing entity identity, evaluation step, definition reference and two translations. |
| Temporary storage | A fixed-capacity PosePool selects a free slot. Slot addresses remain stable because storage never resizes. An occupied slot cannot be overwritten. |
| Publication | EvaluationJob creates complete outputs, publishes the first to the owner policy, then commits the new continuity step. Consumers receive owning leases to chosen outputs. |
| Consumer completion | Consumer::finish() drops that consumer's lease; destruction also releases it. A later read through a finished Consumer throws. Moving a Consumer transfers its lease. |
| Reclamation | A slot is cleared and reusable only after its last strong lease ends, including job, consumer, owner or any other copied PoseRef. Consumer completion is necessary but need not be sufficient. |

PoseRef is a shared pointer to const Pose with a pool-returning deleter. The deleter clears the old payload, including its resource reference, before marking the slot free. It retains the pool state, so outstanding leases do not depend on the PosePool facade's lifetime. This last property follows from the implementation; facade destruction is not a separate tested case.

An EvaluationJob retains its produced outputs until destruction. A request that exceeds available slots releases partially acquired slots and does not advance continuity or replace the owner's publication. The B copies experiment specifically exercises failure after one partial acquisition; both architectures exercise rejection with no free slots.

This is a **single-threaded execution model**. “Publication” means handing out a complete immutable value in the deterministic sequence, not implementing a C++ cross-thread memory-ordering protocol. Reference counting is not a GPU fence or proof of concurrent scheduler correctness.

### Architecture A — Persistent owner with current-pose reference

PersistentOwner holds its AnimationInstance and one strong current_pose reference to the first output of the latest successful evaluation. The separate pose allocation can therefore outlive every producing job and consumer. Replacing the current publication, clearing it or destroying the owner releases that extra lease; other readers can still extend the old pose's lifetime.

The tests verify retention after consumer completion, explicit clearing and owner destruction. They do not separately exercise every replacement ordering.

### Architecture B — Job-managed temporary outputs

JobManagedOwner contains only AnimationInstance, with no completed-output member. Its publish operation validates the entity association but retains no result. Jobs and consumers own the output leases. After the producing job is destroyed and all consumers complete, no owner reference extends the buffer lifetime.

Both designs use the same registry, resources, evaluator, pose pool and consumer mechanism. The controlled difference is the owner's retention policy.

```mermaid
flowchart LR
    subgraph A["Architecture A"]
        AO["Animation owner"] -->|"strong reference"| AS["Shared skeleton"]
        AO -->|"current-pose lease"| AP["Separate pose"]
        AJ["Producing job"] -->|"lease"| AP
        AC["Consumers"] -->|"leases"| AP
        AP -->|"resource reference"| AS
    end
    subgraph B["Architecture B"]
        BO["Animation owner"] -->|"strong reference"| BS["Shared skeleton"]
        BJ["Producing job"] -->|"lease"| BP["Temporary pose"]
        BC["Consumers"] -->|"leases"| BP
        BP -->|"resource reference"| BS
    end
```

The diagrams describe this source code only. B deliberately has no owner-to-pose arrow.

## 2. Build and recorded test result

Used the already installed Visual Studio Build Tools at C:\BuildTools. Nothing was installed.

| Item | Recorded value |
| --- | --- |
| Host target | Windows x64 |
| Compiler | MSVC 19.44.35229.0; toolset directory 14.44.35207 |
| CMake / CTest distribution | 3.31.6-msvc6 |
| Generator | Visual Studio 17 2022, x64 |
| Configuration | Release, C++17 |
| Diagnostics | /W4 /WX /permissive-; build succeeded with warnings treated as errors |
| Test checks | Exception-based checks remain active with NDEBUG |
| CTest exit status | 0 |
| Result | 6/6 passed; 101 checks, 0 failures |
| Reported CTest time | 0.14 seconds; one local run, not a benchmark |

| Test | Checks | Result |
| --- | ---: | --- |
| A.identity | 14 | PASS |
| A.sharing | 13 | PASS |
| A.copies | 24 | PASS |
| B.identity | 14 | PASS |
| B.sharing | 13 | PASS |
| B.copies | 23 | PASS |

From a repository checkout, using an already available CMake and compiler:

```powershell
cmake -S examples/animation-lifetime-reference -B examples/animation-lifetime-reference/build -G "Visual Studio 17 2022" -A x64
cmake --build examples/animation-lifetime-reference/build --config Release
ctest --test-dir examples/animation-lifetime-reference/build -C Release --output-on-failure -V
```

In this investigation, the source copy was under work/model16/repo and build products under work/model16/build; the installed CMake/CTest executables were invoked by full path. The committed CMake file also has a non-MSVC branch, but no other compiler/platform was tested. Builds and binaries are not committed.

## 3. Three deterministic experiment traces

Traces below are the application event lines extracted from the passing CTest run. Logical slot numbers are printed instead of process addresses. Assertions separately compare actual storage addresses. Translation arithmetic, IDs, steps and event order are deterministic; elapsed time and machine addresses are not trace requirements.

### Experiment 1 — Storage reuse versus identity

Destroy entity 1 while a consumer still holds its pose, then create entity 2 in the same registry slot. The old ID must fail lookup, while the old consumer must still see entity 1. A new evaluation is rejected until that consumer finishes. The pose slot is then reused for entity 2.

```text
A/identity entity-slot=0 reused: id=1 -> id=2; stale lookup rejected; old output still id=1
A/identity old consumer pins pose-slot=0; new evaluation blocked
A/identity old consumer finished; same pose-slot=0 now publishes id=2
B/identity entity-slot=0 reused: id=1 -> id=2; stale lookup rejected; old output still id=1
B/identity old consumer pins pose-slot=0; new evaluation blocked
B/identity old consumer finished; same pose-slot=0 now publishes id=2
```

**Established in the model:** identity belongs to the logical entity, not a reusable slot. The producer entity can be destroyed without changing the identity recorded in an already published result. Failed evaluation does not advance entity 2's continuity.

### Experiment 2 — Shared definition, independent continuity

Two instances share exactly the same definition object, starting at steps 0 and 10. Evaluation of the first does not change the second. Their first output X values are 11 and 21. Remove the external definition reference and both owners; consumer outputs must keep the definition alive until the last completion.

```text
A/sharing shared-definition=paper-bird; steps=(0,10) -> (1,11); first-x=(11,21)
A/sharing external definition and both owners released; consumers keep resource valid
A/sharing last consumer finished; resource expired; leased-slots=0
B/sharing shared-definition=paper-bird; steps=(0,10) -> (1,11); first-x=(11,21)
B/sharing external definition and both owners released; consumers keep resource valid
B/sharing last consumer finished; resource expired; leased-slots=0
```

**Established in the model:** shared resources do not imply shared instance state. Resource validity can be extended by output consumers, independently of entity-owner lifetime. The final expiration result is specific to this model's absence of another resource cache.

### Experiment 3 — Equivalent copies and producer-independent validity

One evaluation produces two separate physical Pose objects with equal semantic fields. Two consumers share the first copy, and one consumes the second. The producing job is destroyed before the subsequent reads and completion sequence.

The tests attempt premature reuse, verify unchanged consumer data, complete same-copy readers separately, and attempt an over-capacity batch. A then retains its current pose after all consumers finish; B retains no output. Finally, after A clears its extra reference, both reuse the first physical pose slot for step 2.

```text
A/copies 2 equivalent copies in distinct slots; 3 consumers; producer destroyed
A/copies owner-retained=1; leased-slots=2; consumers read step=1
A/copies same-copy consumers finished; leased-slots=2; other copy still valid
A/copies all consumers finished; leased-slots=1
A/copies owner released if needed; same pose-slot=0 reused for step=2
B/copies 2 equivalent copies in distinct slots; 3 consumers; producer destroyed
B/copies owner-retained=0; leased-slots=2; consumers read step=1
B/copies same-copy consumers finished; leased-slots=1; other copy still valid
B/copies all consumers finished; leased-slots=0
B/copies owner released if needed; same pose-slot=0 reused for step=2
```

**Established in the model:** releasing the producer does not invalidate consumer-owned results. One of two readers completing is insufficient to release their shared copy. All three consumers completing yields different retained-buffer counts under A and B.

“Equivalent” means equal entity, step, resource identity and translations. It is not a memcmp claim about shared-pointer representations, object padding or whole-object byte identity.

## 4. Distinguishing and non-distinguishing observations

| Observation | Does it distinguish A from B here? |
| --- | --- |
| Current-output member and owner-retained count | **Yes:** A has one strong current-pose lease; B has no such member. |
| Leased slots after producer and all consumers finish | **Yes in this controlled test:** A retains one, B zero. |
| Clearing the owner after consumer completion | **Yes:** this releases A's remaining slot; B's operation does nothing. |
| Same entity slot occupied successively by IDs 1 and 2 | **No:** both use the same explicit identity contract. |
| Shared definition with independent steps | **No:** both have independent continuity. |
| Equal pose values in separate physical slots | **No:** both produce equivalent copies. |
| Valid data after producer destruction | **No:** consumer leases provide this in both. |
| Buffer reuse after all relevant leases end | **No:** both enforce that condition. |
| A single sample of pose-shaped data or a changing address | **No:** neither reveals the owner/reference graph or completion events. |

The diagnostic retention count is intentionally exposed by this model. Observing a buffer lingering elsewhere would not, by itself, prove an A-like owner: an unobserved consumer or cache could also retain it. Distinguishing a real system requires the actual ownership and completion contract.

## 5. What remains unanswered about Tiger Engine

This experiment answers report 15's identity, ownership and output-validity questions **for its own source code only**. It shows that two different retention policies can produce the same pose-value observations.

It does not establish:

- Tiger's identity scheme, object/component membership or storage-reuse policy.
- Whether Tiger retains current poses on animation objects, publishes them only through jobs, or combines other designs.
- Where continuity state resides or how actual skeleton definitions are shared, streamed and released.
- Actual pose coordinate conventions, rig/layer ordering, bind data or skinning consumers.
- Thread synchronization, GPU retirement, allocator policy, frame depth or performance.
- Any present Marathon field, layout, pointer chain, encoding or protected-state access method.

There are no worker threads, GPU commands, animation clips, inverse kinematics, physics, networking or game-file input. Consumer completion is a caller-declared event; production asynchronous work would need a real completion mechanism. A const read borrow must not be kept beyond its owning lease. The tests are bounded functional examples, not a proof against every misuse, exception path or concurrent interleaving.

No Marathon execution, executable analysis, protected-memory access, proprietary data reuse or software installation occurred. Only the self-authored test executable was run. The source, build recipe, small textual test record and this report are committed; the investigation ends at the six passing tests and these evidence limits.
