# B8g Results: Cross-Platform Regression & Offline Android APK Rebuild

**Date:** 2026-12-10  
**Profile:** `work` (`path-b8`)  
**Status:** **OPEN (automated desktop & offline Android APK verification PASS; pending user desktop & phone acceptance)**

---

## 1. Implemented Changes

- **51-Map Corpus & Multi-Rate Regression (`port/tests/b8g_corpus_regression.cpp`, `port/CMakeLists.txt`):**
  - Added `b8g_regression_unit`: verifies `Settings` v1 (8-byte RU) / v2 (9-byte EN) and `PortableSave` v1 / v2 / v3 (`shop_coins`, `shop_tiers`) encode/decode round-trips.
  - Added `b8g_regression_corpus`:
    - Decodes `data/maps/map.map` and all 50 playable levels (`map1-1`..`map5-10`) via `decode_object_scene` and verifies **0** unsupported `typeId`s.
    - Constructs `LevelSession`, `LevelScene`, `WaterScene`, `GameplayAudio`, and `GameplayHud` on every level, ticks 10 steps, projects spatial audio + ambient loops, and renders HUD in both `Language::Russian` and `Language::English` with **0** missing glyphs.
    - Verifies deterministic multi-rate simulation (`30 / 60 / 120 Hz`, `100` ticks) across 9 representative levels spanning Worlds 1–5 + bonus/wave modes (`map1-1`, `map1-5`, `map1-7`, `map2-1`, `map2-10`, `map3-1`, `map4-1`, `map5-1`, `map5-10`).
    - Verifies `PortableSave` v3 snapshot/restore round-trip on `map5-10.map`.
- **Android Packaging & Build Script (`port/platform/android/app/build.gradle`, `tools/android_build.sh`, `port/src/hero_main.cpp`):**
  - Bumped `versionCode` `4 -> 8` and `versionName` `'0.1-b7e' -> '0.1-b8g4'`.
  - Added `-DCMAKE_CXX_FLAGS_DEBUG=-O2 -g` to `build.gradle` for fast Android boot & gameplay while preserving debug symbols.
  - Guarded desktop `SDL_SetWindowFullscreen` calls with `#ifndef __ANDROID__` in `hero_main.cpp` so Android stays in immersive fullscreen on first run.
  - Added Ubuntu `/usr/lib/jvm/java-21-openjdk-amd64` fallback to `tools/android_build.sh` alongside `/usr/lib/jvm/java-21-openjdk`.
- **B8g2/B8g3 Runtime Fixes (`port/include/alexgordon/quad_renderer.hpp`, `port/src/quad_renderer.cpp`, `port/src/effects.cpp`, `port/src/hero_animation.cpp`, `port/src/hero.cpp`, `port/src/hero_level.cpp`, `port/include/alexgordon/level_session.hpp`, `port/src/level_session.cpp`, `port/src/hero_main.cpp`):**
  - `effects.cpp` / `quad_renderer.hpp/.cpp`: Binary-verified `cWaterCaustic::Draw` (`0x435c70`, `recon/b8g3_caustic_insns.json`) + `D3DInterface::SetupDrawMode` (`0x4b2fa0`, `recon/b8g3_setup_draw_mode.json`): `cWaterCaustic` (`1127`) uses `drawMode = 3` (`D3DBLEND_DESTCOLOR = 9`, `D3DBLEND_SRCCOLOR = 3` -> `2 * src * dst`), not additive (`1`). Added `DrawQuad::modulate2x` (`glBlendFunc(GL_DST_COLOR, GL_SRC_COLOR)`) and set `q.modulate2x = true` on `cWaterCaustic`.
  - `hero.cpp` / `hero_level.cpp`: Fixed instant crash on stationary rope/stair cling (`HeroSimulation::movement` had set `animation_speed = 0.0f`, which threw in `HeroAnimationPlayer::set_speed`); now keeps `animation_speed = 1.0f` and skips `player_.tick()` while stationary on a rope/stair.
  - `level_session.cpp`: Binary-verified `cStair::Draw` (`0x474f80`) + quad helper (`0x4019d0`, `recon/b8g3_quad_helper.json`): fixed 90-degree rotated rope ribbon vertices so `u=0..1` runs along `prev->cur` (matching `18x9` horizontal `rope.jpg`/`_rope.tga`) and `v=0..1` runs across the `±5` px width with mitered joints, and detected ropes via `(tag100 & 1) == 0`.
  - `hero_animation.cpp` / `level_session.hpp/.cpp` / `hero_main.cpp` / `quad_renderer.cpp`: Loaded `"stair"`/`"v_rope"`/`"h_rope"`/`"d_rope"`, airborne rope latching + `250 ms` `climb_cooldown_`, `Space`-only jump while climbing, `QuadRenderer` draw batching + cached uniforms, and `LevelSession::quads` viewport culling.
