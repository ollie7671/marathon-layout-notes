# 23 - x8 live state, resolved anchors and debug-HTTP structures (2026-12-20)

Status: **live-observed** while a third-party DMA tool (x8 Universal, payload
build Dec 19 2026 20:50:44) was attached to Marathon PID 30116, module base
`0x7FF6E6340000`, build `249798.26.12.10.2300.gol_retail.rc`.  All values are
what that tool itself held/resolved; they are not newly verified game-side
offset guarantees and may move across builds/sessions.  Captured with a
read-only script (ReadProcessMemory on the tool process + its localhost
debug HTTP on port 27183).  Sanitized: no account/player names.

## 1. Payload module and state struct

- tool payload module `~<pid>.tmp` in the tool process, base
  `0x7FFBA4000000`, image size `0x7A30000` (file `x8\~169383796.tmp`,
  equals file written at session start).
- **state struct RVA `0xCC2DF8`** (RVA = payload VA - base; Ghidra image
  base `0x180000000`), live-modified block `0xCC2DF8..0xCD5CE8`
  (`0x12EF0` bytes).
- state code refs: `FUN_180041e80` (state), `FUN_18003e200` (state+8).
  Other routines: `FUN_1801983e0` (name sweep/cold name scan),
  `FUN_1801b1e20` (health layout search), `FUN_1801a0690` (hull layout),
  `FUN_18002b2e0` (entity update; references "Resolving player names...",
  "AI discovery"), `FUN_180121220` (overlay "TOTAL PLAYERS").

### Resolved game anchors stored in the state (qwords)

| state RVA | off | value (this session) | meaning |
|---|---|---|---|
| `0xCC2F28` | `+0x130` | `0x7FF6E6340000` | game module base |
| `0xCC2F50` | `+0x158` | `0x7FF71B5280C4` | `base + 0x351E80C4` (unidentified: float 1.0 + flags) |
| `0xCC2F60` | `+0x168` | `0x7FF71B2447C0` | `base + 0x34F047C0` PlayerArray header (ptr@+8 = `0x1338A0DA600`, stride `0x370`, count `0x20`) |
| `0xCC2F68` | `+0x170` | `0x7FF71A940F28` | `base + 0x34600F28` master/roster header (`ptr +8` = `0x1338AD9EE80`, stride `0x150`, count `0x2000`, `+0x18` = `0x19B7` = 6583 = `ai_pool_count`) |
| `0xCC2F70` | `+0x178` | `0x7FF71A940F30` | master header `+0x10` |
| `0xCC2F78` | `+0x180` | `0x7FF71A940F38` | master header `+0x18` |
| `0xCC2F80` | `+0x188` | `0x7FF71C8DB6B0` | `base + 0x3659B6B0` handle pool global (pool `0x1327C26F000`, descriptor table pool `+0x80`) |

Live reads through the tool's `/readrva`:
- `0x34F047C0` (0x20 bytes) = `20 14 0e 8a 33 01 00 00 | 00 a6 0d 8a 33 01 00 00 | 70 03 00 00 | 20 00 00 00 | 0f 00 00 00 ...`
  (header `+0` = `0x1338A0E1420`, `+8` = `0x1338A0DA600` ptr, `+0x10` =
  `0x370` stride, `+0x14` = `0x20` count, `+0x18` = `0x0F` in-use).
- `0x34600F28` = `0x1338AD9EE80` ptr, `0x150` stride, `0x2000` count,
  `0x19B7` (+0x18).
- `0x3659B6B0` = `0x1327C26F000`; pool head qword = `0x1327C26F080`
  (descriptor table).  Handle decode as docs/04: `row=(h>>13)&0x3FF`,
  `slot=h&0x1FFF`, descriptor 0x40 bytes `{base @+8, stride @+0x30,
  mask @+0x34, id @+0x38}`; mask 0 or 0xFFFFFFFF with back-pointer.

### Cached record vectors in the state (begin/end/cap = 24-byte vector)

