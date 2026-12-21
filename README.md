# marathon-layout-notes

Read-only data-layout notes for a 64-bit Tiger-engine game build (marathon,
build `249798.26.12.10.2300`). Reports 01–08 preserve historical snapshot and
polling observations; reports 09–14 cover offline tooling and public sources.
Those evidence streams are distinct, and the later executable's exact match
to the earlier research build was not independently established.

**Start with [15 - Research baseline and next decisions](docs/15-research-baseline-and-next-decisions.md).**
It governs current interpretations; earlier measurements remain historical evidence.
[Report 08](docs/08-correction-key-stub-pairs.md) retracts the actor-ID interpretation: the observed join was key sharing.

No proprietary files are modified, nothing is injected, nothing is written to the game process.

## Conventions

- All addresses are **relative to the image base** (rva) unless marked
  absolute. The image base is ASLR-randomised; one example run had base
  `0x7FF72D360000` and image size `0x3ACEF000`.
- "entry" / "record" = one element of a fixed-stride array.
- "encoded" = value stored XOR'd with a 64-bit key returned by a tiny code
  fragment; the fragment's relative address is stored next to the encoded
  value (see docs/02).
- "single-moment capture" = a snapshot of the whole address space taken at
  one instant (used to avoid cross-read tearing).

## Historical observed anchors (relative to image base)

Build-scoped observations, not newly verified locations or lifetime guarantees.

| what | rva | notes |
|---|---|---|
| camera object chain root | `0x36AE5358` | -> `[+0x10]` -> `[+0x8]` -> camera object |
| camera object fields | | view 4x4 f32 @ `+0x10`, projection 4x4 f32 @ `+0x50`, position 3f @ `+0xBE0` |
| view-projection matrix | `0x3526EF50` | 16 f32, row-major, transposed convention (clip = M * [x,y,z,1]) |
| local player position | `0x369A9560` | float4 (x,y,z,1) |
| player-state table | `0x34F047C8` | pointer -> 32 slots x `0x370` bytes (header `0x34F047C0`: ptr@+8, stride@+0x10, count@+0x14) |
| handle-pool global | `0x3659B6B0` | -> pool object; pool+0 -> descriptor table (0x40-byte descriptors) |
| "master table" (roster/name table) | `0x34600F28` | header: ptr 0x1BBE22CEE80, stride `0x150`, count 4983 (seen in one snapshot; not decoded) |

## Documents

- [docs/01-projection-and-camera.md](docs/01-projection-and-camera.md)
- [docs/02-player-state-table.md](docs/02-player-state-table.md) - the 32 x 0x370 table, encoded values, body-point interpretations, decoder references
- [docs/03-pose-descriptors.md](docs/03-pose-descriptors.md) - 0x50-byte pose descriptors, bone records, copies, joint tables
- [docs/04-handle-pools.md](docs/04-handle-pools.md) - 0x40-byte pool descriptors, handle resolution, the 0xB50 transform-containing pool (identity and lifetime unresolved)
- [docs/05-open-questions.md](docs/05-open-questions.md) - what is still unknown
- [docs/06-method-notes.md](docs/06-method-notes.md) - how the values were validated (known-plaintext test, relational join, single-moment captures)
- [docs/07-actor-id-occurrences.md](docs/07-actor-id-occurrences.md) - historical full-snapshot scan of shared key-stub RVAs; not an actor-identity map
- [docs/08-correction-key-stub-pairs.md](docs/08-correction-key-stub-pairs.md) - **CORRECTION**: the value at +0x120 (and block+0x20) is a second key-stub RVA returning the same key as +0x124; not an actor id

- [docs/09-offline-rea-import-assessment.md](docs/09-offline-rea-import-assessment.md) - initial import assessment
- [docs/10-ghidra-import-diagnostics.md](docs/10-ghidra-import-diagnostics.md) - loader diagnostics and controls
- [docs/11-pe-loader-compatibility.md](docs/11-pe-loader-compatibility.md) - compatibility limits and positive controls
- [docs/12-static-analysis-alternatives.md](docs/12-static-analysis-alternatives.md) - dated tool decision matrix
- [docs/13-tiger-engine-architecture-atlas.md](docs/13-tiger-engine-architecture-atlas.md) - historical architecture evidence
- [docs/14-siggraph-animation-architecture.md](docs/14-siggraph-animation-architecture.md) - bounded slide-access investigation
- [docs/15-research-baseline-and-next-decisions.md](docs/15-research-baseline-and-next-decisions.md) - **current baseline and priorities**
- [docs/16-animation-lifetime-reference-model.md](docs/16-animation-lifetime-reference-model.md) - independently authored C++ lifetime model; six passing experiments
- [docs/17-binary-ninja-feasibility.md](docs/17-binary-ninja-feasibility.md) ... [docs/20-binary-ninja-function-completion.md](docs/20-binary-ninja-function-completion.md) - Binary Ninja database/decompiler validation reports
- [docs/21-skeleton-object-and-pose-chain.md](docs/21-skeleton-object-and-pose-chain.md) - skeleton object `{u32 id, u32 N, ptr, end}` with `N x 0x30` 3x4 bone matrices (`+0x110` on a 0x7a0 entity record); activation signatures for player-state / master-table / handle-pool globals (static analysis of a third-party payload, game-side confirmation pending)
- [docs/23-x8-live-state-and-debug-endpoints.md](docs/23-x8-live-state-and-debug-endpoints.md) - live-observed x8 payload state (RVA 0xCC2DF8): resolved game anchors, cached vectors (0x180 AI records with name/type/def/name-hash fields, world objects, SObjects), debug HTTP endpoint structures (players, AI, loot, hulls, doors, quests), health-layout anchors, plain-text heap name cluster, and the open colleague player-object fields
- [docs/22-direct-skeleton-component-chain.md](docs/22-direct-skeleton-component-chain.md) - live-verified direct skeleton chain: PlayerArray slot +0x90 handle -> pose entity (SObject) -> skeleton handle -> back-pointer -> pose component (+0x220/+0x250 counts, +0x260 bone records), entity quaternion +0xC0, local-rig 14-joint tables (26/30/40 bones), camera two-object aspect/dynamic-FOV notes, colleague-supplied name/health/shield fields (base object open), update-recovery recipe
- [Reference implementation](examples/animation-lifetime-reference/README.md) - source, build instructions and test traces

## Why this repo exists

The current goal is to distinguish logical identity, animation continuity,
asset ownership and evaluated outputs. Historical notes report duplicate
pose-like records at changing addresses; that does not establish their exact
lifetime or require one persistent skeleton/animation owner. Current work is
documentation and public or independently authored material, not renewed
protected-state extraction. See report 15 for the evidence boundaries.
