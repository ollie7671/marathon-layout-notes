# 19 - Binary Ninja semantic validation

Date: 2026-12-19 UTC  
Baseline: [3fe0995 / report 18](18-binary-ninja-analysis-validation.md)

## Decision

**Semantic validation did not pass. A suitable, independently identified ordinary library entry was found, but the saved analysis does not provide its completed function body.**

The new evidence is more specific than the earlier import-name search: the executable exports `AK::SoundEngine::IsInitialized()`, and Audiokinetic publishes its API contract. Binary Ninja recognizes the entry but reports zero basic blocks, no ranges and `needsUpdate=true`. Its decompiler returns `function_text_unavailable`.

Report 18's verified database persistence and completed anonymous-candidate result remain valid. They do not establish reliable semantic recovery for this named routine, nor readiness for Marathon-specific component ownership research.

## Scope and method

Used the existing 706,084,864-byte database at `%LOCALAPPDATA%\BinaryNinjaResearch\bn17\Marathon.exe.bndb`. No new executable import or fresh analysis database was created. Reopening the database automatically scheduled discovery/disassembly; this was aborted through MCP as soon as the open request returned. Idle state was confirmed. No whole-program update was requested.

The earlier data-reference query for an import was not a code-reference query and did not establish that ordinary wrappers were absent. This phase therefore checked a bounded additional route: the first 20 export entries, a small set of runtime-name searches, and named initialization-status entries. It did not scan the executable's code for patterns or follow game-specific callers.

The export listing reported 437 entries. Runtime-name searches did not yield a ready standard C runtime function; substring matches included unrelated `AK::` signatures. Several export names shared an address, so names and counts were not treated as distinct verified function bodies. A small named `AK::` status query supplied the final candidate.

## Independent identity and expected semantics

Selected **`AK::SoundEngine::IsInitialized()`**.

Audiokinetic's [public AkSoundEngine.h, pinned to commit be96b3a](https://github.com/audiokinetic/WwiseIncludes/blob/be96b3af20bf27647f458bac10d973a63cd75e02/SDK/include/AK/SoundEngine/Common/AkSoundEngine.h) declares a no-argument Boolean query indicating whether sound-engine initialization succeeded. It also warns against concurrent use with initialization or termination.

This establishes an independent expected API contract. It does not identify the exact Wwise version embedded in Marathon or prove that the executable's implementation satisfies that contract.

A bounded, read-only PE export-table reader independently verified the named entry in the original executable. It used the retained PE section metadata, checked file-backed RVA bounds, capped the export table sizes, and read only metadata. It did not recover protected runtime code or interpret encryption.

| Identity/mapping check | Result |
| --- | --- |
| Decorated export name | `?IsInitialized@SoundEngine@AK@@YA_NXZ` |
| Export ordinal | 145 |
| RVA | `0x32999d60` |
| VA at the established image base | `0x172999d60` |
| File offset | `0x32999360` |
| Original section | `.text`, executable |
| Forwarded export | No |
| Binary Ninja entry | Same VA and demangled API name |

The mapping establishes an exported entry address, **not the full function boundary**. RVA, VA and file offset were kept distinct.

## Function validation result

| Requirement | Observation |
| --- | --- |
| Independent identification | Export-table identity plus the vendor's public declaration |
| Executable mapping | File-backed entry in the original executable section |
| Function boundaries | Not established: zero basic blocks and no reported ranges |
| Function metadata | Exported; `needsUpdate=true`; analysis skipped=false |
| Recovered type | Generic `int64_t()`; not accepted as recovery of the documented Boolean signature |
| Disassembly request | Returned a three-line rendering; this did not establish an analyzed instruction body or valid boundaries |
| Completed pseudocode | Unavailable: `function_text_unavailable` |
| Behavioral comparison | Cannot be performed without a trustworthy body |
| Semantic correctness | Unverified |
| New-result persistence | Not attempted: no completed semantic result existed to save |

The decompiler error explicitly said the tool requested the function-specific IL/decompiler artifact but could not return function text. The task did not substitute an anonymous candidate, infer semantics from the export name, or treat metadata flags as execution evidence.

No conclusion was drawn about why this particular body is missing. Incomplete analysis is observed; protection, obfuscation, a loader error, and a decompiler defect were not established. No attempt was made to investigate or bypass such mechanisms.

## Preservation, memory and MCP

The saved database remained unchanged in reported size and modification time: **706,084,864 bytes**, local timestamp **2026-12-18 18:03:24**. MCP reported both `modified=false` and `analysisModified=false` when the view was closed without saving. No additional save/reopen cycle was justified by a new completed result.

The one-second sampler for this phase's final database opening observed at least **2,115 MiB free RAM** and at most **6,306 MiB Binary Ninja private memory**. These are sampled opening values, not bounds for the entire session. The 1 GiB stop threshold was not reached. The view was closed at the end.

MCP communication worked at the existing loopback endpoint. A correction to the earlier operational wording: a manual server-start step must not be assumed necessary after every restart. On a preceding restart in this continuation, the user reported taking no start action, and the endpoint was already responding when checked. The reliable procedure is to check connectivity first; the automatic-start mechanism itself was not investigated. Native Codex tool discovery remains separate and unverified.

The original executable SHA-256 still matched:

```text
3D584888BF1095E0F1711B9172A959EF653D52C8CCBBAA6F1B28D8B0ACA2060D
```

No game execution, live-memory access, proprietary modification, software installation, protected-state investigation, or upload of bytes, pseudocode, binaries or databases occurred.

## Next substantive decision

**Do not yet use recovered Marathon pseudocode as authoritative evidence of animation ownership.** The missing requirement is completed, independently checkable analysis of a known ordinary function; database persistence is no longer the obstacle.

The next substantive architectural question remains specific: **does destruction of a persistent animation instance release a shared skeleton-resource reference, or does a separate resource owner manage that lifetime?** Resolving it would require independently identified lifecycle routines, trustworthy call targets and verified reference-management behavior, supported by documentation for the same implementation. Those prerequisites are not met here.

No additional conceptual model or repeated whole-program experiment is recommended. If narrowly scoped analysis later becomes available, this named initialization query is a concrete semantic control with an independent contract; until then, this phase is complete with a negative semantic-validation result.
