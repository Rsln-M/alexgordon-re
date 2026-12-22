# RESUME.md

## Immediate Next Work — Live Playtest Re-Verification & M6/M7 Decision (2026-12-15)

All 3 live PC playtest bug families from `recon/b8g_playtest_bugs.md` have been fixed against binary evidence (`0x44e8b0`/`0x44a7a0`/`0x43e3b0`, `0x470a20`/`0x41bed0`, `0x450250`/`0x4502b0`/`0x450360`/`0x40ba50`/`0x41ef80`) and verified (`python3 tools/dev.py build` `0` warnings, `13/13` focused CTests PASS in `recon/b8g_playtest_tests.log`):
1. **Enemies (`cWarrior` / `cBullet`):** Fixed `warrior_enter_run` non-forcing clip select (`force = false`, fixing Panda/Dog/Hiena run-animation freeze on frame 0), removed bogus `friction = 0.5f` from `cWarrior`/`cBullet` `world.solve(...)` (restoring Panda chase & Archer patrol speeds + `0x72` mask), and aligned arrow/stone bounds to `0x43e3b0` (`64×11` for `arrow.tga`). Verified `map3-5.map` Archers spawn and fly live arrows.
2. **Launch platforms (`cJumpad` `1102`):** Added `jumpad_hero_can_trigger(...)` feet-on-upper-surface landing gate (`vy >= 0`, upper band) for non-sphere jumpads while keeping hemisphere checks for sphere jumpads.
3. **Fragile ground (`cDestroySurface` `208`):** Fixed vertical 9-frame UV slicing for `crack.tga` (`64×432`, gated on `proto_flags & 0x40`), added `CollisionWorld::disable_segments_in_bounds(...)` / `reset_segment_flags()` so broken fragile ground disables its `.wrf` floor segments on break and restores them on reset, and gated cracking on `impact_vy > 4.0f` (`0x41ef80`).

**Next:** User live PC re-test on `map3-5` (`python3 tools/dev.py run`), then proceed to **M6** (optional DTM-driven UI) or **M7** (Android APK `versionCode 9` + touch tuning) upon user go-ahead.

## Current B8g automated handoff — 2026-12-10

**B8g** automated verification (51-map corpus & multi-rate regression, B8g2/B8g3/B8g4 runtime/rendering/rope/water/enemy fixes, offline Android APK `versionCode 8 / 0.1-b8g4`, and desktop/phone acceptance checklists) is **PASS** on `work` profile (`path-b8`); **B8g** and **B8** remain `IN PROGRESS` pending user desktop visual/audible sign-off and Android phone acceptance (`recon/b8g_device_acceptance.md`).

Read `recon/b8g_results.md`, `recon/b8g_device_acceptance.md`, and `NOTES.md §11.60`:
- `port/tests/b8g_corpus_regression.cpp` (`b8g_regression_unit` + `b8g_regression_corpus`) verifies `Settings` v1/v2, `PortableSave` v1/v2/v3, `0` unsupported `typeId`s across all 51 maps (`map.map` + 50 levels), spatial audio/loops, RU/EN HUD (`0` missing glyphs), `30/60/120 Hz` determinism across Worlds 1–5 + bonus/wave modes, `modulate2x` water caustics, spatially sorted oriented rope ribbons + pendulum bend/relax, stationary rope clinging, and `map1-3` live `cFishWarrior` movement/bobbing.
- `port/platform/android/app/build.gradle` (`versionCode 8 / 0.1-b8g4`, `-DCMAKE_CXX_FLAGS_DEBUG=-O2 -g`), `platforms.hpp/.cpp` (`cFolder` `tag 48` spatial sorting, `GetCenter()`, dynamic pendulum/sag updates), `enemies.cpp` (`distance==0 && bob_amp!=0` bobbing), `hero.hpp/.cpp` + `hero_level.hpp/.cpp` (`drive_climb`, `add_velocity`, `climb_moving`), and `level_session.hpp/.cpp` (removed bogus `ready_enemies` `EntrancePhase::Open` gate, `0x41e010`/`0x41dc70`/`0x412fd0` edge-triggered rope pendulum inertia + post-collision wall blocking + horizontal/diagonal traversal + swing-jump momentum, `0x474f80` `GetCenter()` ribbon rendering).
- **Verification:** `python3 tools/dev.py build` PASS with `0` warnings; B8g5 rope inertia/wall-blocking CTests PASS (`b8g_regression_unit`, `b8g_regression_corpus`, `platforms_unit`, `platforms_corpus`, `session_corpus`, `hero_unit`, `hero_animation_unit`); prior `python3 tools/dev.py smoke` PASS (`304` checks, `recon/b8g4_smoke.log`), full `78/78` CTest PASS (`recon/b8g_tests.log`), `python3 tools/test_b7c_import.py` **15/15** PASS, and offline APK `versionCode 8 / 0.1-b8g4` check/signature PASS (APK rebuild pending B8g5 desktop sign-off).
- **M1 Visible Hazards (`2026-12-14`):** Fixed invisible `cSpike` (`206`, `0x406380` `cInstance::Draw`) and waiting/charging/shaking `cTrap` (`1113`, `0x449220`/`0x449310`/`0x449680`), and fixed scrambled `cTrap::ReadTag` (`0x449f40`, `recon/m1_trap_readtag.json`) tag-to-field mappings (`watch_dx`/`dy` `128/129`, `shake_dx`/`dy` `126/127`, `proj_gx`/`gy` `112/113`, timers `119..123`). Desktop build (`0` warnings) + `4/4` focused CTests PASS (`b8g_regression_unit`, `hazards_unit`, `hazards_corpus` with `map3-5.map` visibility + 5-rate determinism, `session_corpus`). See `recon/b8g_parity_roadmap.md` for the full PC-first → Android-last **M1–M7** zero-guessing decompilation roadmap (**M2** All Enemies & Projectiles is next).
- **M2 Full Enemy AI (`2026-12-14`):** Batch-decompiled all `128` enemy functions (`recon/m2_decompile_warrior/` `51`, `recon/m2_decompile_fish_bird/` `77`) and rewrote `cWarrior` (all 17 states `0x44f080` + 18 clips `0x44f920` + `0x44b170` lunge + `0x44ad30` melee hit + `throw_rapid` bursts + `0x440bf0` sleep/spiky contact), `cFishWarrior` (`0x4438d0` boost/jump/kamikaze `terrain_expl`/`damage_on_jump`), and `cBombBird` (`0x43bab0`–`0x43da30`) in `enemies.hpp/.cpp` + `level_session.cpp`. Desktop build (`0` warnings) + `4/4` focused CTests PASS (`b8g_regression_unit`, `enemies_unit`, `enemies_corpus`, `session_corpus`).
- **M3 Hero Ropes & Interactive Platforms (`2026-12-14`):** Disassembled all 5 platform `ReadProperty` switch tables (`recon/m3_readtags/`) and decompiled `cHero` rope helpers (`0x41da50`/`0x41ebb0`/`0x41ed40`), `cBox` (`0x456420`/`0x45d210`), `cJumpad` (`0x471060`), and `cFallSurface` (`0x453260`) (`recon/m3_decompile/`, `recon/m3_evidence.md`). Fixed `cElevator` swapped `tag 65` (`spline_mode`) / `tag 66` (`flip_x_on_dir`) and `wait_for_hero` mutation across resets; implemented `cStair` per-node held-flag (`+0x1f2`) relaxation (`0x475520`/`0x4757c0`) + exact `0x41ebb0`/`0x41ed40` rope pinning + `0x41da50` Up-edge horizontal-rope jump-off; implemented `cJumpad` sphere launch (`0x470c30`), `[offset]`/`[deform]` vertex deltas (`0x4710b0`), `destroy` lifecycle, sibling `cJumpadBack` (`209`) propagation, and rotated/deformed quads (`0x471640`/`0x473450`); implemented `cBox` `0x456420` `200 ms` bounce + `5..9` drop spawner + non-hero projectile/rolling-hazard triggers. Desktop build (`0` warnings) + `7/7` focused CTests PASS (`b8g_regression_unit`, `platforms_unit`, `hero_animation_unit`, `hero_unit`, `b8g_regression_corpus`, `platforms_corpus`, `session_corpus`).
- **M4 Remaining Hazards + Environments, Water & Particles (`2026-12-14`):** Disassembled `ReadTag` jump tables & helpers (`recon/m4_readtags/`, `recon/m4_decompile_rolling/`, `recon/m4_evidence.md`) and extracted exact binary `ParticleTemplate` definitions (`0x42ca60`/`0x432cc0`, confirming no `data/fx/*.ini` exists in shipped assets) + burst dispatcher (`0x429b00`). Fixed `cPressUnit` easing to exact `1 - cos(t * pi/2)` (`0x448720`); fixed `cMine` oscillation to separate `tag 158`/`159` `cos`/`sin` with `pi` factor (`0x448070`) + enemy triggers & 150 px blast (`0x447cb0`/`0x447d20`); fixed `cRollingStone` timer launch (`0x477e80`/`0x477f10` `tags 112/113/114`) and `cRollingBarell` 300 ms kick ramp (`0x475f10`) + enemy-only active contact (`0x477c80`); added optional GLES2 `mask_image` support in `QuadRenderer` for `cWaterfall` dual-texture silhouette masking (`0x4377b0`/`0x402ac0`, `proto tag 13`); fixed `cBlinkLight` `2*pi / period_ms` + `proto tags 14..17` corner alphas (`0x429540`); replaced hardcoded particle approximations with 3-stop `ParticleTemplate` curves, emitter shapes (`0x432890`), sinusoidal X drift (`0x431f50`), `cSpike` variants `1`/`2` fire/lava emitters (`0x448980`), `cBubbleSource` `mirror_y` flip (`0x456570`), `cEffectSource` (`0x42aac0`), and `0x429b00` bursts. Desktop build (`0` warnings) + `11/11` M4 CTests PASS (`hazards_unit`/`corpus`, `effects_unit`/`corpus`, `water_unit`/`corpus`, `graphics_recovery`, `b8g_regression_unit`/`corpus`, `session_corpus`, `hero_trace_rates`).
- **M5 Audio & Campaign/Level Rules Parity (`2026-12-15`):** Batch-decompiled `cHero`, `cCheckpoint`, `cStaticCoin`, `cDynamicCoin`, `cEntrance`, `cEntranceFlag`, `cTutorial`, `cGame`, `cSecretTrigger`, `CMapMenu`, and `CShopMenu` (`recon/m5_decompile_*/`, `recon/m5_evidence.md`). Implemented enemy `[snd_step]`/`[snd_run]` footsteps (`0x44f920`/`0x44b170`/`0x44b360`/`0x44b460`, including `turtle.ini`), hero `HERO_CLIME` (`0x4141c0`), vertical rope wall-impact `HERO_LAND` (`0x414540`), `cBubbleSource` air recharge `+100/tick` + `HERO_AIR_CHARGE` loop (`0x41d3c0`/`0x413900`), and `2000 ms` music fades (`0x47ee30`–`0x47f2b0`). Fixed 10× wave-coin lifetime bug to exact `header[4] * 100` ticks (`0x410590`/`0x45cf90`) + 25-tick zoom-in & last-100-tick blink (`0x45b8b0`), 16-bit bonus duration (`header[2..3]`, `0x4126b0`), exact `dlgBonusComplete` (`0x47b9b0`) 30-star / `-10` timeout-or-death star calculation without losing lives, all 4 timed powerups (`0x47dc60`/`0x47e610`–`0x47e660`/`0x441410`/`0x440bf0`: `freeze` shatter & icy tint, `sleep` immunity, airborne `cBombBird` downing, `lava_boots`/`ice_boots` ice traction + fire-spike/lava immunity + respawn clear `0x47d9a0`), `[condition]`/`[bonus]` HUD timers (`0x478a90`/`0x47ddc0`), `cSecretTrigger` sibling folder disabling (`0x428d50`), and `--unlock-all` CLI flag (default `false` in `hero_main.cpp`). Desktop build (`0` warnings) + `26/26` M5 CTests PASS (`recon/m5_tests.log`, `recon/m5_tests_part2.log`, `recon/m5_tests_retest.log`). See `recon/b8g_parity_roadmap.md` (**M6** optional DTM UI — confirm with user — or **M7** Android APK `versionCode 9` is next).
- **APK:** `port/platform/android/app/build/outputs/apk/debug/app-debug.apk` (SHA-256 `49c49ab8a4ab24d5c3d199785067d9eb7d842153d774ebe274cbfb55e945f6c8`).
- Git remains user-managed on `path-b8`; no `src/` or original assets were modified.

