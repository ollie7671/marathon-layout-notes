# 17 - Binary Ninja feasibility

Date: 2026-12-18 UTC  
Baseline: [81c8c71](https://github.com/ollie7671/marathon-layout-notes/tree/81c8c71000bb5f4cb0479e5f5fc22102cdf5ce71)

## Decision

**Qualified success: Binary Ninja Free passes the independently authored controls and completes Marathon's native PE load. Completed whole-program analysis and Marathon database persistence are not established.**

This supersedes the earlier absence-of-an-installed-alternative blocker. It does not establish Marathon's animation objects, skeleton ownership, pose lifetime, or the correctness of every recovered function.

## Installation and local operation

Installed **Binary Ninja Free 6.0.10905-Stable**, UI build **fe7968aa**, Windows file version **6.0.10905.0**, per user at `%LOCALAPPDATA%\Programs\Vector35\BinaryNinja`.

The [official Free page](https://binary.ninja/free/) linked directly to the [Windows installer](https://cdn.binary.ninja/installers/binaryninja_free_win64.exe). Windows Authenticode reported **Valid**, signer **Vector 35 Inc**, certificate thumbprint `0E164C61A81A1BD5E52964AA44E454047020EF02`. Installer SHA-256:

```text
5BE2EF60F48650B3D441AA87892565E24098F33C55B43F378A0BBFB0B7EB2711
```

Installation used the vendor's setup wizard. The completed elevated installer initially blocked automation; the user subsequently dismissed it. No paid license, unrelated package, Python API enablement, or third-party analysis plugin was installed. Free is licensed for noncommercial use/internal evaluation; see the [vendor license](https://docs.binary.ninja/about/license/free.html).

The persisted user settings disable automatic PDB downloading, Debuginfod, collaboration, extension networking, external resources/URLs, release notes, update-channel queries, automatic update checks and crash reporting. These are documented [application settings](https://docs.binary.ninja/guide/settings.html), not an OS firewall guarantee. No cloud analysis or proprietary-file upload was requested.

Marathon was analyzed from a hash-identical copy under `%LOCALAPPDATA%\BinaryNinjaResearch\bn17`, outside OneDrive, to keep any future database out of a sync folder. The original executable was untouched.

## Independently authored controls

Used the existing minimal PE fixture and [report 16's C++ model](16-animation-lifetime-reference-model.md), without rebuilding, changing, or executing either binary during this phase.

| Check | Minimal return-42 PE | Animation lifetime model |
| --- | --- | --- |
| PE/x64 recognition and expected entry VA | Pass | Pass |
| Original PE section mappings | 1/1 matched | 6/6 matched |
| Function inventory | 1 function | 252 functions reported |
| Local disassembly and Pseudo C | Pass | Pass on inspected functions |
| Comparison with known source | Returns 42 | Main/dispatch and copies-test checks agree |
| Database save, close and reopen | Pass; 1,736,704-byte BNDB | Pass; 2,809,856-byte BNDB |
| Original SHA-256 unchanged | Pass | Pass |

Input hashes:

```text
return42-x64.exe
BBA3DD02DE6975417AC96AD090AA3898A65BA689E3B303037075E901808227A1

animation_lifetime_tests.exe
646F6D8C53456173C72588E359BEE75ACADB8770DABB4D4907AE25B2A9910608
```

For the minimal fixture, RVA `0x1000` maps to VA `0x140001000` and file offset `0x200`. Recovered instructions were `mov eax, 0x2a; ret`; Pseudo C returned `0x2a`. For the model, the same starting code RVA maps to file offset `0x400`, illustrating why offsets cannot be substituted for RVAs.

The model's `main` at VA `0x14000A2C0` recovers the argument-count checks, A/B dispatch, and identity/sharing/copies loop. The two dispatch routines lead to distinct copies tests. Their recovered final-consumer checks expect one retained slot for A and zero for B; both check the next evaluation's step 2 and first X value 12, agreeing with the source. These are sampled semantic checks, not proof of complete C++ reconstruction. Optimized pseudocode contains lossy types and does not reproduce the source's exception structure verbatim.

Section starts, virtual extents, raw offsets, raw lengths and executable flags matched the independent PE reader. Beginning/end byte samples matched except for one model IAT sample: its four pointer-sized entries were redirected into Binary Ninja's synthetic `.extern` range. The sample lies within the declared IAT. This is an analysis-view transformation; the executable hash stayed unchanged. Synthetic sections and zero-filled alignment ranges must not be mistaken for extra on-disk PE sections.

## MCP integration

The installed built-in GUI server listens on **127.0.0.1:24642**, endpoint `/mcp`. MCP initialization succeeded: server `binaryninja_ui_mcp` version `0.1.0`, negotiated protocol `2025-11-25`. Tool discovery and actual file-open, mapping, disassembly, pseudocode, status, abort, close and reopen requests succeeded.

The [vendor's MCP documentation](https://docs.binary.ninja/guide/mcp.html) supports this GUI HTTP route on Windows/Free. Headless MCP and general API/plugin access are separate capabilities and were not assumed available.

Added the documented registration to the existing Codex configuration, preserving other entries and making a local backup:

```toml
[mcp_servers.binaryninja_gui]
url = "http://127.0.0.1:24642/mcp"
```

This session exercised standard MCP HTTP requests through a small local Python-standard-library client. Native Codex tool discovery after a client reconnect has not been verified; registration is not proof of hot reload.

**Save limitation:** the installed `bn_open_item_save` schema accepts only an open-item handle. Its first save opens a desktop filename dialog. Both control databases were saved through that dialog before the user requested MCP-only interaction. One client request timed out while its dialog remained pending; the eventual database and successful reopen establish persistence. This was a client/dialog timeout, not a PE-loader failure. Subsequent work used MCP without screen control. A fully unattended first database save was not established.

## One bounded Marathon compatibility attempt

Original and staged file: **904,995,408 bytes**. SHA-256 matched before and after inspection:

```text
3D584888BF1095E0F1711B9172A959EF653D52C8CCBBAA6F1B28D8B0ACA2060D
```

| Question | Observed result |
| --- | --- |
| Native PE load | Completed in **12.751 seconds**, including the local client initialization/request interval |
| Architecture and base | PE, x86_64, windows-x86_64; base `0x140000000` |
| Section mappings | All **8 original sections** matched retained PE metadata for this exact hash |
| Executable byte sampling | Two bounded samples in the executable section matched the local file |
| Loader-created view | 18 segments, 10 sections including synthetic sections |
| Function identification | **290,682 candidates** reported after stopping analysis; not individually validated functions |
| Local decompiler | Entry-point Pseudo C rendered, but reported **needsUpdate=true**; completed target decompilation is unverified |
| Complete automatic analysis | **Not completed**; stopped deliberately for resource pressure |
| Marathon BNDB save/reopen | **Unverified**; first-save dialog requires a user action under the MCP-only preference |

Only approximately 3.2 GiB of physical RAM was free before opening. Samples rose from 2,876 MiB private / 2,498 MiB working set to 3,935 MiB private / 3,385 MiB working set, while free physical RAM fell to 896 MiB. MCP abort changed `DisassembleState` to `IdleState`; the latter indicates an aborted idle view, not completed analysis. A later sample was about 4.29 GiB private memory. These are samples, not a measured peak or minimum RAM requirement. No out-of-memory failure or crash was observed.

The planned five-minute analysis budget was curtailed by memory pressure. There was one Binary Ninja PE-open attempt and no repeated Ghidra import. Mapping validation reused the previously retained header report after verifying its hash, rather than repeating the earlier import investigation. No protected code reconstruction, runtime observation, pointer-chain investigation, or animation-component search occurred. Proprietary pseudocode and bytes are not included here.

## Next decision

**One next step: validate completion and persistence of a bounded analysis session with adequate available RAM.** Preserve the current paused view through a user-confirmed local database save, then verify reopen and a completed nonsensitive function with `needsUpdate=false`, while monitoring memory. Do not treat the candidate count or rendered incomplete entry pseudocode as success criteria.

The environment is validated for the controls and for Marathon PE mapping. It is not yet validated for reliable completed Marathon architectural analysis. No actual animation ownership relationship has been discovered.
