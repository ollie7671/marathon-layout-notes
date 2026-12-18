# 04 - handle-pool-style descriptor table

- Image base + `0x3659B6B0` -> pool object. pool+0x00 -> a descriptor table of
  0x40-byte descriptors.
- descriptor: base pointer `+0x08`, 32-bit stride `+0x30`, 32-bit value
  `+0x34`, 32-bit id `+0x38`. (field names provisional)
- about 105 descriptors in one capture, with strides:
  8 (x21), 12 (x2), 16 (x9), 20, 24 (x12), 32 (x3), 40 (x4), 48 (x5), 64 (x10),
  68, 72, 80 (x1), 96 (x10), 104, 112 (x2), 160 (x2), 176, 192, 200, 220,
  256, 284, 288, 320 (x2), 384, 496, 544, 584, 704 (x2), 1088, 2896 (x1),
  8544, 524440.
- handle resolution observed in a decrypt routine: `index = handle & 0x1fff`,
  object = `descriptor.base + index * descriptor.stride`; the descriptor index
  comes from higher handle bits.

## Pool with stride 0xB50 (2896), descriptor id 0x2400014A

Base `0x1BAF22F0300` in one run. This pool contains the actor ids from the
0x370 player-state table (found by searching the whole capture for the 13
distinct ids from the table; the ids appear only here).

Entry shape (0xB50 bytes):
- `+0x00` qword header with tag, e.g. `0x00800000FEEF0074`, `0x00C00001...`
- `+0x08` entry index
- `+0x10` small value (2, 3, 4, 5, 12 seen) - NOT a record count
- `+0x18..0x50` filled with 0xFFFFFFFF
- `+0x58` module pointer -> executable code (bytes decode as
  `test al,al; jne; mov eax,[rdi+0x18]; adc dword [rax],0xc; ...`)
- `+0x100`, `+0x1D0` ... unit quaternions
- embedded **0x40-byte transform records**:
  - `+0x00` quat 4f
  - `+0x10` 16-byte XOR-encoded float4 world position (w = 1.0), key stub rva
    at `+0x34` (block + 0x24)
  - `+0x20` 16 unknown bytes
  - `+0x30` u32 actor id
  - `+0x34` u32 key-stub rva
- records sit at 0x40-aligned relative positions starting around +0x100; an entry holds
  1-8 records (some entries none).

Decoded positions (single-moment capture):
- one entry: (-225.617, 66.425, 9.0)
- another entry: (-149.871, -30.619, 4.479) then (-141.893, -59.377, 11.226)
  repeated 5 times in a row, then (-141.893, -59.377, 15.126)

So this pool is a persistent actor-transform store: actor id <-> world
position + orientation. It is not yet known whether it also holds a link to
the character's skeleton/animation owner.

## Other descriptors

- descriptor with stride 0x50 (80): its entries look like quat/vector rows
  around a world position but are not the 0x50 pose descriptors described in
  docs/03.
- no other descriptor contains the actor ids in its first 64 entries.