## Historical B8f completion handoff — 2026-12-09

**B8f** (English localization, `settings.agc` v2 `Language` toggle, Overworld `FlowScreen::Overworld`, Island Shop `shop_core` + `PortableSave` v3, Level-Complete tally, Controls, Credits, and Ending `final0..6`) is **DONE** on `work` profile (`path-b8`); **B8** remains `IN PROGRESS` (**B8g** queued next pending user go-ahead).

Read `recon/b8f_results.md`, `recon/b8f_evidence.md`, and `NOTES.md §11.59`:
- `settings.hpp/.cpp` and `localization.hpp/.cpp` (`localization_core`) provide RU/EN switching (`Language`) with v1/v2 `settings.agc` compatibility.
- `shop.hpp/.cpp` (`shop_core`), `portable_save.hpp/.cpp` (v1/v2/v3), `level_catalog.hpp/.cpp`, `player_flow.hpp/.cpp`, `flow_menu.cpp`, `gameplay_hud.hpp/.cpp`, and `hero_main.cpp` implement Overworld, Shop, Tally, Controls, Credits, and Ending.
- **Verification:** `python3 tools/dev.py build` PASS with `0` warnings (`recon/b8f_build.log`); focused UI/settings/save/catalog CTests (`12/12`) PASS; `python3 tools/dev.py test` **76/76** CTest PASS in `1003.34s` (`recon/b8f_tests.log`).
- Git remains user-managed on `path-b8`; no `src/` or original assets were modified.

## Historical B8e completion handoff — 2026-12-09

**B8e** (Deferred B6 audio fidelity: spatial attenuation/panning `0x4964d0`/`0x496b60`, `music_fade`, `HERO_WATER_IDLE`/`HERO_AIR_CHARGE` loops `0x413900`/`0x496c80`, and `HERO_STAIR`/`HERO_ROPE`/`HERO_AIR_WARNING`/`HERO_WATER_DROP` cues) is **DONE** on `work` profile (`path-b8`); **B8** remains `IN PROGRESS` (**B8f**–**B8g** queued, **B8f** next pending user go-ahead).

Read `recon/b8e_results.md`, `recon/b8e_evidence.md`, and `NOTES.md §11.58`:
- `SoundCatalog` / `AudioBackend` (`port/include/alexgordon/audio.hpp`, `port/src/audio.cpp`) implement `compute_spatial_mix(...)`, `effect_at(...)`, `music_fade(...)`, and `set_loop(...)`.
- `LevelSession`, `GameplayAudio`, and `port/src/hero_main.cpp` thread world positions, `air`/`maximum_air`, loops, and `500 ms` music fades.
- **Verification:** `python3 tools/dev.py build` PASS with `0` warnings (`recon/b8e_build.log`); focused `audio` CTests (`4/4`) PASS; `python3 tools/dev.py test` **74/74** CTest PASS in `1209.05s` (`recon/b8e_tests.log`).
- Git remains user-managed on `path-b8`; no `src/` or original assets were modified.

## Historical B8d completion handoff — 2026-12-09

**B8d** (Water, particles & special rendering effects: `cSkewTile` `204`,
`cWaterfall` `205`, `cBlinkLight` `210`, `cEffectSource` `214`,
`cBubbleSource` `1120`, `cWaterCaustic` `1127`, `ParticlePool`, and B8c2/B8c3
deferred particle bursts) is **DONE** on `work` profile (`path-b8`); **B8**
remains `IN PROGRESS` (**B8e**–**B8g** queued, **B8e** next pending user go-ahead).

Read `recon/b8d_results.md`, `recon/b8d_evidence.md`, and `NOTES.md §11.57`:
- `205`, `210`, `214`, and `1120` are registered in `port/src/scene.cpp` (`204`
  and `1127` already whitelisted); `effects_core`
  (`port/include/alexgordon/effects.hpp` / `port/src/effects.cpp`) implements
  all B8d visual actors and the bounded visual-RNG `ParticlePool`.
- Integrated into `LevelSession` (decode, tick, death-retry/reset, B8c2/B8c3
  bursts) and `port/src/hero_main.cpp` `draw(...)` alongside `WaterScene`.
- **Verification:** `python3 tools/dev.py build` PASS with `0` warnings
  (`recon/b8d_build.log`); `effects_unit` (`4` checks) and `effects_corpus`
  (`719` checks across all 51 maps) PASS; `python3 tools/dev.py test`
  **74/74** CTest PASS in `1216.72s` (`recon/b8d_tests.log`).
- Git remains user-managed on `path-b8`; no `src/` or original assets were
  modified.

## Historical B8c3 completion handoff — 2026-12-09

**B8c3** (World 1–5 hazards, traps & lose triggers: `cSpike` `206`,
`cPressUnit` `1110`, `cRollingStone` `1111`, `cRollingBarell` `1112`,
`cTrap` `1113`, `cMine` `1124`, `cLoseTrigger` `1126`) is **DONE** on `work`
profile (`path-b8`); **B8** remains `IN PROGRESS` (**B8d**–**B8g** queued,
**B8d** next pending user go-ahead).

Read `recon/b8c3_results.md`, `recon/b8c3_evidence.md`, and `NOTES.md §11.56`:
- All 7 B8c3 `typeId`s are registered in `port/src/scene.cpp`; `hazards_core`
  (`port/include/alexgordon/hazards.hpp` / `port/src/hazards.cpp`) implements
  `HazardDefinitions` (`trap.ini`, `mine.ini`) and all 7 hazard families.
  `cCannon` (`1115`) and `cLaunchStone` (`1123`) confirmed unused.
- Integrated into `LevelSession` (decode, tick, hero contacts, death-retry
  resets, quads) and `GameplayAudio` (`hazard_sounds`).
- **Verification:** `python3 tools/dev.py build` PASS with `0` warnings
  (`recon/b8c3_build.log`); `./port/build-work/hazards_tests` PASS (`61`
  checks); `python3 tools/dev.py test` `72/72` CTest PASS in `997.15s`
  (`recon/b8c3_tests.log`), including `hero_trace_rates`.
- Git remains user-managed on `path-b8`; no `src/` or original assets were
  modified.

## Historical B8c2 completion handoff — 2026-12-09

**B8c2** (World 1–5 non-turtle `cWarrior` `1107`, `cFishWarrior` `1119`,
`cBombBird` `1122`, `cBullet`, and `cDynamicCoin` `1118` drops) is **DONE** on
`work` profile (`path-b8`); **B8** remains `IN PROGRESS` (**B8c3**–**B8g**
queued, **B8c3** next pending user go-ahead).

Read `recon/b8c2_results.md`, `recon/b8c2_evidence.md`, and `NOTES.md §11.55`:
- `1119` and `1122` are registered in `port/src/scene.cpp`; `enemies_core`
  (`port/include/alexgordon/enemies.hpp` / `port/src/enemies.cpp`) implements
  `EnemyDefinitions`, `BulletState`, `spawn_enemy_drops`, non-turtle `cWarrior`
  (`267` instances; `78` variant `7` turtles remain untouched in `turtles.cpp`),
  `cFishWarrior` (`141` instances), and `cBombBird` (`34` instances).
- Integrated into `LevelSession`, `GameplayAudio`, and `PortableSave` (defeated
  enemies persist across checkpoint saves and survive death retries).
- **Verification:** `python3 tools/dev.py build` PASS with `0` warnings
  (`recon/b8c2_build.log`); `./port/build-work/enemies_tests` PASS (`9` unit +
  `42` corpus checks); `python3 tools/dev.py test` `70/70` CTest PASS in
  `958.21s` (`recon/b8c2_tests.log`), including `hero_trace_rates`.
- Git remains user-managed on `path-b8`; no `src/` or original assets were
  modified.

## Historical B8c2.1 handoff — 2026-12-09

**B8c2.1** (corpus tag scan, `.ini` dump, and binary evidence extraction for
World 1–5 enemies and dynamic spawns) is **DONE** on `work` profile
(`path-b8`); **B8c2** remains `IN PROGRESS` (**B8c2.2–B8c2.5** ready to
implement in a fresh session without re-running `rea`).

Read `recon/b8c2_map_tags.json`, `recon/b8c2_object_inis.txt`,
`recon/b8c2_evidence_01.json`..`22.json`, and `NOTES.md §11.54`:
- **Corpus counts (`51` maps):** `1107` (`cWarrior`) = `345` across 30 maps
  (`tag 145` in `0..8`, no `tag 55` on any instance; `78` are variant `7`
  turtles, `267` are non-turtle variants); `1119` (`cFishWarrior`) = `141`
  across 10 maps (`tag 139` in `0..4`); `1122` (`cBombBird`) = `34` across
  7 maps (`tag 139` in `0..2`).
- **Recovered variant tables (`rea@7.0.0` + Ghidra `12.2`):**
  - `cWarrior` (`0x44a530`): `0=dog` (`1.2`), `1=panda`, `2=hiena` (`1.3`),
    `3=archer` (`throw_id=2` `arrow.tga`), `4=hippo` (`throw_id=1` `stone1.tga`),
    `5=beaver`, `6=hedgehog` (`damage_on_contact=1`), `7=turtle` (keep in
    `turtles.cpp` untouched), `8=bars/bars.ini`.
  - `cFishWarrior` (`0x443040`): `0=fish.ini` (`0.9`), `1=shark.ini`,
    `2=fly_bird.ini`, `3=jump_fish.ini`, `4=kamikaze.ini` (`0.65`).
  - `cBombBird` (`0x43b950`): `0=ride_bomb.ini` (drops `bomb.tga` `cBullet`),
    `1=ride_bird.ini`, `2=ride_fish.ini` (`0.9`), `3=ride_shark.ini`.
  - `cBullet` (`0x43e550`/`0x4401e0`) and `cBox::Contact` (`0x456420` in
    `recon/b8c1_evidence_27.json`) recovered.