| state RVA | off | stride | count (match) | content |
|---|---|---|---|---|
| `0xCC30F0` | `+0x2F8` | `0x370` | 32 | raw PlayerArray copy (active rows had pose handle +0x90, plain float4 +0x310) |
| `0xCC3390` | `+0x598` | `0x180` | 30 (45..46 in outpost; 21) | **AI entity records** |
| `0xCC3470` | `+0x678` | `0x180` | 11 (5..10) | world objects: "UESC Turret", "Claymore Mine" |
| `0xCC4240` | `+0x448` | `0x150` | 5 | SObject / pose entities |
| `0xCC5778` | `+0x980` | `0x180` | 30 | AI records (duplicate buffer) |
| `0xCC5818` | `+0xA20` | `0x180` | 30 | AI records (duplicate buffer) |
| `0xCC5900` | `+0xB08` | `0x180` | 11 | world objects (duplicate buffer) |

Vector counts follow the live entity set (AI 21 at 18:58, 30 at 19:00, 46
records/45 seen in the 18:46 outpost snapshot).

### AI record layout (0x180 bytes), live-verified against the tool's own /ai JSON

```
+0x00 f32 x, +0x04 f32 y, +0x08 f32 z, +0x0C f32 (unknown; e.g. 171.98)
+0x10 u32 handle      0x43F83756   == /ai handle == "Health layout found AI key=..."
+0x14 u32             0x0225180A   (same in all records seen)
+0x18 u32 type_hash   0x80A8E093   == /ai type_hash (same for all UESC)
+0x1C u32 def_id      0x80A97319   == /ai def_id (UESC Grenadier; Recruit 0x80A636E6)
+0x20 u32 name_hash   0x8D9CB3B4   == /ai name_hash (Recruit 0xB924EAC8)
+0x24 char name[]     "UESC Grenadier\0"  (also "UESC Recruit", "UESC Assault Trooper",
                       "UESC Ghost", "UESC TOX Warden", "UESC Grenadier Cmdr", "UESC Ghost Cmdr")
+... rest: float arrays (hull/vertex data, not decoded)
```

World-object record 0x180: name string at `+0x65` ("UESC Turret",
"Claymore Mine"); `+0x10` differs from the AI layout (e.g. `0x43214846`).
SObject 0x150 entry: `+0x00` u32 handle e.g. `0x56F89F32`, `+0x04` `0x200`,
`+0x08` ptr, `+0x10` ptr.

## 2. Tool's debug HTTP (127.0.0.1:27183) - decoded structures

Endpoints: `/info /camera /entities /ai /loot /birds /unknown_containers
/doors /skeletons /player_list /quests /quest_targets /modules
/regions?vamin=..&vamax=.. /scanplain /read /readrva /dump /memsearch
/findmany`.  `/read` -> `{success,address,size,hex,ascii}`; `/readrva`
adds module base; `/memsearch` searches game memory by hex pattern.

### /info fields

- `camera_valid true, camera_rva 0x389B43A0, vp_rva 0x389B4460`
  (separate from the camera chain in docs/01: root `0x36AE5358`, VP
  `0x3526EF50` - relationship not yet checked).
- `fields`: `relation {off 0x52}`, `squad {off 0x38}`, `lifestate {off
  0x1D0}`, `downed {off 0x74, source "native_stance", field 0x2F247BFF,
  class 0x80803936, downed_tag 0x3997FB0E}`.
- counters: `player_count, animated_skeleton_count, valid_player_count,
  local_player_count, names_cache_size (9..20), ai_pool_count 6583,
  ai_slot_count (30..55), hull_slot_count (42..66), ai_discovery_cursor
  6583, ai_discovery_count 6583, ai_seen_count (30..45)`.
- log self-check: `PlayerArray baked, poolB baked, master table baked,
  .data shift +0 | camera RVA 0x389B43A0 (baked), VP +0xC0 | code end RVA
  0x32D9FEBC | lanes player +0x100`.

### /entities (/player_list identical)

