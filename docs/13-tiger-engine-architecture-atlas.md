# 13 - Tiger Engine architecture atlas

Date: 2026-12-18 UTC  
Scope: public, primarily Destiny-era architecture; no new executable or process analysis.

> **Baseline update:** [14](14-siggraph-animation-architecture.md) completed the bounded slide-retrieval follow-up without obtaining deck bodies. [15](15-research-baseline-and-next-decisions.md) consolidates current conclusions and next decisions. This atlas's historical source claims and inferred diagram edges are unchanged.

## Executive summary

**The strongest supported model separates logical state, evaluation work and its products. It does not identify one persistent object that must contain all animation data.**

Bungie explicitly describes a componentized object system and pervasive job scheduling. The renderer documentation supplies a concrete example of data with a different lifetime: disposable frame packets (C01–C07, C13). The animation sources establish several distinct subjects, but the inspected material does not resolve their complete runtime ownership graph.

The most important unanswered questions are who owns a controller instance, where continuity between animation updates is retained, and how skeleton resources outlive or are shared by instances. None is answered by finding repeated pose-like bytes.

The atlas contains seven inspected Bungie/conference/engineer sources, 20 individually sourced claims, three diagrams, a terminology glossary and a lifetime analysis. Its detailed animation coverage is limited by unavailable SIGGRAPH slide bodies. A separate standards reference explains generic transform vocabulary; it is not evidence that Tiger uses that standard.

## 1. Scope, evidence and confidence

Read [09](09-offline-rea-import-assessment.md), [10](10-ghidra-import-diagnostics.md), [11](11-pe-loader-compatibility.md) and [12](12-static-analysis-alternatives.md) before research. Also reviewed the relevant earlier [pose notes](03-pose-descriptors.md), [pool notes](04-handle-pools.md), [open questions](05-open-questions.md) and [identity correction](08-correction-key-stub-pairs.md).

The earlier import limitation is unchanged. No import, scan, decoder experiment, process attachment, binary read or software installation was performed. Public-source retrieval and this Markdown commit used the network; proprietary artifacts were not uploaded.

Labels apply to individual claims and relationships:

- **Verified (V):** explicitly present in an inspected primary source, at the stated historical scope. It does not mean independently verified against game code.
- **Inferred (I):** an engineering interpretation or conceptual example. It is not a recovered Bungie class or execution sequence.
- **Unknown (U):** not established by the inspected material. Absence here is not proof that Bungie never documented it elsewhere.

“Persistent” means surviving the relevant operation or update interval. It does not mean a fixed address, immortality, or persistence across a level/session. “Transient” describes a validity interval, not an allocator or physical memory region.

### Source register