- **Host tool note:** `rea@7.0.0` requires
  `JAVA_HOME=/usr/lib/jvm/java-25-openjdk-amd64 GHIDRA_INSTALL_DIR=/home/user/tools/ghidra_12.2_PUBLIC`
  (keep system default Java 21 untouched for Android Gradle).
- **State:** No `src/`, `port/`, or original asset files were modified; no
  builds/tests were run in this unit (`68/68` B8c1 CTest remains latest);
  Git remains user-managed on `path-b8`.
- **Next:** Summarize `recon/b8c2_evidence.md` from `01..22.json`, then
  implement **B8c2.2** (`cBullet`/`cDynamicCoin`), **B8c2.3** (non-turtle
  `cWarrior`), **B8c2.4** (`cFishWarrior`/`cBombBird`), and **B8c2.5**
  (`LevelSession`/`GameplayAudio`/`PortableSave`/tests/full verification).

## Current B8c1 completion handoff — 2026-12-09

**B8c1** (World 1 completion & interactive platforms/surfaces: `cDestroySurface`
208, `cJumpadBack` 209, `cElevator` 1101, `cJumpad` 1102, `cStair` 1109, `cBox`
1116, `cFallSurface` 1117) is **DONE** on `work` profile (`path-b8`); **B8**
remains `IN PROGRESS` (`B8c2`–`B8g` queued, **B8c2** next pending user
go-ahead).

Read `recon/b8c1_results.md`, `recon/b8c1_evidence.md`, and `NOTES.md §11.53`:
- All 7 B8c1 `typeId`s are registered in `port/src/scene.cpp` and implemented in
  `port/include/alexgordon/platforms.hpp` / `port/src/platforms.cpp`, with
  `HeroSimulation` (`launch`, `apply_platform_carry`, `set_climbing`),
  `LevelSession`, and `GameplayAudio` integration.
- **Verification:** `python3 tools/dev.py build` PASS with 0 warnings
  (`recon/b8c1_build.log`); `./port/build-work/platforms_tests` PASS (`85` checks);
  `python3 tools/dev.py test` `68/68` CTest PASS in `712.67s`
  (`recon/b8c1_tests.log`), including `platforms_unit`, `platforms_corpus`,
  `level_catalog_corpus`, `hero_trace_rates`, `checkpoint_corpus`, and
  `session_corpus`.
- Git remains user-managed on `path-b8`; no `src/` or original assets were
  modified.

## Current B8b completion handoff — 2026-12-08

**B8b** (multi-level loading, `map.header[1]`/`header[5]` modes, overworld
catalog & progression, versioned portable save v1+v2) is **DONE** on `work`
profile (`path-b8`); **B8** remains `IN PROGRESS` (`B8c`–`B8g` queued,
**B8c** next pending user go-ahead).

Read `recon/b8b_results.md`, `recon/b8b_progression_evidence.md`, and
`NOTES.md §11.52`:
- All 19 pickup kinds (`0..18`), `map.header[1]`/`header[2]` collection-goal
  bonus mode, `map.header[5]`/`header[4]` wave-spawn mode (ordered by `tag 157`),
  50-level `map.map` catalog (`level_catalog.hpp/.cpp`), versioned `PortableSave`
  (v1 backward-compatible + v2 multi-level/progression), and `FlowAction::NextLevel`
  / `ActiveLevel` reload (`theme1..5.ogg` / `bonus.ogg`) are implemented.
- **Verification:** `python3 tools/dev.py build` PASS with 0 warnings
  (`recon/b8b_build.log`); `python3 tools/dev.py test` `66/66` CTest PASS in
  `278.68s` (`recon/b8b_tests.log`), including `hero_trace_rates`,
  `level_catalog_unit`/`corpus` (all 50 levels loaded & ticked),
  `portable_save_unit`/`corpus`, `pickup_unit`/`corpus`, `checkpoint_corpus`,
  and `session_corpus`.
- Git remains user-managed on `path-b8`; no `src/` or original assets were
  modified.

## Current B8a completion handoff — 2026-12-08

**B8a** (corpus-wide inventory, progression & localization audit) is **DONE**
on `work` profile; **B8** is `IN PROGRESS` (`B8b`–`B8g` queued, **B8b** next
pending user go-ahead).

Read `recon/b8a_corpus_inventory.md` and `NOTES.md §11.51`. Generated
`tools/inventory_b8a.py` and `recon/b8a_corpus_inventory.json` from saved
repository evidence (`recon/map_parse.jsonl`, `recon/dtm_parse.json`,
`tools/data_inventory.json`, `recon/phase3_formats.md` `0x40d460`) plus
`port/src/` inspection:
- 51 maps audited: 38 distinct `n2_types` (11 `implemented`, 6 `partial`, 21
  `unimplemented`). `level_session.cpp` currently locks saves to `map1-1.map`
  and rejects `map.header[1]`/`header[5]` modes.
- 29 DTM `blockA` modules: 3 `implemented`, 6 `partial`, 20 `unimplemented`.
- Localization: `v1.0.3 RUS` ships only 290 CP1251 Russian strings in
  `Resources.dtm` `blockC`; B8f needs a portable English string table and
  `settings.agc` language toggle.
- Sandbox note: `/mnt/c/...` and `rea`/Ghidra are outside the sandbox mount;
  no `src/` or `port/` code, assets, or Git commits were modified.

## Current B7e / B7 completion handoff — 2026-12-07

B7e and B7 are **DONE at user-reported partial phone-acceptance scope**.
User checked steps 1–4, 6, and 7 of `recon/b7e_device_acceptance.md` on the
`versionCode 4 / 0.1-b7e` APK and reported they passed (noting not all checks
could be performed reliably). User also confirmed settings (`settings.agc`) stay
independent when loading a checkpoint (`continue.ags`). Step 5 (real Android
audio-focus interruption), actual GLES context-loss occurrence, device
properties/16 KiB runtime page size/logcat, and Android-side deterministic
traces remain unverified/deferred.

Read `recon/b7e_completion.md` and `NOTES.md §11.50`. Historical automated
verification (64/64 CTest, 677 lifecycle checks, surfaceless EGL 3-context
regression, 15/15 importer, 30/30 Linux traces, 233/233 immutable hashes, and
offline APK/signature checks in `recon/b7e_results.md`) was not rerun in this
documentation-only closeout.

No code, `src/`, `port/`, asset, build, test, APK, ADB, original-executable,
Ghidra, or Git mutations. Base `path-b7` at `0d78cfa`; Git remains
user-managed. **B8** is next (`NOT STARTED`) and requires separate go-ahead.
Earlier handoffs below remain historical.

## Current B7e automated handoff — 2026-11-16

User selects work and confirms previously tested B7d core D-pad/action touch
behavior (separate-finger movement/jump worked). B7d DONE at that user-reported
scope; unreported checklist details remain unverified. User authorizes B7e
implementation with stay-paused interruption policy and phone checks deferred.
Read recon/b7d_completion.md, b7e_results.md and b7e_device_acceptance.md, then
NOTES §11.49. B7e implemented; B7e/B7 OPEN, B8 unstarted.

Work selection persisted. Full64/64 CTest PASS232.99s; final build and focused
6/6 PASS;677 lifecycle checks; three actual Linux EGL context replacements with
identical RGBA output; importer15/15; final30/30 traces and233/233 immutable
hashes agree with no missing files. These are desktop checks, not phone evidence.
Offline asset-free APK versionCode4/0.1-b7e built and checker/signature PASS,
including audio-focus JNI export and16KiB ELF/ZIP alignment. Artifact:
port/platform/android/app/build/outputs/apk/debug/app-debug.apk. Home/work debug
key compatibility is unknown; if update fails for signing mismatch, preserve
existing installation/data and report rather than uninstalling.

Work B7a cache lacks the application plugin marker and Maven aapt2; build now
uses cached pinned AGP module and installed SDK35.0.0 aapt2. Approved offline
Gradle daemon socket retries used expanded permissions after sandbox failure.
No dependency download/install, device/ADB operation, original/Ghidra execution,
asset/frozen-source modification or Git mutation/push. Git user-managed on
path-b7 at bd504fc. Persistent logs/reports recon/b7e_*.

Next: await phone checklist results; actual Android traces/focus/lifecycle/GLES
acceptance remain deferred. Preserve explicit saves and require Resume on return.
Stop here; B7e/B7 completion and B8 advancement are not established.
Earlier handoffs below remain historical.

## Current B7d implementation handoff — 2026-11-10

User authorized B7d D-pad/action-button plan with manual APK acceptance.
Implemented portable multi-touch controller, direct menu taps, Android gameplay
overlay and Back navigation. B7d remains OPEN pending user phone results;
B7e/B8 unstarted. Read recon/b7d_results.md and b7d_device_acceptance.md,
then NOTES §11.48. No new import is needed when updating the existing app.
Git remains user-managed on path-b7 at753f462; no commits/push by agent.
Current home setup retained. No original/Ghidra execution, asset/frozen-source
modification, dependency installation or agent device/ADB operation.
Review manual results and fix focused failures; close B7d only after acceptance,
update tracker/handoff and provide terminal commit commands, then STOP.
Earlier handoffs below remain historical.

## Current B7c completion handoff — 2026-11-10

User reports "All checks passed" for the B7c manual acceptance checklist and
requests progress text updates only, with commands for committing all pending
changes directly in the response, not in an .md file. B7c DONE at user-accepted
manual import/launch/relaunch/save/settings persistence scope. B7 remains OPEN;
B7d/e unstarted and require separate go-ahead. STOP here.

Read recon/b7c_completion.md and NOTES §11.47. Acceptance is user-reported,
not agent-observed; device model/ABI/API/page size/logs remain unverified.
Prior synthetic15/15, desktop61/61 and APK/signature checks remain historical;
no new tests, build, APK inspection or code changes in this documentation unit.
No agent phone/ADB operation, outside-project setup, original/Ghidra run,
asset/frozen-source modification, dependency installation or Git mutation/push.
Existing pending path-b7 work at582c7bd preserved. Git remains user-managed.
Provide future commit commands directly in the response, not Markdown files.
Earlier acceptance-pending handoffs below are historical.

## Earlier B7c manual ZIP import handoff — 2026-11-09

User selects manual ZIP import and requests implementation of the plan.
B7c implemented, automated checks PASS; remains OPEN for user-run phone
import/launch/settings/checkpoint persistence acceptance. B7d/e unstarted.
Read recon/b7c_results.md and b7c_device_acceptance.md; NOTES §11.46.

Data-only ZIP helper tools/b7c_prepare_assets.py creates a size/SHA-256 manifest;
output must be outside repo/original root. User runs real ZIP creation and
manual transfer/install. Agent only ran read/hash-only corpus inventory:
2364 files/100234932 bytes PASS; no real assets copied or ZIP created.
Android ImportActivity uses a system picker/background importer, bounded
CRC/hash/path validation, verified staging/backup recovery and Start button.
Private/singleTask GameActivity runs in :game with an exclusive asset file lock.
files/game is asset root; native canonical files/saves formats remain unchanged.

