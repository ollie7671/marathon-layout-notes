# 02 - player-state table (32 slots x 0x370)

> **Correction ([08](08-correction-key-stub-pairs.md)):** the value at `+0x120` is a second key-stub RVA that returns the same key as `+0x124` - not an actor id. The "actor id" join was key sharing. See [15 - Research baseline and next decisions](15-research-baseline-and-next-decisions.md) for current confidence and lifetime limits.

- Image base + `0x34F047C8` holds a pointer to 32 slots of `0x370` bytes.
- No ordinary pointer-like fields were identified in the inspected occupied
  slots; scalars and XOR-encoded float4 values were recorded. This is not proof
  that no indirect association or unrecognized field exists.
- Empty slots are zero (only a 7-byte header remains).

## Encoded float4 pattern

Every encoded float4 block at slot-relative address `+B`:

- `+B`      : 16 bytes = float4 `(x, y, z, w)` XOR a 64-bit key applied to both qwords
- `+B+0x20` and `+B+0x24` : two 32-bit RVAs of distinct tiny code fragments
  (the "key stubs"), not copies of one RVA. Both tested stubs return the same
  64-bit key; report 08 establishes the scope of that result.

The stub is obfuscated arithmetic only (mov/xor/sub/rol, junk short jumps
over bytes, trampolines into further stubs). It takes no arguments, reads no
memory, and always returns the same 64-bit constant (RAX at ret). Evaluating
it once per rva gives the key: `value = (enc ^ key)` on both qwords.
Keys are constant per stub rva, shared between records that reference the
same rva, and stable over minutes.

`w` is 1.0 on valid blocks. Blocks in use decode to world positions; unused
blocks decode to `(0, 0, 0, 1)`.

## Fields

Body-point names below are interpretations of the recorded geometry, not a
verified bone mapping or authoritative gameplay schema. Slot and object
lifetimes were not established by these observations.

| relative to slot | content | notes |
|---|---|---|
| `+0x100` | encoded float4 position (root) | two equivalent key-stub rvas: `+0x124` and `+0x120` (both evaluate to the same key) |
| `+0x140` | encoded float4 torso point | ~root + 1.15 m; stub rva at `+0x164` |
| `+0x170` | encoded float4 head point | ~root + 1.47..1.50 m; stub rva at `+0x194`; `+0x1E0` repeats head |
| `+0x1A0` | encoded float4 top point | ~root + 1.50..1.53 m; stub rva at `+0x1C4` |
| `+0x220`, `+0x250`, `+0x280` | unused encoded blocks | decode to (0,0,0,1); stub rvas at `+0x244`, `+0x274`, `+0x2A4` |
| `+0x120` | key-stub rva A (decoder reference) | NOT an actor id - evaluates to the same 64-bit key as `+0x124` for the `+0x100` block; see docs/08 |
| `+0x130` | two small ints | e.g. 9/7, 13/13, 14/0xFFFFFFFF |
| `+0x1D0` | unit quaternion (4f) | |
| `+0x2C0` | float | 1.257 |
| `+0x2D0` | plain float4 "eye" | e.g. z = 15.24 for all slots; 0 for some |
| `+0x310` | plain float4 | only in the local player's slot |

## Decoded examples (single-moment capture)

slot 3: `+0x100` (-137.447, -3.587, -5.375), `+0x140` (-137.423, -3.600, -4.222),
`+0x170`/`+0x1E0` (-137.581, -3.755, -3.910), `+0x1A0` (-137.447, -3.587, -3.875)

local slot 24 (same capture): `+0x100` (-162.699, -49.195, 0.022),
`+0x140` (-162.651, -49.116, 1.197), `+0x170`/`+0x1E0` (-162.625, -49.332, 1.502),
`+0x1A0` (-162.683, -49.205, 1.525)

## How the XOR transform was established

- Local slot: plain position at `+0x310` (and the dedicated local position
  rva) equals the decrypted `+0x100` value; e.g. key `0x1bdf55eb255d1b13`
  gives (-125.4056, -24.4229, 0.001683, 1.0) for one slot.
- Other slots decrypt to plausible positions at different heights, with
  `w = 1.0`.
- `C1 ^ C2 = P1 ^ P2` checks hold across observations (fixed key).

