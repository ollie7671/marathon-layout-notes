# 22 - Direct skeleton component chain (live-verified)

Status: **live-verified** on build `249798.26.12.10.2300.gol_retail.rc` in two
sessions (game PIDs 31080 and 7128, then again PID 30116).  Independent of any
third-party tool state: everything below was read from target memory only.
This supersedes docs/03 (0x50 pose descriptors) as the skeleton data source
and answers the open "producer of the skeleton data" question in docs/05.

All addresses are module-relative (rva) unless marked absolute.  Handles are
32-bit; `slot = handle & 0x1FFF`, `descriptor row = (handle >> 13) & 0x3FF`
(see docs/04).

## 1. Chain overview

```
PlayerArray slot +0x90  u32 pose handle
  -> descriptor row from handle bits (live: row 972)
     descriptor 0x40 bytes: base @+0x08, stride @+0x30, mask @+0x34, id @+0x38
     live: stride 0x150, mask 0x0, id 0x80872          (object = base + slot*stride)
  SObject 0x150 bytes (pose entity; the pool is the "master table" 0x150 pool):
     +0x0C u32 self handle     == the slot's pose handle (validation)
     +0x4C u32 skeleton handle
     +0xC0 f32x4 entity quaternion (x,y,z,w)   (a second copy is at +0x100)
  skeleton descriptor (live rows 964 / 963):
     stride 0x20, mask 0xFFFFFFFF, id 0x209087a (row 964) / 0x209087b (row 963)
     rawEntry = base + slot*0x20
     rawEntry +0x08 u64 backPtr
     component = rawEntry - (int64)(int32)(backPtr & mask)   // mask 0xFFFFFFFF -> low int32
  pose component (the colleague's "pose" = component + 0x20):
     component + 0x220 u32 countA      ("pose + 0x200")
     component + 0x228 u32 capacity    (live 40)
     component + 0x250 u32 countB      ("pose + 0x230")
     component + 0x260 count * 0x20 bone records ("pose + 0x240")
  bone record (0x20 bytes): +0x00 unit quat (4f), +0x10 local xyz (3f) + 1.0
  world bone = PlayerArray root (decrypted slot +0x100 position) + qrot(SObject quat, local xyz)
```

Live example (PID 7128, slot 8): pose handle `0x78f983f8` -> desc 972 bean
`0x280cf892400`; self == handle; skeleton handle `0x64f89fe0` -> desc 964 raw
`0x280cfd21700`, backPtr `0xffffffffff6f5f10` (-0x90a0f0) -> component
`0x280d062b7f0`; countA = countB = 40; bone 0 = (0,0,0), bone 1 = head at
local z 1.662 -> world root.z + 1.66 with the SObject quaternion.  A second
session (PID 30116) had desc 972 base `0x1338ad9ee80` (same base as the
"master table" pointer), desc 964 `0x1338b241b00`, desc 963 `0x1338b281f80`.

Validation used by the reader: descriptor id check for the pose entity
(`0x80872`) and skeleton rows (`0x209087a`/`0x209087b`), SObject self handle
equals the slot pose handle, component counts in 10..512, all bone records
finite with unit quaternion norm (0.9..1.1) and position w = 1.0.

## 2. Local rig bone counts and 14-joint tables

