# B8e Results — Deferred B6 Audio Fidelity (2026-12-09)

## 1. Summary

Implemented **B8e** on `work` profile (`path-b8`) from [b8e_evidence.md](file:///home/user/re/alexgordon/recon/b8e_evidence.md) (synthesized from `recon/b6f_evidence_03.json` and `data/sound/sound.ini` / `data/objects/hero/cat.ini`):

- **Spatial Audio & Sound Catalog ([audio.hpp](file:///home/user/re/alexgordon/port/include/alexgordon/audio.hpp), [audio.cpp](file:///home/user/re/alexgordon/port/src/audio.cpp)):**
  - Extended `SoundClip` and `SoundCatalog` to parse `min_vol` (default `0.0`), `range` (default `400.0`), and `pan_range` (default `400.0`) alongside `vol` and `pan` (`0x4964d0`).
  - Added `compute_spatial_mix(clip, dx, dy)` implementing the binary's squared-distance cull (`dist_sq > range_sq`), linear-in-`dist_sq` gain attenuation toward `min_vol`, and clamped stereo panning (`0x496b60`) mapped to `Mix_SetPanning`.
  - Extended `AudioBackend` / `DeviceAudio` / `SilentAudio` with `effect_at(key, dx, dy)`, `music_fade(path, fade_ms)` (`Mix_FadeInMusic`), and bounded looping channel management `set_loop(slot, key, active, ...)` (paused/resumed/cleared cleanly alongside one-shots).
- **World-Position Threading & Additional Cues ([level_session.hpp](file:///home/user/re/alexgordon/port/include/alexgordon/level_session.hpp), [level_session.cpp](file:///home/user/re/alexgordon/port/src/level_session.cpp), [gameplay_audio.hpp](file:///home/user/re/alexgordon/port/include/alexgordon/gameplay_audio.hpp), [gameplay_audio.cpp](file:///home/user/re/alexgordon/port/src/gameplay_audio.cpp), [hero_main.cpp](file:///home/user/re/alexgordon/port/src/hero_main.cpp)):**
  - `LevelSession` records `PositionedSound` entries for platform, enemy, and hazard cues plus `PickupEvent::position` and `CombatEvent::position`; `audio_tick(...)` passes hero listener coordinates and `air`/`maximum_air`.
  - `GameplayAudio` adds `advance_spatial(...)`, `loops(...)` (`HERO_WATER_IDLE` while `swim_idle`, `HERO_AIR_CHARGE` while air recharges), `HERO_WATER_DROP` on water entry, and `cat.ini` periodic cues `HERO_STAIR` (`260 ms`), `HERO_ROPE` (`260 ms`), and `HERO_AIR_WARNING` (`500 ms`).
  - `hero_main.cpp` dispatches positional vs. centered cues, updates `water_idle`/`air_charge` loops, and uses `500 ms` `music_fade` on track transitions.

## 2. Verification

- **Build (`recon/b8e_build.log`):** `python3 tools/dev.py build` PASS with `0` warnings (`-Wall -Wextra -Wpedantic`).
- **Focused (`audio` CTests):** `audio_unit`, `audio_corpus`, `audio_decode_corpus`, and `audio_unavailable_device` PASS (`4/4` in `20.77s`).
- **Full regression (`recon/b8e_tests.log`):** `python3 tools/dev.py test` **74/74 CTest PASS** in `1209.05s` (including `audio_unit`, `audio_corpus`, `audio_decode_corpus`, `audio_unavailable_device`, `hero_trace_rates`, `session_corpus`, `level_catalog_corpus`).

## 3. Provisional & Open Items

- `HERO_WATER_DROP` on `in_water` false→true, `500 ms` `Mix_FadeInMusic` transition duration, deterministic per-world `LevelCatalog` track selection (vs. original RNG track shuffle `0x47f160`), and independent audio RNG remain documented portable policies.
- Subjective audible playback on desktop GUI (`python3 tools/dev.py run`) remains pending user review.
- **Next:** **B8f** (English localization & remaining UI/menu/shop flow) pending user go-ahead.