Final synthetic15/15 PASS3.231s; home Debug build PASS and full61/61 CTest
PASS46.31s. Final offline APK build PASS11s; APK checker and apksigner PASS:
six arm64 libraries, asset-free, SDL_main/closure, ELF/ZIP16KiB alignment,
API26/35/no permissions and ImportActivity launcher. Artifact:
port/platform/android/app/build/outputs/apk/debug/app-debug.apk, versionCode2.
Logs/reports recon/b7c_*; first sandbox Gradle socket failure retained; approved
offline retry succeeded. No dependencies installed or new downloads needed.

Next: user follows manual checklist and reports import/rendering/relaunch and
settings/Save/Continue results. Fix focused failures if any; close B7c only after
acceptance, update tracker/handoff and provide commit commands, then STOP.
Actual device model/ABI/API/page size/logs remain unverified. No agent phone/ADB
operation, outside-project setup, original/Ghidra run, asset/frozen-source change
or Git mutation/push. Existing pending path-b7 work at582c7bd preserved; Git
remains user-managed. Earlier B7c-e-unstarted statements below are historical.

## Current B7b completion handoff — 2026-11-09

User chose manual APK transfer/install instead of ADB, then reported
“checked, it works” after the missing-assets notice/Back/relaunch checklist.
User authorized implementing the closeout plan. B7b DONE at user-accepted
asset-free shell scope; B7 remains OPEN; B7c-e unstarted and need approval.
This is user-reported acceptance, not agent-observed device execution.
Actual model/ABI/Android version/page size and diagnostic logs remain unverified;
no device16KiB runtime claim. Earlier artifact checks remain separate evidence.

Fresh home Debug configure/build PASS (no compilation needed); full61/61 CTest
PASS42.54s. Logs recon/b7b_closeout_build.log and b7b_closeout_tests.log.
Read recon/b7b_completion.md for scope, remaining questions and user-managed
commit commands. No app-code change/APK rebuild, ADB/phone operation by agent,
original execution, frozen-source/asset change, dependency install or Git mutation.
Existing pending path-b7 changes at582c7bd preserved; no push. STOP here.
Earlier acceptance-pending handoffs below are historical.

## Earlier B7b user-run acceptance handoff — 2026-11-09

User selected “I run commands” and requested implementation of the plan.
Device checklist/log-capture commands prepared in recon/b7b_device_acceptance.md;
Android README links it. Fresh existing-APK inspection PASS (six arm64 libraries,
asset-free, SDL_main, closure,16KiB alignment/API/permission checks), report
recon/b7b_acceptance_apk_verification.json; apksigner verify exit0. No app-code
change, build or desktop regression rerun in this documentation unit.
No ADB invocation, host ~/.android creation, phone operation or asset staging
by agent. Actual device properties and notice/Back/relaunch observations remain
unknown. Wait for user-run results; keep B7b OPEN and B7c-e unstarted. Review
results, fix focused failures if needed, run full desktop suite before closeout,
update tracker/handoff and provide user-managed commit commands, then STOP.
Existing path-b7 pending changes preserved; no Git mutation/push.

## Current B7b home Android wrapper handoff — 2026-11-09

User selects home, reports desktop visual/audio checks both passed, requests
plan implementation, approves workspace-local Android restoration and installs
JDK. Java/javac21.0.12.1; pinned SDK/NDK/Gradle/native sources restored under
ignored port/build-android-tools. Existing SDK agreement compared exactly and
previous acceptance reused. Native probe316 steps PASS,5 SDK packages and6
AArch64/16KiB libraries PASS. New evidence b7_home_* preserves old B7a files.

B7b implemented: SDLActivity/Gradle/CMake wrapper, shared SDL_main, canonical
app-private saves/settings root, asset-free missing-data screen/native wait.
Pinned libc++ required replacing two floating from_chars readers with tested
strict finite_decimal parser. Final desktop61/61 PASS56.85s; all30 accepted
traces and231 present immutable hashes PASS. Baseline verifier INCOMPLETE only
because original exe and frozen reference bass.dll are absent in this clone.
No need to restore those files merely for portable work.

Asset-free debug APK built (online33s, final offline17s):
port/platform/android/app/build/outputs/apk/debug/app-debug.apk. APK checker
and apksigner PASS:6 uncompressed arm64 libraries, SDL_main export, dependency
closure,16KiB ELF/ZIP alignment, API26/35, no game assets/runtime permissions.
Read recon/b7b_results.md, b7b_apk_verification.json and NOTES §11.43. Build
command bash tools/android_build.sh; device commands port/platform/android/README.md.

B7b remains OPEN: actual phone ABI/page size and launch/notice/Back/relaunch
unverified. No ADB server, ~/.android creation, device install or asset staging.
Host ADB initialization outside project and phone install require explicit
authorization or user execution. B7c-e unstarted. Git remains user-managed on
path-b7 at582c7bd with prior home changes preserved; commit commands in report.
No original executable/Ghidra use, frozen-source modification, original asset
copy/change, agent system install or Git mutation/push. Network/build-socket
tool approvals were used after sandbox DNS/socket failures. Earlier home
visual/audio acceptance-pending and Android-tooling-missing text is historical.

## Current home desktop verification — 2026-11-09

User installed prerequisites. Home Debug build PASS137 steps, full61/61 CTest
PASS45.09s, headless hero inspection PASS. Logs: recon/home_cachyos_tests.log,
home_cachyos_inspect.log and home_cachyos_smoke.log. GCC16.2.1, CMake4.4.5,
SDL2-compat2.32.74, image2.8.12, mixer2.8.2, TinyXML2 11.0.0; audio enabled.
Visible smoke failed `SDL video: No available video device` inside this session.
User should run `python3 tools/dev.py smoke` then `python3 tools/dev.py run`
in normal desktop terminal. Visual/audible home acceptance pending. No original
runtime equivalence claim, phase advancement, dependencies installed by agent,
asset/frozen-source change or Git mutation. Host selection persists per clone;
no need to repeat each session. Earlier missing-dependency handoff below is
historical.

## Earlier host migration / desktop retest — 2026-11-09

User is on home CachyOS, assets `/home/ruslan/Alex Gordon v1.0.3 RUS`.
Read ENVIRONMENTS.md; `python3 tools/dev.py select home` persisted in ignored
`.environment.local`. Use helper build/test/smoke/run commands. Work profile
retains old WSL asset path. Clean starting checkpoint582c7bd on path-b7;
Git remains user-managed, no commit/push attempted (.git read-only).

First local build blocked: cmake/ninja/SDL2_image/SDL2_mixer/tinyxml2 absent.
C++/Python/pkg-config/SDL2-compat/EGL/GLES present; external data/ readable.
Asked user to run CachyOS pacman command in ENVIRONMENTS.md and reply installed.
No dependency installed, original run, asset changes/copies, or GUI launch.
After installation run helper build, full tests, inspect and visible smoke;
then offer normal run for user review. No fresh desktop success claimed.
Ignored Android tooling did not transfer in clone; old B7a success below applies
to work PC only. B7b remains unstarted. New host helper/status and whitespace
checks pass; attempted build reports missing cmake cleanly.

## Current B7a toolchain completion handoff — 2026-11-06

User approves tools/native dependencies and replies “accept” to SDK agreement.
B7a DONE at toolchain scope; B7 OPEN; B7b Android wrapper unstarted. Read
recon/b7a_results.md and b7a_toolchain_verification.json, NOTES §11.40.
All5 SDK packages installed under ignored port/build-android-tools: API35rev2,
build-tools35.0.0, NDK28.2.13676358 (Clang19.0.1), CMake3.22.1, platform-tools37.0.1.
Existing Java21 plus Gradle8.11.1/AGP8.9.2 verified; approved native sources
SDL2 2.32.10/image2.8.8/mixer2.8.1/XML11.0.0 available locally. No reinstall
or new dependency/license approval needed. SDK TLS retry succeeded.

Final Android configure/build probe PASS316 steps; all6 shared libraries are
AArch64 with16KiB LOAD alignment, including libc++_shared. Probe links C++17
filesystem/SDL/image/mixer/XML/GLES/EGL; no Android runtime claim. Initial unused
WavPack failure corrected by disabling that codec in probe; upstream unchanged.
One upstream SDL sensor deprecation warning. Source/hash preparation, bash
syntax, diff checks PASS. No game source change or desktop61-test rerun.

User target Xiaomi12Lite / Android14; arm64/minSdk26/compile-target35 build
baseline. Actual phone ABI/page-size/connection unverified. ADB37 version startup
tries host ~/.android, blocked by sandbox despite ANDROID_USER_HOME; do not
override HOME or create outside directories without approval. No ADB server or
device operation. Host/ADB setup remains a device-work dependency. Wrapper/APK,
ZIP alignment, assets, touch/lifecycle/audio/GLES recovery remain B7b-e.

User subsequently requests “commit”; local B7a checkpoint explicitly authorized.
path-b7 created from9191ebd after sandbox .git write permission was granted;
checkpoint contains B7a documentation/probes/helpers only (see git log for hash).
No frozen-src/asset changes, original/Ghidra run, outside-project installation
or push. STOP at B7a completion;
B7b requires go-ahead. Earlier license-pending handoffs below are historical.

## Current B7a approved installation handoff — 2026-11-06

User: Xiaomi12Lite / Android14, no SDK, “Approved. You install them”. Dependency
installation is explicitly authorized; do not ask again. B7a remains OPEN.
Read recon/b7a_install_progress.md, NOTES §11.39 and download manifest.
Bootstrap15859902 and Gradle8.11.1 publisher SHA256 PASS; all4 pinned native
sources downloaded/unpacked under ignored port/build-android-tools. AGP8.9.2
load PASS63s on existing Java21. Workspace environment wrapper and native
compile/link probe prepared; no game implementation/APK/device work.

SDK packages NOT installed: sdkmanager PTY37107 waits at android-sdk-license
Accept?(y/N). Asked asynchronously whether user accepts, honoring the setup
proposal's user license-review reservation. Exact text:
recon/b7a_android_sdk_license.txt. No response yet; no acceptance inferred.
After acceptance, resume installer or rerun command in progress report; reuse
all downloads/cache. Then inventory installed versions, cross-compile probe,
inspect AArch64/16KiB alignment, record results before claiming B7a done.
Native probe has NOT run. Git remains user-managed path-b6 at9191ebd; no Git
mutations. Initial sandbox DNS/Gradle sockets failed; explicit tool network
approval allowed downloads/AGP probe. No outside-project installation/config,
original game execution/assets operations or Ghidra session. Earlier approval
pending language below is historical; license response alone remains pending.

## Current B7a prerequisite handoff — 2026-11-06

User approves B7a with “go” after next-phase plan. B7 IN PROGRESS; B7a
inventory/proposal prepared, actual device/API/ABI and setup approval pending.
Read NOTES.md §11.38 and recon/b7a_setup_proposal.md for exact candidate pins,
official sources, inventory and SDK setup commands (not executed). Asked user
for test device model/Android version and any existing Windows/Linux SDK.
No SDK found in checked usual paths; Android/Gradle tools absent from PATH.
Existing Java21 and desktop tools/libs available. Proposed workspace-local SDK
and caches, arm64/minSdk26 provisionally; no installation or license acceptance
authorized by “go”. AGENTS rule10 requires explicit dependency approval.
Only documentation changed; no regression rerun. B7a is not DONE and no APK
compiled. Next resolve user answer/setup approval before dependent build work.
Git remains user-managed path-b6 at9191ebd with planning notes/reports pending;
checkpoint/branch commands in report. No external writes/downloads, asset copies,
original execution or Ghidra session. Earlier B6 stop text below is historical;
B6 accepted scope and B8 fidelity/English deferrals remain unchanged.