- **B8g4 Runtime Fixes (`port/include/alexgordon/platforms.hpp`, `port/src/platforms.cpp`, `port/src/enemies.cpp`, `port/include/alexgordon/hero.hpp`, `port/src/hero.cpp`, `port/include/alexgordon/hero_level.hpp`, `port/src/hero_level.cpp`, `port/include/alexgordon/level_session.hpp`, `port/src/level_session.cpp`):**
  - `level_session.cpp` / `enemies.cpp`: Removed the bogus `ready_enemies` (`EntrancePhase::Open`) guard that froze all B8c2 enemies, B8c3 hazards, and B8d effects during `SessionPhase::Playing` (fixing `map1-3` fishes never moving or falling offscreen after defeat), and enabled vertical sine bobbing for `distance == 0 && bob_amp != 0` `cFishWarrior` instances.
  - `platforms.hpp/.cpp` / `level_session.cpp`: Sorted `cStair` (`1109`) folder children by parent `cFolder` `tag 48` (`1=X`, `2=Y`) to eliminate 480–640 px criss-cross stretched rope segments, and used node `GetCenter()` (`+0x70`) in `cStair::Draw` (`0x474f80`).
  - `hero.hpp/.cpp` / `hero_level.hpp/.cpp` / `level_session.hpp/.cpp` / `platforms.cpp`: Implemented binary-verified `cHero::UpdateOnStair` (`0x41e010`, `recon/b8g4_0x41e010.json`) & `0x41dc70` (`recon/b8g4_0x41dc70.json`) vertical rope pendulum swinging (Left/Right drive + gravity restore + tangential jump-off momentum + dynamic rope node bending/relaxation per `0x475520`) and horizontal/diagonal rope traversal (`h_rope`/`d_rope` + 30 px midpoint sag).

---

## 2. Automated Verification

- **Desktop Build (`recon/b8g_build.log`):** `python3 tools/dev.py build` PASS with **0** compiler warnings.
- **Focused B8g4 Regression:** PASS (`b8g_regression_unit`, `b8g_regression_corpus` `353.56s` in `recon/b8g4_tests.log`, `platforms_unit`/`corpus`, `enemies_unit`/`corpus`, `hazards_unit`/`corpus`, `effects_unit`/`corpus`, `session_corpus`, `water_corpus`, `hero_trace_rates`, `hero_unit`, `hero_animation_unit`, `audio_unit`); prior full `78/78` CTest PASS (`recon/b8g_tests.log`).
- **Desktop Graphical Smoke:** `python3 tools/dev.py smoke` PASS (`304` `QuadRenderer` checks, `recon/b8g4_smoke.log`).
- **Android Importer (`recon/b8g_import_tests.log`):** `python3 tools/test_b7c_import.py` **15/15** PASS in `2.213s`.
- **Offline Android Debug APK (`recon/b8g_apk_build.log`):** `bash tools/android_build.sh --offline` PASS (`8s` incremental, NDK `28.2.13676358`, `arm64-v8a`, `BUILD_TESTING=OFF`, `0` project warnings).
- **APK Checker (`recon/b8g_apk_check.log`, `recon/b8g_apk_verification.json`):** `b7b_verify_apk.py` PASS: asset-free, 6 uncompressed `arm64-v8a` shared libraries (`libSDL2.so`, `libSDL2_image.so`, `libSDL2_mixer.so`, `libtinyxml2.so`, `libmain.so`, `libc++_shared.so`), 16 KiB ELF/ZIP alignment, API `26/35`, no runtime permissions, `ImportActivity` launcher, `SDL_main` + `Java_org_alexgordon_study_GameActivity_nativeAudioFocus` exports.
- **APK Signature (`recon/b8g_apk_signature.log`):** `apksigner verify --verbose` PASS (v2 scheme, 1 signer).
- **Artifact:** `port/platform/android/app/build/outputs/apk/debug/app-debug.apk`  
  **SHA-256:** `49c49ab8a4ab24d5c3d199785067d9eb7d842153d774ebe274cbfb55e945f6c8`

---

## 3. Remaining Manual Acceptance

Follow [b8g_device_acceptance.md](b8g_device_acceptance.md) for:
1. Desktop visual & audible sign-off (`python3 tools/dev.py run`).
2. Android phone in-place update (`versionCode 7 / 0.1-b8g3`), B8 UI/gameplay/touch check, and deferred B7e step 5 (real audio-focus interruption).
