# 08 - CORRECTION: the "actor id" at +0x120 is a second key-stub RVA

> Current synthesis: [15 - Research baseline and next decisions](15-research-baseline-and-next-decisions.md). The results below are retained historical tests, not rerun measurements.

Status: decisive test passed. The 32-bit value at slot +0x120 (previously
called "actor id") and the value at +0x124 are **both** key-fragment RVAs that
return the **same** 64-bit XOR key for the block at +0x100. Likewise in the
0xB50 pool records: the value at block+0x20 (previously the "actor id") and
block+0x24 are two equivalent key stubs.

So the record layout is:

```
[16-byte encoded float4 block][16 bytes other][key-stub RVA A][key-stub RVA B]
```

where evaluating either A or B (they are different addresses, different code)
returns the same key K, and `block ^ K` decodes the float4. The "actor id
relational join" between the 0x370 table and the 0xB50 pool was therefore
**key sharing** (records reusing the same key-stub pair), not character
identity.

## Test (snapshot-based emulator, read-only, same single-moment capture)

For each record: evaluate RVA A and RVA B as x86-64 code with the same
instruction budget used before (~20k instructions, no arguments, RAX at ret),
compare the two return values, then decode the block with the key and check
the float4 (w = 1.0, finite, plausible range).

- 32-slot table: 15/15 occupied slots — both +0x120 and +0x124 evaluate
  cleanly (err = 0) to identical keys. Decoded root positions agree with the
  previously reported ones where non-zero (e.g. slot 3 (-137.45, -3.59,
  -5.37); slot 24 (-162.70, -49.19, 0.02)). Some occupied slots decode to
  (0, 0, 0, 1).
- 0xB50 pool: 606 records found (block at record start, A at +0x20, B at
  +0x24); 606/606 have A and B returning the same key and decode to plausible
  float4; 0 failures. 99 distinct keys among them (~6 records per key).
- The other big regions from the full scan, sampled 25 hits each:
  0x1BBE0588000 25/25, 0x1BBEDAE5000 25/25, 0x7FF7623D7000 25/25,
  0x1BAD1CA0000 25/25, pool region 25/25, 0x7FF766915000 12/12,
  0x7FF763E3F000 11/11 — both keys equal, err 0.
- One region behaves differently: 0x7FF761921000 (13 hits) is a flat array of
  key-stub RVAs (neighbours are all valid stubs, evaluated fine, different
  keys) — a list of stubs, not [A][B] pairs.

## Slot table result (capture, 15 occupied slots)

| slot | A (+0x120) | B (+0x124) | common key |
|---|---|---|---|
| 3 | 0x1a3a8bbe | 0x1c786ac9 | 0xa38b4856024095fc |
| 9 | 0x10f259e1 | 0x1e4b1c27 | 0x5d95e38cb0e85f4e |
| 11 | 0x1d822bcc | 0x04e9711d | 0xaf1b44cfdeaadbed |
| 13 | 0x0534c171 | 0x0e825e2a | 0xfcb5d808a9f7c71f |
| 16 | 0x117442ea | 0x1e7bd9db | 0xcd32d2eaa2d2354e |
| 17 | 0x1ff77f0b | 0x18b76ca8 | 0x0ea30d3a6f88e9d8 |
| 21 | 0x0deb1df9 | 0x15150067 | 0x1d40b0783adf1b7d |
| 23 | 0x10097ed0 | 0x1b792b9b | 0xc99fcdc96f3e83e7 |
| 24 | 0x0fdea467 | 0x14779cf4 | 0x35fbb0d286566ddf |
| 25 | 0x177ac4fc | 0x0c864b10 | 0x5bb2ac7b2f8a19f3 |
| 26 | 0x0cbca4c7 | 0x1ba3339d | 0xf34c14de6dc72f53 |
| 27 | 0x0b8d30ef | 0x0bbb39b5 | 0x95800080cd351fd9 |
| 28 | 0x0707601c | 0x1ec94ca9 | 0xbaa6a0f04fcfe263 |
| 29 | 0x177ac4fc | 0x0c864b10 | 0x5bb2ac7b2f8a19f3 |
| 30 | 0x0707601c | 0x1ec94ca9 | 0xbaa6a0f04fcfe263 |

The two formerly "duplicate actor ids" (slots 25/29 and 28/30) are simply the
same stub pair reused, i.e. same key.

## Consequences

- Player-state table "actor id": actually a decoder reference (key stub). No
  character identity is carried by it.
- "The 13 actor ids appear only in the 0xB50 pool": they appear wherever the
  same key-stub pair is used (see docs/07) - several containers reuse keys.
- Still unknown: how animation continuity and skeleton resources are owned
  and associated with a character. One common persistent owner is not established. The key-stub records only carry obfuscated
  float4 transforms (plus 16 unknown bytes).
- The 0x7FF7623D7000 region (0x40-byte records [A][B][0][0], 64-bit key copied
  twice at +0x20/+0x28, 48 bytes of blocks at +0x50) stores precomputed keys
  next to stub pairs - consistent with a key cache/table interpretation.
  Its semantic authority and lifetime are not established by that pattern.
- Descriptor table: 374 "valid-looking" descriptors were counted up to index
  1500, but the resolver's descriptor index is 10 bits (0-1023). Descriptors
  above 1023 are not reachable through that resolver; keep as open question.
