# B8c3 Binary & Corpus Evidence — Hazards, Traps & Lose Triggers

**Date:** 2026-12-09  
**Target:** `AlexGordon.exe` (SHA-256 `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b`)  
**Tools:** `rea@7.0.0` + Ghidra `12.2` (`recon/b8c3_evidence_01.json`..`44.json`), `tools/parse_map.py` (`recon/b8c3_map_tags.json`), `data/` `.ini` dump (`recon/b8c3_object_inis.txt`), PE vtable dump (`recon/b8c3_vtables.txt`).

---

## 1. 51-Map Corpus Counts (`recon/b8c3_map_tags.json`)

| `typeId` | Class | Total Instances | Maps | First Seen | Status |
|---|---|---|---|---|---|
| `206` | `cSpike` | 505 | 19 | `map2-1.map` | Active |
| `1110` | `cPressUnit` | 50 | 15 | `map2-3.map` | Active |
| `1111` | `cRollingStone` | 10 | 1 | `map2-6.map` | Active |
| `1112` | `cRollingBarell` | 13 | 8 | `map1-5.map` | Active |
| `1113` | `cTrap` | 276 | 12 | `map2-5.map` | Active |
| `1115` | `cCannon` | 0 | 0 | — | Unused (`0x5f00ec` only xref `0x40e02a` factory) |
| `1123` | `cLaunchStone` | 0 | 0 | — | Unused (`0x5ff714` only xref `0x478087` ctor) |
| `1124` | `cMine` | 10 | 2 | `map1-6.map` | Active |
| `1126` | `cLoseTrigger` | 48 | 3 | `map2-8.map` | Active |

---

## 2. Per-Class Binary Evidence

### 2.1 `cSpike` (`typeId = 206`, vtable `0x5fe07c`, base `cBoundInstance`)
- **ReadTag (`0x448fb0`):** `tag 145` (`0x91`, `uint8`, observed `0, 1, 2`) sets variant byte at `+0x4e8`; delegates all other tags to `0x408410` (bounds/transform).
- **PostLoad (`0x448980`):** Sets flag `0x80` at `+0x6c`. Variants `1` and `2` attach 2 or 3 particle/glow emitters (`DAT_0062b920..30`). No own sprite; map spike visuals are `cInstance` (`200`) sprites.
- **Contact (`0x448db0`):**
  - On `cHero` (`0x3e9 == 1001`): calls hero `Damage(-1.0f)` (`0xbf800000`, 1 heart).
  - Knockback: if variant `== 1`, `vx = 0`; otherwise `vy = -10.0f` (`0xc1200000`) when hero bottom is above spike center Y else `+10.0f` (`0x41200000`), and horizontal knockback away from spike center X.
  - On non-hero units with `flags & 4`: calls `Damage(-1.0f)`.

### 2.2 `cPressUnit` (`typeId = 1110`, vtable `0x5fdfd4`, base `cUnit`)
- **ReadTag (`0x4487f0`):**
  - `tag 104` (`0x68`, `int16`): `dx` (`+0x1ec`)
  - `tag 105` (`0x69`, `int16`): `dy` (`+0x1ee`)
  - `tag 106` (`0x6a`, `uint16`): `time_go` ms (`+0x1e4`)
  - `tag 107` (`0x6b`, `uint16`): `time_back` ms (`+0x1e6`)
  - `tag 108` (`0x6c`, `uint16`): `time_wait_down` ms (`+0x1e8`)
  - `tag 109` (`0x6d`, `uint16`): `time_wait_up` ms (`+0x1ea`)
  - `tag 110` (`0x6e`, `uint16`): `delay` ms (`+0x1f0`)
  - `tag 111` (`0x6f`, `uint8`): `start_phase` (`+0x1f2`, `0..3`)
