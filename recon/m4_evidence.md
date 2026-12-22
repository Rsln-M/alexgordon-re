# M4 Binary Audit Evidence — Remaining Hazards, Environments, Water & Particles

**Date:** 2026-12-14  
**Target:** `AlexGordon.exe` (SHA-256 `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b`)  
**Tools:** `rea@7.0.0` + Ghidra `12.2` (`recon/m4_readtags/*.json`, `recon/m4_decompile_rolling/functions/*.c`), reusing `recon/b8d_decompile_obj/functions/*.c` and `recon/b8c3_map_tags.json` / `recon/b8d_map_tags.json`.

---

## 1. Remaining Hazards Audit

### 1.1 `cPressUnit` (`typeId = 1110`, vtable `0x5fdfd4`)
- **`ReadTag` (`0x4487f0`, `recon/m4_readtags/cPressUnit_ReadTag.json`, jump table `0x4488f8`):**
  - `tag 104 (0x68)` -> `+0x1ec` (`int16 dx`)
  - `tag 105 (0x69)` -> `+0x1ee` (`int16 dy`)
  - `tag 106 (0x6a)` -> `+0x1e4` (`uint16 time_go_ms`)
  - `tag 107 (0x6b)` -> `+0x1e6` (`uint16 time_back_ms`)
  - `tag 108 (0x6c)` -> `+0x1e8` (`uint16 time_wait_down_ms`)
  - `tag 109 (0x6d)` -> `+0x1ea` (`uint16 time_wait_up_ms`)
  - `tag 110 (0x6e)` -> `+0x1f0` (`uint16 delay_ms`)
  - `tag 111 (0x6f)` -> `+0x1f2` (`uint8 start_phase`)
- **Easing (`0x448720`, `recon/m4_readtags/cPressUnit_Ease.json`):**
  - Constants verified from PE `.rdata`: `0x60d218 = 3.1415927410125732 (pi)`, `0x60d108 = 0.5`, `0x5fb0a8 = 1.0`.
  - Exact formula: `ease(t) = 1.0 - cos(t * pi * 0.5)` (ease-in quarter-cosine, **NOT** `0.5 * (1 - cos(pi * t))`).
  - Phase 1 (`Go`): `t = timer_ms / time_go_ms`, `pos = pos0 + ease(t) * (dx, dy)`.
  - Phase 3 (`Back`): `t = (time_back_ms - timer_ms) / time_back_ms`, `pos = pos0 + ease(t) * (dx, dy)`.
- **Update (`0x448450`) & Reset (`0x4483d0`):**
  - Timer increments by `+10` at end of tick (`0x448450` line 66).
  - Phase 0→1 plays `"PRESS_START"`; Phase 1→2 plays `"PRESS_STOP"`; Phase 2→3 plays looping press-back sound (`+0x1fc`).

### 1.2 `cMine` (`typeId = 1124`, vtable `0x5fdf04`)
- **`ReadTag` (`0x447e80`, `recon/m4_readtags/cMine_ReadTag.json`, byte table `0x447f4c` + jump table `0x447f34`):**
  - `tag 53 (0x35)` -> `+0x220` (`int32 start_time_ms`)
  - `tag 54 (0x36)` -> `+0x218` (`int16 amp_x`)
  - `tag 55 (0x37)` -> `+0x21a` (`int16 amp_y`)
  - `tag 158 (0x9e)` -> `+0x21c` (`int16 period_x_ms`)
  - `tag 159 (0x9f)` -> `+0x21e` (`int16 period_y_ms`)
- **Oscillation (`0x448070`, `recon/m4_readtags/cMine_Osc.json`):**
  - `timer_ms` (`+0x224`) starts at `start_time_ms` (`+0x220`) and increments `+10` each tick (`0x447c50`).
  - If `period_x_ms != 0`: `x = x0 + amp_x * cos((double)(uint32_t)timer_ms * pi / period_x_ms)`.
  - If `period_y_ms != 0`: `y = y0 + amp_y * sin((double)(uint32_t)timer_ms * pi / period_y_ms)`.
  - Note: factor is `pi` (`0x60d218`), **NOT** `2 * pi`; X uses `cos` with `period_x` and Y uses `sin` with `period_y`.