Local rig counts seen live: 26, 28, 30, 40.  **The count depends on the
character model, not on player vs AI**: in a lobby with six human players the
counts were 26, 26, 40, 30, 30, 30 (and the local player's own rig 26).

14-joint contract order: pelvis, chest, neck, head, l_sh, l_el, l_hand,
r_sh, r_el, r_hand, l_knee, l_foot, r_knee, r_foot.

| local bones | indices |
|---|---|
| 26 | 2, 12, 13, 1, 16, 20, 22, 18, 21, 23, 7, 10, 8, 11 |
| 30 | 2, 12, 13, 1, 16, 20, 22, 18, 21, 24, 7, 10, 8, 11 |
| 40 | 2, 18, 20, 1, 24, 28, 33, 26, 30, 35, 7, 13, 9, 16 |

Derived from the standing idle local pose (same pose across rig sizes): the
26-bone rig is the 40-bone rig with 14 helper bones removed (26 index 7/8 ->
40 index 7/9, 10/11 -> 13/16, 12/13 -> 18/20, 16/18 -> 24/26, 20/21 ->
28/30, 22/23 -> 33/35).  The 30-bone rig keeps 0..19 identical to the 40-bone
rig and its arm tail starts at 20 (elbows 20/21, hands 22/24).  Head is bone
1 in every rig (local z 1.65..1.70), pelvis bone 2.

## 3. Field notes / gotchas

- The "master table" header (`0x34600F20`, ptr@+8, stride 0x150, count 0x2000)
  points at the same base as descriptor row 972: the pose entities are that
  table.  SObject entries are spaced by multiples of 0x150 (live idx steps 5
  or 195 = 0xFFF0), so fields beyond ~0x150 belong to neighbouring entries;
  offsets like +0x253A / +0x7688 only make sense on a larger object.
- The SObject holds more handles: `+0x44` -> another pose entity (row 972),
  `+0xB8` -> a second skeleton handle (row 963/964), `+0xA0/+0xA4` -> small
  0x14-stride components (rows 974/969), `+0xF0` -> 0x80-stride component
  (row 971), `+0x70` -> 0x50-stride component (row 878).
- Camera chain (docs/01): root `0x36AE5358` -> `+0x10` -> `+0x8` -> object
  (view 4x4 @+0x10, projection 4x4 @+0x50, position @+0xBE0).  The root
  alternates near-randomly between two camera objects sharing the same view:
  the rendered world camera has focal ratio fy/fx equal to the screen aspect
  (16:9 live: p00/p11 0.82727/1.47071) while the second object has ~1.758
  ratio (0.79117/1.39095); the rendered camera's focal animates smoothly
  while the player moves (0.82727 -> 0.63623 -> 0.82727 over ~1 s, dynamic
  FOV).  Using the second object's projection draws off-centre points ~4.5%
  closer to screen centre; holding the old focal during the FOV animation
  makes the skeleton drift off the model until the FOV settles.

## 4. Colleague-supplied fields on a "player object" (not yet located)

Reported as correct by a colleague; the base object ("playerobj") still has
to be identified (the pose-entity SObject is only 0x150 bytes):

```
playerobj + 0x253A  player encrypted name
playerobj + 0x7688  u32 handle -> health/shield component
   component + 0x1058  float current health
   component + 0x0F78  float current shield
playerobj + 0x77C0  u32 handle -> shield level component
   component + 0x0DC8  shield level
```

What was already checked without success: the big descriptor pools with
stride >= 0x7800 (rows 90 stride 0x80098, 905 0xb060, 934 0x2837e0, 937
0xba090, 965 0x11020, 966 0x1f410, 990 0xeb60) in their first 0x200 slots
(no +0x7688 handle resolves to a component with a plausible health float at
+0x1058); the PlayerArray DataPtr container (`header+0x00` object with 32
0xFEEFxxxx handles at +0x60..0x160 pointing to row 888 0x228-stride records);
the skeleton-sibling pools 944/945 and 952..964.  Open: which pointer / handle
yields "playerobj".

## 5. Update-recovery recipe

1. Module globals (PlayerArray header `0x34F047C0` and handle-pool global
   `0x3659B6B0`) are re-derived from game .text byte signatures:
   - PlayerArray: `48 83 EC 40 48 8B 05 ?? ?? ?? ?? 48 8D 3D ?? ?? ?? ??
     48 8B 48 08 48 8B 59 10 48 8B CF E9` (disp32 at `48 8B 05` gives the
     header RVA; header ptr@+8, stride@+0x10, count@+0x14).
   - handle pool: `41 81 E0 FF 1F 00 00 C1 F8 0D 8B D0 0F B7 C0 81 CA 00
     00 FC 0F C1 EA 12 23 D0 48 8B 05 ?? ?? ?? ?? C1 E2 06`.
2. Descriptor rows/bases/strides/masks are live data (no fixed constants);
   type ids (pose `0x80872`, skeleton `0x209087a/b`) are read from a live
   pose handle's descriptor and its SObject +0x4C handle.
3. A recovery helper re-derives every constant by pattern from one live pose
   handle: self-handle offset by equality, skeleton-handle offset by
   descriptor type + back-pointer resolve + unit-quat bone-record run, quat
   offset by unit-quat scan, count/bones offsets by the longest 0x20-byte
   unit-quat record run; prints PASS/CHANGED per documented value.
4. Camera root RVA is re-found via its code anchors (docs/01); the projection
   signature check is p00 0.4..1.0, p11 1.0..1.8, |p[10]+1| < 0.05.

## 6. Open questions

- Base pointer / chain to the colleague's "player object" (name + health +
  shield fields above).
- Encrypted name cipher at +0x253A.
- Player vs AI classification: all PlayerArray actors seen so far are human
  players (the "enemy" labels were only a wrong bone-count heuristic).  No AI
  entity source has been found yet; where AI actors live (another array,
  hull/shell list, or big object pools) is open.
- Loot / containers / NPCs: no layout yet; candidates are the non-humanoid
  pose/hull records (docs/03 counts 10..59) and the big object pools.
