# B8b Multi-Level Loading, Map Modes, Progression & Save v2 Results — 2026-12-08

## 1. Scope & Evidence

- **Binary evidence:** [b8b_progression_evidence.md](b8b_progression_evidence.md) (`recon/b8b_evidence_01.json`..`17.json`), plus `ev_181de919faf55e9743937f792152ae3b60246c27ebb30108edaab825d962e081` (`0x4101c0` / `0x5f0380..0x5f042c` pickup table from `recon/b5c1_evidence_02.json`).
- **Profile:** `work` (`path-b8` branch).

## 2. Implemented Changes

1. **All 19 pickup kinds (`0..18`):**
   - `port/src/pickups.cpp`, `port/src/pickup_effects.cpp`, `port/src/gameplay_audio.cpp`, `port/src/hero_main.cpp`: expanded from `{0,1,12,13,18}` to all 19 verified kinds (`coin_small`..`lucky_star`), with HUD arrival targets, `bonus.ini` sound mappings, and labels.
   - `port/tests/pickups.cpp`: updated negative checks to kind `19` and verified all 19 kinds load on the corpus (`780` checks PASS).
2. **Multi-level `LevelSession` & map modes:**
   - `port/include/alexgordon/turtles.hpp`, `port/src/turtles.cpp`: added `skip_other_variants = false` parameter to `decode_turtle_spawns` so non-turtle `cWarrior` variants (`tag 145 != 7` or `tag 55 != 0`) are skipped during multi-level `LevelSession` load until B8c2.
   - `port/include/alexgordon/level_session.hpp`, `port/src/level_session.cpp`: enabled `save_supported_` for all loaded levels; implemented `map.header[1]` collection-goal completion and `map.header[2]` bonus countdown (`bonus_ticks_remaining_`), plus `map.header[5]` wave-spawn mode sorted by `(tag 157, original_index)` with `map.header[4] * 10` tick lifetime; allowed `cFolder`-parented actors (`parent_ref != 0` with `cFolder` parent).
   - `port/src/entrance.cpp`: supported nested `cFolder` parents and unfoldered adjacent `cEntrance` + `cEntranceFlag` pairs (as in `map3-7.map`).
   - `port/src/scene.cpp`: added `case 211:` (`cMapPoint`) to `known_object()`.
3. **Overworld level catalog & progression:**
   - `port/include/alexgordon/level_catalog.hpp`, `port/src/level_catalog.cpp`: decodes all 50 `cMapPoint` (`type 211`) nodes from `data/maps/map.map` (`world` 1–5, `level`, `stars_required`, `bonus`, `theme1..5.ogg` / `bonus.ogg`), plus `find_level_by_path`, `next_normal_level`, `is_level_unlocked`, and `record_level_completion`.
4. **Versioned portable save v1 + v2:**
   - `port/include/alexgordon/portable_save.hpp`, `port/src/portable_save.cpp`: extended `PortableSave` with `map_path`, `total_stars`, and `completed_levels`. Emits version `1` for default `map1-1` saves (preserving byte-for-byte B6d/B7 compatibility) and version `2` for multi-level/progression saves; validates `map_path` and `completed_levels`.
   - `port/tests/portable_save.cpp`: added v2 roundtrip, truncation, corruption, and validation tests (`539` checks PASS).
5. **Interactive multi-level flow & music:**
   - `port/include/alexgordon/player_flow.hpp`, `port/src/player_flow.cpp`: added `FlowAction::NextLevel` / `FlowEffect::NextLevel` on `FlowScreen::Completed`.
   - `port/src/hero_main.cpp`: loads `LevelCatalog`, reloads `ActiveLevel` on `NextLevel` or cross-level `Load`, passes `(world, level)` to `hud_state`, and selects `theme1..5.ogg` / `bonus.ogg`.
6. **Multi-level regression tests:**
   - `port/tests/level_catalog.cpp`, `port/CMakeLists.txt`: `level_catalog_unit` and `level_catalog_corpus` (`31` checks PASS), loading and ticking all 50 levels (`map1-1`..`map5-10`), verifying `map1-7.map` (`header[1]=1`), `map2-10.map` (`header[5]=1`, wave order & 5-rate determinism), and `map1-2.map` v2 save/restore.

## 3. Verification

- **Build (`python3 tools/dev.py build`):** PASS, zero warnings ([b8b_build.log](b8b_build.log)).
- **Full CTest (`python3 tools/dev.py test`):** `66/66` PASS in `278.68s` ([b8b_tests.log](b8b_tests.log)), including `hero_trace_rates`, `checkpoint_corpus`, `session_corpus`, `portable_save_unit`/`corpus`, `pickup_unit`/`corpus`, `level_catalog_unit`/`corpus`.

## 4. Provisional Policies & Deferred Items

- **`map.header[1]` / `header[5]`:** `header[2]` bonus countdown completes the level as `SessionPhase::Completed`; `header[5]` cycles `cStaticCoin` activation rather than spawning `cDynamicCoin` (`1118`, deferred to B8c2).
- **World/level unlock & overworld:** Sequential normal progression + world-end/star-gated bonus unlocks; `mnMapMenu` interactive overworld screen (`0x4a7590`) and `cGame` score-screen bonus tally (`0x47ff00`) remain deferred to B8f.
- **Remaining B8 queue:** B8c (enemies/platforms/hazards), B8d (water/particles/effects), B8e (audio fidelity), B8f (English localization + remaining DTM menus), B8g (cross-platform/Android verification).