## Current B6 completion handoff — 2026-11-06

User approved next-phase continuation with “go”. SDL2_mixer2.8.1 is now present
(pkg-config); no dependency installed by Codex. Mixer backend compilation fixed
with explicit SDL.h include. Enabled build succeeds without warnings. Initial
audio4/4 PASS54.33s; strengthened dummy-device/unavailable2/2 PASS18.80s:
135 actual effect decodes,7 music loads/starts, independent gains, active mute,
pause/resume,32-channel bound, clear, nonfatal errors/recovery and cleanup/reopen.
Music test does not decode entire streaming files. Full61/61 regression
PASS217.19s; all59 prior tests retained. All30 accepted gameplay comparisons
and233 frozen hashes PASS. Read NOTES.md §11.36 and
recon/b6f_mixer_results.md / b6f_mixer_verification.json.

User answers “pass” to audible/settings/fullscreen/persistence and B6c visual
review and explicitly selects “Defer these gaps to B8” for the documented
distance attenuation, playlist/fades, continuous water and remaining animation
cue gaps. B6c/B6e/B6f and B6 DONE at accepted scope. Remaining approximations
remain documented; runtime equivalence is not established. B7 Android is next
but unstarted; English option remains final B8 requirement. STOP at B6
completion and await go-ahead. User-managed
path-b6 at192be6a with prior uncommitted settings/audio work preserved; no Git
mutations/push, installs, original execution, asset changes/copies or Ghidra
session. Continuation logs/reports use recon/b6f_mixer_* and preserve earlier
reports. Commit commands in continuation report. B6 completion does not
authorize B7 implementation or dependency installation.
Earlier handoffs below are historical, including the old missing-mixer gate.

## Current B6e–B6f settings/audio progress handoff — 2026-11-06

User reports “Saves work”: B6d2 accepted. User authorized settings/audio plan
with “continue”. B6e settings implemented/tested; graphical/fullscreen acceptance
pending. B6f catalog/silent event projection implemented/tested; **SDL2_mixer is
absent, mixer backend source is not compiled/decoded and current build has no
audible output. B6 remains OPEN.** B6c visual recheck remains pending.

Read NOTES.md §11.35 and recon/b6ef_results.md. Final focused8/8 PASS45.75s;
30 accepted gameplay trace comparisons and233 frozen hashes PASS. Full59/59 regression
PASS690.84s in recon/b6ef_tests_full.log, retaining all56 prior entries. Aggregate: recon/b6ef_verification.json. Final no-mixer build
without warnings. No original/GUI execution, installs, original asset changes/
copies, host/Git mutation or push. User-managed path-b6, base192be6a.

Settings from main/pause: fullscreen, music/effects0..100, Apply/Cancel, left/right
or half-row mouse clicks. Separate ignored port/saves/settings.agc under existing
--save-dir policy. Defaults windowed/100/100; invalid files show notice/defaults;
failed writes keep old settings. Screen displays “Звук недоступен” without mixer.
Settings preview hooks and pause/focus/reset/load audio integration are wired.

Remaining prerequisite: user-managed `sudo apt install
libsdl2-mixer-dev=2.8.1+dfsg-5` (Ubuntu26.04 candidate, not installed by Codex).
AGENTS forbids dependency installation without approval and sandbox bypass.
After installation, reconfigure/build and run audio tests including newly
registered dummy-driver135-effect/7-music decode and unavailable-device tests.
Fix any mixer-branch compilation/decoder/backend failures before user playback
review; then full regression as justified by those changes. Do not require new
permission for already-authorized remaining B6e/B6f implementation/verification.

Audio evidence: recon/b6f_audio_evidence.md / b6f_evidence_index.md; cumulative
66-record fresh read-only Ghidra export b6f_evidence_03.json. Root session closed
without annotations/snapshot. Two old selectors reproduce exact IDs.135 manifest
sounds (139 loose sound Ogg files); lucky_star deliberately follows authored
BONUS_SLEEP. Independent variant RNG, centered mixing, theme1 gameplay track,
fixed feedback clocks, provisional secret mapping and once-per-prompt tutorial
speech remain explicit fidelity limits. Continuous water sounds/full original
attenuation/playlist/fades and other animation sounds remain incomplete.

Graphical/audible review and existing B6c recheck follow dependency verification.
Android remains B7, English B8. Commit commands in b6ef_results.md. Earlier
handoffs below are historical.


## Current B6d1–B6d2 saves handoff — 2026-11-06

User authorized with “go”. Portable checkpoint saves and Russian pause Save /
main-menu Continue implemented and tested. B6d1 DONE; B6d2 graphical acceptance
pending. B6 remains OPEN; B6c visual recheck still pending. Settings/audio and
Android remain unstarted; English remains final B8 requirement.

Read NOTES.md §11.34 and recon/b6d_results.md; save policy/format in
recon/b6d1_save_contract.md. Builds without warnings; full56/56 PASS198.76s,
final focused5/5 PASS18.71s (including new separate-process reload/menu-feedback
checks),30 accepted-baseline trace comparisons and233 frozen hashes PASS.
Aggregate hashes/results: recon/b6d_verification.json. No GUI/original execution.

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Review: play/collect/activate checkpoint → Escape → Сохранить → quit → relaunch
→ Продолжить. Retain score/lives/health/stars and pickup/checkpoint/defeated-enemy/
secret ledgers; resume at checkpoint or spawn. Motion/effects/uncollected dynamic
drops reset and surviving enemies restart (portable policy). No autosave; new
game retains old slot until successful Save. Live normal map1-1 only. Default
ignored slot port/saves/continue.ags; --save-dir restricted below port/saves.
Stale continue.ags.tmp blocks writes safely; remove only with app closed after
inspection. Old slot remains loadable. Corrupt/unsupported/incompatible saves
leave usable menus with Russian status. Legacy import deferred; Android save-root
wiring/concurrent writes/directory power-loss guarantees remain outside this unit.
Also recheck B6c pickup flights/exit detail/water. STOP for graphical review;
settings/audio need separate authorization. User-managed path-b6 started clean
at18a147e; commit commands in b6d_results.md. No Git mutation/install/asset copies.
Earlier handoffs below are historical.

## Current B6c implementation handoff — 2026-11-06

User authorized with “go”. Pickup flights/arrival bursts, irregular exit mesh/
rock/dust/spark/ray effects and all7 authored water mesh objects implemented.
Accepted final crystal doorway and numeric gameplay preserved. B6c build/tests
PASS; visual recheck pending, B6 OPEN. Saves/settings/audio and Android remain
unstarted. Russian stays current; English option at final project closeout.

Read NOTES.md §11.33 and recon/b6c_results.md; focused evidence/limitations in
b6c_pickup_results.md, b6c_exit_results.md, b6c_water_results.md. Final build
without warnings; full54/54 CTest PASS162.07s; focused6/6 PASS17.67s;30 prior
gameplay trace comparisons and233 frozen hashes PASS. Aggregate hashes/results
in recon/b6c_verification.json. No original/portable GUI run claimed.

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Check coin/health/star flights and arrival bursts; richer exit breakup with final
crystals retained; water surface/reflection textures while moving/swimming.
Pause/resume and new-game reset should freeze/clear presentation appropriately.
Exact shared visual RNG/activity timing, phase interpolation/rasterization and
some exit ground-plume/blink/lighting/shake/sound details remain incomplete.
Allthree Ghidra sessions closed without edits/snapshot; no installs, original
asset changes/copies, host or Git mutations. Existing user-managed path-b6 at
fb2bde9 preserved; commit commands in b6c_results.md. STOP for visual review;
next B6 unit requires separate authorization. Earlier handoffs are historical.

## Current B6c correction planning handoff — 2026-11-06

User reports menus/other latest additions work: B6a/B6b accepted at that scope,
without a separately itemized manual checklist. Three explicit remaining visual
mismatches: missing pickup collection animations (coins/health/stars), missing
detail during the exit transformation (final doorway accepted), incorrect water
texture. Keep Russian now; English language option required at project closeout
(final B8 acceptance), with resource/translation scope still unknown.

B6 remains OPEN. Proposed next unit B6c: independently testable pickup effects,
exit detail and water rendering corrections, in that order, before remaining
saves/settings/audio. Read NOTES.md §11.32. Implementation awaits approval;
next-phase skill requires stopping after the plan. Use saved relevant reports
first; focused fresh REA/Ghidra only for required binary questions. Preserve
accepted gameplay/rewards/final doorway; verify effect timing, pause/reset/retry,
render-rate determinism and regression, then user graphical acceptance.

Git was clean on path-b6 at fb2bde9 before these planning documentation changes.
Git remains user-managed; no commit/branch mutation performed. No builds/tests
or binary sessions during planning; prior50/50 PASS is historical. Earlier
handoffs below retain their original historical acceptance/status wording.


## Current B6b menu/pause implementation handoff — 2026-11-06

User authorized B6b with “go” and requests commit commands at every phase
closeout (now in AGENTS.md). B6b implemented/tested: final build without warnings, full50/50 PASS170.96s,
focused3/3 PASS;30 six-schema/five-rate comparisons and233 frozen hashes PASS.
Final automated results in
recon/b6b_verification.json and b6b_results.md. B6 OPEN; B6a/B6b graphical
acceptance pending. Saves/settings/audio and Android remain unstarted.

Normal launch opens main menu. Arrows/Tab select, Enter/Space activate, mouse
clicks select; Escape pauses/resumes/goes back. Top-right original menu plate
also pauses. Focus loss pauses; focus return alone does not resume. Held
gameplay keys must be released after menu/resume. Retry preserves session/lives;
restart/menu/quit confirm with Cancel default. R direct reset removed. Original
save-and-exit is not promised; reduced layout/replay are portable policies.

Fresh42-record Ghidra evidence, index/report and selected external assets in
recon/b6b_menu_evidence*. Root reviewed fresh pause update/callback exports;
session closed without annotations/snapshot. No original/GUI execution,
installs, assets writes/copies, host or Git mutations. Existing user-managed
path-b5 at b9a8634 and prior pending work preserved. Commit commands covering
cumulative pending B5/B6 changes are in recon/b6b_results.md.

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Check launch/play, pause/resume, held keys, focus return, mouse hit targets,
window sizes, retry/restart/menu/quit confirmations and completion replay.
Also check B6a HUD/Russian guidance readability. STOP for graphical review;
next unit needs separate authorization. Earlier handoffs below are historical.

## Current B6a font/HUD implementation handoff — 2026-11-05

User authorized B6a with “go”. Implementation/automated verification PASS;
**B6 OPEN; B6a graphical acceptance pending. B6b and B7 unstarted.** Read
NOTES.md §11.29 and recon/b6a_results.md / b6a_verification.json. Focused
evidence: b6a_hud_evidence.md, b6a_hud_evidence_index.md and
b6a_tutorial_baseline_review.md; font details: b6a_font_results.md.