- **Reset (`0x4483d0`):** Restores `(x0, y0)`, sets `phase = start_phase`, sets `timer = -delay` if `start_phase == 0 || start_phase == 2` else `0`, clears velocity.
- **Update (`0x448450`, `0x448720`):**
  - Increments `timer += 10` per 100Hz tick.
  - Phase `0` (WaitUp): `timer > time_wait_up` → phase `1`, `timer = 0`, sound `"PRESS_START"`.
  - Phase `1` (Go): `timer > time_go` → phase `2`, `timer = 0`, sound `"PRESS_STOP"`; else `t = timer / time_go`, smooth interpolation `FUN_00448720(t)`.
  - Phase `2` (WaitDown): `timer > time_wait_down` → phase `3`, `timer = 0`, loop sound.
  - Phase `3` (Back): `timer > time_back` → phase `0`, `timer = 0`; else `t = (time_back - timer) / time_back`, `FUN_00448720(t)`.
- **Hero interaction:** `cPressUnit` carries/moves its linked child `cFolder` (`tag 51` = `press`, `sosulki`, `stair`, `UNDER_TILES`, `under_decor2`), acting as a moving solid/crushing block.

### 2.3 `cTrap` (`typeId = 1113`, vtable `0x5fe1bc`, base `cUnit`)
- **Variants (`tag 145` = `0x91`, `0..7`):** `0=acid`, `1=forest_cone`, `2=lava_cone`, `3=lava_volcano`, `4=icecle`, `5=snow_volcano`, `6=kaktus`, `7=bullet` (sounds in `data/objects/trap/trap.ini`: `shake`, `fall`, optional `charge`, `land`, optional `start`).
- **ReadTag (`0x449f40`):** Reads `tags 112..135` (`0x70..0x87`) and `145` (`0x91`): watch radius (`+0x290`, `+0x292`), shake offset (`+0x294`, `+0x296`), `respawn_ms` (`+0x29c`), `charge_ms` (`+0x2a0`), `shake_ms` (`+0x2a4`), `period_ms` (`+0x2a8`), projectile velocity/randomness (`+0x2ac..0x2b6`), scale (`+0x2b8`), `start_delay` (`+0x2c0`), flags (`+0x298..0x29b`).
- **Update (`0x449680`, `0x449310`, `0x449570`, `0x4499e0`):**
  - State `0` (Initial delay) / `1` (Respawn wait): waits until `timer > delay/respawn_ms`, spawns/arms projectile (`0x449310`), transitions to `3` (Ready) or `2` (Charge).
  - State `2` (Charge): waits `charge_ms`, then transitions to `3` (Ready).
  - State `3` (Ready): `0x449570` triggers when `(period_ms > 0 && timer > period_ms)` OR `(|hero_cx - cx| < watch_dx && |hero_cy - cy| < watch_dy)`. Transitions to `4` (Shake) if `shake_ms > 0` (playing `shake` sound), else fires immediately (`0x4499e0`).
  - State `4` (Shake): shakes for `shake_ms`, then fires (`0x4499e0`) with `fall`/`start` sound.
  - State `5` (Fired/Falling): spawned projectile moves with configured `(vx, vy)` and gravity, damages hero on contact (`-1.0f`), plays `land` sound on terrain hit, and respawns if `respawn_ms > 0`.

