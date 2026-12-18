# 03 - pose descriptors (0x50 bytes) and bone records

> **Interpretation limits ([13](13-tiger-engine-architecture-atlas.md), [15](15-research-baseline-and-next-decisions.md)):** measurements below are historical. "Pose", "bone" and coordinate-space labels describe the observed interpretation; allocation ownership, exact validity intervals and the consumer of matrix-like data remain unverified. Fields beyond the 0x50-byte prefix describe the surrounding block, not an expanded proof of descriptor size.

These live in a 71 MiB heap window (`0x1BAD3800000..0x1BAD7F00000` in one
run, 1 MiB chunks; the window is not anchored, just observed) and were used in the earlier research to draw animated bone-like positions.

## Pose descriptor: 0x50 bytes, base = world-position float4 address - 0x40

| relative to base | content |
|---|---|
| `+0x00` | pointer to a per-copy matrix-like buffer (skinning role unverified) (starts with 3x4 identity + quat rows) |
| `+0x08`, `+0x10` | 0 |
| `+0x18` | int64 bone count (81 / 85 / 88 / 96 / 103 seen; 10..59 are props) |
| `+0x20` | 0 (unresolved) |
| `+0x28` | pointer to bone records (same chunk, right after the header) |
| `+0x30` | world quat (4f, unit) |
| `+0x40` | world pos float4 (x, y, z, 1.0) |
| `+0x50` | second pointer (points after the first bone array) |
| `+0x58` | second count (81->76, 85->105, 88->117, 96->104, 103->104) |
| `+0x68` | float 1.0 |

- Bone record: 0x20 bytes `[quat 4f, local x, y, z, 1.0]`;
  "local" below is relative to the descriptor root in this reconstruction,
  not an established parent-joint-local coordinate system;
  `world_bone = root_pos + qrot(root_quat, local_pos)`.
- Descriptor + header block + bone records were observed contiguously per
  copy; interpreting them as one allocator-owned allocation is unverified. For 85/88/96/103-bone rigs bone records start at base + 0x80; for
  81-bone rigs there is a second 0x50 descriptor at base + 0x80 with root
  `(0.002, -0.037, -1.66)` (model-space copy) and bones at base + 0xD0.
- Copies: each character's pose exists 1-6 times simultaneously in different
  chunks; within a single-moment capture the copies are byte-identical (root
  pos, root quat, all bone records); the live chunk set rotates tick to tick
  and the addresses change. Differences between copies seen when polling live
  (e.g. one hand bone local z 0.48 vs 1.22) were recorded; reading copies updated
  at different moments (mid-update tearing) was the original explanation.
  The difference is an observation; that specific cause remains an interpretation.
- No actor-identity field or pointer back to a character was identified in
  the inspected header; this is not proof that no association exists. Model-space
  copies sit at `(0, 0, -1.66)`; the local player's rig root is the camera
  ground point `(cam.x, cam.y, cam.z - 1.5)`.

## 14-joint tables per rig kind

Base table (81, 88, 103 bones) mapping joint -> bone index:
`{pelvis 6, chest 12, neck 17, head 1, left_shoulder 18, left_elbow 21,
left_hand 2, right_shoulder 14, right_elbow 20, right_hand 74,
left_knee 8, left_foot 29, right_knee 7, right_foot 28}`

- 85-bone rigs insert 2 extra bones before index 26: every index >= 26 shifts
  by +2 (right_hand 76, left_foot 31, right_foot 30).
- 96-bone rigs insert 4 extra bones before index 26: shift +4 (right_hand 78,
  left_foot 33, right_foot 32).

## Standing vs collapsed poses

- standing rigs: local zmax 1.48..1.71
- collapsed / downed poses: torso on the ground (pelvis 0.13..0.21, chest
  0.17..0.31, neck 0.13..0.54), head bone raised (1.48..1.67), and bone 3 at
  2.23..2.30 (these were earlier called "2.2 m rigs"). About 6 of 16 81-bone
  rigs in one capture were lying rigs.

