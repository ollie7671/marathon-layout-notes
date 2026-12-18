# 12 - Static-analysis alternatives and research direction

Date: 2026-12-18 UTC  
Scope: planning from retained offline evidence and public technical documentation.

## Decision

> **Roadmap update:** the atlas proposed here was completed in [13](13-tiger-engine-architecture-atlas.md); [14](14-siggraph-animation-architecture.md) records the subsequent slide-access limit. [15](15-research-baseline-and-next-decisions.md) now governs next decisions. The vendor/provider matrix below remains a dated assessment, not a fresh availability check.

**Continue with a source-cited architecture study and the existing bounded PE readers. Defer another full native importer until a specific research question justifies it.**

The next recommended research direction is a **public Destiny/Tiger object-and-animation architecture atlas**, with explicit historical scope and no proposed Marathon memory layouts. It can produce useful, reviewable conclusions without installing software or repeating import experiments. Existing byte and PE readers remain suitable for general format questions, subject to the address and coverage rules below.

IDA is a legitimate candidate for a later independent loader evaluation, not a verified solution. IDA Free offers local disassembly, but its decompilation is cloud-based. Binary Ninja Free is a more relevant no-cost candidate if local pseudocode becomes essential, while Cutter/Rizin offers an open-source route. None has been tested on this Marathon file, and no installation is recommended as the immediate next step.

## 1. Evidence reused and work performed

Read before proceeding:

- [09 - Offline REA/Ghidra import assessment](09-offline-rea-import-assessment.md): target admission succeeded; the 330-second startup deadline expired before a completed analysis was established.
- [10 - Ghidra import diagnostics](10-ghidra-import-diagnostics.md): native loading remained incomplete in the controlled budget; raw-byte import and bounded Python/.NET metadata readers worked.
- [11 - PE-loader compatibility](11-pe-loader-compatibility.md): ordinary independent delay-import controls passed; the known upstream warning change was not a demonstrated performance fix.

The report-10 artifact identity is 904,995,408 bytes, SHA-256 **3D584888BF1095E0F1711B9172A959EF653D52C8CCBBAA6F1B28D8B0ACA2060D**. That identity is inherited evidence, not a new file read in this phase.

This phase reviewed vendor/provider documentation, public conference materials and the prior reports. No executable was opened, no import or fixture test was rerun, and no new performance measurement was made. Provider availability below comes from reports 10–11, not a fresh inventory of every installed application. “Not configured” does not prove software is absent from disk.

Public-document retrieval and this report's GitHub commit used the network. Binary research remained offline: no executable, proprietary bytes, diagnostic dump, or analysis database was sent to a service. No software was installed, purchased, activated, or reconfigured. No game launch, process attachment, protection bypass, or protected-state investigation occurred.

## 2. Decision matrix

“Value” is an assessment for the present research scope, not a benchmark.

| Route | Technical capability | Main limitation / evidence status | Installation and license requirements | Expected value / decision |
| --- | --- | --- | --- | --- |
| Existing bounded Python PE reader + .NET header cross-check | File identity, declared sections/directories, range checks, selected structurally validated records | Report 10 validated specific checks, not every nested structure or runtime behavior | Already used; no new installation | **High now** for general PE-format work; retain |
| Existing pefile 2024.8.26 | Headers and selective directory parsing; distinct offset/RVA APIs | Report 11 validated ordinary controls only; selective loading is not a universal resource bound | Already installed | **Medium now** as an independent structural reader |
| Existing Ghidra raw-byte/no-analysis view | File bytes and explicit file-offset annotations | Report 10 succeeded, but produced no PE mappings, instructions or functions; that read-only Program was discarded | Installed; no new license | **Medium when a byte-view question arises**; no repeat needed now |
| Existing Ghidra PE loader / REA | Mapped native analysis, disassembly and pseudocode once loading succeeds | Working on controls; Marathon did not finish within tested limits | Installed | **Low immediate value** from another unchanged attempt; defer |
| IDA Free | Local x86/x64 disassembly and saved analysis | Cloud-only decompilation; no IDAPython; Marathon compatibility untested | Installation approval if absent; free/noncommercial license and activation requirements | **Conditional** second-opinion disassembler; not offline pseudocode |
| IDA Pro with a suitable local decompiler entitlement | Native analysis plus local pseudocode and automation, depending on purchased configuration | Paid edition name alone does not guarantee local decompilation; no target benchmark | Explicit approval for installation and any commercial license | **Potentially high later**, but unjustified expenditure now |
| Binary Ninja Free desktop | Local x86/x64 decompilation and saved databases | Restricted API/plugin access; target compatibility and resource use untested | Installation approval if absent; free-edition terms/noncommercial use | **Best no-cost shortlist candidate for later local pseudocode**, not a current remedy |
| Cutter/Rizin | Independent analysis front end, disassembly, graphs; Cutter integrates native Ghidra decompilation | Different loading path does not establish compatibility; analysis quality/scaling untested | Installation approval if absent; open source, no commercial license purchase | **Plausible later alternative**, with additional validation/setup |
| REA Hopper / Kuna | Alternative native providers in supported environments | Reports 10–11 identify current Windows-host limitations | Different supported environment and possibly licensing/setup | **Low immediate value**; avoid host migration as a speculative fix |
| Cloud analysis/decompilation services | Remote native analysis | Incompatible with this offline/no-upload workflow | Network service and applicable terms | **Exclude** for proprietary target material |
| Public Bungie engineering sources | Documented historical design, terminology, scheduling and authoring constraints | Not proof of present Marathon implementation or binary layout | Browser/document access only | **Highest immediate research value**; recommended direction |