Per-player fields: `slot_index, is_local, valid, player_id, name, x, y, z,
health, shield, health_valid, shield_valid, downed, downed_valid,
downed_raw, downed_tag, downed_source, downed_va, tag_hash, pose_handle,
shell_type, shell_model_type, shell_schema_handle, shell_pose_entity,
shell_hull_entity, ability_def, ability_shell, ability_tactical,
ability_prime, shell_name, have_backpack, backpack_item_id, backpack_tier,
backpack_raw_tier, backpack_name, backpack_source, held_weapon_item,
held_weapon_tier, chams_weapon_tag, chams_weapon_bone, holstered,
have_skeleton, anim_valid_mask, anim_joint_count, update_age_s,
update_speed, xor_key, entity_root`.

- `entity_root` = PlayerArray slot row (`0x1338A0DA600 + slot*0x370`).
- `pose_handle` = slot +0x90 handle (direct chain docs/22);
  `shell_pose_entity` = SObject (0x150 pool); `shell_hull_entity` = hull.
- `health`/`shield` normalized (1.0 full; 0.725/0.0 seen; 0.0 when downed);
  `downed_va` = address of the native-stance downed field (e.g.
  `0x1338ED54304`).
- `xor_key` per-player, e.g. `0x8089AC427D46FC99`.
- `shell_name` values seen: Assassin, Thief, Vandal, Destroyer, Bishop …

### /ai

`{handle, type_hash, def_id, name_hash, name, x, y, z, distance, health,
shield, health_valid, shield_valid, dead_flagged, life_raw, dead_streak,
life_resolved, last_seen_age_ms, have_skeleton, anim_valid_mask,
anim_joint_count}`.  Name histogram (45): UESC Recruit 28, UESC Assault
Trooper 9, UESC Grenadier 5, UESC Ghost 1, UESC TOX Warden 1, UESC
Grenadier Cmdr 1.

### /skeletons

`{handle, schema_handle, type_id, vertex_count, is_player, player_id,
pose_entity, hull_entity, name, valid, valid_mask, valid_joint_count,
distance, joints}` - `joints` 16 x [x,y,z].  Player skeleton: `schema_handle
0x80AA11ED, type_id 0x80AA0D7A, vertex_count 26, is_player true, name`.
Non-player example: `type_id 0x80A63676, vertex_count 32, hull_entity
0x1338D89FD40, is_player false, name ""`.

### /loot, /unknown_containers, /doors, /quests, /quest_targets

- `/loot` (419 / 155): `{handle, type_hash, item_id, pool_kind, name,
  category, tier, is_item, opened, x, y, z, dist}`; pool_kind 19 (208),
  9 (206), 13 (5) in the 419 snapshot; categories 0..4.
- `/unknown_containers` (519..564): `{def_id, pool_kind, seen, x, y, z}`.
- `/doors`: `table true, shapes 90, defs 50, map "outpost", pool
  0x1338AD9EE80 (= master table ptr), stride 336 (0x150), count 289..564,
  live/leaves 350..406, generations, sightings`.
- `/quests`: `{valid, status "Active contract", card_id, player_id,
  assignment, group, entry, title, profile, source_rva, age_ms, steps,
  assigned_cards}`.
- `/quest_targets`: `{card_id, map, interactable_count, objectives[]}`,
  objective = `{card_id, assignment, id, text, hints, current, goal,
  map_allowed, markers, authored_sites}`.
- `/modules` 204 `{name, base}`; `/regions` 1466 VAD records `{start, end,
  private, image, committed, protection}`.

## 3. Health layouts / anchors (tool log)

- Player: `Health layout found player key=0x800000003DDA9551
  entity=0x1338BF64620 anchor=+0x1F88 downed=+0x21860 (player table)`.
  key = `0x8000000000000000 | player_id`.  Anchor is **per player**:
  `+0x1F88`, `+0x1E38`, `+0x1D58`, `+0x1968`, `+0x2098` seen; downed
  offset matched it: `+0x21860`, `+0x1FED0`, `+0x200D0`, `+0x1ED70`,
  `+0x201D0`.  "Player stat table failed its signature at entity ...:
  re-resolving" = signature-validated stat table.
