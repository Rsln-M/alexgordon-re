# M3 Binary Evidence Summary — Hero Ropes & Interactive Platforms (2026-12-14)

**Target:** `AlexGordon.exe` (SHA-256 `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b`)  
**Tooling:** `rea@7.0.0` + Ghidra 12.2 (`recon/m3_readtags/`, `recon/m3_decompile/`) plus reused `recon/b8c1_evidence_01..41.json` and `recon/b8g4_0x41*.json`.

---

## 1. Disassembled `ReadTag` Switch Tables

### `cStair::ReadProperty` (`0x474ed0`, `recon/m3_readtags/cStair_ReadTag.json`)
- `tag 99 (0x63)` -> `+0x1e4` (`int32`, `0x429420`)
- `tag 100 (0x64)` -> `+0x1f0` bit `0x1` (`is_static_ladder`, via `0x40ca90` with `EAX=1`)
- `tag 101 (0x65)` -> `+0x1f0` bit `0x2` (`is_vertical_rope`, via `0x40ca90` with `EAX=2`)

### `cJumpad::ReadProperty` (`0x472fb0`, `recon/m3_readtags/cJumpad_ReadTag.json`, table `0x4730c0`/`0x4730a0`)
- `tag 67 (0x43)` -> `+0x1e4` (`int16` `vx0 / 100.0f`)
- `tag 68 (0x44)` -> `+0x1e6` (`int16` `vy0 / 100.0f`)
- `tag 69 (0x45)` -> `+0x1ec` (`uint16` `boost_ms`)
- `tag 70 (0x46)` -> `+0x21c` (`uint8` `variant` `0..14`)
- `tag 102 (0x66)` -> `+0x1e8` (`int16` `vx1 / 100.0f`)
- `tag 103 (0x67)` -> `+0x1ea` (`int16` `vy1 / 100.0f`)
- `tag 136 (0x88)` -> `+0x224` (`uint16`/`int16` `rotate_speed`)

### `cElevator::ReadProperty` (`0x45e330`, `recon/m3_readtags/cElevator_ReadTag.json`, table `0x45e4b8`)
- `tag 53 (0x35)` -> `+0x1f4` (`int32` `initial_delay_ms`)
- `tag 54 (0x36)` -> `+0x1e8` (`int16` `dx`)
- `tag 55 (0x37)` -> `+0x1ea` (`int16` `dy`)
- `tag 56 (0x38)` -> `+0x1ec` (`uint32` `move_ms`)
- `tag 57 (0x39)` -> `+0x1f8` (`uint8` `wait_for_hero`)
- `tag 58 (0x3a)` -> `+0x202` (`int16` `sag_y`)
- `tag 59 (0x3b)` -> `+0x204` (`uint32` `sag_ms`, converted to ticks `(sag_ms * 100) / 1000` in `0x45d6e0`)
- `tag 60 (0x3c)` -> `+0x20c` (`int16` `easing_percent`, default `100`)
- `tag 61 (0x3d)` -> `+0x1fc` (`uint32` `pause_ms`)
- `tag 62 (0x3e)` -> `+0x20e` (`int16` `grow_w`)
- `tag 63 (0x3f)` -> `+0x210` (`int16` `grow_h`)
- `tag 64 (0x40)` -> `+0x218` (`uint8` `fade_alpha`)
- **`tag 65 (0x41)` -> `+0x23e` (`uint8` `spline_mode`)** *(previously swapped with 66 in `platforms.cpp`!)*
- **`tag 66 (0x42)` -> `+0x23d` (`uint8` `flip_x_on_dir`)** *(previously swapped with 65 in `platforms.cpp`!)*

### `cBox::ReadProperty` (`0x456530`, `recon/m3_readtags/cBox_ReadTag.json`)
- `tag 145 (0x91)` -> `+0x1e4` (`uint8` `kind`, corpus values `0..4`)