All8 external bitmap fonts load. Normal hero view now renders original-font
score/lives/level/stars/hearts/oxygen plus original Russian guidance, per-key
static illustrations, keyboard clarification and Enter/R status instructions.
HUD reads game_menu.ini; tutorial reads nested tutorial/tutorial.ini. Font
punctuation absent from original atlas visibly falls back to `?`. Six CLI
schemas and gameplay state remain unchanged. Oxygen fade is presentation-only.

Full47/47 CTest PASS111.03s, all43 prior tests retained; final focused4/4 PASS.
Six-schema/five-rate trace comparison and233 immutable hashes recorded in
b6a_trace_final_comparison.json. Primary41-record plus5-record fresh Ghidra
followup; four old selectors reproduced. Sessions closed without annotations
or snapshot. No original/GUI execution, installs, asset writes/copies, host
changes or Git mutations. Existing user-managed path-b5 at b9a8634 preserved.

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Check live counters/hearts/oxygen, Russian prompt readability/illustrations,
Enter retry, completion and R reset at multiple window sizes. Remaining limits:
font fallback/wrapping/rasterization detail, profile accumulated score, alternate
HUD modes/bonus timers and existing gameplay fidelity limits. B6b menus/pause,
saves/settings, audio and Android remain outside this authorization. STOP here.
Earlier handoffs below are historical.

## Current B5 acceptance / B6 planning handoff — 2026-11-05

User reports “Accepted” and invokes next-phase. B5f2 and B5 are DONE with
user-reported graphical acceptance; prior fidelity limits remain. NOTES.md
§11.28 records acceptance. B6 is the next unfinished phase; implementation
awaits plan approval. Recommended first unit: external bitmap fonts and HUD,
followed by menu/pause/dialog flow, portable saves/settings, audio and integrated
acceptance. B7 remains unstarted. Existing43/43 verification is historical,
not rerun during planning. Git remains user-managed on path-b5 at b9a8634;
preserve pending work. Earlier pending-acceptance handoffs below are historical.

## Current B5f2 implementation handoff — 2026-11-05

User approved B5f2 with “go”. Implementation/automated verification PASS;
**B5 remains OPEN for full-level graphical acceptance.** B6/B7 unstarted.
Read NOTES.md §11.27, recon/b5f2_results.md and b5f2_verification.json;
focused evidence: b5f2_guidance_evidence.md / b5f2_evidence_index.md;
route: b5f2_route_results.md and tick-indexed input/state exports.

Eight tutorial markers now render external runtime strips and provide nearby
guidance (150/170 hysteresis,30-tick accumulation/decay). Provisional ASCII panel
adapts instructions to keyboard; original Russian UTF8 text prints in terminal.
Secret3387 fires once, survives Enter retry and resets with R. Separate
--guidance-trace; all five old trace schemas retain baseline bytes at five rates.
Real-spawn completion5047 ticks through all3 checkpoints repeats after reset;
natural drowning/checkpoint799 retry then completion13358 ticks. All8 tutorial
keys encountered naturally; optional secret is outside this main route.

Final build without warnings; full43/43 CTest PASS107.63s, all39 old tests
retained. Guidance13 unit/72 corpus checks, overlay10395 and route216350 checks
(216354 when exporting4 files) pass. Five simulated rate traces agree. Fresh
37-record Ghidra export,3 selected old selectors reproduced, closed without
annotations/snapshot.233 immutable exe/src/prompts hashes unchanged. No
original/GUI run, install, asset writes/copies, host changes or Git mutations.
Existing path-b5 at b9a8634 remains user-managed with pending work preserved.

Launch for graphical acceptance:

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Check full-route terrain/water visibility, marker/prompt readability, checkpoint
death/Enter recovery, exit completion hold and R reset. Briefly backtrack left
to descend central staggered platforms; swim below the right-side wall before
surfacing. Original fonts/dialogs/audio remain B6; tutorial RNG/source-order
scheduling, camera/x87/object surfaces and detailed exit motion are limits.
User already accepts B5f1 animation overall while noting detailed differences.
STOP for graphical acceptance; earlier handoffs below are historical.

## Current next-phase planning handoff — 2026-11-05

User accepts B5f1 animation overall while noting detailed differences from the
original. Overall graphical acceptance supersedes the pending-recheck wording
below; exact animation fidelity remains provisional. NOTES.md §11.26 records
feedback. Next unfinished unit is B5f2: secret trigger, essential guidance and
visibility, then deterministic real-spawn full-level route, reset repetition and
death/checkpoint recovery. Plan proposed; implementation awaits approval per
next-phase skill. B5 remains OPEN; B6/B7 unstarted. Git inspected: path-b5 at
b9a8634 with pending work preserved; Git remains user-managed.

## Current B5f1 visual correction handoff — 2026-11-05

User rejected exit appearance and approved the focused correction plan.
Correction implemented and automated verification PASS. B5 remains OPEN;
B5f2 is unstarted. Read NOTES.md §11.25 and
recon/b5f1_visual_correction.md (current presentation authority),
b5f1_visual_evidence_index.md and b5f1_visual_verification.json.

Exit initially draws outer door, centered pupils and eyelids, with bare pole.
Activation raises the flag; destruction now reveals crystal back/front behind
the fading outer-door cells. Crystal doorway and raised flag persist through
victory and Completed hold. R immediately restores intact door and bare pole.
No simulation/contact/win timing or CLI schema changes. Flag simulation was
already activation-only; the reported initially raised animated flag was not
reproduced headlessly. New tests check its initial absence,80ms world position
and size,1000ms top position/full scale, persistence and reset.

Fresh read-only Ghidra10 records;7 old selectors reproduced identically and3
new selectors. Ghidra closed without annotations/snapshot. Hero rebuilt without
warnings; full39/39 CTest PASS; final focused2/2 PASS,997 entrance checks.
Original538-tick fixture endpoint and1600-row two-cycle completion/session
trace are unchanged; five simulated render schedules agree.233 immutable
exe/src/prompts hashes unchanged. No original/GUI execution, dependency installs,
asset writes/copies, host changes or Git mutations. Existing pending work on
user-managed path-b5 is preserved.

Run for visual recheck:

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Approach doorway near world x6019: intact doorway/bare pole before contact;
flag rises, outer door breaks/fades to persistent crystal doorway; victory and
one-shot completion hold; R restores initial appearance. Graphical recheck is
pending. Regular fragment geometry/motion and omitted particles/blink/lighting/
audio/shake remain limits. Stop after this correction; B5f2 needs approval.

## Previous B5f1 handoff — 2026-11-05 (historical)

B5f1 DONE; B5 remains OPEN. User approved “Implement the plan.” Normal
map1-1 entrance487 now activates folder-linked flag488 in folder524, advances
alpha-derived door destruction, waits for grounded hero victory/end delay, and
emits one portable completion event. No coin/star gate for this normal mode.
Completed holds rendering/gameplay; R resets fresh; Enter remains retry-only.
New --completion-trace is separate; all old trace schemas remain unchanged.

Handoff: recon/b5f1_results.md, b5f1_entrance_evidence.md,
b5f1_evidence_index.md and b5f1_verification.json. Fresh84 Ghidra records,35
old exact selectors reproduced; Ghidra closed without annotations/snapshot.
Shared win gravity bytes at0x60d188 reuse explicitly labeled historical REA
evidence; fresh win assembly binds that address. Clean build and final handoff
rebuild without warnings, full39/39 CTest PASS, all37 old entries retained.
182 entrance checks;1600-tick two-cycle fixture agrees at five simulated rates.
All four pre-B5f1 1000-tick CLI trace schemas are byte-identical at five rates.
No original/GUI run, installation, asset writes/copies, host changes, retained
database edits or Git mutations.233 immutable exe/src/prompts hashes unchanged.
User-managed path-b5 at b9a8634; prior pending work preserved. Launch:

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Manual acceptance pending: enter doorway around world x6019, observe flag
growth/rise, door disappearance, victory, then one completion message and hold;
R restores the gate/flag. Regular mesh and multipart rendering remain
provisional; particles/blink/lighting/audio/shake omitted. Original shared RNG,
camera and previous x87/object-surface limits remain open. Automated fixtures
relocate the hero in memory; no full start-to-exit route is claimed.

Next unfinished unit: B5f2 full-level route plus required guidance/visibility,
requiring separate approval. B6/Android B7 unstarted. STOP after B5f1. Earlier
handoffs below are historical.

## Previous B5e3 handoff — 2026-11-05 (historical)

B5e3 DONE: life pickup feedback prints life and includes lives. User reports
combat works, accepting B5e2 interaction. Fresh11-record Ghidra audit supports
current turtle patrol/contact behavior for supplied turtle.ini: missing
run_dist/attack_dist/throw_dist/watch_dist become zero in0x44f920, and
positive-distance guards0x44ac70/0x44ab10/0x44abc0/0x450140 disable sight
responses. No turtle simulation changes or invented thresholds. Different
release/preset observations remain unknown; optional user clarification pending.

Current handoff: recon/b5e3_results.md, b5e3_detection_evidence.md and
b5e3_verification.json. Full37/37 CTest PASS (existing five-rate turtle/combat
and hero traces included); hero rebuilt. No original/GUI run, installation,
asset writes/copies, retained database edits or Git mutations. Ghidra closed.
User-managed path-b5 at b9a8634 with prior pending work preserved. Launch:

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

B5 remains OPEN. Next unfinished gameplay unit B5f1 entrance/exit eligibility
and portable completion, then B5f2 complete-level route, needs separate approval.
Stop after this correction/audit. Earlier handoffs below are historical.

## Where things stand

Current authority (2026-11-05): B4 through B5e2 are DONE; B5 remains OPEN.
User approved B5e2 with “Implement the plan.” Handoff: recon/b5e2_results.md,
b5e2_contact_evidence.md and b5e2_evidence_index.md. User accepts B5e1 turtle
visuals; B5e2 combat graphical acceptance remains pending. Pending work on
path-b5 at b9a8634 preserved; Git remains user-managed, no Git mutations.

Alex now interacts with five turtles: normal height-based defeat/bounce or
side/below damage with existing immunity/death. Defeated turtles fly vy=-10,
retain clip/facing and retire when their current image leaves the viewport.
One-time defeat spawns5..11 collectible coin/health/life drops with owner delay,
water/gravity, WRF bounce,1000-tick expiry and flashing. Enter preserves
actors/drops/RNG; R resets. Separate --combat-trace adds5 columns; hero18,
session50 and turtle3 schemas remain unchanged. Portable drop streams each
start at1 separately from turtle/checkpoint streams; original sharing unknown.

Clean Debug configure/build without warnings and full37/37 CTest PASS,
retaining all35 old tests.52280 combat checks PASS;1300-tick defeat/collection
fixture agrees at simulated30/60/100/120/144Hz. Ordinary1000-tick session traces
are byte-identical to B5e1 at all five rates. Inspector/help/combat CLI PASS.
Fresh49 Ghidra records in bundle10;41 distinct old selectors reproduce equal
normalized results. Session closed without annotations or retained edits.
Original/frozen source hashes unchanged; no original/GUI run, installation,
asset writes/copies or host changes. Full verification in b5e2_verification.json.