- AI: `Health layout found AI key=0x51F7F1A3 entity=0x1338EBC2B90
  anchor=+0x1F18 downed=+0x0`; key = AI record +0x10 handle; anchors
  `+0x1F18`, `+0x2278`, `+0x22D8` seen; fallback log "Wide AI stat search
  key=... entity=... chunks=... candidates=... chosen=+0x...".

## 4. Names (plain text in a heap name cluster)

- log `Loaded name cluster cache [0x13209931148..0x13209932A38]`;
  cluster block at `0x13209931140`: `u32 0x0A`, then a 16-byte id/hash run
  (`00 75 82 44 c8 3f ef be 44 84 84 93 77 3d 34 10 40 10 00 00 00 38 23
  36 3d 25 69 a9 4b 8a 36 20 36 23 38 00 00 00 10 40`), **plain ASCII
  name at block+0x30**, followed by game pointers (`0x1339D....`).
- `/memsearch` over the heap range `0x13200000000..0x13220000000` finds
  the same names in plain text (6..13 hits each, including chat text
  `Name#7850', fireteam ...`).
- tool log: `Name sweep %s [..] roster 0x%llX: ... hits, named`,
  `Resolved N player name(s); cache=N`, `Cold name scan finished ...`.

Implication: for a standalone ESP the roster/name-cluster block is the
cheapest name source in the observed build (plain string, validated by
hash), independent of the colleague's encrypted `+0x253A` field.

## 5. Colleague fields vs. this tool

The payload contains **no immediate `0x253A`, `0x7688` or `0x77C0`**
(Ghidra scalar scan over all instructions) and `0x1058`/`0xF78` only as
stack offsets - i.e. the tool's health/name path is the dynamic
stat-table/name-cluster route above, not the fixed-offset
`playerobj + 0x253A / +0x7688 / +0x77C0` chain.  Those fields remain
open until a base object is identified; `/memsearch`, `/read` and
`/readrva` on the tool's HTTP now give a read bridge to the game memory
while the tool is attached, so the chain can be verified directly next
time a match is live.

## 5b. AI entity chain via the master-table pool (live-observed)

- The `/ai` handle is a poolB handle (docs/04 decode): e.g. handle
  `0x76F804AE` -> desc row `0x3C0`, slot `0x4AE`, descriptor
  `{base 0x1338B342D00, stride 0x20, mask 0xFFFFFFFF, id 0x209087E}`;
  back-pointer -> AI entity component `0x1338DDE08F0`.
- component `+0x04` = `def_id` (`0x80A97319` UESC Grenadier), `+0x30`
  `0x80A961F3`, `+0x34` `0x80809FB7`, `+0x1F18` = float 1.0 (health;
  matches "Health layout found AI ... anchor=+0x1F18").  Position floats
  around `+0x8F0`/`+0x910`/`+0xB20` (not fully pinned; anchors
  +0x2278/+0x22D8 appear for other AI).
- Handle source: **master-table pool** `0x1338AD9EE80` (stride 0x150,
  count 0x2000): entry 3434 @ `0x1338AEB89A0` carries the AI handle at
  **+0x4C** (hit `0x1338AEB89EC`), type hash `0x80A8E093` at +0x80,
  self handle at +0x0C, unit-quat-like floats at +0xC0 - same 0x150
  SObject shape as pose entities, but the +0x4C handle points to the
  `0x209087E` component.  `ai_pool_count 6583` equals the master header
  `+0x18` (`0x19B7`), so the tool's AI discovery walks these 0x2000 entries.
- AI display names are not in game memory; they are keyed by
  `(type_hash, def_id, name_hash)` in the tool's `.rdata` (e.g. UESC
  Recruit/Grenadier/Assault Trooper/Ghost/TOX Warden/Grenadier Cmdr).

## 6. Reproduce

`python scripts/x8_live_capture.py --out <dir>` (DMA-Base) fetches every
HTTP endpoint and dumps the state anchor/vector summary + `x8_state.bin`.
The tool's payload was imported to Ghidra as `x8_payload_new.dll`
(project `ghidra_x8_new`); `X8Scan.java`/`X8Refs.java`/`DecompFile.java`
in `ghidra_scripts` do scalar scan / data xrefs / decompile.
