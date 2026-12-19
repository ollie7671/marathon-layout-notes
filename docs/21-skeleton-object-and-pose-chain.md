# 21 - skeleton object (3x4 bone matrices) and the pose chain

Status: **static layout from a third-party DMA tool payload + live confirmation of the consumer-side skeleton object** (2026-12-19); see docs/15 for current evidence boundaries.

The payload module was read locally, offline; no game code was run or modified.  The layout below is what that consumer expects from the
game; the skeleton object's shape (`end - ptr == N*0x30`) was **confirmed live on 2026-12-19 evening in the tool's own process heap**
(see "Live confirmation" below) - it has not yet been located in a raw game-memory snapshot of the target process (see "snap checks" and docs/05).

## Skeleton object (the thing this consumer reads)

    +0x00  u32   skeleton / rig type id   (key; used to pick a rig remap table)
    +0x04  u32   bone count N
    +0x08  ?     (not read by this consumer)
    +0x10  ptr   -> N x 0x30-byte records: 3x4 float matrices (12 f32)
    +0x18  ptr   end pointer == +0x10 ptr + N*0x30

Validation the consumer performs before trusting the object:
`N != 0` and `((end - ptr) >> 2) == N * 12` (i.e. exactly N 0x30-byte
records).  Record format: 3x4 float matrix (rotation 3x3 + translation
column) - this is the same `0x30`-stride 3x4 layout already seen in
model-space runs in a snapshot (see docs/03 and the snap checks below).

How it is used (per entity, per frame):
- matrices `M_skel[0..N-1]` are indexed through a `ushort` remap table
  (`remap[i] < N`), combined as `M_out[i] = M_skel[remap[i]] * M_bind[i] *
  root`, then a world-position delta is added to the translation column;
  `M_out` is uploaded to the GPU (skinning).  So the skeleton object holds
  the **live bone matrices**; the remap / bind matrices live client side.

## Reachability (as the consumer does it)

- entity record (`0x7a0`-stride, client-side record for one character):
  `+0x110` -> skeleton object (qword), `+0x118` -> a refcounted owner handle
  (qword, incremented on copy), `+0x120` -> world position (16 bytes: 3 f32
  + pad/1.0), `+0x120/0x128` copied together.
- `+0x110` is copied from a `0x180`-stride source record: `src+0xC8` ->
  `rec+0x110`, `src+0xD0` -> `rec+0x118`, `src+0xD8` / `src+0xE0` ->
  `rec+0x120` / `+0x128`.  The producer of that `0x180`-stride list and how
  the skeleton object is found per character is **still open** - this is
  the last missing hop for a static chain.
- gate flags checked on the `0x7a0` record before reading the skeleton:
  byte `+0x161` set and byte `+0x15a` clear.

## Other anchors resolved by the same payload (signatures in game .text)

The payload finds these by scanning the unpacked game `.text` (byte
signatures, afterwards validated by field checks), so they survive builds
that only move globals:

| what | signature | validated globals in snap9 (one run) |
|---|---|---|
| player-state table header | `48 83 EC 40 48 8B 05 ?? ?? ?? ?? 48 8D 3D ?? ?? ?? ?? 48 8B 48 08 48 8B 59 10 48 8B CF E9` | RVA `0x34F047C0` -> ptr 0x1BBE160A600, stride 0x370, count 32 |
| "master table" (roster/name table) | `48 8D 64 24 08 4C 8B 05 ?? ?? ?? ?? 48 8B 15 ?? ?? ?? ?? E9` | header RVA `0x34600F28`: ptr 0x1BBE22CEE80, stride 0x150, count 4983 |
| handle pool global | `41 81 E0 FF 1F 00 00 C1 F8 0D 8B D0 0F B7 C0 81 CA 00 00 FC 0F C1 EA 12 23 D0 48 8B 05 ?? ?? ?? ?? C1 E2 06` | RVA `0x3659B6B0` -> pool 0x1BAC959F000, descriptor table 0x1BAC959F080 |

Validation rules: player-state header = `ptr@+8`, `u32 stride@+0x10` in
`0x40..0x2000`, `u32 count@+0x14` in 1..0x40 and `<= stride`; master table =
`ptr@+0`, `u32 stride@+8`, `u32 count@+0x10` (each in the same ranges, count
up to 50000); handle pool = `[global]` pointer valid and descriptor table
readable.

