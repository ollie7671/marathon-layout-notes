# 07 - everywhere the actor id occurs (full-snapshot scan)

> **Correction (docs/08):** the scanned values are key-stub RVAs, not actor ids. Each hit is followed by a second key-stub RVA that returns the same key; the regions below are containers that reuse the same key-stub pairs (or stub lists). Read "actor id" below as "key-stub rva A".

Scan: whole 19.24 GB single-moment capture, 4-byte aligned u32 search for the 13
distinct actor ids from the 32-slot table. 1769 hits in total.

## Inside the 32-slot table (26 hits)

- 15 hits at slot+0x120 = each occupied slot's own id.
- 11 more at slot+0x160 (3), +0x1C0 (3), +0x240 (1), +0x270 (4): in those slots
  the id of *another* record embedded in the same slot appears.
- Slots are built from repeated 0x30-0x40-byte records, each with its own
  `[value u32][key-stub rva u32][16B enc block][16B enc block]` shape. For
  example slot 13 (+0x120 own id `0x0534c171`, stub `0x0e825e2a`) continues at
  +0x140 with a record carrying id `0x0cbca4c7` (stub `0x1ba3339d`), at +0x190
  value `0x173cac16`, at +0x1c0 value `0x201a2078`, at +0x240 value
  `0x16d33a14`, at +0x270 id `0x0fdea467` (stub `0x14779cf4`), at +0x2a0 value
  `0x20069891` (stub `0x1dbf58a6`). The `value` is not always an actor id.
  So the actor id at +0x120 is the first of a sequence of records, and
  neighbour slots' records reference ids of other actors.

## Outside the table (1743 hits)

Every one of the 1743 hits is immediately followed (dword at +4) by a value in
the key-stub rva range, i.e. the pair `[actor id][key-stub rva]` is a general
encrypted-record header and is reused in several containers:

| region (one capture) | size | hits | notes |
|---|---|---|---|
| `0x1BBE0588000` | 67 MB | 703 | all 13 ids; record shape like the pool-84 records: `[id][stub][0][0]` then `0xffffffff` fill, e.g. `117442ea 1e7bd9db` |
| `0x1BBEDAE5000` | 39 MB | 394 | all 13 ids; e.g. `0cbca4c7 1ba3339d` |
| `0x7FF7623D7000` | 1.9 MB | 381 (346 on a 0x40 grid) | 0x40-byte records `[id][stub][0][0]`, at +0x20/+0x28 the 64-bit key repeated twice, at +0x30 another 8-byte value twice, at +0x50.. 48 bytes of blocks; e.g. `0deb1df9 15150067` then key `0x5ccbe2228ce2ed4f` twice |
| `0x1BAD1CA0000` | 188 MB | 134 | all 13 ids, each followed by a stub; e.g. `1a3a8bbe 1c786ac9` |
| `0x1BAF2230000` | 55 MB | 83 | the pool-84 entries (52 id-bearing entries) |
| `0x7FF763E3F000` | 42 MB | 11 | |
| others | | 25 | module pages |

Notes:
- 13 ids x ~1 random 4-byte collision per 4 GB of data ~ 14 accidental hits
  expected in 19 GB, so the counts above are real structure (not noise).
- The regions `0x7FF7623D7000` and `0x7FF763E3F000` sit inside the module's
  address span in this capture (base `0x7FF72D360000`, size `0x3ACEF000`), so
  these could be module data pages or separately mapped data.
- The meaning of the non-actor `value` dwords (many look like random 32-bit
  numbers) is unresolved; possibly type/name hashes or entity ids of other
  kinds.

Open: whether one of the `[id][stub]` containers is the scene-object / entity
component table and whether any of them leads to the skeleton.
