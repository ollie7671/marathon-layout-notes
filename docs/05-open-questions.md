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

---

## Update 2026-12-19 - skeleton object lead (docs/21)

Offline static analysis of a third-party DMA tool's payload (its native module
was read locally; nothing was run or modified) gives a concrete lead for a
skeleton representation.  The payload resolves the player-state table, the
handle pool and a "master table" (roster table at `0x34600F28`, stride 0x150,
count 4983, snapshot-scoped) by byte signatures in the unpacked game .text,
and expects a **skeleton object** `{u32 rig id, u32 bone count N, ?, ptr,
end}` with `N x 0x30`-byte 3x4 bone matrices at `ptr` (`(end - ptr) >> 2 ==
N * 12`), reached through `+0x110` of its own 0x7a0 entity record (copied
from `+0xC8` of a 0x180-stride source record; a refcounted handle at +0xD0
goes to +0x118, world position from +0xD8/+0xE0 goes to +0x120/+0x128).
Combination: `M_out[i] = M_skel[remap[i]] * M_bind[i] * root` then a world
position delta is added to the translation column.  See
[docs/21](21-skeleton-object-and-pose-chain.md) for the full layout,
validation rules and the snap9 checks.  Still open: the producer of the
0x180-stride records and a live confirmation of a skeleton object.  Whether
this belongs to the animation-ownership questions above (1, 5, 7) is
unresolved; it is recorded here as a dated lead, not as a validated fact about
this build.

## Update 2026-12-19 (evening) - skeleton object confirmed live in the tool's heap

With the tool's chams pose path active, the skeleton object was validated live
in the tool process (not yet in raw target memory): its global state at
payload RVA 0xbcf980 holds at `+0xe8` a vector of 0x180-byte animated-skeleton
records; each record has `+0x10` = handle (matches the tool's skeleton list),
`+0x110` = skeleton object pointer (gate bytes `+0x161` = 1, `+0x15a` = 0),
`+0x00` = f32 x,y,z.  The pointed object is `{u32 type_id = 0x80AA0D7A,
u32 N = 81, u32 vertex_count = 26, u32 pad, ptr@+0x10, end@+0x18 = ptr +
N*0x30, cap@+0x20}`; the bone array holds N x 0x30-byte 3x4 f32 matrices.
All live records validated.  The 0x7a0 entity records in `state+0xd0` had
`+0x110` = 0; the `+0xC8` source-record copy belongs to a separate table.
Still open: the target-side (game memory) source pointer/offset for the
skeleton objects - needed for a standalone ESP without the tool.  Full
details in [docs/21](21-skeleton-object-and-pose-chain.md).

## Update 2026-12-20 - direct skeleton component chain found and live-verified (docs/22)

Following a colleague's hint that the skeleton handle's 0x20-byte record
carries a self-relative back-pointer (`component = rawEntry - int32(rawEntry+8
& mask)`), the skeleton data source is solved in target memory without any
third-party tool: PlayerArray slot +0x90 pose handle -> descriptor row (id
0x80872, stride 0x150) -> SObject (self handle +0x0C, skeleton handle +0x4C,
entity quaternion +0xC0) -> skeleton descriptor (rows 964/963, id
0x209087a/b, stride 0x20, mask 0xFFFFFFFF) -> back-pointer -> pose component
(countA +0x220, countB +0x250, bones +0x260, 0x20-byte [unit quat][local xyz,
1.0] records) -> world = PlayerArray root + qrot(SObject quat, local).  Local
rig bone counts 26/28/30/40 are character models, not player/AI.  Still open:
the colleague-supplied player-object fields (encrypted name at +0x253A,
health/shield handles at +0x7688/+0x77C0 -> component +0x1058/+0xF78/+0xDC8)
lack a known base pointer; player vs AI classification and loot/container/NPC
sources are still open.  Details, 14-joint tables, camera two-object
projection/dynamic-FOV notes and the update-recovery recipe are in docs/22.

## Update 2026-12-20 - x8 live state + debug endpoints (docs/23)

While a third-party DMA tool was attached, its payload state (RVA 0xCC2DF8)
was read from its process and all its localhost debug-HTTP endpoints
(port 27183) were captured.  Resolved anchors in the state: game base,
PlayerArray header (0x34F047C0), master/roster header (0x34600F28..0x38),
handle-pool global (0x3659B6B0); cached vectors: 32 x 0x370 PlayerArray
copy, 0x180 AI records (handle +0x10, type_hash +0x18, def_id +0x1C,
name_hash +0x20, name +0x24), 0x180 world objects, 0x150 SObjects.
Decoded HTTP structures give players (names, normalized health/shield,
downed, shell, backpack, weapon, pose_handle, entity_root = slot row),
AI list, loot, hulls/skeletons, doors, quests.  Health layouts are
signature-validated stat tables with per-entity anchors (player
+0x1968..+0x2098, AI +0x1F18/+0x2278/+0x22D8).  Names are plain ASCII in a
heap name cluster (0x13209931148..0x13209932A38, name at block+0x30).
The colleague's fixed player-object fields (+0x253A/+0x7688/+0x77C0) are
not used by this payload build and stay open; the tool's HTML
/read,/readrva,/memsearch provide a read bridge to the game memory while
it is attached for verifying them.  Details in docs/23.
