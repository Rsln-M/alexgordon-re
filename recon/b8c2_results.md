# B8c2 Results — World 1–5 Enemies, Projectiles & Dynamic Coins

**Date:** 2026-12-09  
**Branch:** `path-b8`  
**Profile:** `work`  
**Evidence:** [`recon/b8c2_evidence.md`](recon/b8c2_evidence.md) (`recon/b8c2_evidence_01.json`..`22.json`, `recon/b8c1_evidence_27.json`, `recon/b8c2_map_tags.json`, `recon/b8c2_object_inis.txt`)

---

## Implemented Scope

1. **Scene registration (`port/src/scene.cpp`):**
   - Registered `1119` (`cFishWarrior`) and `1122` (`cBombBird`) alongside `1107`, `1116`, `1117`.
2. **`enemies_core` (`port/include/alexgordon/enemies.hpp`, `port/src/enemies.cpp`):**
   - **`EnemyDefinitions`:** Loads all 8 non-turtle `cWarrior` variants (`0=dog` `1.2f`, `1=panda`, `2=hiena` `1.3f`, `3=archer`, `4=hippo`, `5=beaver`, `6=hedgehog`, `8=bars`), all 5 `cFishWarrior` variants (`0=fish` `0.9f`, `1=shark`, `2=fly_bird`, `3=jump_fish`, `4=kamikaze` `0.65f`), all 4 `cBombBird` variants (`0=ride_bomb`, `1=ride_bird`, `2=ride_fish` `0.9f`, `3=ride_shark`), and projectile images (`arrow.tga`, `stone1.tga`, `bomb.tga`). Handles omitted optional `.ini` sections (`bars.ini` `idle2`, `archer.ini` `run`/`hit_*`, etc.) cleanly.
   - **`cBullet` (`BulletState`):** Implements `Arrow` (`vx = dir * 10, vy = 0, g = 0`), `Stone` (`vx = dir * 5, vy = -7, g = 0.5`), and `Bomb` (`g = 0.3, damp = 0.98`, emits `BOMBER_ATTACK` on terrain hit), plus `bullet_hits_hero` damage/knockback.
   - **`cDynamicCoin` (`1118`) helper:** `spawn_enemy_drops` reuses `DropState` / `turtle_drop_kind` with each variant's `[drop_item]` parameters.
   - **Non-turtle `cWarrior` (`1107`, `tag 145 != 7`):** Patrol, idle, sleep/wake (`watch_dist`), chase/melee, ranged throw (`archer` `throw_id=2`, `hippo` `throw_id=1`), stomp defeat (or `hedgehog` `damage_on_contact`), and drop spawning. Variant `7` turtles remain untouched in `turtles.cpp`.
   - **`cFishWarrior` (`1119`) & `cBombBird` (`1122`):** Horizontal patrol/flight, vertical sine bob (`tag 55`/`tag 141`), jump/dive lunge (`can_jump_attack`), `ride_bomb` bomb-dropping (`0x43da30`), respawn (`tag 140`), and stomp vs. non-stomp (`ride_shark`) contact rules.
3. **`LevelSession`, `GameplayAudio`, `PortableSave` (`level_session.hpp/.cpp`, `gameplay_audio.hpp/.cpp`):**
   - Ticks enemies and bullets when `Playing` and entrance is open; resolves hero contacts and drop spawns; resets surviving enemies and clears bullets on death retry; emits scaled actor/bullet quads; forwards `enemy_sounds` to `GameplayAudio`; persists/restores defeated `warriors_`, `fish_warriors_`, and `bomb_birds_` in `PortableSave` (`turtles` ledger, v1/v2 compatible).

---

## Verification

- **Build (`python3 tools/dev.py build`, `recon/b8c2_build.log`):** PASS, `0` warnings (`-Wall -Wextra -Wpedantic`).
- **Focused `enemies_tests`:**
  - `enemies_unit`: `9` checks PASS (`Arrow`/`Stone`/`Bomb` physics, hero hit, `spawn_enemy_drops`).
  - `enemies_corpus`: `42` checks PASS (all 51 maps scanned with exact counts: `78` turtles + `267` non-turtle `cWarrior` = `345`, `141` `cFishWarrior`, `34` `cBombBird`; multi-world `LevelSession` determinism on `map1-2`, `1-3`, `1-6`, `3-8`, `4-1`, `5-4`; `PortableSave` v2 round-trip; `GameplayAudio` integration).
- **Full CTest (`python3 tools/dev.py test`, `recon/b8c2_tests.log`):** `70/70` PASS (`100% tests passed, 0 tests failed out of 70` in `958.21 sec`), including `hero_trace_rates`, `enemies_unit`, `enemies_corpus`, `platforms_corpus`, `level_catalog_corpus`, `turtle_corpus`, and `session_corpus`.

---

## Provisional / Deferred Items

- Exact sub-function melee/lunge curves (`0x44e6e0`–`0x44ee90`, `0x443670`–`0x4438a0`) are modeled from `.ini` `[param]` thresholds and `[damage]` values; ambient `[snd_step]` footsteps and bomb explosion particles remain omitted/deferred (`B8e`).
- Next queued subphase: **B8c3** (hazards/traps: `cCannon`, `cSpike`, `cFire`, etc.).
