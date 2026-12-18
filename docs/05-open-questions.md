# 05 - open questions

1. **Where is the persistent skeleton/animation owner?**
   The pose descriptors (docs/03) are transient, duplicated and carry no
   identity. The 0x370 player-state table (docs/02) has no pointers. The 0xB50
   pool (docs/04) links actor ids to transforms, but no skeleton pointer has
   been found yet. What object owns the skeleton definition / animation state
   for a character, and is it reachable by pointer or handle from either
   table?

2. **What is a 0xB50 pool entry?**
   It has an `FEEF` tag + index at +0x08, a small value at +0x10 (not a
   count), FFFFFFFF-filled fields, a code pointer at +0x58, and 0x40-byte
   transform records. Is it a transform/presentation cache, a spatial-state
   container, or a cell/region object? What is the 0x10 value?

3. **What is in the 16 unknown bytes (+0x20) of the 0x40 transform record?**
   Between the encoded position and the actor id. Velocity, flags, a handle,
   rotation? And does the actor id namespace match destiny 2's published
   scene-object handle (+0x84) or is it a separate registry?

4. **What does the 0x50 descriptor's `+0x58` second count mean**
   (81->76, 85->105, 88->117, 96->104, 103->104) and what is the sub-block at
   +0x50 (pointer) / +0x58 (count) / +0x68 (1.0)?

5. **Do handle-pool descriptor ids** (e.g. 0x2400014A) encode a pool type, and
   can a skeleton/animation component pool be recognised by id pattern /
   stride / contents? Published destiny 2 skeleton component constants
   (root quat +0xB0, root pos +0xC0, count +0x140, bones +0x180 stride 0x20)
   are known, but whether the +0x140 count is 32 or 64-bit and whether +0x180
   holds inline records or a pointer is not documented.

6. **Identity after the key-stub correction (docs/08)**: +0x120 / block+0x20 are key-stub RVAs, so there is no actor-id field known yet. Where is a character identity (actor id) actually stored, and how does a record link to the persistent skeleton/animation owner?

7. **Static-analysis evidence wanted**: which code reads/writes the 0x370
   table (rva 0x34F047C8) and the actor id at +0x120; which code consumes the
   0xB50 pool entries; which code writes the 0x50 pose descriptors. The
   header of the dumped image was mangled so the disassembler import failed
   so far.
