# 20 - Binary Ninja function completion

Date: 2026-12-19 UTC  
Baseline: [6c11392 / report 19](19-binary-ninja-semantic-validation.md)

## Decision

**Binary Ninja can produce completed analysis artifacts for the independently identified ordinary export when analysis is allowed to run. Semantic validation still does not pass. No-go for broader Marathon implementation analysis using this result as trusted evidence.**

This corrects an important limitation of report 19: its zero-block and unavailable-pseudocode observations followed an immediate analysis abort. They did not demonstrate an inherent inability to analyze the selected function.

This single controlled attempt produced three basic blocks, available disassembly and untruncated Pseudo C with `needsUpdate=false` in approximately 43 seconds. The recovered body was not established to implement the documented Boolean initialization query. No protection or obfuscation investigation was undertaken to explain the discrepancy.

## Reviewed behavior and available controls

The [Binary Ninja user guide](https://docs.binary.ninja/guide/index.html#analysis) describes automatic analysis after opening and prioritization of user-requested analysis. Reopening this existing database was independently observed to schedule analysis. The same guide explains that progress totals can grow during discovery; they are not a stable completion percentage.

The [version 6 BinaryView API documentation](https://api.binary.ninja/binaryninja.binaryview-module.html) states that abort suspends the workflow machine, with recovery through its enable API. The installed MCP interface exposes open, status, update and abort operations but no workflow-enable or function-scheduling control. An update request was therefore not used as an assumed resume mechanism.

The [function API documentation](https://api.binary.ninja/binaryninja.function-module.html) defines `needs_update` as whether analysis needs updating. A false value is a freshness indicator, not a guarantee of semantic correctness. Block coverage, available artifacts and behavioral agreement remain separate checks.

The [documented MCP function tools](https://docs.binary.ninja/guide/mcp.html) were sufficient to request metadata and Pseudo C for the selected entry while automatic analysis remained active. No direct Binary Ninja Python API, invented tool, GUI control, software installation or manual GUI step was used. For reference, the documented manual way to prioritize a location while analysis is running is to press **G**, enter its VA and navigate to it; that action was not needed in this experiment and is not equivalent to re-enabling an aborted workflow.

## Single controlled experiment

Used the existing report 18 database:

`%LOCALAPPDATA%\BinaryNinjaResearch\bn17\Marathon.exe.bndb`

Selected only `AK::SoundEngine::IsInitialized()` at VA `0x172999d60`. Its independent PE export identification and expected contract are established in report 19. Audiokinetic's [public declaration](https://github.com/audiokinetic/WwiseIncludes/blob/be96b3af20bf27647f458bac10d973a63cd75e02/SDK/include/AK/SoundEngine/Common/AkSoundEngine.h) specifies a no-argument Boolean initialization-status query; the exact embedded library version is still unverified.

The maximum budget was five minutes including database opening, with a one-second memory sampler and a stop threshold of less than 1 GiB free physical RAM. No private-memory cap or earlier 2 GiB cutoff was imposed. There was one database opening and no fresh executable import.

| Time from start | Observation |
| --- | --- |
| Before open | Approximately 7,518 MiB free RAM; Binary Ninja private memory 739 MiB |
| 32.8 seconds | Existing database opened successfully |
| 32.9 seconds | Metadata initially reported zero blocks and needs-update; the subsequent Pseudo C request returned `needsUpdate=false` |
| Same initial check | View remained in `DiscoveryState`; analysis had not been aborted |
| 42.9 seconds | Metadata now reported three blocks, `bool()`, no skip, and `needsUpdate=false`; Pseudo C again reported false and was untruncated |
| After completion indicators | Analysis aborted through MCP; no remaining time budget was consumed merely to continue whole-program analysis |

The initial metadata and decompiler observations were sequential, not an atomic snapshot. Their difference is consistent with analysis progressing during the requests; it is not evidence of a persistent contradiction.

Sampled minimum free RAM was **2,458 MiB**, and maximum Binary Ninja private memory was **6,342 MiB**. The memory threshold was not crossed. The experiment ended because candidate artifacts became available, not because of timeout or pressure.

## Artifact availability versus semantic validation

| Criterion | Result |
| --- | --- |
| Independently identified entry and mapping | Established by report 19; no repeated PE-loader verification |
| Analyzed basic blocks | Three |
| Function ranges | Two disjoint ranges totaling 31 bytes; one starts before the exported entry |
| Disassembly | Rendering available |
| Pseudo C | Available, untruncated, `needsUpdate=false` |
| Reported signature | `bool()` |
| Independently validated complete boundaries | Not established |
| Behavior consistent with documented API | Not established |
| Reliable semantic validation | Fail |

The reported ranges were `0x172999d12–0x172999d23` and `0x172999d60–0x172999d6e`, with exclusive ends. A range before the exported entry is not inherently invalid: code sharing and noncontiguous control flow can exist. These ranges were not independently proved to constitute the complete ordinary routine.

Local checks of the complete returned text found an undefined-operation marker in Pseudo C and no explicit return statement. The disassembly text had no recognized return mnemonic. Those checks are limited structural checks, not a full semantic interpretation or proof that the underlying executable is incorrect. In particular, absence of a textual return alone is not conclusive.

Together with the unvalidated boundaries, these observations do not support the expected Boolean behavior. The exported name and recovered `bool()` signature cannot fill that evidence gap. Recovered text and bytes were not uploaded. No unrelated functions were inspected, and no attempt was made to reconstruct or explain protection, cryptographic, anti-cheat or obfuscation behavior.

## Preservation and integrity

The semantic acceptance criteria failed, so no replacement database state was committed and no redundant database copy or persistence cycle was created. The view was closed through MCP without saving. The existing database remained **706,084,864 bytes**, with its prior local modification timestamp **2026-12-18 18:03:24**. Report 18's separate successful persistence result remains valid.

The original executable's final SHA-256 remained:

```text
3D584888BF1095E0F1711B9172A959EF653D52C8CCBBAA6F1B28D8B0ACA2060D
```

No Marathon execution, process attachment, live-memory access, binary modification, security-setting change or proprietary upload occurred.

## Final recommendation

**No-go for further Marathon implementation analysis on this validation basis.** This is a decision about the trustworthiness demonstrated by the current workflow, not a claim that Binary Ninja inherently cannot analyze the executable.

The distinction requested by this phase is resolved: allowing analysis to progress removed the missing-artifact condition. It did not establish correct function semantics. Another timed rerun would not by itself resolve the remaining boundary and behavioral uncertainty.

The long-term question remains whether persistent animation instances own shared skeleton-resource references or rely on a separate resource owner. This experiment supplies no evidence about that relationship. Do not derive ownership conclusions from these unvalidated artifacts or expand this test into protected-state investigation.