### 2.4 `cRollingBarell` (`typeId = 1112`, vtable `0x5ff664`) & `cRollingStone` (`typeId = 1111`, vtable `0x5ff7c4`)
- **Base `cRollingItem` (`0x475a30`, `0x475bb0`):**
  - `tag 145` (`0x91`): variant (`cRollingBarell` `0, 2, 3, 4`; `cRollingStone` `5`).
  - `cRollingStone` (`0x477f10`) also reads `tags 53, 112, 113, 114` (watch radius / delay).
  - `0x475bb0` (`Update`): when dormant (`active == 0`), damps velocity by `0.98` and checks trigger (`0x476030`); when active (`active != 0`), accelerates over `ramp_ms`, rotates sprite proportional to `vx`, applies gravity `vy += 0.3f`, and stops/destroys after resting (`speed < 0.001f` for `200ms`).
  - `cRollingBarell::Contact` (`0x477c80`): damages target (`-1.0f`) when active (`+0x230 != 0`) and destroys with `"BAREL_DESTROY"` (`0x477c30`).
  - `cRollingStone::Contact` (`0x477cd0`): on `cHero` (`0x3e9`) when active, calls `Damage(-1.0f)` and destroys with `"STONE_DESTROY"` (`0x477d80`).
  - `cHero::Contact` (`0x41d3c0`): `sVar1 == 0x458` (`1112` `cRollingBarell`) can also be kicked by the hero (`"HERO_KICK"`).

### 2.5 `cMine` (`typeId = 1124`, vtable `0x5fdf04`, base `cActionUnit`)
- **Assets:** `data/objects/mine/mine.ini` (`data\objects\mine\mine.tga`, `80×80` bounds `[-40, -40, 80, 80]`).
- **ReadTag (`0x447e80`):** `tag 53` (`start_time`), `tag 54` (`dx`), `tag 55` (`dy`), `tag 158`, `tag 159` (`period` ms).
- **Update (`0x447c50`):** `timer += 10`, oscillates along `(dx, dy)` with `period` ms (`0x448070`).
- **Contact (`0x447cb0`) & Blast (`0x447d20`):** Triggers on `cHero` (`0x3e9`), `cFishWarrior` (`0x45f`), or `cBombBird` (`0x462`). Plays `"MINE_EXPLOSION"`, damages all nearby hero/fish/bombbird within `dist^2 < 22500.0` (`150 px` radius) by `-1.0f`, and disables the mine (`enabled = false`).
- **Reset (`0x447c20`):** Restores `(x0, y0)` and `timer = start_time` (resets on death retry).

### 2.6 `cLoseTrigger` (`typeId = 1126`, vtable `0x5f0234`, base `cBoundInstance`)
- **PostLoad (`0x428eb0`):** Sets flag `0x80` at `+0x6c`. No own sprite; bounds come from geometry tags `39..45`.
- **Contact (`cHero::Contact` `0x41d3c0`):** On `sVar1 == 0x466` (`1126`):
  - If hero is not already dying (`+0xee8 == 0`), sets hero death state `4`.
  - If normal mode (`!collection_goal_mode`), deducts 1 life (triggering death/checkpoint retry or GameOver if lives == 0).
  - If bonus mode (`collection_goal_mode`), ends the bonus level.

### 2.7 Unused Types (`cCannon` `1115`, `cLaunchStone` `1123`)
- `cCannon` (`0x5f00ec`): `rea xrefs` (`b8c3_evidence_32.json`) shows only `0x40e02a` (the `FUN_0040d460` factory). Zero map instances, zero runtime spawners.
- `cLaunchStone` (`0x5ff714`): `rea xrefs` (`b8c3_evidence_33.json`) shows only `0x478087` (its own constructor). Zero map instances, zero runtime spawners.

---

## 3. Portable Policies & Deferred Items

- **Particle & glow emitters** (`cSpike` variants `1`/`2` emitters, `cTrap` volcano/acid/bullet trails, `cMine` explosion particles, `cRollingBarell`/`cRollingStone` debris) are deferred to `B8d`/`B8e`, matching `B8c2` policy.
- **Exact `cPressUnit` solid/crush integration:** Modeled as a moving solid/crusher platform using `LevelSession` platform/damage hooks without altering `HeroSimulation` baseline physics on `map1-1`.
- **Save persistence:** `cSpike`, `cPressUnit`, `cTrap`, `cMine`, `cRollingBarell`, `cRollingStone`, and `cLoseTrigger` all reset on death retry (`Reset` vtable slot), so no new `PortableSave` ledger is required.
