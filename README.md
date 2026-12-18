# marathon-layout-notes

Read-only data-layout notes for a 64-bit Tiger-engine game build (marathon,
build `249798.26.12.10.2300`). Everything here was observed from external,
read-only snapshots of the running process (single-moment captures and live
polling) and is written up so other people can review, question or extend it.

No files are modified, nothing is injected, nothing is written to the process.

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

## Known anchors (relative to image base)

| what | rva | notes |
|---|---|---|
| camera object chain root | `0x36AE5358` | -> `[+0x10]` -> `[+0x8]` -> camera object |
| camera object fields | | view 4x4 f32 @ `+0x10`, projection 4x4 f32 @ `+0x50`, position 3f @ `+0xBE0` |
| view-projection matrix | `0x3526EF50` | 16 f32, row-major, transposed convention (clip = M * [x,y,z,1]) |
| local player position | `0x369A9560` | float4 (x,y,z,1) |
| player-state table | `0x34F047C8` | pointer -> 32 slots x `0x370` bytes |
| handle-pool global | `0x3659B6B0` | -> pool object; pool+0 -> descriptor table (0x40-byte descriptors) |

## Documents

- [docs/01-projection-and-camera.md](docs/01-projection-and-camera.md)
- [docs/02-player-state-table.md](docs/02-player-state-table.md) - the 32 x 0x370 table, encoded values, body points, actor id
- [docs/03-pose-descriptors.md](docs/03-pose-descriptors.md) - 0x50-byte pose descriptors, bone records, copies, joint tables
- [docs/04-handle-pools.md](docs/04-handle-pools.md) - 0x40-byte pool descriptors, handle resolution, the 0xB50 entity-transform pool
- [docs/05-open-questions.md](docs/05-open-questions.md) - what is still unknown
- [docs/06-method-notes.md](docs/06-method-notes.md) - how the values were validated (known-plaintext test, relational join, single-moment captures)
- [docs/07-actor-id-occurrences.md](docs/07-actor-id-occurrences.md) - full-snapshot scan: where the actor id occurs (several containers share the [id][key-stub] record header)
- [docs/08-correction-key-stub-pairs.md](docs/08-correction-key-stub-pairs.md) - **CORRECTION**: the value at +0x120 (and block+0x20) is a second key-stub RVA returning the same key as +0x124; not an actor id

## Why this repo exists

We are trying to find the persistent skeleton/animation owner object for a
character (the stable component that owns the skeleton and animation state),
because the evaluated pose we can currently read lives in transient, duplicated
heap buffers. Review, corrections and pointers to similar public write-ups are
very welcome - see docs/05.