Test build and exact desktop launch:

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Controls unchanged. Check side-hit knockback/immunity, jump onto a turtle,
observe Alex's bounce and defeated motion, collect rewards, then death/Enter
and R. Build/tests demonstrate evidence-based conformance, not original runtime
equivalence. Top limits: combat visual acceptance, original RNG, inferred CRT
trig identification/x87, portable dynamic-drop activity bounds/offscreen policy,
static-WRF tie order/object surfaces, camera and omitted glows/sounds.

Next unfinished bounded unit: B5f1 entrance/exit eligibility and portable
completion, followed by B5f2 complete-level route. Both need separate approval;
B6 and Android B7 remain unstarted. Stop at B5e2 completion.

## Previous B5e1 handoff (historical)

Current authority (2026-11-05): B4, B5a, B5b, B5c1, B5c2, B5d1, B5d2 and
B5e1 are DONE; B5 OPEN. User approved B5e1 with “Implement the plan.” Current
handoff: recon/b5e1_results.md, b5e1_turtle_evidence.md and
b5e1_evidence_index.md. Git remains user-managed on path-b5 at b9a8634;
pending B5d1/B5d2 changes preserved and extended by uncommitted B5e1 work.
No Git mutations authorized.

Five variant7 turtles now load external idle0/1/2 and move strips, patrol signed
extents using strict timers, probe WRF terrain, and render in original layers.
Activity includes patrol extent, offscreen grace699/deactivation700, and reset
on activation/reentry. Enter retry preserves turtle motion/animation/RNG; R
creates a fresh session. Combat bodies remain excluded until B5e2, so turtles
currently pass through the hero. Separate seed1 turtle RNG is explicit portable
policy; accepted checkpoint stream is unchanged. --turtle-trace adds a separate
3-column schema; old18-column hero and50-column session formats retained.

Final Debug configure/clean build and handoff rebuild PASS without warnings;
full35/35 CTest PASS, retaining all33 old tests. Turtle10102 checks cover all
five numeric floors/extents, strict2000/2010ms idle transition, movement/cap,
turn/terrain/animation, real masks, malformed/truncated input, reentry and paired
retry preservation.3000-tick viewport fixture agrees at simulated
30/60/100/120/144Hz; final trace b5e1_turtle_final_trace_100.tsv. Ordinary1000
CLI traces preserve all50 prior B5d2 columns byte-for-byte. Inspector/help PASS.
Fresh96 Ghidra records in final nonempty b5e1_evidence_14.json,24 earlier exact
selectors agree. After continuation the live ledger was empty (export15), and
explicit close returned null. No annotations/retained edits or original run.

Test build is ready at port/build/alexgordon_hero. Exact launch command:

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

A/D or arrows move; Space/Up/W jump; Shift walk; Ctrl crouch; Enter retry after
life lost; R fresh session; Escape quit. Includes all prior implemented hero,
pickup/checkpoint/water/damage/death/retry capabilities. Graphical acceptance
remains pending; no GUI run, dependency installation, host changes, asset writes
or Git changes occurred. Original/frozen source hashes are unchanged.

Next proposed bounded unit B5e2 turtle/hero contact, damage/defeat and reachable
drops requires separate approval. Exit/full-level milestone remains later B5;
menus/HUD/audio/saves B6 and Android B7 unstarted. Original shared RNG,
registered-object terrain/equal-time WRF order and camera/x87/runtime equivalence
remain unresolved. Stop at B5e1 completion.

## Previous B5d2 handoff (historical)

Current authority (2026-11-04): B4, B5a, B5b, B5c1, B5c2, B5d1 and B5d2
are DONE; B5 OPEN. User approved B5d2 with “Implement the plan”. Current handoff:
recon/b5d2_results.md, b5d2_lifecycle_evidence.md and b5d2_evidence_index.md.
Git remains user-managed on path-b5 at b9a8634; pending B5d1 work preserved and
extended by uncommitted B5d2 changes. No Git mutations authorized.

B5d2 replaces the lethal-request hold with death damping/gravity, grounded die
selection, endpoint/life accounting once, explicit Enter retry, initial/latest
checkpoint restoration and portable terminal GameOver. R remains fresh reset.
Retry preserves collected pickups, score/count/stars/bits, activated checkpoints,
actor state/registration/subset RNG; resets hero and vitals (health4/max5,
air0/max40000, full air when swimming). Pickup/checkpoint contacts remain live
during death, correcting B5d1's temporary suppression. Enter substitutes for
original text/click readiness; GameOver holds until R pending B6 menus.

Final Debug build without warnings; full33/33 tests PASS, all31 prior entries
retained with provisional hold assertions updated. Lifecycle838 checks cover
all authored checkpoints, latest selection, water respawn, paired actor/RNG
preservation, repeated deaths and game over. Two1200-tick scenarios agree at
simulated30/60/100/120/144Hz; final trace2400 rows/52 fields in
b5d2_lifecycle_final_trace_100.tsv (scenario + fixture tick +50 session columns).
Hazard1597 checks and350-tick water fixture PASS. Ordinary1000-tick five-rate
CLI traces preserve all46 prior B5d1 fields and18-column accepted hero baseline
exactly; four pickups/80 points, no hazard/checkpoint/death on that route.
Fresh Ghidra56 records in b5d2_evidence_07.json;30 prior exact selectors agree.
Immutable-source session closed without annotations/retained edits. No original
or graphical run, dependency installation, host/Git changes or asset writes.

Graphical death/retry and earlier object/water presentation acceptance remain
pending. Full game-over/menu/profile/audio/spawn effects are B6; original camera,
shared RNG and x87/runtime equivalence remain unresolved. Dying airborne without
a floor has no fabricated timeout. Next proposed bounded unit B5e1 turtle
animation/patrol/terrain needs separate approval; contact/defeat B5e2 and exit
later B5. B6/Android B7 remain unstarted. Stop at B5d2 completion.

Previous B5d1 handoff (historical):
Current authority (2026-11-04): B4, B5a, B5b, B5c1, B5c2 and B5d1 are
DONE; B5 OPEN. User approved B5d1 with “go”. Current handoff:
recon/b5d1_results.md, b5d1_hazard_evidence.md and b5d1_evidence_index.md.
Git remains user-managed on path-b5 at b9a8634, with uncommitted B5d1 code and
evidence preserved; no Git mutations authorized.

B5d1 adds map-flag water contact/entry/reset, swimming/surface exit, air/boost,
health/impulse/immunity/damage clip/blink and appended session trace diagnostics.
Lethal requests expose a death-request state and hold the hero on following
updates as explicit portable inspection policy. R remains fresh-session reset.
Death animation/lives/restart/checkpoint application and persistence stay B5d2.
No arbitrary fall-kill height: map1-1 flags0x0b enable water but exclude bit4
hazard; the separately tested bit4 branch uses selected bounds and damage-.25.

Final Debug configure/build without warnings and all31/31 tests PASS (prior29
preserved). Hazard175 unit/1597 corpus checks;350-tick relocated full water/damage
fixture traces agree at simulated30/60/100/120/144Hz. Saved water trace plus
final real-map CLI1000 traces and comparison under recon/b5d1_*. The ordinary
route still collects4/80 points, reaches no water/damage/checkpoint, and preserves
the accepted B4/B5b hero projection byte-for-byte. Fresh Ghidra73 records in
b5d1_evidence_08.json72 plus b5d1_constants_evidence_01.json1;28 prior selectors
reread/indexed. Both immutable-source sessions closed without retained edits.
No original/GUI run, dependency installation, host/Git changes or asset writes.

Opaque CRT helper0x5dedd0's sine identification is explicit visual inference;
water clipping/reflections, particles/audio and graphical water/damage acceptance
remain unresolved. Existing camera/x87 and checkpoint RNG limits persist.
Next proposed bounded unit B5d2 death/lives/restart/checkpoint restore needs
separate approval. Turtle/exit later B5, HUD/audio/saves B6 and Android B7 remain
unstarted. Stop at B5d1 completion.

Previous B5c2 handoff (historical):
Current authority (2026-11-04): B4, B5a, B5b, B5c1 and B5c2 are DONE; B5 OPEN.
User approved B5c2 with “go”. Current handoff: recon/b5c2_results.md and
b5c2_checkpoint_evidence.md / b5c2_evidence_index.md. B5a remains later-unit
sequence authority. Git remains user-managed on path-b5 at6f5310d with pending
B5b/B5c1/B5c2 files preserved; no Git mutations authorized.

B5c2 adds three animated checkpoints (IDs796/798/799), hero-only once activation,
latest checkpoint and stored respawn coordinates, mixed source-order registration,
terminal notices, drawing and appended --session-trace columns. Sleep/wake/idle
transitions use fresh evidence; random idle uses recovered arithmetic with explicit
portable subset seed1 (original shared seed/other consumers unknown). Reentry
preserves activation/phase. R still creates a fresh session, not death/restart.
Final Debug build and full29/29 tests PASS; focused7/7 PASS. Checkpoint corpus101
checks cover all authored coordinates, endpoint numbers, repeated/ordered contacts,
strict bounds, offscreen/reentry/reset, mixed first64 capacity and draw placement.
Activated fixture600-tick session/RNG traces agree at five simulated rates; CLI
1000-tick real-map traces agree and preserve accepted hero projection exactly.
That demonstration collects4/80 points but reaches no checkpoint. Fresh Ghidra
bundle b5c2_evidence_04.json53 queries,30 exact saved queries reproduce; session
closed without edits. No graphical/original run, installation/host/Git changes.
Graphical pickups/checkpoints, original RNG/camera and death/respawn persistence
remain unresolved. Next proposed unit B5d1 water/fall/damage needs separate
approval. Death/restart is B5d2; HUD/audio/saves B6 and Android B7 unstarted.
Stop at B5c2 completion.

Previous B5c1 handoff (historical): B4, B5a, B5b and B5c1 are DONE. B5 remains
OPEN. User approved B5c1 with “go”; pending B5b work on path-b5 at6f5310d
was preserved. Git remains user-managed; no Git mutations are authorized.
Current handoff: recon/b5c1_results.md, plus b5c1_contact_evidence.md and
b5c1_definition_index.md. B5a remains the later-unit sequence authority.

B5c1 adds181 animated static pickups (148 small,29 big,1 health,3 stars),
a portable LevelSession with one hero, score/health/star state, source-indexed
collection events, spatial registration/activity and once-only lifecycle.
Hero object contacts run before static WRF solving/integration. Serialized
bounds feed grid/activity; bonus.ini animation bounds feed interaction.
Normal parallax1 grid51x12 visits y/x cells with source order per cell and dedup.
Camera remains the B4 portable follow policy; all other actors are excluded
from this supported projection. R starts a fresh session, not death/restart.
CLI --trace preserves B4 columns; --session-trace includes actor phase/flags,
registration and event IDs. Normal CLI draws pickups and prints collection totals.

Final Debug build and full27/27 tests PASS; focused session tests cover181
once-only collections over64/64/53 contacts, all numeric effects, authored
viewport edge/nextafter, grid order/dedup, offscreen freeze/removal and reentry,
no respawn, and explicit nearest/even conversion. Full session traces agree at
five simulated render schedules. CLI1000 ticks collect4 pickups/80 points;
hero projection is byte-identical to accepted B4/B5b baseline including roll.
Fresh evidence: parent b5c1_evidence_03.json44 records, contact exports05/06
98+11 records. Both Ghidra sessions closed without annotations or saved edits.
No original/graphical run, installation, host changes, escalation or Git changes.
Graphical pickup presentation is implemented but not visually accepted yet.
Verification and limitations: recon/b5c1_verification.json and b5c1_results.md.
Next proposed unit: B5c2 checkpoints, requiring separate approval. Stop here.

