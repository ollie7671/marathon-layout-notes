# 09 - skeleton object (3x4 bone matrices) and the pose chain

Status: **derived from static analysis of a third-party DMA tool payload** (2026-12-19); see docs/15 for current evidence boundaries.  \nOriginal note: **derived from static analysis** of a third-party tool's payload
(DMA cheat, its native module was read locally, offline; no game code was
run or modified).  The layout below is what that consumer expects from the
game; the skeleton object has **not yet been confirmed in a live snapshot**
(see "snap checks" at the end and docs/05).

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