- **Contact (`0x447cb0`) & Blast (`0x447d20`):**
  - Triggers on `cHero` (`0x3e9`), `cFishWarrior` (`0x45f`), or `cBombBird` (`0x462`).
  - Plays `"MINE_EXPLOSION"`, damages all active hero/fish/bombbird within `dist_sq < 22500.0` (`150 px`) by `-1.0f` with radial impulse `((22500.0 - dist_sq) * 5.0) / (dist * dist_sq)` (clamped if `dist <= 0.001`), calls `FUN_00429b00` burst `4` (explosion), and disables mine (`flags &= ~1`).

### 1.3 `cRollingItem` / `cRollingBarell` (`1112`) / `cRollingStone` (`1111`)
- **`cRollingStone::ReadTag` (`0x477f10`, `recon/m4_readtags/cRollingStone_ReadTag.json`, byte table `0x47800c` + jump table `0x477ff8`):**
  - `tag 53 (0x35)` -> `+0x364` (`uint32 start_delay_ms`)
  - `tag 112 (0x70)` -> `+0x360` (`int16 launch_vx_raw`, divided by `100.0` in `0x477e80`)
  - `tag 113 (0x71)` -> `+0x362` (`int16 launch_vy_raw`, divided by `100.0` in `0x477e80`)
  - `tag 114 (0x72)` -> `+0x36c` (`uint32 ramp_ms`)
  - `tag 145 (0x91)` -> `+0x250` (`uint8 variant`)
- **`cRollingStone::Update` (`0x477e80`, `recon/m4_readtags/cRollingStone_Update.json`):**
  - Calls `cRollingItem::Update` (`0x475bb0`), then `delay_timer_ms += 10`.
  - When `(launch_vx_raw != 0 || launch_vy_raw != 0) && delay_timer_ms > start_delay_ms && !active`, calls `cRollingItem::Activate` (`0x476030`) with `vec = {launch_vx_raw / 100.0f, launch_vy_raw / 100.0f}` and `ramp_ms`. (Does **NOT** check hero proximity!)
- **`cRollingItem::Update` (`0x475bb0`) & `Activate` (`0x476030`) & `KickByHero` (`0x475f10`):**
  - Dormant (`active == 0`): `vel *= 0.98f`; if `speed > 5.0f`, calls `Activate` (`0x476030`).
  - Active (`active != 0`): while `ramp_timer_ms < ramp_ms`, `vel += (ramp_timer_ms * ramp_accel) / ramp_ms`; `ramp_timer_ms += 10`; if `speed < 0.001f`, increments `rest_timer_ms += 10` and destroys when `rest_timer_ms >= 200` (calling `vtable +0xa8`: `0x477c30` barrel wood burst + `"BAREL_DESTROY"`, or `0x477d80` stone burst + `"STONE_DESTROY"`).
  - Rotation (`0x475bb0`): if `|vx| >= 15.0f`, `angle -= sign(vx) * 40.0f`; else `angle -= (vx * 40.0f) / 15.0f`; gravity `vy += 0.3f`.
  - Hero kick (`0x475f10`): on dormant barrel contact with hero, if `|hero_cx - barrel_cx| > 1.0f`: sets `active = 1`, `ramp_ms = 300`, `ramp_accel = {(hero_cx > barrel_cx ? -0.2f : +0.2f), 0.0f}` and plays `"HERO_KICK"`.
  - **`cRollingBarell::Contact` (`0x477c80`):** When active, ONLY damages enemies (`+0x6c == 4`) by `-1.0f`; does **NOT** damage hero or self-destruct on hero contact.
  - **`cRollingStone::Contact` (`0x477cd0`):** When active, on `cHero` (`0x3e9`) damages hero (`-1.0f`) and destroys stone (`0x477d80`); on enemies (`+0x6c == 4`) if `dot(vel, enemy_center - stone_pos) > 0` (`0x4760c0`), damages enemy (`-1.0f`) without destroying stone.

