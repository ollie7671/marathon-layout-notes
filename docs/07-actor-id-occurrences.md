# 07 - key-stub RVA occurrences (historical full-snapshot scan)

> **Correction ([08](08-correction-key-stub-pairs.md)):** the scanned values are key-stub RVAs, not actor IDs. Sampled paired references returned equal keys; report 08 also identifies a flat stub-list exception. The original filename is retained for link stability. Counts and examples below are historical; terminology is corrected under [15](15-research-baseline-and-next-decisions.md).

Scan: whole 19.24 GB single-moment capture, 4-byte aligned u32 search for the 13
distinct key-stub RVAs from the 32-slot table. 1769 hits in total.

## Inside the 32-slot table (26 hits)

- 15 hits at slot+0x120 = each occupied slot's selected decoder reference.
- 11 more at slot+0x160 (3), +0x1C0 (3), +0x240 (1), +0x270 (4): in those slots
  a selected decoder reference also appears in another record within the slot.
- Slots are built from repeated 0x30-0x40-byte records, each with its own
  `[key-stub RVA A u32][key-stub RVA B u32][16B enc block][16B enc block]` shape. For
  example slot 13 (+0x120 reference A `0x0534c171`, stub `0x0e825e2a`) continues at
  +0x140 with a record carrying reference A `0x0cbca4c7` (stub `0x1ba3339d`), at +0x190
  value `0x173cac16`, at +0x1c0 value `0x201a2078`, at +0x240 value
  `0x16d33a14`, at +0x270 reference A `0x0fdea467` (stub `0x14779cf4`), at +0x2a0 value
  `0x20069891` (stub `0x1dbf58a6`). The earlier `value`/actor-ID interpretation
  at +0x120 is superseded. These occurrences do not establish references to other actors;
  use report 08's block-relative layout for the corrected field interpretation.

## Outside the table (1743 hits)

The original scan recorded all 1743 hits as immediately followed (dword at +4)
by a value in the key-stub RVA range. Adjacency alone does not prove equivalent
pairs: report 08's later tests distinguish paired references from a stub list.
The region measurements are retained below without the actor-identity claim:

| region (one capture) | size | hits | notes |
|---|---|---|---|
| `0x1BBE0588000` | 67 MB | 703 | all 13 selected RVAs; record shape like the pool-84 records: `[A][B][0][0]` then `0xffffffff` fill, e.g. `117442ea 1e7bd9db` |
| `0x1BBEDAE5000` | 39 MB | 394 | all 13 selected RVAs; e.g. `0cbca4c7 1ba3339d` |
| `0x7FF7623D7000` | 1.9 MB | 381 (346 on a 0x40 grid) | 0x40-byte records `[A][B][0][0]`, at +0x20/+0x28 the 64-bit key repeated twice, at +0x30 another 8-byte value twice, at +0x50.. 48 bytes of blocks; e.g. `0deb1df9 15150067` then key `0x5ccbe2228ce2ed4f` twice |
| `0x1BAD1CA0000` | 188 MB | 134 | all 13 selected RVAs, each followed by a stub; e.g. `1a3a8bbe 1c786ac9` |
| `0x1BAF2230000` | 55 MB | 83 | the pool-84 entries (52 entries sharing selected key-stub pairs) |
| `0x7FF763E3F000` | 42 MB | 11 | |
| others | | 25 | module pages |

**Count reconciliation pending ([15](15-research-baseline-and-next-decisions.md)):** the regional hit rows sum to 1731, not the stated outside-table total of 1743 (difference 12). With 26 inside-table hits, the listed rows account for 1757 rather than 1769. Original figures are preserved; no omitted-region attribution or replacement total is inferred.

Notes:
- 13 selected RVAs x ~1 random 4-byte collision per 4 GB of data ~ 14 accidental hits
  expected in 19 GB under a uniform-independent-byte model. This historical
  heuristic is not a formal significance test for structured memory; repeated
  patterns do not establish entity identity.
- The regions `0x7FF7623D7000` and `0x7FF763E3F000` sit inside the module's
  address span in this capture (base `0x7FF72D360000`, size `0x3ACEF000`), so
  these could be module data pages or separately mapped data.
- **Superseded hypothesis:** the selected `value` dwords were proposed as
  type/name hashes or other entity IDs. Report 08 instead establishes their
  decoder-reference role within its tested coverage.

Open: the semantic role and lifetime of each container. Key sharing alone
cannot classify a scene-object table or establish a skeleton association.
