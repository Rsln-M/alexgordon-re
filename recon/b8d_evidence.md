# B8d1 Binary & Corpus Evidence — 2026-12-09

## 1. Sources & Tools

- **Corpus scan:** `recon/b8d_map_tags.json` across all 51 `.map` files in `/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS/data/maps/`.
- **Effect assets:** `recon/b8d_effect_inis.txt` (`data/fx/`, `trap.ini`, `mine.ini`, `explode.ini`).
- **Vtable dump:** `recon/b8d_vtables.txt` from `AlexGordon.exe` (SHA-256 `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b`).
- **Decompilation (`rea@7.0.0` + Ghidra `12.2`):**
  - `recon/b8d_decompile_img/functions/` (`0x4d2000..0x4d2400`, 16 functions, `ev_3ead4c07e82f99f119559b4bb4e8f8cd74c96684ce06b72a4b61113c9942ccbb`)
  - `recon/b8d_decompile_part/functions/` (`0x498000..0x49b500`, 15 functions, `ev_b96a0c6bee673cfaabf4021224307aef3b4c26f2d25e8ab4c4d30ce9e95b980c`)
  - `recon/b8d_decompile_obj/functions/` (`0x428000..0x458000`, 367 functions, `ev_14f6e3ef0d5296ab66f3106700670226f4f15f60f3b7e418705e046704dd0918`)

---

## 2. 51-Map Instance Counts

| `typeId` | Class | Instances | Maps | Notes |
|---|---|---|---|---|
| `201` | `cWaterPlane` | `12` | `12` | Already in `water.cpp` |
| `202` | `cWaterMirror` | `31` | `7` | Already in `water.cpp` |
| `203` | `cWaterBorder` | `19` | `19` | Already in `water.cpp` |
| `204` | `cSkewTile` | `3846` | `30` | Whitelisted in `scene.cpp`; needs `effects_core` |
| `205` | `cWaterfall` | `44` | `3` | `map.map`, `map5-9.map`, `map5-10.map` |
| `210` | `cBlinkLight` | `505` | `14` | Pulsing colored/alpha lights |
| `214` | `cEffectSource` | `1` | `1` | `map.map` (`tag 145 = 0`) |
| `1120` | `cBubbleSource` | `44` | `3` | Particle bubble emitters |
| `1127` | `cWaterCaustic` | `20` | `10` | Whitelisted in `scene.cpp`; needs `effects_core` |

---

## 3. `Image` Fork Virtuals (`0x4d2130`, `0x4d21a0`, `0x4d2220`, `0x4d2270`)

All 4 extra virtuals on `DDImage` (`recon/b8d_decompile_img/functions/0x4d2130.c`..`0x4d2270.c`) wrap `D3DInterface` quad/triangle/mesh draw helpers (`0x4b3c60`, `0x4b3ce0`, `0x4b42c0`, `0x4b4dd0`). None require FBOs or multi-pass render-to-texture; `QuadRenderer`'s existing 4-corner `DrawQuad` with per-vertex RGBA `color`, `repeat`, and `additive` blending is sufficient.

---

## 4. Per-Class Binary Evidence

### 4.1 `cSkewTile` (`typeId 204`, vtable `0x5fd3ec`)
- **ReadTag (`0x434bb0`):**
  - `tag 79` (`0x4f`, uint8): `corner_index` (`0` or `2` in corpus)
  - `tag 80` (`0x50`, int16): `period_x_ms` (e.g., `0..8000`)
  - `tag 81` (`0x51`, int16): `period_y_ms` (e.g., `0..5000`)
  - `tag 82` (`0x52`, float): `amp_x` (`+0x1d0`)
  - `tag 83` (`0x53`, float): `amp_y` (`+0x1d4`)
  - `tag 84` (`0x54`, float): `max_x` (`+0x1d8`)
  - `tag 85` (`0x55`, float): `max_y` (`+0x1dc`)
  - `tag 86` (`0x56`, float): `hero_vel_scale` (`+0x1e0`)
  - `tag 87` (`0x57`, float): `hero_repel` (`+0x1e4`)
  - `tag 88` (`0x58`, float): `spring_stiffness` (`+0x1f0`)
  - `tag 89` (`0x59`, float): `force_scale` (`+0x1f4`)
  - `tag 90` (`0x5a`, float): `damping` (`+0x1f8`)
- **Init (`0x432df0`):** Seeds initial timer `+0x1fc` in `[0, period_x + period_y)` using visual RNG (`0x343fd * s + 0x269ec3`).
- **Update (`0x432e40`):** Increments `+0x1fc` by `10` ms. When `max_x != 0 || max_y != 0`, tests AABB overlap against `cHero` (`iVar2`), applies directional force `hero_vel_scale * hero_v ± hero_repel`, integrates damped spring `(vel, pos)`, and clamps to `[-max_x, max_x]`, `[-max_y, max_y]`. Purely visual on the tile (does not modify `cHero`).
- **Draw (`0x433170`):** Adds sinusoidal sway `sin(t * pi / period) * amp` to spring `(pos_x, pos_y)`, offsets the corner pair selected by `corner_index` (accounting for prototype mirror flags `0x80`/`0x100`), and emits textured quad(s) (or tiled/repeated quads when `flags & 0x200`).