Path B was selected on 2026-11-02: behavior-equivalent portable C++17 with
Android as the primary target and desktop Linux for development. Historical
Phases 0–5a remain complete; B0 (documentation transition) is complete.
Read AGENTS.md, NOTES.md, this file, then recon/path_b_transition.md.
B1 Linux asset viewer is DONE. Implementation is in port/ on path-b1 (started
clean at a7cd2e8). Finalization configure/build passed; CTest 2/2 passed:
293 synthetic checks and 2,934 corpus checks, including all 2,023 JPEG/TGA/GIF
images and 907 mask pairs. The user reported normal WSLg X11 graphical smoke
PASS at 800×600, 1200×600, 600×900 and 1024×768, with clean exit. GLES 3.2,
Mesa 26.0.8, llvmpipe, max texture 16384. llvmpipe is software rendering;
GPU acceleration is not established. This external pass resolves the visible
acceptance blocker. Earlier offscreen resize and sandbox X11 failures remain
historical evidence; causes unknown. Manual clicks/physical high-DPI display
behavior were not separately reported; coordinate conversion is tested.
Read recon/b1_completion.md (current authority), then recon/b1b_results.md for
history. B2 resource foundation is DONE (2026-11-03), implemented in port/ on
path-b2 at base cddcabb. Read recon/b2_completion.md for current resource
interfaces, evidence limits, tests and missing-asset ledger. TinyXML2 11.0.0
is installed (distribution 11.0.0+dfsg-1build1); no Codex installation occurred.
B2 covers bounded DTM, CP1251, INI, manifest/XML comparison, cached images and
headless inspection. Final build and CTest 5/5 PASS; full Python comparison
agrees on 4,939 canonical records, and DTM/XML has zero differences.
Two explicit image paths are missing: welcome_board and
battons (full paths in completion report). Inspector --validate reports these
and exits 1; corpus tests assert the exact ledger. Resource-backed visible
smoke remains unverified: sandbox X11 initialization failed after decoding.
B1's external graphical pass is unchanged. B3 was approved and implemented on
path-b3 at base e62c195 (2026-11-03). B3 is DONE: Debug build and all 13 tests
PASS; user subsequently reported the graphical smoke test passed and controls
work fine. This is user-reported acceptance, not a Codex-observed graphical run.
The earlier sandbox "x11 not available" failure remains historical evidence.
Read recon/b3_completion.md (current authority), recon/b3_results.md,
recon/b3_map_evidence.md and the full map1-1 coverage
ledger. It accounts for all 3,730 records: 206 decoded metadata, 3,053
provisional static candidates and 471 skipped instances (462 derived bodies
and nine secondary-image paths). Layer geometry/parallax has fresh Ghidra
evidence; lighting, batching, sampling and wrapping remain provisional.
No installation, host changes, escalation, Git commits or branch
changes are authorized inside Codex; the user handles Git manually.

B4 was authorized with “go” and implemented on path-b4 (2026-11-03).
Final Debug configure/build PASS without warnings; full CTest20/20 PASS.
Original B4 authority: recon/b4_results.md plus b4_timing_evidence.md,
b4_collision_evidence.md, b4_animation_evidence.md and b4_movement_evidence.md.
port/build/alexgordon_hero provides the normal hero/static-WRF map1-1 slice,
keyboard movement/jump/double jump, eight clips, player-layer insertion and
portable follow camera. Fixed100Hz normal simulation is now evidence-supported.
Per-tick physics and animation traces match at simulated30/60/100/120/144Hz
render schedules; these are not GPU measurements. Static contact ordering,
camera, detailed state/effect behavior and x87 precision have documented limits.
B4 visible smoke failed in sandbox with “x11 not available” (historical).
User subsequently reports smoke PASS and interactive behavior working except
the double-jump roll animation does not complete; double-jump movement works.
B4 remains OPEN for correction acceptance, not general display acceptance.
User approved the correction plan with “go”. The missing tick-driven rotation
and centered pivot are now implemented; see recon/b4_roll_correction.md (latest
handoff) and NOTES.md §11.14. Focused5/5 and full20/20 tests PASS. All old
1000-tick trace columns are unchanged; new angle traces agree at five simulated
render rates. User visual recheck of the rebuilt roll remains required before
closing B4. Existing B4 authorization persists; no B5 work authorized.
Fresh REA export b4_roll_evidence_01.json retained; session closed without
annotations or retained edits.

Latest user report (2026-11-04): viewer window does not open; terminal output
reaches X11/GLES context creation and controls without an error. Source review
found the first draw/swap was gated on keyboard focus. hero_main now presents
before checking focus and keeps drawing while unfocused with gameplay paused.
Rebuilt without warnings; focused5/5 regressions PASS, including cross-rate
traces (recon/b4_window_build.log, b4_window_tests.log). This is a candidate
fix; host visibility remains unverified. Retry the same normal terminal command
and capture the new initial-frame/drawable/flags lines if still invisible.
No GUI launch/host changes attempted; historical sandbox X11 failure is distinct.

Follow-up: user reports no visible window and WARN:COPY MODE. Local Weston log
confirms shared-memory open Input/output error and copy-warning enabled;
WSLg1.0.73.2. Leading diagnosis is WSLg transport failure (Microsoft WSLg
issue1456/discussion312); see recon/b4_wslg_display_diagnostic.md. Suggested
external step: save WSL work, `wsl --shutdown` from Windows PowerShell, reopen
Ubuntu, retry. No shutdown or host changes performed. If persistent, obtain
WSL version and new startup output, then recheck logs; no guaranteed fix claimed.

Fresh corrections F-074/F-075 supersede the earlier statements where relevant:
0x5892b0 unconditionally probes basename TGA then JPEG, even with an explicit
extension; the two historical B2 exact-path misses have existing JPG bases/GIF
masks and resolve through this behavior. B2 ResourceStore keeps its explicit
path policy; its test ledger is historical policy coverage, not proof of missing
original runtime resources. 0x408880 layer names are variable NUL strings after
the 30-byte prefix, not fixed32 fields. Full evidence: recon/b3_evidence_04.json.
REA was closed without annotations or saved-database edits.

Key conclusions so far (details and evidence in NOTES.md):
- The exe is a plain MSVC 2005 C++ build, not packed. Built June 2008.
- The framework is pre-1.34, labeled between 1.30 and 1.33, with documented deviations.
  SexyAppBase is the 1.33 layout plus four extra bytes at about +0x564.
  Sexy::Image has 4 extra virtuals (slots 17 to 20, names unknown).
- The game ships 2,364 loose files. There is no .pak.
- Formats are documented in recon/phase3_formats.md (Resources.dtm, .map, .wrf,
  .ini, save files).
- Nothing in src/ has ever been compiled. The entire src/ tree, including its
  framework copy and README.md, is frozen reference material.

## Selected architecture and verification

- New code goes in port/, using C++17, SDL2, direct GLES 2.0 rendering and CMake.
  Proposed support libraries: SDL2_image, SDL2_mixer with Ogg, and TinyXML2.
- Preserve 800×600 logical coordinates and aspect ratio; decouple simulation
  from rendering. 100 Hz is a provisional shell default, not proven gameplay
  timing. Recover timing before validating movement.
- Use new versioned portable saves; defer legacy-save import. First Android
  build uses locally staged user-supplied assets in app-private device storage.
- Configure desktop assets with --asset-root pointing to the game root below,
  or ALEXGORDON_ASSET_ROOT as fallback. Never write to that directory.
- Use existing parsers as development oracles, not Android dependencies. Some
  scripts overwrite historical reports: inspect side effects before running.
- Distinguish structure checks, compilation, tests, and behavior comparison.
  No original execution is authorized; runtime equivalence is not established.

## Correction precedence

Read phase4b/4c/4d/4e corrections and phase5a_evidence before using older claims.
Phase 5a corrects sObject geometry and completes DTM B/C readers; Phase 4e
supersedes Phase 4d's layout/ZYLOM claims; Phase 4b retracts the missing dialog
callbacks. Historical NOTES summaries and old handoffs may retain stale claims.
See NOTES.md §11 and the transition report for the current interpretation.
For B3 map bodies and image probing, recon/b3_map_evidence.md takes precedence
over phase3_formats §1.4/3.5 and earlier B2 absence interpretations.

## What is NOT in the repo (recreate locally)

- AlexGordon.exe: copy from your own game copy into the project root.
  SHA-256 must be 425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b
- sexy/: git clone https://github.com/LolHacksRule/sexy
- sexy133/: git -C sexy worktree add ../sexy133 b2daf5a
  (after restoring from a bundle, run git worktree prune first)
- Game data folder (read-only):
  /mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS
- extracted/: unused (no .pak)

## Tools and setup

- B1b verified GCC 15.2.0, CMake 4.2.3, Ninja 1.13.2, pkg-config 2.5.1,
  SDL2 2.32.10, SDL2_image 2.8.8, EGL/GLES development packages. Original
  game assets remain accessible on a read-only /mnt/c mount.
- B1 needs a modern C++17 compiler, CMake, SDL2/SDL2_image and GLES development
  libraries. Audio/XML dependencies can be introduced at their milestones.
- Present exact dependency versions and install commands for approval before
  installation. Do not download dependencies implicitly at configure time.
- Android SDK/NDK, Gradle and device setup belong to B7, not this transition.
- REA/Ghidra 12.1.4 and its JDK are needed only for focused binary questions.
  Use existing reports first; do not reinstall or reconfigure working tools.
  Database/project changes require approval. No broad RE or startup reanalysis.
- VS2005/2008 is relevant only to the frozen matching reconstruction, not B1.

## How to restart

1. Read the context and correction precedence above; inspect git status/diff.
2. Inspect branch/status read-only; user handles checkpoint/branch operations.
   Preserve existing B1b implementation and reports; no Git mutations in Codex.
3. B1/B2/B3 complete. Read recon/b3_completion.md and fresh corrections.
   Preserve prior reports and external smoke provenance. Builds stay under
   port/build. B3 visible acceptance is user-reported; original runtime
   equivalence and renderer-specific measurements are not established.
4. B4 through B5f1 are DONE. Read NOTES.md §11.24 and recon/b5f1_results.md;
   consult b5a_results.md only for the remaining B5 sequence. Preserve pending
   implementation/evidence and historical traces. Do not repeat completed hero,
   lifecycle, turtle, combat or entrance investigations. B5f2 needs approval.
5. Preserve B2 exact-path tests but use the fresh map image resolver for B3.
   Do not confuse policy-specific misses with absent runtime resources. All
   map1-1 candidate images currently resolve. Consult saved/new evidence before
   focused REA; do not regenerate historical outputs or reopen Ghidra by default.
6. Keep all39 CTest entries, including entrance completion and every prior
   regression. Git remains user-managed. Stop at B5f1 completion; B5f2 needs
   approval. Android and the complete-level route milestone remain unstarted.

## Never commit

The exe, game assets, extracted files, DLLs, or any API keys or login tokens
(~/.codex, ~/.config/opencode).
