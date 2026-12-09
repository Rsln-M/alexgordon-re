# B8c1 Interactive Platforms, Jumpads, Boxes & Stairs Results — 2026-12-09

## 1. Scope & Binary Evidence

- **Binary evidence:** [b8c1_evidence.md](b8c1_evidence.md) (`recon/b8c1_evidence_01.json`..`41.json`) and [b8c1_map_tags.json](b8c1_map_tags.json) (all 51 shipped `.map` files).
- **Profile:** `work` (`path-b8` branch).

## 2. Implemented Changes

1. **Scene decoding (`port/src/scene.cpp`):**
   - Registered all 7 B8c1 `typeId`s in `known_object()`: `208` (`cDestroySurface`), `209` (`cJumpadBack`), `1101` (`cElevator`), `1102` (`cJumpad`), `1109` (`cStair`), `1116` (`cBox`), `1117` (`cFallSurface`).
2. **Platforms module (`port/include/alexgordon/platforms.hpp`, `port/src/platforms.cpp`):**
   - **`cJumpad` (`1102`, `0x472fb0`/`0x470a20`/`0x470c30`/`0x470ff0`/`0x4710b0`/`0x470940`):** `JumpadDefinitions` loads all 15 variant slots (`0..14`) from `data/objects/jumpad/*.ini` (falling back to `explode.ini` for the 3 omitted `forest_explode.ini`, `ice_explode.ini`, `desert_explode.ini` files), decodes tags `67/68/102/103/69/136/70`, and handles 2D rotated launch, animation state, cooldown, and reset.
   - **`cJumpadBack` (`209`, `0x473450`):** Decodes decorative background sprite geometry, rotation, and layer.
   - **`cElevator` (`1101`, `0x45e330`/`0x45d6e0`/`0x45da70`/`0x45e310`/`0x45d8e0`/`0x45d650`):** Decodes tags `53..66` and implements the 4-phase state machine (`0` WaitForHero, `1` Moving with easing `pow(t, easing/100)`, `2` PauseAtStart, `3` PauseAtEnd), sag under hero, dynamic bounds/alpha solidity, mirror flip, and `ELEVATOR_START`/`ELEVATOR_FINISH`/`PLATE_START`/`PLATE_FINISH` cues.
   - **`cFallSurface` (`1117`, `0x4562c0`/`0x453230`/`0x4532d0`/`0x456370`/`0x456340`):** Decodes tags `126/127/137` and implements Idle -> Shaking (`SHAKE_PLATE`) -> Falling (`FALL_PLATE`, `+0.3f/tick`) -> Gone -> 5000ms Respawn.
   - **`cDestroySurface` (`208`, `0x450250`/`0x4501c0`/`0x4502b0`/`0x450360`):** Groups tiles by parent `cFolder`, tracks `hp=3` and 9-frame `data/objects/crack/crack.tga` overlay, and disables folder tiles at `hp <= 0 && crack_timer >= 500` (`BREAK_SURFACE`/`DESTROY_SURFACE`).
   - **`cBox` (`1116`, `0x456530`/`0x456420`):** Decodes `tag 145`; on hero overlap breaks box, bounces hero (`1.7f`), spawns `SessionDrop` pickups, and emits `"BOX"`.
   - **`cStair` (`1109`, `0x474ed0`/`0x4753d0`/`0x475320`/`0x4757c0`/`0x475520`/`0x474e90`):** Groups nodes by parent `cFolder`, computes slope/rope flags (`tag 100`/`101`), and runs pendulum damping.
3. **Hero & session integration (`hero.hpp/.cpp`, `hero_level.hpp`, `level_session.hpp/.cpp`, `gameplay_audio.hpp/.cpp`, `CMakeLists.txt`):**
   - Added `HeroSimulation::launch()`, `apply_platform_carry()`, `set_climbing()` (`stair`/`v_rope` clips from `cat.ini`), and `LevelSession` per-tick update, contact/landing resolution, death-restart reset, quad emission, and `GameplayAudio::advance` forwarding of `platform_sounds`.
4. **Tests (`port/tests/platforms.cpp`):**
   - `platforms_unit` & `platforms_corpus` (`85` checks PASS), verifying exact corpus counts (`208: 103`, `209: 21`, `1101: 194`, `1102: 328`, `1109: 6999`, `1116: 722`, `1117: 183`) and 5-rate determinism across `map1-2`, `map1-3`, `map1-4`, `map1-5`, `map4-7`, and `map5-4`.

## 3. Verification

- **Build (`python3 tools/dev.py build`):** PASS, 0 warnings ([b8c1_build.log](b8c1_build.log)).
- **Focused test (`./port/build-work/platforms_tests`):** PASS (`85 checks passed`).
- **Full CTest (`python3 tools/dev.py test`):** `68/68` PASS in `712.67s` ([b8c1_tests.log](b8c1_tests.log)), including `platforms_unit`, `platforms_corpus`, `level_catalog_corpus`, `hero_trace_rates`, `checkpoint_corpus`, and `session_corpus`.

## 4. Provisional Policies & Deferred Items

- **Missing jumpad explode INIs:** Shipped `data/objects/jumpad/` omits `forest_explode.ini`, `ice_explode.ini`, and `desert_explode.ini`; `JumpadDefinitions` falls back to `explode.ini`.
- **Climbing & dynamic landing:** `set_climbing` uses a fixed `2.0f`/`2.5f` velocity and `LevelSession` uses a `[py0 - 2.0f, py0 + 18.0f]` top-landing band rather than full `cHero` (`0x4126b0`) spline/rope-swing physics; `cBox` drop spawning reuses `turtle_drops` (`0x45d350`).
- **Remaining B8 queue:** `B8c2` (non-turtle `cWarrior` variants, `cFishWarrior`, `cBombBird`, `cDynamicCoin`, `cBullet`), `B8c3` (hazards/traps/lose triggers), `B8d`–`B8g`.