### 4.2 `cWaterfall` (`typeId 205`, vtable `0x5efefc`)
- **ReadTag (`0x437cc0`):**
  - `tag 92` (`0x5c`, float): `scroll_speed` (`+0x1c4`, converted in `0x437da0` via `* pi / 180.0` — angle/direction or speed!)
  - `tag 93` (`0x5d`, float): `tile_scale_x` (`+0x1c8`)
  - `tag 94` (`0x5e`, float): `tile_scale_y` (`+0x1cc`)
  - `tag 95` (`0x5f`, uint16): `period_ms` (`+0x1d0`; negative signed int16 in `map.map` is cast to uint16)
  - `tag 96` (`0x60`, uint8): `mode/flag` (`64`, `-56` in corpus)
- **Update (`0x4377a0`):** Increments timer `+0x1c0` by `10` ms.
- **Draw (`0x4377b0`):** Computes UV repeat `(tile_scale_x * w / tex_w, tile_scale_y * h / tex_h)` plus scrolling UV offset `(cos/sin(angle) * t / period_ms)` and draws with `repeat = true`.

### 4.3 `cBlinkLight` (`typeId 210`, vtable `0x5fd1ac`)
- **ReadTag (`0x4298a0`):**
  - `tag 53` (`0x35`, int32): `phase_ms` (`+0x1c8`)
  - `tag 147..153` (`0x93..0x99`, int32/uint32): color/alpha delta amplitudes (`+0x1cc..+0x1e4`, all `0` in corpus!)
  - `tag 155` (`0x9b`, int32): `period_ms` (`+0x1e8`, e.g., `200..6000`)
  - `tag 156` (`0x9c`, uint8): `alpha_amp` (`+0x1c4`, e.g., `-2`, `-128`, `64` as uint8 `254`, `128`, `64`)
- **Update (`0x429540`):** Increments timer `+0x1c8` by `10` ms. Computes `osc = sin(...) * 0.5 + 0.5`, modulates base instance RGBA + secondary RGB by `1 - round(alpha_amp * osc) / 255.0` (clamped `0..255`), and scales alpha by prototype corner alpha.

### 4.4 `cWaterCaustic` (`typeId 1127`, vtable `0x5fd684`)
- **ReadTag (`0x435d80`):**
  - `tag 53` (`0x35`, int32): `phase_ms` (`+0x1e4`)
  - `tag 54` (`0x36`, uint16): `wave_amp` (`+0x1ec`, `100` or `150` in corpus)
  - `tag 93` (`0x5d`, float): `scale_x` (`+500`, `0.5` or `0.7` in corpus)
  - `tag 94` (`0x5e`, float): `scale_y` (`+0x1f8`, `0.5` or `0.7` in corpus)
  - `tag 95` (`0x5f`, int32): `period_ms` (`+0x1e8`, `10000` or `15000` in corpus)
- **Update (`0x435d50`):** Advances timer `+0x1e4` by `10` ms modulo `2 * period_ms`.
- **Draw (`0x435a20`):** Computes oscillating UV offsets `((cos/sin + 1) * wave_amp + (1 - parallax) * cam) / tex_size` and UV span `(w / tex_w * scale_x, h / tex_h * scale_y)`, and draws with `repeat = true` and instance alpha/tint.

### 4.5 `cEffectSource` (`typeId 214`, vtable `0x5fd25c`), `cBubbleSource` (`typeId 1120`, vtable `0x5f0044`), `cBubble` (`0x5fe974`), and `cParticleSystem` (`0x4315e0`–`0x432650`)
- **`cParticleSystem` (`0x4315e0` init, `0x4316c0` reset, `0x431f50` tick, `0x431710` draw, `0x4320c0` alloc_emitter):**
  - Manages a fixed pool of emitters (`0x108` B) and particles (`0x38` B) with intrusive linked list of active particles.
  - Each emitter (`0x432100` init, `0x432280` update) spawns particles at `rate` per second after `delay`, with randomized lifetime, velocity, scale/color interpolation (`t <= split` then `t > split`), optional gravity/drag/sinusoidal drift, and `additive` blend flag (`*puVar4 & 0x10`).
- **`cBubbleSource` (`0x456570` init, `0x456970` update):**
  - Allocates 3 emitters (`0x432100`) using `bubble_small.gif` (`DAT_0062b8a4`) and `bubble_big.gif` (`DAT_0062b8a8`) with rate `20.0` (`0x41a00000`), life `700`/`500` ms, and calls `0x432280` 3× per tick. Purely visual!
- **`cEffectSource` (`0x42aac0` init, `0x42ac80` update):**
  - `tag 145` (`0x91`, uint8): `effect_kind` (`0` in `map.map`). When `0`, allocates 2 emitters (`rate 50.0`, `life 500`, `DAT_0062b934`; and `rate 20.0`, `life 1000`, `DAT_0062b938`) and ticks both. Purely visual!
- **`cBubble` (`0x456a60`..`0x456f60`, `0x439ba0`):**
  - Has `0` instances in all 51 `.map` files and no spawner in `cBubbleSource`; `0x456f10` pops when hit by `cFishWarrior` (`1119`) or `cBombBird` (`1122`), and `0x439ba0` adds velocity to position. (Unused in shipped maps; we can still include a clean `BubbleActor` helper or note it as unused.)