Product capabilities and licensing summaries were checked on the official [IDA Free page](https://hex-rays.com/ida-free), [Hex-Rays offline-use FAQ](https://hex-rays.com/faqs/does-ida-9.0-subscription-require-online-connection), [IDA plans](https://hex-rays.com/pricing), [Binary Ninja Free page](https://binary.ninja/free/), [Rizin site](https://rizin.re/), and [Cutter site](https://cutter.re/). Commercial eligibility was not determined, and no quoted price or entitlement is assumed.

### IDA: what it would and would not change

A second PE loader could supply independent evidence. Its success cannot be inferred from IDA's reputation or the fact that Ghidra timed out.

Hex-Rays documents offline disassembly separately from cloud decompilation. IDA Free supports x86/x64 and saving analysis, but its decompiler uses the cloud and its FAQ excludes IDAPython access. Buying a cloud-decompiler plan would not satisfy the offline-pseudocode requirement. Any later purchase must explicitly include the required local x64 decompiler. [IDA Free](https://hex-rays.com/ida-free), [offline-use FAQ](https://hex-rays.com/faqs/does-ida-9.0-subscription-require-online-connection).

There is an important qualification to the automation limitation: current [REA IDA-provider documentation](https://github.com/morluto/rea/blob/main/docs/providers/ida-provider.md) describes an experimental native GUI bridge for IDA Free that does not require IDAPython, as well as separate headless profiles. Thus “no IDAPython” does **not** mean all REA integration is impossible. It still requires additional components and configuration, has profile-specific verification limits, and does not make Free's decompiler local. Current repository documentation may be ahead of installed REA 7.2.0. No bridge was installed or tested here.

In this documentation, “attached” can mean attached to an IDA analysis GUI/database; it does not necessarily mean debugging a running target. This report does not authorize any game-process attachment.

Binary Ninja's current Free page distinguishes its local desktop product from its upload-based Cloud product. The desktop edition advertises x64 pseudocode, database saving and an MCP server while restricting general API/plugins. Those product-level statements do not establish integration with this REA installation. Cutter's native Ghidra decompiler also does not imply use of Ghidra's Java PE importer; its Rizin-backed workflow is a distinct candidate. [Binary Ninja Free](https://binary.ninja/free/), [Cutter features](https://cutter.re/).

## 3. What raw bytes and bounded readers can reliably establish

**Yes: general binary-format analysis can continue. No: a raw view is not a recovered executable image.**

Report 10 already established header/section consistency, selected import-table checks and a complete file-offset byte view. These observations remain useful without functions or a decompiler. They do not validate every directory, explain why anomalous data exists, establish executed code, or identify runtime object ownership.

### Coordinate discipline

The following rules apply to ordinary, unambiguous PE mappings:

| Coordinate | Meaning / conversion |
| --- | --- |
| File offset F | Position in stored bytes. The prior BinaryLoader base-zero address is F. |
| RVA R | Image-relative location, distinct from F. |
| Preferred VA | Optional-header ImageBase + R; not an observed live address. |
| Section-backed conversion | With section RVA S and raw pointer P: F = P + (R - S), only within validated raw backing and file bounds. |
| Virtual-only tail | Declared image storage without corresponding stored bytes; never continue a file-linear read into the next section. |
| Certificate directory | Its address field is a file offset, not an RVA. |

Validate headers separately; do not force them through a section formula. Reject ambiguous overlaps, gaps and unsupported alignment/padding cases. Check the entire requested span, not just its first byte. A live base and relocations cannot be inferred from the raw view. These distinctions follow the [Microsoft PE specification](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format).

For an **invented arithmetic example**, let S = 0x2000, P = 0x400, raw size = 0x200 and virtual size = 0x600. RVA 0x2050 corresponds to file offset 0x450. RVA 0x2300 is in virtual-only storage, so it has no corresponding stored byte in that section. Reading file offset 0x700 instead would be an error. This is explanatory arithmetic, not a new executable experiment or a Marathon address.

### Practical evidence rules

Use an explicit record such as:

~~~text
artifact_sha256
coordinate_kind: file_offset | rva | preferred_va
start, length
section_or_header
backing: file | virtual_only | ambiguous | unmapped
observation_source, parser_version, limits, stopping_reason
claim_status: observed | derived | hypothesis | unknown
~~~

This is a recommended reporting convention, not a newly implemented parser.

- Preserve declared values separately from derived mappings and parser-produced counts.
- Stop at invalid references, section/file boundaries and explicit byte/record limits; record incomplete coverage rather than treating truncation as an empty result.
- Keep strings as located byte patterns unless a validated structure gives them a role.
- A section's name or byte entropy does not identify a protector, encryption scheme or executable behavior.
- Treat exception records as metadata about code ranges, not an exhaustive proof of all function boundaries.
- Keep the existing anomalous delay directory classified as partially understood; do not rescan it under looser bounds.

The [pefile API](https://pefile.readthedocs.io/en/latest/modules/pefile.html) supports fast loading and explicit directory selection, plus separate file-offset and RVA accessors. These features help select work, but are not proof of hard resource limits for every nested parser. No full-load or memory-image reconstruction is required for the recommended route.

The [.NET PEReader documentation](https://learn.microsoft.com/en-us/dotnet/api/system.reflection.portableexecutable.pereader) describes a PE reader and warns that it is not designed for untrusted input. Report 10's successful header agreement is therefore a narrow cross-check, not a blanket endorsement for parsing arbitrary anomalous structures. Retain the purpose-built reader's explicit bounds as the primary control.

## 4. Public Tiger/Destiny architecture: documented versus unknown

The useful primary material is predominantly **Destiny-era, 2014–2015**. It documents Bungie's design at that time. It does not establish that a present Marathon build preserves the same implementation, ownership relationships or layouts.

| Source and inspected locator | Documented design / research value | What it does not establish |
| --- | --- | --- |
| Chris Butcher, GDC 2015, [Destiny engine presentation](https://media.gdcvault.com/gdc2015/presentations/Butcher_DestinyEngine_GDC2015_final.pdf), PDF pages 6 and 34 | The core includes an object system and reflection; animation appears in the feature layer. The notes explicitly describe a componentized object system and shared assumptions about lifetimes and state. This gives a vocabulary for studying subsystem contracts. | A particular ECS storage model, a universal entity layout, handle encoding, or Marathon compatibility |
| Barry Genova, GDC 2015, [Multithreading the Entire Destiny Engine](https://www.gdcvault.com/play/1022164/Multithreading-the-Entire-), session overview | Most engine work is organized into a job graph. Job fibers and resource tracking address scheduling and valid read/write/create/destroy lifecycles. | Specific present-day animation buffer lifetimes or a pointer owner |
| Yongjoon Lee, Tam Armstrong and Joe Spataro, SIGGRAPH 2014, [Destiny Character-Animation System and Lessons Learned](https://advances.realtimerendering.com/destiny/siggraph2014/animation/index.html), course description and syllabus | Animation design is constrained by response latency, networking/distributed AI, CPU and memory budgets. Object-update time slicing is discussed. The syllabus separates action system, runtime rig and animation layers as topics. | An executable data schema or complete networking implementation |
| Lico, GDC 2014, [Designing the Bungie Animation Workflow](https://www.gdcvault.com/play/1020441/Designing-the-Bungie-Animation), session overview | The workflow covers rigging, creation and playback across Maya and the engine. Authoring and runtime playback are distinct research subjects. | That a Maya rig object maps one-to-one to a runtime C++ object |
| David Hunt and Forrest Sderlind, GDC 2015, [Tools-Based Rigging in Bungie's Destiny](https://www.gdcvault.com/play/1022339/Tools-Based-Rigging-in-Bungie), session overview | A Python/PyMEL toolset in Maya supports rigging production and iteration across many asset categories. | Runtime ownership, game-language choice, or in-memory representation |
| Lico, [Animation in Games: Function and Automation](https://80.lv/articles/animation-in-games-function-and-automation), 25 April 2017, “Gun Animations” | First-person content is described as performance clips alongside gameplay-driven additive overlays. This provides concrete evidence that animation content has different composition roles. | The blend algorithm, storage format, or current Marathon animation graph |

PDF page numbers above are one-based physical PDF pages; printed slide numbers can differ. Conference-overview claims are explicitly limited to the overview; no video was watched or fully transcribed.

The SIGGRAPH course links slides for Action System, Runtime Animation Rig and Animation Layers. Their PPTX bodies could not be retrieved successfully in this phase: the web tool could not open them and direct public-host requests failed. Consequently, this report does not assert detailed queue rules, rig-solver order, retargeting structures or blend equations from those decks. The course page also labels networking/performance slides as pending; the syllabus is not evidence of those unpublished details.

### Working interpretation, with limits

The documented componentized object system, job scheduling, runtime animation topics and Maya tooling are **different architectural concerns**. A useful model should keep them separate until a source explicitly connects them.

It is reasonable to ask how scheduling contracts constrain animation evaluation, or how authored rig concepts become runtime inputs. Those are research questions, not verified answers about this binary. The public material supplies no verified bridge from a historical design term to the repository's old memory observations. In particular:

- “Componentized” does not automatically mean a modern archetype ECS.
- “Runtime rig” does not identify a persistent owner address.
- An authored animation layer is not evidence of a specific heap buffer.
- Shared engine ancestry is not an ABI or layout guarantee.
- Public scheduling descriptions do not explain the provenance of the unusual PE metadata.

No protected-state extraction method follows from this literature review.

## 5. Work that can continue without a full PE import

| Research question | Can continue? | Appropriate evidence |
| --- | --- | --- |
| What does the file declare about architecture, sections and directories? | Yes; reuse existing results | Report 10 and explicit specification-based mappings |
| Which general metadata checks are trustworthy or incomplete? | Yes | Retained bounded-reader output and stopping conditions |
| How should file/RVA/VA findings be recorded? | Yes | The coordinate convention above and independently authored examples |
| What did Bungie publicly document about object composition, scheduling and animation? | Yes | Dated primary presentations, abstracts and engineer accounts |
| How do historical terminology and claims differ across sources? | Yes | A source/claim ledger; contradictions preserved |
| Are imports/strings evidence of a specific engine subsystem? | Only as hypotheses unless independently corroborated | Valid structure plus separate semantic evidence |
| What are Marathon's function bodies, complete callers and runtime ownership relationships? | Not established by the current fallback | Requires additional evidence; not a deliverable of this route |
| Can protected player/skeleton state be extracted? | Outside scope | No investigation proposed |

## 6. Recommended next direction and success criteria

**Build a public architecture atlas of Destiny-era object composition, task scheduling, and animation authoring/playback.** This is one focused documentation task, not an environment migration or a binary-layout reconstruction.

Proposed next artifact: a source-cited diagram and claim ledger, using the sources above as its starting bibliography. Suggested conceptual groups are object/reflection services, scheduling/lifecycle contracts, authoring tools, and action/rig/layer topics. Any relationship not explicitly supported by an inspected source must remain a labeled question rather than an asserted arrow.

Success criteria:

1. At least four primary Bungie/conference sources, each labeled with year, engine/game scope and inspection depth.
2. At least ten concise design claims, each with an exact PDF page, inspected slide, timestamp, or named HTML section. Abstract-only claims must say so.
3. A diagram whose asserted relationships all cite those claims; no inferred runtime memory layout.
4. A glossary distinguishing component, resource, job, authoring rig, runtime rig and animation layer, with undefined terms kept unresolved.
5. An explicit list of at least five unknowns, including which historical details cannot be carried forward to Marathon.
6. Completion requires no new installation, commercial license, PE import, executable upload, process access or proprietary-state extraction.

If a source remains unavailable, record the missing detail and finish the bounded study; do not substitute community reverse-engineering claims for inspected primary evidence. The atlas succeeds by improving the documented conceptual model, not by locating engine objects in memory.

A later tool decision should be triggered by a concrete unmet question. For local pseudocode, consider an approved Binary Ninja Free desktop evaluation first if its license fits the use; consider suitably licensed IDA Pro when automation and local decompilation justify the cost. For disassembly alone, IDA Free remains a reasonable candidate. Any such evaluation must begin with authorized ordinary controls and must not be described as a fix before evidence exists.

## 7. Completion and limitations

All six planning/research tasks are addressed at documentation level. The matrix is a capability and suitability comparison, not a comparative loader benchmark. Existing format-reader results were assessed rather than rerun. Public design claims are sourced, while inaccessible slide details and transfer to Marathon remain unknown.

Only this report is committed. No binary, presentation deck, database or diagnostic dump is uploaded. The immediate route requires no additional setup.
