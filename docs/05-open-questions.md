# 05 - open questions

> **Current priorities:** see [15 - Research baseline and next decisions](15-research-baseline-and-next-decisions.md). These historical questions are retained with corrected terminology; they are not a plan for new protected-state investigation.

1. **How are animation continuity, skeleton resources and outputs owned?**
   Duplicate pose-like records and changing addresses were reported in docs/03;
   no identity field was identified there. No ordinary pointers were identified
   in the inspected 0x370 records. The 0xB50 pool shares decoder references,
   not established actor identities ([08](08-correction-key-stub-pairs.md)).
   Ownership and lifetime remain unknown; one persistent object need not own
   all three responsibilities ([13](13-tiger-engine-architecture-atlas.md)).

2. **What is a 0xB50 pool entry?**
   It has an `FEEF` tag + index at +0x08, a small value at +0x10 (not a
   count), FFFFFFFF-filled fields, a code pointer at +0x58, and 0x40-byte
   transform records. Is it a transform/presentation cache, a spatial-state
   container, or a cell/region object? What is the 0x10 value?

3. **What is in the 16 unknown bytes (+0x20) of the 0x40 transform record?**
   Between the encoded position and the key-stub references. Velocity, flags,
   a handle and rotation were hypotheses, not established roles. The former
   comparison with a Destiny 2 scene-object handle (+0x84) relied on the
   retracted actor-ID interpretation and is superseded by docs/08.

4. **What does the 0x50 descriptor's `+0x58` second count mean**
   (81->76, 85->105, 88->117, 96->104, 103->104) and what is the sub-block at
   +0x50 (pointer) / +0x58 (count) / +0x68 (1.0)?

5. **Do handle-pool descriptor ids** (e.g. 0x2400014A) encode a pool type, and
   can a skeleton/animation component pool be recognised by id pattern /
   stride / contents? Published destiny 2 skeleton component constants
   (root quat +0xB0, root pos +0xC0, count +0x140, bones +0x180 stride 0x20)
   were cited in the older question without a source validated here. Whether
   the +0x140 count is 32 or 64-bit and whether +0x180 holds inline records or
   a pointer was unresolved; none of these values establishes Marathon layout.

6. **Identity after the key-stub correction ([08](08-correction-key-stub-pairs.md))**: +0x120 / block+0x20 are key-stub RVAs. No actor-identity field or identity relation among these record families has been established. What explicit identity and lifecycle contract could support such an association?

7. **Historical code-analysis question, now deferred**: the roles of the 0x370
   table (rva 0x34F047C8), decoder reference at +0x120, 0xB50 records and
   0x50 pose descriptors were not resolved by later static analysis. The old
   "mangled header" explanation is unverified. [10](10-ghidra-import-diagnostics.md)
   found valid top-level PE structure in the supplied file, nested delay-import
   anomalies and expensive loader markup; it did not establish the earlier
   dump's identity. No complete native import or ownership semantics followed.
