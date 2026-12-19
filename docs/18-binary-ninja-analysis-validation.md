# 18 - Binary Ninja analysis validation

Date: 2026-12-19 UTC (2026-12-18 local)
Baseline: [3538119](https://github.com/ollie7671/marathon-layout-notes/tree/3538119052423ba9fe4a006d6202473284f7e57c)

## Decision

**Qualified success: a local Marathon database was saved, closed, and reopened, and one small function candidate returned identical, untruncated Pseudo C with `needsUpdate=false` before saving and after reopening.**

This establishes persistence and repeatable availability of one completed decompiler result. It supersedes report 17's unverified Marathon database persistence. It does **not** establish reliable whole-program analysis, correct boundaries for the wider function inventory, or a semantically verified ordinary routine. The candidate's application purpose was not investigated. The full ordinary-function validation criterion therefore remains open.

No animation, skeleton, protected-state, cryptographic, or anti-cheat behavior was investigated. No proprietary pseudocode, recovered bytes, executable, database, or diagnostic dump accompanies this report.

## MCP connection and controls

Binary Ninja Free 6.0.10905-Stable's existing GUI MCP server responded at `http://127.0.0.1:24642/mcp`. Standard HTTP MCP initialization, tool discovery, view selection, status, decompiler, abort, save, close and open operations worked through the existing local standard-library client. No replacement registration or software installation was made. After restarting the application, the user manually selected **Plugins > MCP > Start Server**, as required by the [documented GUI startup procedure](https://docs.binary.ninja/guide/mcp.html).

**Native Codex discovery remains unverified:** Binary Ninja tools were absent from this chat's callable native tool catalog during these checks. Working HTTP MCP requests must not be represented as successful native Codex hot reload.

The installed open tool accepts a path, kind and active-view preference; it exposes no analysis options. Analysis update/abort commands operate on the active view, with no function-selection argument or workflow-enable tool.

A material correction to the earlier workflow assumption: abort is not simply a pause that an update request necessarily reverses. Observed update requests left the aborted view idle. Binary Ninja's [version 6 API documentation](https://api.binary.ninja/binaryninja.binaryview-module.html) says abort suspends the workflow machine and recovery uses its enable API. That API was not exposed by the installed MCP server; general Python API availability in Free was not assumed.

The [documented Initial Analysis Hold setting](https://docs.binary.ninja/guide/settings.html) could not be applied through these MCP tools. The user did not find it in the attempted opening dialog. Resource settings persist in a database and can override user settings, so changing a global JSON setting was not treated as a verified solution.

## Memory and earlier bounded attempts

The machine reports 15,805 MiB usable physical RAM. Earlier measurements identified substantial unrelated application use, and the user closed applications manually. No security software or system protection was disabled.

Initial 6 GiB start and 2 GiB free-memory stop thresholds were conservative experimental choices, **not vendor requirements**. After the user challenged them, the stop threshold was revised to 1 GiB free RAM. A 60-second attempt progressed from discovery through disassembly into analysis while sampled free RAM stayed at or above 2,256 MiB. It ended on time, not memory. Earlier statements implying approximately 2.5 GiB free necessarily prevented useful analysis were too strong.

A subsequent reopening in the same application process produced genuine pressure: a separate sample showed 890 MiB free and 9,364 MiB private memory; a later sample reached 9,623 MiB private memory. An abort request timed out during loading; after loading, another abort succeeded and the view closed. No out-of-memory exception or crash was established.

The user then requested a process restart. The active application exited cleanly with no open views; a second idle process was also stopped. A single fresh application process was launched. The successful sequence below followed that restart. This association does not establish a memory leak or prove restart was the sole cause of improvement.

## Successful focused persistence sequence

Database location: `%LOCALAPPDATA%\BinaryNinjaResearch\bn17\Marathon.exe.bndb`, outside OneDrive.

The selected candidate was VA `0x140001030` (RVA `0x1030`), a six-byte, single-basic-block candidate in the original executable section. Selection was for its small size, not any game-specific role. Earlier metadata reported no analysis skip, while earlier decompiler requests sometimes returned `function_text_unavailable`; function metadata alone was not accepted as completed pseudocode.

| Check | Independently observed result |
| --- | --- |
| Fresh-process database open | Completed in approximately 40.5 seconds |
| Selected Pseudo C before save | Available; `needsUpdate=false`; not truncated |
| Local render comparison | Complete returned body retained only transiently for a local digest comparison |
| Analysis stop before save | MCP abort requested; no exhaustive analysis completion claimed |
| Save | MCP returned `saved=true`; existing database path needed no filename dialog |
| Database size after save | 706,084,864 bytes |
| Close | Completed through MCP |
| Memory after close, before reopen | 6,733 MiB free; 1,339 MiB Binary Ninja private memory |
| Reopen | Completed through MCP |
| Selected Pseudo C after reopen | Available; `needsUpdate=false`; not truncated |
| Before/after render | Identical local digest and length |
| Original section virtual mappings | All eight names, starts and virtual sizes matched retained PE metadata for the unchanged executable |
| Synthetic sections | Separate `.extern` and `.synthetic_builtins` entries remained distinguishable |
| Cleanup | Analysis aborted and reopened view closed through MCP |

A one-second sampler covered opening, checking, saving, closing and reopening. Across that successful sequence, sampled minimum free RAM was **1,767 MiB**, and maximum Binary Ninja private memory was **6,312 MiB**. The 1 GiB stop threshold was not crossed. These are sampled values, not absolute extrema or a hardware sizing guarantee.

The save and reopen verify availability across a database lifecycle. Because reopening can schedule analysis, the comparison does not prove that every intermediate representation was read verbatim from disk without any regeneration. Matching Pseudo C is also not a semantic correctness proof.

## Integrity and evidence limits

The original executable's final SHA-256 remained:

```text
3D584888BF1095E0F1711B9172A959EF653D52C8CCBBAA6F1B28D8B0ACA2060D
```

No game execution, attachment, binary modification, cloud analysis, or proprietary upload occurred. Installation and fresh PE-loader verification were not repeated. Section checking reused retained PE metadata and compared the reopened database's virtual section table; this phase did not repeat raw-byte sampling or validate all raw-to-virtual segment mappings again.

Remaining limitations:

- One completed candidate is not a verified ordinary application function. Its semantics and true boundary remain unconfirmed.
- No complete whole-program analysis was demonstrated. An idle state after abort is not completion.
- Function-candidate counts changed during automatic discovery and remain unvalidated.
- Automatic analysis on reopening and the missing MCP workflow-enable/hold controls complicate predictable resource use.
- One successful lifecycle is evidence of feasibility, not long-duration reliability or a general minimum-RAM specification.
- Native Codex tool discovery is still unverified.

## Next decision

Preserve this database as a **limited static-analysis baseline**. The immediate validation question is whether a separately identified, ordinary library routine can reproduce this completion/persistence result with semantic checks; do not substitute another anonymous candidate count for that evidence.

The next architectural question remains: **what observations distinguish a persistent animation owner retaining a current-pose reference from consumers retaining job-produced poses?** Continue reasoning about that distinction using report 16's independently authored model and public architecture sources. This persistence result provides no answer about Marathon's ownership relationships.