### 1.4 `cSpike` (`typeId = 206`, vtable `0x5fe07c`)
- **`PostLoad` (`0x448980`, `recon/m4_readtags/cSpike_PostLoad.json`) & `Update` (`0x448f50`):**
  - Variant `1` (fire line): 2 continuous emitters (`rate = 20.0 Hz`) along top edge of bounds:
    - `DAT_0062b920` (`bomb_spark`, life `200..300 ms`, vel disc `(0, -1.0)` r=`0.5`)
    - `DAT_0062b924` (`bomb_dust`, life `400..500 ms`, vel disc `(0, -1.0)` r=`0.5`)
  - Variant `2` (lava/fire pit): 3 continuous emitters (`rate = 20.0 Hz`) in disc r=`24.0` around bounds center:
    - `DAT_0062b928` (`bomb_spark`, life `400..500 ms`, vel disc `(0, -2.0)` r=`1.0`)
    - `DAT_0062b92c` (`bomb_cloud`, life `400..500 ms`, vel disc `(0, -1.0)` r=`0.5`)
    - `DAT_0062b930` (`bomb_dust`, life `400..500 ms`, vel disc `(0, -2.0)` r=`1.0`)

---

## 2. Environments, Water & Particles Audit

### 2.1 `cSkewTile` (`typeId = 204`)
- **`ReadTag` (`0x434bb0`, `recon/m4_readtags/cSkewTile_ReadTag.json`, jump table `0x434d20`):** All 12 tags `79..90` verified 1-to-1 (`+0x1c0` corner_index, `+0x1cc`/`+0x1ce` period_x/y, `+0x1d0`..`+0x1f8` amp/max/hero_vel_scale/hero_repel/stiffness/force_scale/damping).

### 2.2 `cWaterfall` (`typeId = 205`)
- **`ReadTag` (`0x437cc0`, `recon/m4_readtags/cWaterfall_ReadTag.json`, jump table `0x437d84`):**
  - `tag 92` -> `+0x1c4` (`float angle_deg`, converted `* pi / 180` in `0x437da0`)
  - `tag 93` -> `+0x1c8` (`float tile_scale_x`)
  - `tag 94` -> `+0x1cc` (`float tile_scale_y`)
  - `tag 95` -> `+0x1d0` (`uint16 period_ms`)
  - `tag 96` -> `+0x1d2` (`uint8 overlay_alpha`, observed `64` and `200` (`-56`) in corpus)
- **`Draw` (`0x4377b0`, `recon/m4_readtags/cWaterfall_Draw.json`, helper `0x402ac0`):**
  - First calls `cInstance::Draw` (`0x406380`) to draw static `proto[12]` (lake/waterfall/volcano base image).
  - Then if both `proto[12]` and `proto[13]` (`WATER_TEX.JPG` / `LAVA_TEXTURE.TGA`) are present, computes scrolling UVs against `proto[13]`'s dimensions (`span = tile_scale * size / sec_size`, `off = fmod(timer_ms, period_ms / |dir|) * dir / period_ms`) and calls dual-texture pass `0x402ac0` → `0x4d4a90` (stage 0 = `proto[12]` silhouette mask, stage 1 = scrolling `proto[13]`).

### 2.3 `cBlinkLight` (`typeId = 210`)
- **`ReadTag` (`0x4298a0`, `recon/m4_readtags/cBlinkLight_ReadTag.json`, table `0x4299f0`/`0x4299c4`):**
  - `tag 53` -> `+0x1c0` (`int32 phase_ms`)
  - `tag 147..153` -> `+0x1cc..+0x1e4` (color delta ints, all `0` in corpus)
  - `tag 155` -> `+0x1e8` (`int32 period_ms`)
  - `tag 156` -> `+0x1c4` (`uint8 alpha_amp`)
