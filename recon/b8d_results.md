# B8d Results — Water, Particles & Special Rendering Effects (2026-12-09)

## 1. Summary

Implemented **B8d** on `work` profile (`path-b8`):
- **Scene registration (`port/src/scene.cpp`):** Registered `205` (`cWaterfall`), `210` (`cBlinkLight`), `214` (`cEffectSource`), and `1120` (`cBubbleSource`) alongside existing `204` (`cSkewTile`) and `1127` (`cWaterCaustic`).
- **`effects_core` (`port/include/alexgordon/effects.hpp`, `port/src/effects.cpp`):**
  - `SkewTileActor` (`204`): sinusoidal sway (`tags 80..83`) + hero-overlap damped spring (`tags 84..90`) + corner-pair deformation (`tag 79`, mirror flags `0x80`/`0x100`, repeat `0x200`).
  - `WaterfallActor` (`205`): UV-scaled & angle-scrolling waterfall quad (`tags 92..96`, `repeat = true`).
  - `BlinkLightActor` (`210`): oscillating RGBA/alpha modulation (`tags 53`, `155`, `156`, additive blend flag `0x10`).
  - `WaterCausticActor` (`1127`): parallax-coupled oscillating UV caustics (`tags 53`, `54`, `93..95`, `repeat = true`).
  - `ParticlePool`: bounded visual-only particle/emitter system (`kMaxParticles = 512`, `kMaxEmitters = 128`, independent LCG visual RNG) supporting `BubbleSourceActor` (`1120`, 3 emitters), `EffectSourceActor` (`214`, 2 emitters), and B8c2/B8c3 deferred bursts (`BombExplosion`, `MineBlast`, `TrapTrail`, `WoodDebris`, `StoneDebris`).
  - `cBubble` (`0x456a60`..`0x456f60`) confirmed to have `0` map instances and no runtime spawner in `cBubbleSource`.
  - `Image` fork virtuals (`0x4d2130`..`0x4d2270`) confirmed to be D3D quad/triangle/mesh draws with no FBO/render-to-texture requirements; `QuadRenderer` remains sufficient without extension.
- **Session & renderer integration (`port/include/alexgordon/level_session.hpp`, `port/src/level_session.cpp`, `port/src/hero_main.cpp`):**
  - `LevelSession` owns, resets, ticks, and triggers particle bursts on `EffectsScene` (`session.effects()`), while `hero_main.cpp` `draw(...)` appends `session.effects().quads(camera)` alongside `water.quads(...)` (preserving `session_corpus` sole-hero quad contract).

## 2. Verification

- **Build (`recon/b8d_build.log`):** `python3 tools/dev.py build` PASS with `0` warnings (`-Wall -Wextra -Wpedantic`).
- **Focused (`effects_tests`):**
  - `effects_unit` PASS (`4` checks: bounded `kMaxParticles`/`kMaxEmitters`, `reset()`, malformed `AssetSource` rejection).
  - `effects_corpus` PASS (`719` checks across all 51 maps: exact counts `201:12`, `202:31`, `203:19`, `204:3846`, `205:44`, `210:505`, `214:1`, `1120:44`, `1127:20`, finite quad coordinates/UVs, and `LevelSession` + `EffectsScene` reset determinism).
- **Full regression (`recon/b8d_tests.log`):** `python3 tools/dev.py test` **74/74 CTest PASS** in `1216.72s` (including `effects_unit`, `effects_corpus`, `water_corpus`, `session_corpus`, `hero_trace_rates`, `level_catalog_corpus`).

## 3. Provisional & Open Items

- Particle presets (`BombExplosion`, `MineBlast`, `TrapTrail`, `WoodDebris`, `StoneDebris`, `BubbleSmall`/`Big`, `EffectGlow`/`Spark`) reproduce the `cParticleSystem` (`0x4315e0`–`0x432650`) pool/emitter architecture; exact per-emitter INI/constant tuning and subjective visual fidelity on desktop GUI (`python3 tools/dev.py run`) remain provisional/pending visual inspection.
- **Next:** **B8e** (deferred B6 audio fidelity: distance attenuation/panning, music playlists/fades, water ambience, and remaining object/animation cues).
