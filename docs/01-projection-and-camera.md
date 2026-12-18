# 01 - projection and camera anchors

> **Historical scope:** recorded build-specific observations and working labels, not a fresh validation or a current experiment plan. Null reads do not establish the camera object's lifetime. See [15 - Research baseline and next decisions](15-research-baseline-and-next-decisions.md).

- Camera object chain: image base + `0x36AE5358` -> `[+0x10]` -> `[+0x8]` -> camera object.
  - view 4x4 f32 at `+0x10`
  - projection 4x4 f32 at `+0x50`
  - camera position 3f at `+0xBE0`
  - the root slot is transient; a fresh read can return 0, so retry and
    validate by the projection signature (proj[0] in 0.4..1.0, proj[5] in
    1.0..1.8, proj[10] ~ -1.0).
- View-projection matrix also at image base + `0x3526EF50` (16 f32).
  Convention: clip = M * [x, y, z, 1]^T, i.e. row-major here; equals
  transpose(view * projection) in the row-vector convention.
  The camera eye can be recovered from M:
  row0 = p00 * (R, -eye.R), row1 = p11 * (U, -eye.U), row3 = (F, -eye.F) ->
  eye = (eye.R) R + (eye.U) U + (eye.F) F with R = row0.xyz/p00 etc.
- Local player position: image base + `0x369A9560` float4 (x, y, z, 1).
  The player's own pose descriptor root sits at (cam.x, cam.y, cam.z - 1.5).
- When no world is loaded these are identity / zero and the player table is
  empty.
