# M5 Binary Evidence — Audio & Campaign/Level Rules Parity

**Date:** 2026-12-14  
**Target:** `AlexGordon.exe` (SHA-256 `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b`)  
**Tooling:** `rea@7.0.0` + Ghidra `12.2` (`recon/m5_decompile_hero/`, `recon/m5_decompile_hero2/`, `recon/m5_decompile_objects/`, `recon/m5_decompile_game/`, `recon/m5_decompile_secret/`, `recon/m5_decompile_menus/`, `recon/m5_decompile_misc/`), cross-referenced with saved `recon/m2_decompile_*`, `recon/b8b_evidence_*.json`, and `recon/b8e_evidence.md`.

---

## 1. Audio & Music Parity

### 1.1 Enemy Periodic Footsteps & Combat/Ambient SFX
- **`cWarrior` periodic loader (`0x44f920`, `recon/m2_decompile_warrior/functions/0x44f920.c`):**
  - Calls `FUN_00496ee0` twice to load `[snd_step]` and `[snd_run]` (`name`, `period`, optional `offset`) from each enemy `.ini`:
    - `archer.ini`: `[snd_step]` `MEDIUM_MONSTER_STEP` (`period=500`)
    - `bars.ini`: `[snd_step]` `LARGE_MONSTER_STEP` (`500`), `[snd_run]` `LARGE_MONSTER_STEP` (`500`)
    - `beaver.ini`: `[snd_step]` `SMALL_MONSTER_STEP` (`250`)
    - `dog.ini`: `[snd_step]` `MEDIUM_MONSTER_STEP` (`500`), `[snd_run]` `MEDIUM_MONSTER_STEP` (`500`)
    - `hedgehog.ini`: `[snd_step]` `MEDIUM_MONSTER_STEP` (`500`), `[snd_run]` `HEDGEHOG_ATTACK` (`250`)
    - `hiena.ini`: `[snd_step]` `MEDIUM_MONSTER_STEP` (`500`), `[snd_run]` `MEDIUM_MONSTER_STEP` (`500`)
    - `hippo.ini`: `[snd_step]` `LARGE_MONSTER_STEP` (`800`)
    - `panda.ini`: `[snd_step]` `MEDIUM_MONSTER_STEP` (`750`, `offset=200`), `[snd_run]` `MEDIUM_MONSTER_STEP` (`250`)
    - `turtle.ini`: `[snd_step]` `SMALL_MONSTER_STEP` (`750`, `offset=250`)
- **Dispatch sites (spatial `FUN_00496fe0`):**
  - `cWarrior::Move` (`0x44b460`): emits `[snd_step]` at enemy position while patrolling.
  - `cWarrior::Run` (`0x44b360`): emits `[snd_run]` at enemy position when `variant != 6` (non-hedgehog).
  - `cWarrior::AttackProcess` (`0x44b170`): for `variant == 6` (`hedgehog`), plays `[snd_run]` (`HEDGEHOG_ATTACK`); otherwise when `attack_max_speed > 0.001f`, emits `[snd_run]`.
  - `cWarrior::Update` (`0x44f080` state `0`, `0x44e750`, `0x44e7c0`): emits `sound.sleep` (`DOG_SLEEP`) on sleep entry and cycle wrap.

### 1.2 Hero Audio Triggers & Loops
- **`cHero` periodic loader (`0x4111f0`, `recon/m5_decompile_hero/functions/0x4111f0.c`):**
  - Loads all 8 `[snd_*]` sections from `data/objects/hero/cat.ini`: `snd_run` (`300 ms`), `snd_walk` (`600 ms`), `snd_crouch` (`600 ms`), `snd_stair` (`260 ms`), `snd_rope` (`260 ms`), `snd_clime` (`260 ms`), `snd_air_warning` (`500 ms`), `snd_swim` (`300 ms`).
  - Loads loop handles `HERO_AIR_CHARGE` (`+0x1074`/`+0x1078`) and `HERO_WATER_IDLE` (`+0x107c`/`+0x1080`).
