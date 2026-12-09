# B8c3 Results — Hazards, Traps & Lose Triggers

**Date:** 2026-12-09  
**Branch:** `path-b8`  
**Profile:** `work`  
**Evidence:** [`recon/b8c3_evidence.md`](recon/b8c3_evidence.md) (`recon/b8c3_evidence_01.json`..`44.json`, `recon/b8c3_map_tags.json`, `recon/b8c3_object_inis.txt`, `recon/b8c3_vtables.txt`)

---

## Implemented Scope

1. **Scene registration ([port/src/scene.cpp](file:///home/user/re/alexgordon/port/src/scene.cpp)):**
   - Registered `206` (`cSpike`), `1110` (`cPressUnit`), `1111` (`cRollingStone`), `1112` (`cRollingBarell`), `1113` (`cTrap`), `1124` (`cMine`), and `1126` (`cLoseTrigger`).
   - Verified `1115` (`cCannon`) and `1123` (`cLaunchStone`) have `0` map instances and no runtime spawners (`0x5f00ec` only xref `0x40e02a`; `0x5ff714` only xref `0x478087`).
2. **`hazards_core` ([port/include/alexgordon/hazards.hpp](file:///home/user/re/alexgordon/port/include/alexgordon/hazards.hpp), [port/src/hazards.cpp](file:///home/user/re/alexgordon/port/src/hazards.cpp)):**
   - **`HazardDefinitions`:** Loads `data/objects/trap/trap.ini` (`8` variants: `acid`, `forest_cone`, `lava_cone`, `lava_volcano`, `icecle`, `snow_volcano`, `kaktus`, `bullet`) and `data/objects/mine/mine.ini`.
   - **`cSpike` (`206`, `505` instances):** Bounds contact (`-1.0f` damage), variant `1` vertical-only knockback vs. variants `0`/`2` horizontal+vertical knockback (`0x448db0`).
   - **`cPressUnit` (`1110`, `50` instances):** 4-phase WaitUp/Go/WaitDown/Back state machine (`tags 104..111`, `PRESS_START`/`PRESS_STOP`/`PRESS_BACK`, `0x448450`/`0x448720`), solid landing carry, and downward crush damage.
   - **`cTrap` (`1113`, `276` instances):** 8 variants (`tags 112..135`, `145`), period/watch-box trigger (`0x449570`), shake/fire/projectile gravity/terrain hit/respawn (`0x449680`), and variant-specific sound cues.
   - **`cLoseTrigger` (`1126`, `48` instances):** Bounds overlap triggers hero death (`-1` life in normal mode) or immediate bonus-level completion in `collection_goal_mode` (`0x41d3c0`).
   - **`cRollingBarell` (`1112`, `13` instances) & `cRollingStone` (`1111`, `10` instances):** Watch-box trigger (`STONE_MOVE`), hero barrel kick (`HERO_KICK`), gravity/rotation (`0x475bb0`), and hero damage/destroy (`BAREL_DESTROY`/`STONE_DESTROY`).
   - **`cMine` (`1124`, `10` instances):** Sine oscillation (`tags 53..55, 159`, `0x447c50`), contact detonation (`MINE_EXPLOSION`, `-1.0f` damage + radial knockback, `0x447cb0`/`0x447d20`), and death-retry reset (`0x447c20`).
3. **`LevelSession` & `GameplayAudio` ([level_session.hpp](file:///home/user/re/alexgordon/port/include/alexgordon/level_session.hpp), [level_session.cpp](file:///home/user/re/alexgordon/port/src/level_session.cpp), [gameplay_audio.hpp](file:///home/user/re/alexgordon/port/include/alexgordon/gameplay_audio.hpp), [gameplay_audio.cpp](file:///home/user/re/alexgordon/port/src/gameplay_audio.cpp)):**
   - Decodes, ticks, contacts, resets on death retry, emits rotated/unrotated quads, and forwards `hazard_sounds` to `GameplayAudio`.

---

## Verification

- **Build (`python3 tools/dev.py build`, `recon/b8c3_build.log`):** PASS, `0` warnings (`-Wall -Wextra -Wpedantic`).
- **Focused `hazards_tests` ([port/tests/hazards.cpp](file:///home/user/re/alexgordon/port/tests/hazards.cpp)):** `61` checks PASS (`hazards_unit` + `hazards_corpus`: exact 51-map counts `206:505`, `1110:50`, `1111:10`, `1112:13`, `1113:276`, `1124:10`, `1126:48`; 5-rate determinism on `map1-5`, `map1-6`, `map2-1`, `map2-3`, `map2-5`, `map2-6`, `map2-8`; `GameplayAudio`; `PortableSave`).
- **Full CTest (`python3 tools/dev.py test`, `recon/b8c3_tests.log`):** `72/72` PASS (`100% tests passed, 0 tests failed out of 72` in `997.15 sec`), including `hazards_unit`, `hazards_corpus`, and `hero_trace_rates`.

---

## Provisional / Deferred Items

- Particle/glow emitters (`cSpike` variants `1`/`2`, `cTrap` trails, `cMine` explosion particles, barrel/stone debris) are deferred to `B8d`/`B8e`.
- Next queued subphase: **B8d** (water rendering/caustics/reflections, `cSkewTile`, `cBlinkLight`, `cWaterfall`, `cBubbleSource`/`cBubble`, `cEffectSource`, and `Image` fork primitives).
