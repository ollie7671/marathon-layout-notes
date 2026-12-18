# 04 - handle-pool-style descriptor table

> **Correction (docs/08):** the values in the 0xB50 records called "actor id" are key-stub RVAs; block+0x20 and block+0x24 both evaluate to the same XOR key. The join with the 0x370 table is key sharing, not identity.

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
  comes from higher handle bits (exact layout in the section below).
- the descriptor table is sparse and much larger than the ~105 non-zero
  descriptors seen by eye: 374 valid descriptors were found up to index 1500
  (blocks 0-127, 832-1023, 1152-1535), so the table has up to 1024 slots
  (10-bit descriptor index) and pool ids encode a class + sequence
  (e.g. 0x24000148, 0x24000149, 0x2400014a, 0x2400014b for descriptors 82,
  83, 84, 85).

## Pool with stride 0xB50 (2896), descriptor id 0x2400014A

Base `0x1BAF22F0300` in one run. This pool contains the key-stub values that
were previously called actor ids (the 13 distinct values at slot+0x120). They
are decoder references: block+0x20 (previous "actor id") and block+0x24 are two
key stubs returning the same key (docs/08).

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
  - `+0x30` u32 key-stub rva A (same key as B; previously called actor id)
  - `+0x34` u32 key-stub rva B
- records sit at 0x40-aligned relative positions starting around +0x100. With the true
  pool extent (400 entries) there are 606 records (block at record start, A at +0x20,
  B at +0x24); all 606 have A and B returning the same key (99 distinct keys, ~6
  records per key). The 52 "id-bearing" entries are entries whose records reuse one
  of the 13 key-stub pairs that also appear in the 32-slot table.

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


## Follow-up: +0x58 code pointer and +0x08 index (same capture)

- +0x08 index vs physical slot: 226 of 724 sampled entries differ -> not always the physical
  slot; recycling or movement of entries is a hypothesis, not established.
- header top-16 variants across sampled entries: 0x80 (60), 0xc0 (122), 0 (196), plus few 0xffff...
- +0x58: 126 entries share one pointer (rva 0x30f8b3a8), 65 are 0, 10 are 0xffff, others vary.
  Unverified storage purpose: could be a stored callback, a saved return address, or a leftover value.
  rva 0x30f8b3a8 is NOT a function entry: it is 5 bytes after a call instruction inside a**handle-resolver function** whose code does:
  mov rax,[rip+0x561035e] -> rva 0x3659b6b0 (the handle-pool global); shl r8d,6; mov rcx,[rax] (descriptor table);
  movzx eax,r10w; and eax,0x1fff; imul eax,[r8+rcx+0x30] (stride); add rdi,[r8+rcx+0x08] (base); ...
  i.e. the pool global -> descriptor table -> descriptor stride/base -> object path.
  rva 0x30f8b3a8 sits 5 bytes after a call instruction, so it is consistent with a return
  site / continuation inside that routine (not a vtable, not a function entry); whether it is
  deliberately stored, part of execution state, or a leftover is unverified.

## Handle bit layout (from the resolver code)

The resolver around rva 0x30F8B3A8 reads a 32-bit handle (`r10d`) and computes:

```
eax = handle >> 13 (arithmetic, 32-bit)
r8d = (eax | 0x0FFC0000) >> 18
r8d &= eax & 0xFFFF                 ; = (handle >> 13) & 0x3FF
r8d <<= 6                           ; descriptor index * 0x40
rcx = [pool_global] ; rcx = [rcx]   ; descriptor table
stride = [rcx + r8 + 0x30]
base   = [rcx + r8 + 0x08]
object = base + (handle & 0x1FFF) * stride
```

- entry index = `handle & 0x1FFF` (13 bits, so at most 8192 entries per pool)
- descriptor index = `(handle >> 13) & 0x3FF` (10 bits; the or/shr/and is an
  obfuscated 10-bit mask)
- remaining top 9 bits (`handle >> 23`): vary between references; values seen
  are all odd (3, 7, 15, 47, 73, 85, 149, 199, 217...) - probably a
  generation/type tag
- `0xFFFFFFFF` is the null sentinel.
- pool extents from consecutive bases: desc 82 ~2057 entries, 83 ~2057,
  84 = 400 entries, 85 = 513, 86 = 517, 87 = 96, 88 = 102. Pools 82-89 are
  back-to-back in one 55 MB region.

## References to pool 84 objects

- Pool 85 (stride 0x44, id 0x2400014b) entries have a float at `+0x10`
  (10, 15, 20, 25, 30, 35, 50, 55, 80, 100, FLT_MAX seen) and a handle at
  `+0x14`: 263 of its 513 entries point at 140 distinct pool-84 entries
  (40 of those are id-bearing); the top 9 handle bits are odd there too.
- Searching the whole capture for exact low-23-bit handle values of the 52
  id-bearing pool-84 entries gave 1816 hits; 51 of 52 entries are referenced
  at least once; most hits sit in regions near 0x1BAE95... (arrays of
  handle-like dwords) - attribution to a specific pool descriptor there is
  still open.