The master table has stride `0x150`; entries 0.. carry an index-like low
nibble pattern in bytes 12..15 (`00 80 f9 3e`, `01 80 f9 03`, ...) - content
otherwise not decoded.

## Live confirmation (2026-12-19 17:20, tool build 249798 session, live hub)

With the tool's chams path enabled (its pose lookup log went from absent to
running, `no_pose=0`), the skeleton object and its owner pointer were read
live from the tool's process:

- Tool payload image base `0x7FFBBB4A0000` (module `~80483765.tmp`), state
  struct at image RVA `0xbcf980`.
- `state+0xd0` = `{begin,end,cap}` vector of `0x7a0`-byte entity records
  (6 live entries).  `state+0xe8` = `{begin,end,cap}` vector of
  `0x180`-byte **animated-skeleton records** (6 live entries) - this is the
  array the pose consumer iterates (`idx * 0x180`).
- `0x180` record layout (observed): `+0x00` f32 x,y,z world position,
  `+0x10` u32 handle (equals the tool's skeleton-list handle, e.g.
  `0x2CF87219`), `+0x110` u64 **skeleton pointer**, `+0x120` u64 pose entity
  (0), `+0x130..+0x138` f32 (velocity), `+0x140` f64 timestamp,
  `+0x159`/`+0x15a` = 0, `+0x161` = 1 (gate).
- The `+0x110` pointer resolves to a skeleton object `{u32 type_id = 0x80AA0D7A,
  u32 N = 81, u32 vertex_count = 26, u32 pad, ptr@+0x10, end@+0x18,
  cap@+0x20}` with `end - ptr = 0xf30 = 81 * 0x30` for all 6 records.
  `+0x10` points at 81 x 0x30-byte 3x4 row-major float matrices (orthonormal
  rows; bone[1] translation ~ `(0.18, 0, 1.66)`).
- Skeleton objects and bone arrays live in the tool's own heap (cached copies
  built from its DMA reads); their addresses rotate between ticks.
- Note: the `0x7a0` entity records had `+0x110 = 0` in this session; the
  `+0x110 -> skeleton` copy described above for the `0x7a0` record
  (`src+0xC8 -> rec+0x110`) belongs to a different source-record form with the
  skeleton pointer at `+0xC8`.

Reproduction helper: `DMA-Base/scripts/x8_skel_finder.py` (reads the tool
process directly with ReadProcessMemory; no debug HTTP API, no DMA).

Still open: the game-memory (DMA) source pointer/offset for these skeleton
objects - needed for a standalone ESP that does not read the tool's heap.
Raw `/dump` scans of game heap `0x1B9D0000000..0x1C500000000` found no exact
skeleton shape (`end-ptr == N*0x30`); the closest game-memory candidates are
0x30-stride matrix runs at `0x1bc5e569850` (106 matrices) and
`0x1bc62569140` (105).

## Related consumer-side facts

- handles: `index = h & 0x1FFF`, `descriptor = (h >> 13) & 0x3FF` (matches
  docs/04); the payload resolves handles in bulk (one helper for a list of
  handles, one for a single handle) - both return `(object, value)`.
- a health "stat table" search walks `0x3800`-byte entity chunks and looks
  for a dword `0x778` at `+0x6C8` (candidate health/shield block offsets
  +0x1F18 / +0x22D8 / +0x2278 / +0x27D8 / +0x1968 were observed in its
  logs); not verified here.
- the pose descriptors from docs/03 (`0x50` bytes, `N x 0x20` quat+pos
  records) remain a separate, transient representation; the skeleton object
  above is the stable-looking 3x4 matrix source.

## Snap checks (what was and was not found)

- Exact-layout scan of the 19 GB snapshot for `{u32 id, u32 N, ..., ptr,
  end}` with `end - ptr == N*0x30` (N in 60..200): **one coincidental hit**
  (object `...F058`, id `0x21A0`, N=80, elements starting with a module
  pointer `0x7FF760458288`), not a bone-matrix array.  So skeleton objects
  were either not in the captured pages of that snapshot or the count sits
  elsewhere in that build - still to confirm with a fresh capture.
- 3x4 runs (stride 0x30, 12 floats) of lengths 81/84/85/88/96/103/105 do
  exist in the snapshot (`runs3x4` list, mostly model-space: first matrix
  identity, translations within ~0.3 m) - the matrix format matches.

## Open

- who fills the `0x180`-stride source records / where the skeleton pointer
  comes from (game global? handle? component list?).
- a live/local confirmation of a skeleton object and its owner pointer.