| ID | Source, author and publication | Engine/game scope | What was actually inspected |
| --- | --- | --- | --- |
| S1 | Chris Butcher, GDC 2015, [Lessons from the Core Engine Architecture of Destiny](https://media.gdcvault.com/gdc2015/presentations/Butcher_DestinyEngine_GDC2015_final.pdf); [official session title](https://www.gdcvault.com/play/1022105/Lessons-from-the-Core-Engine) | Original Destiny; history from Halo/Reach to Tiger | Selected PDF text/speaker notes, especially physical PDF pages 6, 34 and 46; conference overview. Not a complete video viewing. |
| S2 | Barry Genova, GDC 2015, [Multithreading the Entire Destiny Engine](https://www.gdcvault.com/play/1022164/Multithreading-the-Entire-) | Original Destiny | Official session overview only. No detailed scheduler implementation or video timestamps claimed. |
| S3 | Yongjoon Lee, Tam Armstrong, Joe Spataro, SIGGRAPH 2014, [Destiny Character-Animation System and Lessons Learned](https://advances.realtimerendering.com/destiny/siggraph2014/animation/index.html) | Original Destiny | Course Description and Syllabus. Linked PPTX bodies were not successfully retrieved. |
| S4 | Richard Lico, GDC 2014, [Designing the Bungie Animation Workflow](https://www.gdcvault.com/play/1020441/Designing-the-Bungie-Animation) | Original Destiny | Official session overview only. |
| S5 | David Hunt and Forrest Sderlind, GDC 2015, [Tools-Based Rigging in Bungie's Destiny](https://www.gdcvault.com/play/1022339/Tools-Based-Rigging-in-Bungie) | Original Destiny | Official session overview only. |
| S6 | Natalya Tatarchuk, GDC 2015, [Destiny's Multithreaded Rendering Architecture](https://advances.realtimerendering.com/destiny/gdc_2015/Tatarchuk_GDC_2015__Destiny_Renderer_web.pdf); [session overview](https://www.gdcvault.com/play/1021926/Destiny-s-Multithreaded-Rendering) | Original Destiny console renderer | Selected indexed PDF text/notes. Direct retrieval and screenshots failed; visuals were not inspected. |
| S7 | Lico, 25 April 2017, [Animation in Games: Function and Automation](https://80.lv/articles/animation-in-games-function-and-automation), engineer/animator interview | Retrospective Bungie/Destiny account; article also discusses other work | Introduction and Gun Animations sections; only Bungie-specific statements used. |
| G1 | Khronos, [glTF 2.0 specification](https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html), displayed revision 2.0.1 (2021) | Generic graphics terminology; **not Tiger evidence** | Sections 3.5.3 and 3.7.3, on transforms, joint hierarchies and skinning. |

S1 is the official title of the Chris Butcher talk referred to in the request as “Destiny's Engine.” Physical PDF pages and printed slide numbers can differ. S6 locators below use named sections; slide 141 is identifiable in the extracted notes. This report does not invent timestamps.

Compared with report 12, the useful added source is the indexed body of S6, not a newly successful direct download. A bounded attempt to retrieve the S3 runtime-rig PPTX again failed. Detailed third-party summaries surfaced in discovery but were not promoted to primary evidence. S3 still labels some networking/performance slides as pending; the course schedule is not their content.

## 2. Source/claim evidence table

Each V row asserts only the concise statement shown. Later interpretations cite these IDs without expanding their verified scope.

| Claim | Status | Architectural finding | Primary source and exact locator |
| --- | --- | --- | --- |
| C01 | V | Object/reflection, memory and threading services are core; animation is a feature. | [S1](https://media.gdcvault.com/gdc2015/presentations/Butcher_DestinyEngine_GDC2015_final.pdf#page=6), PDF p.6, core-engine diagram/notes |
| C02 | V | Core services share assumptions about formats, lifetimes and state. | [S1](https://media.gdcvault.com/gdc2015/presentations/Butcher_DestinyEngine_GDC2015_final.pdf#page=6), PDF p.6, speaker notes |
| C03 | V | Butcher explicitly calls the object system componentized. | [S1](https://media.gdcvault.com/gdc2015/presentations/Butcher_DestinyEngine_GDC2015_final.pdf#page=34), PDF p.34, assessment of engine results |
| C04 | V | Destiny combined new, evolved and retained systems. | [S1](https://media.gdcvault.com/gdc2015/presentations/Butcher_DestinyEngine_GDC2015_final.pdf#page=46), PDF p.46, Final Hybrid Engine |
| C05 | V | Almost the entire engine is organized as a job graph. | [S2](https://www.gdcvault.com/play/1022164/Multithreading-the-Entire-), Overview |
| C06 | V | Main-loop job sequences are described as job fibers. | [S2](https://www.gdcvault.com/play/1022164/Multithreading-the-Entire-), Overview |
| C07 | V | Resource tracking validates when reads, writes, creation and destruction are allowed. | [S2](https://www.gdcvault.com/play/1022164/Multithreading-the-Entire-), Overview |
| C08 | V | Action System, Runtime Animation Rig and Animation Layers are separate course topics. | [S3](https://advances.realtimerendering.com/destiny/siggraph2014/animation/index.html), Syllabus; Armstrong/Spataro sessions |
| C09 | V | Animation design considers networking, distributed AI, CPU/memory budgets and object-update time slicing. | [S3](https://advances.realtimerendering.com/destiny/siggraph2014/animation/index.html), Course Description |
| C10 | V | Rigging, creation and playback are addressed across Maya and the engine. | [S4](https://www.gdcvault.com/play/1020441/Designing-the-Bungie-Animation), Overview |
| C11 | V | Object, rendering and visibility systems have separate representations. | [S6](https://advances.realtimerendering.com/destiny/gdc_2015/Tatarchuk_GDC_2015__Destiny_Renderer_web.pdf), Decouple Objects and Rendering |
| C12 | V | Registration caches static render data; dynamic objects may retain cross-system references. | [S6](https://advances.realtimerendering.com/destiny/gdc_2015/Tatarchuk_GDC_2015__Destiny_Renderer_web.pdf), Put That Static Data Away; Data Flow |
| C13 | V | Dynamic renderer data uses disposable, double-buffered frame packets. | [S6](https://advances.realtimerendering.com/destiny/gdc_2015/Tatarchuk_GDC_2015__Destiny_Renderer_web.pdf), Frame Ring Buffer |
| C14 | V | Extract accesses game state; Prepare cannot; Publish closes packet writes. | [S6](https://advances.realtimerendering.com/destiny/gdc_2015/Tatarchuk_GDC_2015__Destiny_Renderer_web.pdf), Extract; Prepare; Publish |
| C15 | V | Skinning work/data can be shared across views and render objects. | [S6](https://advances.realtimerendering.com/destiny/gdc_2015/Tatarchuk_GDC_2015__Destiny_Renderer_web.pdf), Extract: Share data across views; Perf & Memory Optimizations |
| C16 | V | Skinned Prepare evaluates non-gameplay bones by LOD and prepares GPU bone data. | [S6](https://advances.realtimerendering.com/destiny/gdc_2015/Tatarchuk_GDC_2015__Destiny_Renderer_web.pdf), Feature Example: Skinned, slide 141/notes |
| C17 | V | Submit generates GPU commands. | [S6](https://advances.realtimerendering.com/destiny/gdc_2015/Tatarchuk_GDC_2015__Destiny_Renderer_web.pdf), Submit |
| C18 | V | Rigging tools use Python/PyMEL in Maya to support production iteration. | [S5](https://www.gdcvault.com/play/1022339/Tools-Based-Rigging-in-Bungie), Overview |
| C19 | V | First-person content includes performance animations and gameplay-driven additive overlays. | [S7](https://80.lv/articles/animation-in-games-function-and-automation), Gun Animations |
| C20 | V | Lico reports helping design Bungie's Runtime Rig technology. | [S7](https://80.lv/articles/animation-in-games-function-and-automation), Introduction |

The confidence of a V claim is limited by inspection depth. For example, C08 verifies the course's distinctions, not a particular data flow among those systems. C07 verifies an access-validation design, not its lock primitives or the lifetime of every allocation.

## 3. Object composition, identity, ownership and lifetime

### What “componentized” establishes

C03 supports composition as an architectural characterization. It does not establish archetype chunks, sparse sets, inheritance policy, component contiguity, or a particular entity-component-system implementation.

**Inferred:** a useful reading is that an object's behavior and data are divided into responsibilities. That is a conceptual decomposition, not evidence that each responsibility is a separately allocated C++ instance. One component could be embedded, pooled, indirectly referenced, or represented by several records; the inspected sources do not decide among those possibilities.

### Four questions that must remain distinct

| Question | Meaning in this atlas | Evidence boundary |
| --- | --- | --- |
| Identity | What denotes the same logical entity across observations? | U: no universal Tiger identity schema or generation rule is established here. |
| Membership | Which responsibilities belong to an object? | V: C03 supports a componentized system; the complete component taxonomy is U. |
| Ownership | Who is responsible for an instance's creation, mutation and destruction? | U for animation-controller and skeleton-resource instances. An association does not prove ownership. |
| Lifetime | During which interval is a reference/value valid? | V: C02/C07 make lifecycle contracts explicit; per-type intervals remain U unless separately documented. |

**Inferred:** logical identity can survive relocation, and an unchanged address can later hold a different object. Consequently, stable identity, stable storage and stable contents are different claims. Neither a recurring value nor matching transform data supplies all three.

A render-facing representation need not be the authoritative simulation object. Conversely, calling a structure a “cache” does not establish how long it lasts or whether it contains references to longer-lived resources. Avoid promoting role names into storage guarantees.

### Diagram 1 — Documented architectural boundaries

Solid arrows below mean only the relationship written on the edge; grouping is conceptual, not physical containment.

```mermaid
flowchart TB
    subgraph Core["Core services — V C01"]
        O["Object system — V C03"]
        R["Reflection"]
        M["Memory management"]
        J["Multithreading"]
    end
    Core -->|"V C02: shared contracts"| F["Feature systems, including animation — V C01"]

    D["Distinct representations — V C11"]
    D -->|"V: category"| G["Game side"]
    D -->|"V: category"| RE["Rendering"]
    D -->|"V: category"| VI["Visibility"]

    O -.->|"I: conceptual responsibility mapping"| G
    U["U: complete entity identity and ownership model"]
```

Sources: [S1, PDF p.6 and p.34](https://media.gdcvault.com/gdc2015/presentations/Butcher_DestinyEngine_GDC2015_final.pdf), [S6, Decouple Objects and Rendering](https://advances.realtimerendering.com/destiny/gdc_2015/Tatarchuk_GDC_2015__Destiny_Renderer_web.pdf). The isolated U node is deliberate: this atlas has no verified edge from identity to a specific animation owner.

## 4. Animation responsibilities and conceptual relationships

C08 distinguishes **behavior/action**, **runtime-rig**, and **layer** topics at the course level. It does not give permission to collapse their definitions into one controller class.

| Concept | Working interpretation | What the inspected Bungie evidence establishes |
| --- | --- | --- |
| Action system | **I:** coordination of intended behavior and its transitions | C08 establishes the topic. Queue rules, interruption policy and how actions own animation work are U here. |
| Animation controller | **I:** an instance-level coordinator retaining playback decisions or progress | No inspected source defines a universal class with this name or fixes its owner/cardinality. |
| Runtime rig | **I:** runtime machinery relating animation inputs to a character's controllable structure | C08/C20 establish the named technology. Solver order, stored representation and instance lifetime are U. |
| Animation layers | **I:** a way to compose animation contributions | C08 names the topic; C19 supplies a specific additive-content example. Full layer ordering/masking rules remain U. |
| Authoring rig | Tool-facing controls and constraints used to create animation | C10/C18 establish the Maya workflow. Its objects are not thereby runtime game objects. |

This partition is useful because **what to do**, **how to evaluate it**, and **what was evaluated** are different questions. It is not a verified processing pipeline. The inaccessible S3 decks would be the right primary evidence for refining these distinctions; secondary summaries are not substitutes.

### Diagram 2 — Documented topics with explicit inferred relationships

The upper branches are verified topic membership, not runtime calls. Every lower data-flow arrow is an engineering interpretation.

```mermaid
flowchart TB
    T["SIGGRAPH animation course — V C08"]
    T -->|"V: topic"| A["Action system"]
    T -->|"V: topic"| L["Animation layers"]
    T -->|"V: topic"| R["Runtime rig"]

    C["Controller / continuity state — I concept"]
    S["Skeleton definition — I conceptual input"]
    P["Evaluated pose — I result category"]

    A -.->|"I: behavior intent"| C
    C -.->|"I: playback choices"| L
    L -.->|"I: contributions; ordering unverified"| R
    S -.->|"I: structural constraints"| R
    R -.->|"I: evaluation"| P

    U["U: concrete owners, classes and persistence"]
```

Source for solid branches: [S3, Syllabus](https://advances.realtimerendering.com/destiny/siggraph2014/animation/index.html). The dashed graph is not a claim that Tiger always layers before solving, uses one controller per object, or materializes a complete pose at each arrow.

### Latency, memory and synchronization

**Verified:** C09 places animation within a constrained system rather than an isolated clip player. C05–C07 establish the broader execution context.

**Inferred:** latency is an end-to-end budget: a fast individual solve can still deliver stale output if it waits on upstream work or publication. Memory budgeting similarly concerns live overlapping results, not merely the size of one pose. These are general engineering consequences, not measurements of Destiny or Marathon.

**Unknown:** exact update rates, synchronization primitives, per-character job granularity, scheduling priorities, and determinism boundaries for all animation operations. The mention of time slicing does not mean every object or every animation channel uses one common rate.

## 5. Persistent versus transient animation data

### Separate meaning from storage

The categories below are **analytical concepts**, not recovered structures. For generic mathematical vocabulary, G1 distinguishes parent-relative transformations, hierarchy-composed transformations, and skinning transforms involving bind data. This does not imply that Tiger uses glTF or its conventions. [G1, §§3.5.3 and 3.7.3](https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html).

| Data category | Conceptual responsibility | Plausible lifetime, explicitly an inference | What is verified about Bungie storage/lifetime? |
| --- | --- | --- | --- |
| Skeleton asset definition | Joint topology, reference configuration and relationships needed to interpret animation | Often reusable across instances; residency may follow streaming or resource references | **U:** exact resource owner, sharing policy, residency and destruction protocol |
| Persistent runtime animation state | Information needed to continue behavior across updates, such as phase or transition progress | May survive several evaluations while individual values change | **U:** location, grouping and reset policy; the name is an analytical category |
| Animation-controller instance | Coordinates an individual playback/evaluation context | May be associated with an object, action or another owner; none is assumed | **U:** whether a separately allocated controller exists, and its lifetime |
| Evaluated local-space bone transforms | Transforms relative to a declared parent/reference frame | May be scratch, cached or retained; “evaluated” does not choose among them | **U:** whether a full array is materialized and where |
| World-space bone transforms | Hierarchy-composed transforms placed in the world frame | May be computed when needed or cached independently | **U:** ownership, consumers and retention; values alone do not identify their coordinate basis |
| Skinning matrices / equivalent deformation data | Data relating mesh bind coordinates to the deformed result; not simply a list of joint positions | May be repacked for a consumer and have a separate validity interval | **V:** C15/C16 establish renderer involvement. Full format and source ownership are **U** |
| Temporary animation-job output | Intermediate or final values published by a scheduled evaluation | Valid through the required consumers; recycling may occur later | **U:** no universal animation-scratch allocator or interval was established |
| Renderer frame data | A consumer-side presentation product | Use the documented C13 interval only within its stated scope | **V:** C13/C14; this is not proof that every animation result uses that storage |

The table's lifetime column describes possibilities that a correct engine design could use. It does **not** assert that Bungie chose every listed possibility.

### Consequences for a conceptual model

**Inferred:**

1. An asset definition can be shared while each instance retains different animation progress. Shared content is not shared character identity.
2. A controller can retain continuity without storing every output pose inside itself.
3. An output can remain useful after the job that produced it ends, provided its validity contract covers its readers.
4. A logical value can have several representations with different coordinate bases, precision or consumers.
5. A copied output need not carry the identity of its producer; that relationship might be held elsewhere.
6. “Persistent state” and “transient output” are roles, not an exhaustive binary classification. Cached outputs and streaming assets occupy intermediate cases.

These statements show why the persistent-owner question cannot be answered merely by naming a pose buffer. They are general design reasoning, not an explanation of any particular captured allocation.

### What is actually documented about frame-managed resources?

C13–C17 provide a concrete renderer example. They do not establish the allocation or GPU-retirement contract for every temporary, nor prove that the repository's observed copies are instances of it.

**Unknown:** when a specific CPU result becomes reusable relative to GPU completion; how references pin assets while jobs run; whether local, world and deformation data share storage; and whether an object can lose its rendering representation while retaining animation state.

This distinction matters: a conceptual frame boundary is not automatically a memory reclamation boundary for every consumer. A valid lifetime argument must name the producer, readers and completion event. That is an engineering requirement, not a recovered Tiger implementation.

## 6. Scheduling, resource lifetime and rendering

### Diagram 3 — Verified execution concepts and a scoped renderer sequence

The top part summarizes S2. The lower part is a simplified ordering sketch from C14/C17, not a complete job graph.

```mermaid
flowchart TB
    J["Job graph — V C05"]
    J -->|"V C06"| F["Job fibers"]
    J -->|"V C07"| V["Access/lifecycle validation"]

    subgraph Render["Renderer sequence — V C14, C17"]
        E["Extract"] --> P["Prepare"]
        P --> W["Publish"]
        W --> S["Submit"]
    end
    D["Frame packet — V C13"]
    E -->|"V C14: data"| D
    P -->|"V C14: results"| D
    W -->|"V C14: freeze writes"| D

    U["U: universal animation scratch lifetime and GPU retirement"]
```

Sources: [S2, Overview](https://www.gdcvault.com/play/1022164/Multithreading-the-Entire-); [S6, Extract / Prepare / Publish / Submit](https://advances.realtimerendering.com/destiny/gdc_2015/Tatarchuk_GDC_2015__Destiny_Renderer_web.pdf). There is no asserted implementation edge between the two diagrams' groups; the precise scheduler plumbing was not inspected.

### Rendering and skinning responsibilities

C16 is a specific historical counterexample to treating the renderer as only a passive recipient of finished animation. It is not evidence that all bone evaluation belongs there.

**Inferred:** divide responsibilities by required semantics and consumers rather than by names alone. A result needed for gameplay correctness and a result needed only for presentation can have different timing requirements. That distinction is useful across engines, but its exact application in Marathon is unknown.

**Unknown:** CPU/GPU division for every deformation stage, canonical pose representation, matrix conventions, cloth/rig interaction, and how much evaluation can be skipped at a given LOD. C16 must not be expanded into a blanket claim about all bones, all characters, or all engine generations.

## 7. Glossary

Definitions marked “generic” establish vocabulary, not Bungie implementation facts.

| Term | Meaning and evidence status |
| --- | --- |
| Game object | Logical participant in gameplay; its exact universal schema is U. |
| Component | A responsibility within a composed object model; C03 establishes the characterization, not storage. |
| Entity identity | What distinguishes a logical entity from another or a later reuse; generic definition, encoding U. |
| Ownership | Responsibility for managing a resource/instance's lifecycle; not equivalent to having a reference. |
| Lifetime | Interval during which use is valid; distinguish logical lifetime from address reuse. |
| Resource | A managed input or facility; the same word can refer to assets, buffers or scheduling dependencies. Require context. |
| Skeleton definition | Generic structural/reference description; not an evaluated pose. |
| Pose | Generic transform state for a particular evaluation context. It need not be a complete stored array. |
| Parent-local / model / world space | Different coordinate references. “Local” without a named reference is ambiguous. See G1 for a generic hierarchy example. |
| Skinning | Deforming a mesh using joint-related influences; generic terminology, not a Tiger format assertion. |
| Runtime animation state | Generic continuity information needed across evaluations; a role, not an identified class. |
| Controller | Generic coordination role; a distinct Tiger allocation is not verified. |
| Runtime rig | Named Bungie technology in C08/C20; full solver/storage specification U. |
| Layer | A contribution-composition concept; C08/C19 give limited historical support. |
| Job / job graph | A unit of scheduled work / its dependency structure; C05 confirms use, not a particular queue. |
| Job fiber | S2's term for a sequence of main-loop jobs (C06); do not assume a particular OS-fiber implementation. |
| Frame packet | The renderer-specific data unit in C13; not a synonym for all game state. |
| Publication | Making a result available under a synchronization contract; generic definition. |
| LOD | Level of detail: a policy for reducing work/detail. It can affect evaluation, not just mesh complexity; C16 is one historical example. |
| Determinism | Reproducibility under specified inputs and execution assumptions; scope must be named. No whole-engine determinism claim is made here. |

## 8. Earlier assumptions that remain unsupported or were corrected

This is a review of the notes' evidentiary status, not a reanalysis of captured memory.

| Earlier interpretation | Status after this literature study |
| --- | --- |
| A shared decoder reference identifies a character | **Retracted in [08](08-correction-key-stub-pairs.md).** Key sharing is not identity. Residual wording in 04/05 was corrected during [15](15-research-baseline-and-next-decisions.md). |
| The pool note establishes a persistent actor-to-transform identity store | **Unsupported as stated.** The old identity join cannot support that conclusion after the correction. No public source repairs it. |
| A persistent skeleton component must directly own the evaluated pose | **Unsupported assumption.** The existence, cardinality and owner of such a component remain unknown. |
| Repeated pose-like records prove a particular frame-buffering scheme | **Unsupported.** The notes' observations do not identify producer, lifetime contract or allocator. |
| Every record called “local” is parent-joint-local | **Unsupported terminology.** Root-relative/model-space and parent-relative are different possibilities; this report does not choose one for the captured data. |
| A matrix-like buffer is conclusively a skinning palette | **Not independently established here.** Data shape is insufficient to prove bind-space treatment or its consumer. |
| A recurring code address proves a callback, vtable or owner link | **Unresolved in [04](04-handle-pools.md) and [09](09-offline-rea-import-assessment.md).** No new code analysis was performed. |
| Pool stride, a type-like tag, or shared ancestry identifies a skeleton owner | **Unsupported.** A role requires semantic evidence, not resemblance. |
| Raw-byte import supplies a usable PE object model | **False for the tested fallback:** [10](10-ghidra-import-diagnostics.md) established a file-offset view without function semantics. |

The older files were not edited during the original report-13 task; narrow corrections were subsequently made during report 15. The atlas does not repeat their offsets, decoding recipes or operational extraction details.

## What This Research Cannot Establish About Marathon

The user identifies Marathon as part of the research lineage. The inspected historical sources do not independently document the precise 2026 implementation.

This atlas cannot establish:

- Current classes, component counts, offsets, handle encodings, pointer chains or ownership links.
- Whether any observed record is an asset, controller, pose, renderer cache or scratch result.
- Whether Destiny-era action, rig or layer algorithms survive unchanged.
- Which scheduler, allocator, buffering depth, synchronization primitive or update rate Marathon uses.
- Exact coordinate, joint-index, matrix, quaternion or bind-pose conventions.
- Whether a pose is authoritative, stale, interpolated, partial, shared or view-specific.
- Protection behavior, the origin of inconsistent PE metadata, or a way around the import limitation.

C04 is itself a reason to avoid assuming unchanged internals across a lineage. Architectural continuity is a research premise; ABI continuity requires separate evidence.

## 10. Transferable ideas and unresolved questions

### Ideas worth retaining

**Inferred as research method:** separate asset from instance, identity from location, state from output, evaluation from publication, and mathematical space from buffer shape. Ask which consumer needs a result and for how long. These questions remain useful even when the implementation changes completely.

Do not transfer old memory budgets, scheduler granularity, registration mechanisms, frame counts or rig algorithms as current facts. Even a correct historical diagram is not a contract for a later game.

### Explicit unresolved questions

1. What owns runtime animation continuity, and how is it reset on lifecycle transitions?
2. Is a controller a separate instance, an embedded responsibility or a collection of state elsewhere?
3. How are skeleton assets shared, streamed, pinned and released?
4. Which action-to-animation relationships are documented in the unavailable S3 decks?
5. Does rig solving consume controls, bone tracks, or multiple representations, and in what order?
6. Which pose spaces are materialized versus computed on demand?
7. What limits output validity when several jobs or GPU work consume it?
8. How do object destruction and resource unloading wait for outstanding work?
9. What precisely determines animation LOD and its interaction with gameplay requirements?
10. Which of these contracts are publicly documented for later Destiny/Tiger generations?

These are bounded documentation questions. None is a proposal to locate or extract protected game state.

### Most valuable next research

**Resolve one primary-source gap: the public SIGGRAPH 2014 Action System, Runtime Animation Rig and Animation Layers decks.** Use an accessible original or a verifiably faithful public copy. Do not expand into proprietary binary analysis if they remain inaccessible.

Success would be a small addendum with exact slide locators that either validates or replaces the dashed relationships in Diagram 2, explicitly answers what each subsystem consumes/produces, and records whether the material actually specifies ownership or lifetime. If it does not, preserve those questions as unknown. No new software or game access is needed.

## 11. Completion record

- Primary sources inspected: seven Bungie/conference/engineer sources, plus one generic standards reference.
- Individually sourced architectural claims: C01–C20.
- Diagrams: object boundaries, animation concepts, scheduling/resource model.
- Remaining limits: incomplete primary slide access; no current Marathon implementation validation.
- No repeat experiments, game execution, process attachment, software installation, proprietary upload or protected-state extraction.
- Only this Markdown report is committed.

Reviewed repository blobs: 09 = 95ababfd4dbace21fe01ad3150fcb2490d6380b1; 10 = 0bc16c1ae32b750598057225238b6ec2374261b2; 11 = 7315693bc4a43349fab4f245605a19c1b37dfe4d; 12 = 1b767e7959f4e6340051e4060e8f244077a29d2b. Earlier-note references retain their original uncertainty and corrections.