### `cFallSurface::ReadProperty` (`0x4562c0`, `recon/m3_readtags/cFallSurface_ReadTag.json`)
- `tag 126 (0x7e)` -> `+0x1e4` (`int16` `shake_x`)
- `tag 127 (0x7f)` -> `+0x1e6` (`int16` `shake_y`)
- `tag 137 (0x89)` -> `+0x1e8` (`int32` `delay_ms`)

---

## 2. Verified Helper Behavior & Parity Fixes

### `cHero` Ropes & `cStair` (`0x41da50`, `0x41ebb0`, `0x41ed40`, `0x475320`, `0x475520`, `0x4757c0`)
- **`0x41ebb0` (vertical hanging rope post-collision sync):** Pins nodes `1..k` along the straight unit vector from `nodes[0].center()` to hero hand `(hero.x, hero.y + bounds_y)` up to `acc - hero_dist > -2.0f`, setting `held_flag (+0x1f2) = 1`. Unheld tail nodes below hero's hand swing freely via `0x475520` (`ang_vel = ang_vel * 0.9 - (ang * 0.02) / (pi/2)`).
- **`0x41ed40` (horizontal/diagonal rope post-collision sync):** Pins interior nodes `1..N-2` along exact piecewise linear V-segments `anchor_first -> hero_hand` (for `node.x <= hero.x`) and `hero_hand -> anchor_last` (for `node.x > hero.x`), setting `held_flag = 1`. Unheld nodes relax via `0x4757c0` (`0.95` damping, `0.05` spring).
- **`0x41da50` (detach & jump-off):**
  - Jump press detaches from horizontal/diagonal rope (bounce) or vertical rope (adds tangential swing velocity + bounce).
  - Horizontal/diagonal rope: Down-edge drops off; Up-edge jumps off (bounce).
  - Static ladder: Left/Right edge detaches (with jump if Up held).

### `cJumpad` (`0x470c30`, `0x470ff0`, `0x4710b0`, `0x471640`) & `cJumpadBack` (`0x473450`)
- `0x4710b0` updates `angle_degrees` when `rotate_speed != 0`, computes per-corner `[offset]`/`[deform]` vertex deltas (`+0x228..+0x244`), copies both `angle` and the 8 vertex deltas into sibling `cJumpadBack` (`typeId 209`) instances in the same parent `cFolder`, and disables `destroy` jumpads (`+0x7a != 0`) only after `cooldown == 0 && cycles != prev_cycles && state == 1`.
- `0x470c30` implements both non-sphere (rotated `(vx1, vy1)`) and sphere (`def.sphere`, center-to-center `atan2` angle + `(vx0, vy0)`/`(vx1, vy1)`) launch modes.
- `0x471640` and `0x473450` apply quad rotation (`+0x24`) and per-corner vertex offsets (`+0x228..+0x244`).

### `cElevator` (`0x45d6e0`, `0x45da70`, `0x45d8e0`)
- Fix `tag 65` (`spline_mode`) vs `tag 66` (`flip_x_on_dir`) swap.
- Keep `ElevatorSpawn::wait_for_hero` immutable; track mutable `waiting_for_hero` in `ElevatorState` so `reset_elevator` restores wait-for-hero on death-retry.

### `cBox` (`0x456420`, `0x45d350`, `0x45d210`)
- Triggers on hero (`0x3e9`) OR `+0x6c == 0x80` (projectiles/rolling hazards) OR `+0x6c == 0x10` (enemies).
- Spawns drops via `0x45d350`/`0x45d210` with velocity ranges `vx in [1, 3]`, `vy in [3, 8]` and plays `"BOX"`.

### `cFallSurface` (`0x4532d0`, `0x453260`) & `cDestroySurface` (`0x4501c0`, `0x4502b0`, `0x450360`)
- `cFallSurface` tags, shake, fall (`vy += 0.3f`), offscreen hide, and `5000 ms` respawn (`0x453260`) verified.
- `cDestroySurface` `hp = 3`, `target_timer = 500 - (hp * 500) / 3`, `crack_timer += 10`, folder sibling disable, `BREAK_SURFACE` / `DESTROY_SURFACE` verified.