- **Exact trigger sites:**
  - `0x4131d0`: moving on ground emits `snd_crouch` / `snd_walk` / `snd_run`.
  - `0x4141c0`: climbing inside a tunnel (`+0x556`) emits `snd_clime` (`HERO_CLIME`, `260 ms`).
  - `0x41e010`: moving on stair vs rope emits `snd_stair` / `snd_rope` (`260 ms`), and rope jump-off emits `HERO_JUMP`.
  - `0x413900`: horizontal swimming emits `snd_swim` (`300 ms`); `swim_idle` loops `HERO_WATER_IDLE`; `+0x1070` loops `HERO_AIR_CHARGE`; dash emits `HERO_WATER_ATTACK`.
  - `0x41c080`: underwater air `< maximum_air * 0.25f` emits `snd_air_warning` (`500 ms`).
  - `0x41c840` (called from `0x4126b0` when `+0x54f && !+0x550`): emits `HERO_WATER_DROP`.
  - `0x41d3c0`: kicking a `cRollingBarell` (`1112`) or kickable `cBullet` (`1114`) while `!jumping` (`+0x574 < 1`) emits `HERO_KICK`.
  - `0x414540`: swinging rope wall collision with `|ang_vel| > 0.009424779f` emits `HERO_LAND`.
  - `0x47cdd0` (via `cSecretTrigger::Update` `0x428d50`): emits non-positional `FOUND_SECRET` (`FUN_00496ad0`).

### 1.3 Music Selection & Fade Timing
- **`0x47ee30`, `0x47ef00`, `0x47f160`, `0x47f240`, `0x47f2b0`, `0x478a90` (`recon/m5_decompile_game/`):**
  - Track 0 = `data/music/menu.ogg`; tracks 1..5 = `data/music/theme1..5.ogg`; track 6 = `data/music/bonus.ogg`.
  - `0x478a90`: bonus levels (`+0x14b9 != 0`) switch to `bonus.ogg` (`0x47f240`); normal levels play gameplay theme (`0x47f160`).
  - Fade rate is `0.005` (`0x3f747ae147ae147b`) per 10 ms tick = **`2000 ms`** fade-in/fade-out (replacing provisional `500 ms` in `hero_main.cpp`).

---

## 2. Campaign & Level Rules Parity

### 2.1 `map.header[1]` & `header[2..3]` Bonus Mode
- **`0x4126b0` (`recon/m5_decompile_hero/functions/0x4126b0.c`):**
  - Bonus clear: when `map.header[1] != 0 && collected >= total_coins`, sets `hero.win_phase (+0xeec) = 1` (plays `HERO_WIN` and completes via `cContext::slot 13 (+0x34)` = `0x47c9b0` `end_state = 5`).
  - Bonus timer: `duration_ms = *(uint16_t*)(map.header + 2) * 1000` (`*(uint16_t*)(scene + 0x17a) * 1000`). Elapsed ms increments by `10` per tick while `!win_phase && !death_phase` (`0x47b020`). When `elapsed_ms > duration_ms`, sets `hero.death_phase (+0xee8) = 3` and invokes `cContext::slot 12 (+0x30)` = `0x47c680` (`game_timeout`, `end_state = 4`).
  - Bonus death (`0x4126b0`, `0x41d3c0`): when `is_bonus_level (+0x1419) != 0`, dying does **not** decrement lives; instead calls `cContext::slot 9 (+0x24)` = `0x47c350` (`end_state = 1`).
- **`0x47b020` + `0x47b9b0` (`dlgBonusComplete`):**
  - On bonus levels, `end_state` `1` (died), `4` (timeout), and `5` (all items collected) all conclude via `dlgBonusComplete` (`0x47b9b0`):
    - `penalty = (end_state == 4 ? 10 : 0) + (end_state == 1 ? 10 : 0)`
    - `stars_earned = (score > max_score) ? (30 - penalty) : round((30 - penalty) * score / max_score)` (where `max_score` is sum of authored `cStaticCoin` scores from `0x410a50`).

### 2.2 `map.header[5]` & `header[4]` Wave-Spawn Mode
- **`0x410590` (`recon/b8b_evidence_11.json`), `0x45cf90` & `0x45b8b0` & `0x45d140` (`recon/m5_decompile_objects/`):**
  - Wave coin lifetime `+0x264 = ((uint32_t)map.header[4] * 100000) / 1000 = map.header[4] * 100` ticks (**`header[4]` seconds at 100 Hz**, e.g. `800` ticks = 8.0s, `1000` ticks = 10.0s — fixing the 10× bug `header[4] * 10` in `level_session.cpp`).
  - `cDynamicCoin::Update` (`0x45cf90`): increments `age (+0x25c)` by 1 per tick; expires when `age > lifetime` (strict `>`), decrementing `wave_active_count`.
  - `cDynamicCoin::Draw` (`0x45b8b0`): zoom/fade-in during first `25` ticks (`+0x260 = 0x19`); warning blink during final `100` ticks (`age > lifetime - 100`, toggling every `10` ticks: `((age - (lifetime - 100)) / 10) & 1`).