- **`Update` (`0x429540`, `recon/m4_readtags/cBlinkLight_Update.json`):**
  - Both sine evaluations use `angle = ((double)(uint32_t)(timer_ms + phase_ms) * 2*pi) / (double)period_ms` (`0x60d228 = 6.283185482...`), **NOT** `pi` or hardcoded `1000.0`.
  - Multiplies per-corner alpha by prototype corner alphas (`proto tags 14..17`, `+0x13b..+0x13e`) `>> 8`.

### 2.4 `cWaterCaustic` (`typeId = 1127`) & `cWater*` (`201`–`203`)
- **`cWaterCaustic::ReadTag` (`0x435d80`, `recon/m4_readtags/cWaterCaustic_ReadTag.json`):**
  - `tag 53` -> `+0x1f0` (`initial_phase_ms`), `tag 54` -> `+0x1ec` (`wave_amp`), `tag 93` -> `+0x1f4` (`scale_x`), `tag 94` -> `+0x1f8` (`scale_y`), `tag 95` -> `+0x1e8` (`period_ms`).
  - `Update` (`0x435d50`) advances `+0x1e4 = (+0x1e4 + 10) % (2 * period_ms)`.
- **`cWaterPlane/Mirror/Border` (`201`–`203`, `0x434ec0`/`0x435360`/`0x435750`/`0x435fe0`/`0x4364e0`/`0x436880`):** Already verified in `port/src/water.cpp` (exact `5×5` / `5×2` mesh, `tag 72` near parallax Y, `2000`/`1000` ms wave denominators, `8.0`/`16.0` amplitudes).

### 2.5 `cParticleSystem` (`0x4315e0`–`0x432cc0`), `0x42ca60`, & `0x429b00`
- No `data/fx/*.ini` files exist in the shipped game; all ~80 particle templates (`DAT_0062b830`..`DAT_0062b97c`) are constructed programmatically in `0x42ca60` via `0x432cc0` using textures under `data/fx/`.
- **Flags (`*template` at `0x43184b`/`0x431864`):** `0x02` = additive blend (`SetDrawMode(1)`), `0x04` = scale, `0x08` = rotation, `0x10` = colorize/alpha modulation, `0x20` = orient along velocity, `0x80` = sinusoidal X drift (`period = +0x70`, `amp = +0x74`).
- **3-stop curves (`0x431710`):** Piecewise linear interpolation at `t <= split_t` (stop 0 → stop 1) and `t > split_t` (stop 1 → stop 2) for `scale`, `rotation`, `R`, `G`, `B`, `A`.
- **Emitter shapes (`0x432890`):** `0`=Point, `1`=Line, `2`=Box, `5`=Disc/Annulus (`FUN_0041fb10`), `6`=Radial (`0x432780`).
- **Continuous emitters:** `cSpike` (`1`/`2`), `cBubbleSource` (`1120`, 3 emitters with `bubble_big`/`bubble_small`, `vel_y = ±0.7` depending on `mirror_y`), `cEffectSource` (`214`, `kind 0`: `DAT_0062b934`/`938` `bomb_dust` glow + rising smoke).
- **Burst dispatcher (`0x429b00`):** `case 1` wood debris (`wood1..3` + `bomb_dust`), `case 2` stone debris (`rocks1..5` + `bomb_dust`/`bomb_spark`), `case 4` bomb/mine explosion (`bomb_dust`/`bomb_cloud`/`bomb_spark`/flash), `case 5` lava volcano land, `case 6` icicle land, `case 7` lava cone land, `case 8` forest cone land, `case 9` acid land, `case 10` bullet land.
- **Trap trails (`0x4499e0`):** `acid` (`DAT_0062b968`), `lava_volcano` (`DAT_0062b93c`), `bullet` (`DAT_0062b96c`).
