# 15 - Research baseline and next decisions

Date: 2026-12-18 UTC

Reviewed baseline: [repository commit 4171f99](https://github.com/ollie7671/marathon-layout-notes/tree/4171f99c08854d8088e5cbe75804774e1e8b2ae3).

Scope: documentation reconciliation of README and reports 01–14; no new target or fixture experiment.

## Current decision

**The project has documented record patterns, a decisive correction of a false identity join, a working analysis installation with a target-specific import limit, and historical architecture evidence. It has not established the ownership or lifetime relationships connecting the observed record families.**

Use this report as the authoritative project interpretation and priority list. Preserve earlier measurements as historical evidence, with their capture, build and coverage limits. “Authoritative baseline” does not mean independently certified knowledge of the executable.

The three central conclusions are:

1. **Key-stub RVAs are decoder references, not actor IDs.** Matching references or keys establish reuse of decoding material, not a character-identity relation.
2. **Evaluated data, continuity state and skeleton resources are different conceptual responsibilities.** The observations do not require one persistent object to contain or own them all.
3. **Duplication and changing addresses do not establish a lifetime contract.** The producer, consumers and completion/reuse conditions remain unresolved.

The next direction is a bounded, independently authored animation-lifetime reference model. It should make these distinctions testable without another import, snapshot, decoder experiment, software purchase or inaccessible slide deck.

## 1. Evidence rules and precedence

| Label | Meaning in this baseline |
| --- | --- |
| Recorded observation | A measurement or test outcome explicitly reported earlier. Accepted within its documented scope; not rerun or independently revalidated here. |
| Historical primary-source finding | A claim supported at the inspection depth recorded in report 13, about the stated Destiny-era generation. |
| Interpretation | A semantic role, causal explanation or architectural model consistent with some evidence, but not established by it. |
| Superseded | A conclusion contradicted by later evidence or based on an invalid premise. Do not reuse as a current finding. |
| Unknown | Evidence is insufficient or unavailable. This does not establish absence. |

[08](08-correction-key-stub-pairs.md) controls the decoder-reference correction. [09–11](10-ghidra-import-diagnostics.md) delimit native-import and control results. [12](12-static-analysis-alternatives.md) supplies a dated tooling assessment; its atlas task was completed by [13](13-tiger-engine-architecture-atlas.md). [14](14-siggraph-animation-architecture.md) records the completed, unsuccessful slide-content retrieval. This report supersedes their immediate next-task recommendations where they conflict with the decision above.

The README's historical research build label and the file digest recorded in report 10 are different provenance claims. Reports 09–10 did not independently establish that the supplied executable exactly matches the earlier research build. A shared image size alone does not resolve that gap.

All 14 reports were read. This phase inspected their text, not the original snapshots, executable, local analysis databases or retained diagnostic bundles. Product availability and upstream release status from reports 11–12 were not refreshed.

## 2. Review ledger

| Report | Evidence retained | Current classification / reconciliation |
| --- | --- | --- |
| [01](01-projection-and-camera.md) | Historical camera/projection and position observations | Build-scoped observations and geometric interpretations. Null reads do not prove object destruction or lifetime. |
| [02](02-player-state-table.md) | Repeated slot structure, scalar/vector observations and documented decoding checks | No actor identity established. Body-point names are interpretations; absence of identified ordinary pointers is a limited negative result. |
| [03](03-pose-descriptors.md) | Descriptor-like records, pose-like arrays, duplicate values and changing addresses | Coordinate, skinning, allocation and tearing explanations require qualification. No owner or exact lifetime established. |
| [04](04-handle-pools.md) | Descriptor candidates, transform-containing records and reported resolver arithmetic | Identity-store conclusion withdrawn. Descriptor scan range and inferred extents must not be treated as validated allocation bounds. |
| [05](05-open-questions.md) | Historical questions | False identity premises corrected; single-owner assumption removed; current priorities are section 6 below. |
| [06](06-method-notes.md) | Description of earlier methods and consistency checks | Relational identity join and exclusivity claim superseded by 07–08. Geometric plausibility is not semantic proof. |
| [07](07-actor-id-occurrences.md) | Original occurrence counts, regions and examples | Key-stub occurrences, not actor occurrences; regional sum and stated total do not reconcile. Adjacency is not universal proof of paired equivalent keys. Original filename retained for links. |
| [08](08-correction-key-stub-pairs.md) | Equal-key tests and the flat-list exception | Governing correction. Cache classification remains an interpretation; stable keys do not establish object lifetime. |
| [09](09-offline-rea-import-assessment.md) | REA admission and first timed-out import | No new resolver/function/caller validation. Admission is not completed import. |
| [10](10-ghidra-import-diagnostics.md) | Bounded PE inspection, loader-stage samples, memory telemetry, minimal control and raw import | Working environment; complete target PE import unconfirmed. Raw offsets are not virtual addresses. |
| [11](11-pe-loader-compatibility.md) | Passing ordinary delay-import controls and selected upstream review | Positive controls, not a reproduction or fix of excessive target markup. |
| [12](12-static-analysis-alternatives.md) | Dated options matrix and address discipline | Retain the distinction between supported capability and tested target compatibility. Atlas recommendation completed. |
| [13](13-tiger-engine-architecture-atlas.md) | Source/claim ledger and explicitly labeled diagrams | Historical design evidence; no bridge to present target layouts. Diagram 2's inferred edges remain inferred. |
| [14](14-siggraph-animation-architecture.md) | Direct/archived retrieval outcomes and capture locators | No deck bodies inspected. Archive-index availability is not inspected slide evidence. Further immediate retries are not a research priority. |

## 3. Established observations and their limits

### Player-state records

**Recorded:** report 02 describes a fixed-stride, 32-slot family with occupied/empty patterns, scalar values, encoded vector-like blocks and a plain local-position consistency check. Report 08 records equal-key results for all 15 occupied slots tested. Repeated selected references reduce to 13 distinct values in that capture.

**Established correction:** those selected values are references to key fragments. The duplicate references in different slots are key reuse, not duplicate actor identities. Report 08 also clarifies that the two references can be different addresses returning the same key; report 02's earlier “two copies” wording was misleading.

**Interpretation:** “player-state,” “root,” “torso,” “head” and “eye” are historical working roles based on correlations and plausible geometry. The records have not been established as authoritative simulation state, skeletal joints, a replication schema or an entity registry.

**Lifetime:** no documented creation/destruction or slot-reuse contract. Key stability over minutes, as reported in 02, is a property of the tested decoding material; it is not evidence that a logical character, slot assignment or associated allocation persisted for that interval. No ordinary pointer identified in a sample is not proof of no association.

Sources: [02, Fields and validation](02-player-state-table.md), [08, tests and consequences](08-correction-key-stub-pairs.md).

### Handle-pool-style structures

**Recorded:** report 04 describes a descriptor table, varied record strides, transform-containing records and code interpreted as an indexed lookup. Report 08 reports 606 equal-key paired records with 99 distinct keys in the selected pool coverage. Other regions also reuse the selected references.

**Not established:** an actor-to-transform identity store, a skeleton-component pool, generation semantics, a callback/vtable classification, or allocation ownership. The stored code-address purpose remains unresolved. Reports 09–14 supplied no independent function-level confirmation of the older resolver account.

Two limits must stay visible:

- The scan reported 374 valid-looking candidates extending to index 1500, whereas the reported resolver's index addresses only 0–1023. Candidates beyond that range cannot be assumed reachable through that resolver. This is not proof of either the complete allocated table extent or another resolver.
- Report 04 infers an extent of 400 entries from neighboring bases, while another passage reports 724 sampled entries. The prose does not establish an identical valid sampling domain for both. Preserve both historical counts, but do not use the larger sample to certify pool extent or population percentages. Adjacent bases are not allocator evidence.

Report 07 also has an unresolved arithmetic discrepancy: regional hit rows sum to 1731, versus its stated outside-table total of 1743 (difference 12). Including 26 inside-table hits gives 1757 from the listed rows rather than the stated 1769. No missing region or corrected total is inferred; all original counts remain visible. This affects aggregate-count reliability, not report 08's separate equal-key tests.

**Lifetime:** persistence of these entries, their identities and their transform contents is unknown. Index/physical-slot mismatches admit several explanations; recycling or relocation remains a hypothesis.

Sources: [04](04-handle-pools.md), [08, descriptor caveat](08-correction-key-stub-pairs.md), [09, requested-analysis status](09-offline-rea-import-assessment.md).

### Evaluated pose-like data

**Recorded:** report 03 describes quaternion/vector-like records, surrounding descriptor fields, plausible reconstructed geometry, one to six simultaneous matching copies in described single-moment captures, and a changing live address/chunk set. Report 06 records the geometric consistency check.

These observations support the existence of duplicated pose-like values in the sampled data. They do not establish that every copy is a distinct entity or independently verify the original per-character association.

**Interpretation:** evaluated animation output is a useful working category. A particular allocator, ring buffer, rendering stage or persistent owner is not identified. Contiguity does not establish one allocation. Differences observed during polling are consistent with updates occurring at different times; “mid-update tearing” is a possible explanation, not a measured synchronization contract.

The historical reconstruction uses a descriptor root as its reference. Calling those values “local” does not establish parent-joint-local coordinates. Matrix-shaped data does not establish bind-space semantics or a skinning consumer. The 0x50 descriptor label denotes a prefix; later listed fields describe its surrounding block.

**Lifetime:** changing addresses demonstrate storage variation, not a quantified validity interval. No producer/publication/last-reader/reuse sequence was recorded. A described single-moment capture cannot supply that sequence, even if the captured bytes are coherent.

Sources: [03](03-pose-descriptors.md), [06](06-method-notes.md), [13, sections 5 and 8](13-tiger-engine-architecture-atlas.md).

### Lifetime summary

| Subject | Observation that survives review | Lifetime conclusion allowed |
| --- | --- | --- |
| Key material | Tested equivalent references and reported stability | Limited to tested key behavior; no entity-lifetime inference |
| Player-state slot | Reported occupied/empty and value patterns | No identity continuity or reuse contract |
| Pool entry | Reported record content and lookup interpretation | No persistent actor ownership or verified allocation duration |
| Pose-like copy | Matching values and varying observed storage | No exact frame count, owner, retirement event or allocator |
| Skeleton resource / controller | Conceptual roles in the architecture study | No corresponding target instance or lifetime established |
| Historical renderer frame packet | Primary-source finding in report 13 | Applies to that documented renderer, not automatically to the captured records |

## 4. Superseded conclusions and narrow corrections

| Previous claim | Current baseline |
| --- | --- |
| XOR key-stub RVA is an actor ID; matching records identify a character | **Retracted by 08.** Matching decoding references establish key sharing only. |
| Selected values occur only in the transform-containing pool | **Superseded by 07–08.** Wider occurrence coverage includes several regions. |
| Every adjacent pair is an equivalent-key record | **Too broad.** Report 08 tests selected paired records and identifies a flat stub-list exception. |
| The pool is a persistent actor-transform store | **Unsupported.** Both the identity relation and lifetime were unestablished. |
| One persistent skeleton component must own all evaluated outputs | **Unestablished premise.** Continuity, asset management and output storage may be separate responsibilities. |
| Pose contiguity proves one allocation; polling differences prove tearing | **Interpretations only.** Relevant allocation/synchronization evidence is absent. |
| Descriptor-shaped data beyond the reported index range proves more reachable descriptors | **Unsupported.** Candidate shape is not reachability or allocated extent. |
| A mangled header explains the later file's import failure | **Unverified historical explanation.** Report 10 found consistent top-level structure, nested anomalies and expensive loader work; earlier dump identity remains unresolved. |
| Passing controls, raw import or an upstream warning change solves target import | **False inference.** They answer different questions; no full target import was established. |
| Archive capture records or a syllabus verify animation data flow | **False inference.** Report 14 obtained no deck body; topic order is not runtime order. |

The commit accompanying this baseline makes wording/scope corrections in README and reports 01–08, and adds roadmap notes in 12–13. It preserves numeric experimental examples, the occurrence tables, fixture sources and reported resolver pseudocode. The earlier commit remains available for the exact original prose. No operational procedure, offset discovery or extraction capability is added.

Reports 09–11 and 14 remain unchanged. Report 07 keeps its legacy filename to avoid broken links. References to “actor ID” remain only where they name the retracted interpretation, an unresolved concept, or the historical filename.

## 5. Historical Tiger architecture: comparison without identification

The primary-source claims below are inherited from report 13's inspected-source ledger, not a new reading of the original presentations. Abstract-only and indexed-text limitations continue to apply.

| Historical finding | Relevant observation/question | Permitted interpretation | Transfer that is not justified |
| --- | --- | --- | --- |
| Componentized object system and shared lifecycle/state contracts, C01–C03 | Several observed record families | Separate responsibilities are a useful conceptual vocabulary | A particular ECS layout, identity schema or component owner |
| Job graph and resource access/lifecycle validation, C05–C07 | Output coherence and validity are unresolved | Ask when a result is published and when its last consumer finishes | Exact target job ordering, timing or synchronization |
| Separate game/render/visibility representations, C11–C12 | Similar values may appear in multiple containers | Multiple representations can exist without being the same object | Classifying any observed container as the renderer |
| Disposable frame packets and constrained rendering phases, C13–C17 | Duplicate pose-like output | A documented example shows output lifetime can differ from logical-state lifetime | Assigning those buffers the historical double-buffering scheme |
| Action, rig and layer course topics, C08 | Animation responsibility boundaries | Preserve the distinction as vocabulary | Promoting Diagram 2's dashed edges to verified data flow |

Source: [13, claim table and diagrams](13-tiger-engine-architecture-atlas.md); access limit: [14, comparison with Diagram 2](14-siggraph-animation-architecture.md).

**Interpretation:** the most useful transferable ideas are identity versus location, asset versus instance, continuity versus output, and evaluation versus publication. They are questions and distinctions, not a recovered Marathon architecture. Shared ancestry is not an ABI, layout or lifetime guarantee.

## 6. Three highest-priority unanswered architectural questions

### Q1 — What establishes logical identity across representations and reuse?

**Why first:** the retracted join invalidated conclusions built on supposed entity correspondence. Later ownership claims require an explicit association, not merely matching values.

**Evidence required:** a documented identity contract specifying scope, uniqueness and reuse, plus explicit associations between representations in the same implementation/generation. An authoritative public interface or source-owned system can supply such a contract for itself. Historical counts, key reuse and geometric proximity cannot supply it for Marathon.

**Resolution criterion:** every claimed association states what it identifies and when it stops being valid; identity cannot silently change when storage is reused. Without implementation-specific evidence, the target answer remains unknown.

### Q2 — Which responsibilities own animation continuity and skeleton resources?

**Why second:** “the skeleton owner” conflates reusable definitions, instance state and evaluation products.

**Evidence required:** explicit ownership and sharing rules, creation/reset/release responsibilities, and reference-validity rules for asset definitions and per-instance continuity. A diagram showing data flow without lifecycle semantics is insufficient.

**Resolution criterion:** distinguish definition, instance state, coordinator and output; name lifecycle responsibilities without assuming they correspond one-to-one with allocations. Historical Tiger source evidence would answer its own version only.

### Q3 — What does an evaluated output mean, and how long may each consumer use it?

**Why third:** useful bytes can be duplicates, partial products or consumer-specific representations. Validity cannot be inferred from an address or a pose shape.

**Evidence required:** declared coordinate/bind conventions and consumers, together with an explicit producer → publication → reader completion → reuse contract. This must distinguish logical evaluation version from physical storage and, where applicable, CPU from GPU completion.

**Resolution criterion:** every output category has a defined meaning and validity interval; reuse cannot precede its last allowed reader. No amount of matching snapshot values alone supplies that contract.

These are evidence requirements, not requests to collect new protected memory or to reconstruct target mechanisms. The current corpus cannot fully answer any of the three for Marathon.

## 7. Practical next direction

**Create one independently authored, offline animation-lifetime reference model with deterministic event traces.** Use an already installed language and its standard library; no engine SDK, imported game content, live process access or new package is necessary.

Model only conceptual responsibilities: a shared skeleton definition, independent instance continuity, an evaluation result and consumers. Use invented labels and transforms. Compare two explicit storage/ownership choices capable of producing matching output copies. This is a new conceptual study, not a rerun of the PE, decoding or snapshot work.

Three bounded cases should cover:

1. Storage is reused while logical identities remain distinct.
2. Two instances share a definition but retain independent continuity.
3. A result stays valid until all declared readers finish, even after its producer finishes.

**Expected value:** demonstrate exactly which observations fail to distinguish competing architectures and which lifecycle contracts would distinguish them. This can retire false necessity claims without pretending to discover an undocumented object.

**Success criteria:** one small readable model, three deterministic traces, explicit invariants for Q1–Q3, a comparison of the two ownership choices, and a short statement of what additional evidence would distinguish them. Label all model behavior invented; do not reuse proprietary offsets, handles or decoding details. Stop after this bounded result.

**Limit:** a successful model resolves conceptual ambiguity, not Marathon's implementation. Promote a target-specific answer only when appropriate direct evidence exists. Do not turn model choices into inferred Tiger facts.

Other decisions:

- Retain existing bounded PE results and file-offset/RVA/VA discipline; there is no present need to reopen the executable.
- Defer another full importer or installation until a concrete unmet, in-scope question justifies it. No alternative provider has demonstrated target compatibility.
- Resume slide inspection only if a genuinely accessible primary copy appears; routine retries are not the next task.
- Preserve software/license claims as dated assessments, not current purchasing advice.

## 8. Completion and maintenance

This review read README and reports 01–14 at the pinned baseline, reconciled their conclusions, and added no binary or memory evidence. No game launch, executable read/modification, import, live-memory access, decoder run, protection work, software installation or proprietary upload occurred.

Future changes should name the claim being changed, its evidence class, source/build scope and the observation that changes its status. A new interpretation must not silently relabel an old measurement. Keep unresolved sampling domains and unavailable sources visible.

Only Markdown documentation is included in this commit. Historical evidence is retained; current priorities and interpretations start here.