### 2.3 All 19 Pickups & Timed Powerups
- **`0x410980` (`recon/b8b_evidence_16.json`), `0x47dc60` (`recon/b8b_evidence_14.json`), `0x47b020`, `0x47d9a0`, `0x47ddc0`, `0x47e610`–`0x47e660`:**
  - `0..11`: score pickups (`coin_small`..`star2`).
  - `12 (life)`: `+1` life.
  - `13 (armor)`: `+1.0` health/armor.
  - `18 (lucky_star)`: increments level star counter (`+0x4fa` / profile bitmask `1 << (tag157 & 31)`).
  - `14 (freeze)`: **`10000 ms` (`1000` ticks)** (`cContext + 0x159c`, queried via `slot 6` `0x47e650` and `slot 20` `0x47e620`):
    - `0x441410`: sets `enemy.frozen (+0x236) = true`, pauses animation (`0x4414c0`), unpauses on expiry.
    - `0x44f080` / `0x4438d0`: freezes `cWarrior`/`cTurtle`/`cFishWarrior` movement and AI.
    - `0x43dd30`: airborne `cBombBird` (`ride_bomb`/`ride_bird`) is immediately defeated (`state = 2`, `vy = 5.0`); water riders (`ride_fish`/`ride_shark`) freeze in place.
    - `0x440bf0`: hero touching **any** frozen enemy from any angle immediately defeats it with **no hero damage**.
    - `0x4414d0`: icy-blue tint (`r=128, g=128, b=255, a=255`), blinking every `80 ms` during the final `1000 ms`.
  - `15 (sleep)`: **`10000 ms` (`1000` ticks)** (`cContext + 0x15f8`, queried via `slot 7` `0x47e640` and `slot 21` `0x47e610`):
    - `0x441410` + `0x44f750`/`0x44f710`: forces `cWarrior`/`cTurtle` into `SleepIn`/`Sleep` (`0x44e750`) and wakes non-natural sleepers on expiry (`0x44e6e0`).
    - `0x4438d0` + `0x43dd80`: pauses `cFishWarrior`/water `cBombBird`; defeats airborne `cBombBird` (`vy = 5.0`).
    - `0x440bf0`: sleeping enemies (`+0x235`) do not damage hero on side contact and can be stomped even when spiky.
  - `16 (lava_boots)` & `17 (ice_boots)`: **`15000 ms` (`1500` ticks)** each (`cContext + 0x1654` & `+0x16b0`, queried jointly via `slot 5` `0x47e660`):
    - `0x41d250`: immunity to `cSpike` variant `1` (fire/lava spikes).
    - `0x4126b0`: immunity to `map.header[0] & 4` lava floor (`y > -1.0f`).
    - `0x4131d0`: cancels ice slipperiness (`friction 0.99 -> 0.90`, `accel 0.04 -> 1.0`, crisp stop on direction change).
    - `0x47d9a0`: both boots timers reset to `0` on hero death/respawn.

### 2.4 Triggers, Bubble Sources & Overworld/Shop Rules
- **`cSecretTrigger` (`0x428d50`, `recon/m5_decompile_secret/functions/0x428d50.c`):** disables itself and any sibling `cSecretTrigger` (`212`) in the same `cFolder` upon hero overlap.
- **`cBubbleSource` (`0x41d3c0`, `recon/m5_decompile_hero2/functions/0x41d3c0.c`):** hero overlap with `type 1120` (`0x460`) sets `air_recharging (+0x1070) = 1` and adds `+100.0` air per tick (clamped to `maximum_air`).
- **`cStaticCoin` (`0x45b650`), `cDynamicCoin` (`0x45d1d0`), `cCheckpoint` (`0x458f60`/`0x459090`), `cEntrance` (`0x46fce0`), `cTutorial` (`0x4783f0`/`0x478700`):** all tags match existing portable decoders (`tag 75`, `tag 157`, `tag 97`).
- **`CMapMenu` (`0x4a67d0`) & `CShopMenu` (`0x4a98f0`):** level unlock checks `(world, level)` progression plus `total_stars >= stars_required`; `CShopMenu` upgrades are purely cosmetic island decorations (no gameplay stat modifiers).
