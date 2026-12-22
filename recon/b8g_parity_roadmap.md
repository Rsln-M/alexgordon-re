# Alex Gordon Port — Full-Decompilation Parity Roadmap (PC-First → Android-Last)

**Date:** 2026-12-14  
**Branch:** `path-b8`  
**Policy:** Zero guessing / zero `.ini`-only approximations. For every class in a milestone:
1. Disassemble its `ReadTag` switch/jump table (`rea instructions`) so every tag ID → struct offset is proven.
2. Decompile every vtable method AND every non-trivial state-machine helper (`rea decompile`) into `recon/`.
3. Rewrite the portable C++ simulation/rendering in `port/src/` directly from the decompiled C logic while keeping the portable SDL2 + GLES2 + Android architecture.

## Milestone Queue

| Milestone | Scope | Status |
|---|---|---|
| **M1** | `cSpike` (`206`) & `cTrap` (`1113`) visibility + `cTrap::ReadTag` (`0x449f40`) jump-table fix + `cPressUnit` (`1110`) draw verification | **DONE** (`2026-12-14`) |
| **M2** | **All Enemies & Projectiles (PC):** Full decompilation & rewrite of `cWarrior` (all 17 states + `0x44e6e0`–`0x44ee90` + `ReadTag`/`Contact`), `cFishWarrior` (`0x443670`–`0x4438a0` + `ReadTag`), `cBombBird` (`0x43bab0`–`0x43da30` + `ReadTag`), and `cBullet` (`0x43e550`/`0x4401e0`) | **DONE** (`2026-12-14`) |
| **M3** | **Hero Ropes & All Interactive Platforms (PC):** Full binary audit & rewrite of vertical/horizontal/diagonal ropes (`cHero` `0x41dc70`/`0x41e010`/`0x41da50`/`0x41ebb0`/`0x41ed40`), `cStair`, `cElevator`, `cJumpad`, `cJumpadBack`, `cBox`, `cFallSurface`, and `cDestroySurface` (including every `ReadTag` jump table) | **DONE** (`2026-12-14`) |
| **M4** | **Remaining Hazards Audit + Environments, Water & Particles (PC):** Full `ReadTag`/helper audit of `cRollingBarell`, `cRollingStone`, `cMine`, `cPressUnit`, plus `cWater*`, `cSkewTile`, `cWaterfall`, `cBlinkLight`, `cSpike` fire/lava emitters (`DAT_0062b920..30`), and `cParticleSystem` (`0x42ca60`/`0x429b00`) | **DONE** (`2026-12-14`) |
| **M5** | **Audio & Campaign/Level Rules Parity (PC):** `[snd_step]`/`[snd_run]` footsteps, exact music/SFX triggers, `header[1]` bonus mode, `header[5]` wave mode, pickups, checkpoints, entrances, and `--unlock-all` CLI flag | **DONE** (`2026-12-15`) |
| **M6** | *(Optional — confirm with user after M5)* **Original DTM-Driven UI (PC):** Reconstruct original animated `Resources.dtm` screens (`CMapMenu`, `CShopMenu`, `CSlideMenu`, `CFinalMenu`, `CLevelUp`, `sSprite*`) while keeping RU/EN localization | **NOT STARTED** |
| **M7** | **Android APK & Touch Control Adaptation (after PC sign-off):** Rebuild offline `arm64-v8a` APK (`versionCode 9`) from shared `port/` core and tune Android touch controls (`touch_input.cpp` + overlay) for rhythmic rope pumping, swim-dash, and menus | **NOT STARTED** |
