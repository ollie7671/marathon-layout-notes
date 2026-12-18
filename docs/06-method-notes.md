# 06 - method notes (how things were validated)

> Historical methods, not instructions to repeat the experiments. Current evidence classifications are in [15 - Research baseline and next decisions](15-research-baseline-and-next-decisions.md).

- **Single-moment capture**: whole address-space snapshot taken at one instant
  to avoid cross-read tearing. Used to check that the 1-6 copies of a pose
  descriptor are byte-identical, to read the 0x370 table without torn values
  and to snapshot the handle-pool descriptors.
- **Known-plaintext XOR test**: for a fixed key `C1 ^ C2 = P1 ^ P2`. Used to
  confirm the encoded float4 values, and `K = C ^ P` against the plain local
  position to recover keys.
- **Key fragments**: the 64-bit key is the return value (RAX at ret) of a
  tiny obfuscated stub at image base + rva; found via the rva stored next to
  the encoded block (pattern: block at +B, two stub rvas at +B+0x20 and
  +B+0x24). The stub is evaluated in an emulator with a read hook if needed,
  then cached per rva.
- **Superseded identity join**: 13 distinct values from the 0x370 table at
  +0x120 were searched. They are key-stub RVAs, not actor IDs; shared values
  establish key sharing. The original claim of occurrence only in the 0xB50
  pool is also superseded:
  [07](07-actor-id-occurrences.md) records additional regions and
  [08](08-correction-key-stub-pairs.md) supplies the correction.
- **Pose reconstruction check**: `world = pos + qrot(quat, local)` yields
  anatomically plausible heights (pelvis ~0.97, chest ~1.17, neck ~1.44,
  head ~1.66 for a 1.66 m rig). Plausible geometry is a consistency check,
  not proof of joint semantics, skinning use, ownership or lifetime.
- **Handle-pool arithmetic**: index = handle & 0x1fff, object = base +
  index * stride; descriptor index from higher handle bits.
