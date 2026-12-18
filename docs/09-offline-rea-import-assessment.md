# 09 - Offline REA/Ghidra import assessment

Date: 2026-12-18 UTC

## Result

**REA MCP works. REA accepted the executable, but a completed Ghidra import was not confirmed.** The first Ghidra inventory query timed out after 330 seconds with PE delay-import parsing errors in the retained log. No new function-level assembly, pseudocode, or reference evidence was obtained.

## Artifact and integration

| Item | Observed result |
| --- | --- |
| Input | Local `Marathon.exe` supplied by the user |
| File size | 904,995,408 bytes |
| SHA-256 | `3d584888bf1095e0f1711b9172a959ef653d52c8ccbbaa6f1b28d8b0aca2060d` |
| REA MCP server | `rea-agents` 7.2.0; responded to `binary_session` |
| Selected provider | Ghidra 12.2 |
| REA format identification | PE executable, x86_64 |
| Import mode | `ephemeral-source-immutable` |
| Ghidra loader | Portable Executable (PE) |
| Ghidra language/compiler | `x86:LE:64:default:windows` |
| Ghidra query | `binary_overview` |
| Query outcome | `provider_timeout`, startup limit 330,000 ms; observed elapsed 330,012 ms |

The repository README identifies its earlier research build as `249798.26.12.10.2300`. This run did **not** independently establish that the supplied file is that exact build. Recognizing PE headers does not establish a complete, correctly reconstructed image.

## Import evidence and limitations

REA's `open_binary` returned the file identity successfully, and the following session inspection reported an open target bound to Ghidra. This is target admission/provider selection, not proof that Ghidra finished importing or analyzing it.

The retained startup diagnostics show that Ghidra started and attempted to import REA's private copy. In the captured stdout there were:

- 24 `Invalid import pointer` errors from `DelayImportDescriptor`.
- 24 delay-load INT/IAT import-count mismatch warnings.
- A final warning that more than 100 address segments had been created.

The operation ended at its startup deadline. The output is explicitly incomplete. No `OutOfMemoryError` was confirmed, and heap pressure was not ruled out. The diagnostics do not establish whether the underlying issue is malformed metadata, image layout, packing, or another loader limitation. They also do not demonstrate that extending the timeout alone would fix it.

Retained REA error Evidence:
`ev_d8efb22705dd6aad66ab09b67afbb631c743cc957316b1e02a20e805e456d75b`.

The complete diagnostic bundle was saved locally, not uploaded. No loader workaround, header repair, or executable patch was applied. The target was closed after the failed attempt.

## Requested analysis status

| Request | Status in this run |
| --- | --- |
| Verify REA MCP | Confirmed |
| Open executable offline with Ghidra | REA admission succeeded; Ghidra import attempted |
| Confirm successful import | Not confirmed; startup timed out |
| Locate the function containing RVA `0x30F8B3A8` | Not performed |
| Verify the global reference at RVA `0x3659B6B0` | Not independently verified |
| Identify containing function, callers, and references | Not performed |
| Record new assembly and pseudocode | None obtained |

The targeted resolver/caller investigation was excluded because, in the repository's stated context, it would extend extraction of protected player transform and skeleton state. This scope boundary is separate from the technical import failure.

## What the existing notes support

These are summaries of prior repository claims, **not findings independently verified against this executable**:

- [04 - handle pools](04-handle-pools.md) describes a handle selecting a pool descriptor and an element within that pool. At a high level, this is an indexed object-pool lookup.
- The same note describes the supplied code address as an interior continuation after a call, rather than a confirmed function entry. It leaves the purpose of the stored code address unresolved; a saved return site, deliberate storage, and residual data are not distinguished.
- [08 - key-stub correction](08-correction-key-stub-pairs.md) retracts the earlier actor-identity interpretation. Shared decoder references demonstrate key sharing in the documented experiments, not character identity.
- Neither those claims nor this import attempt establishes the persistent skeleton/animation owner or the containing function's full semantics.

The repository sources were read from `main`; the tree query returned Git tree `920d3cffffbef088c9906d4a5b95a99e0036cb9b`. The reviewed file blobs were README `0c1aba06677aae5a63e46b3faf6b8d0f1f7148e6`, docs/04 `c89ab24d782ac17e616a710c3119a33989322545`, docs/05 `eb42ade710f9a335ca3d7d9ed11eab3dcde5e38e`, and docs/08 `71b24e377970b648310b9be67168b8ecdf3a1bb3`.

## Preservation

Marathon was not launched, attached to, or memory-scanned. No anti-cheat interaction was performed. The source executable was not modified or uploaded. A separate SHA-256 read matched REA's initial digest; a final verification after cleanup also matched the same digest. Only this Markdown report is published to the repository.
