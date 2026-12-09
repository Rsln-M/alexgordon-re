# B8c2 Binary & Corpus Evidence Summary

**Date:** 2026-12-09  
**Source bundles:** `recon/b8c2_evidence_01.json`..`22.json` (`rea@7.0.0` + Ghidra `12.2`), `recon/b8c1_evidence_27.json` (`cBox::Contact`), `recon/b8c2_map_tags.json`, `recon/b8c2_object_inis.txt`

---

## 1. Corpus Inventory (`51` maps: `map.map` + `map1-1`..`map5-10`)

From `recon/b8c2_map_tags.json`:
- **`1107` (`cWarrior`):** `345` instances across `30` maps (`tag 145` in `0..8`, no `tag 55` on any instance).
  - Variant `7` (`turtle.ini`): `78` instances (handled by `turtles.cpp` — untouched).
  - Non-turtle variants (`0..6, 8`): `267` instances (`0:75, 1:21, 2:15, 3:65, 4:16, 5:30, 6:30, 8:15`).
  - `tag 53` (initial delay ms): `0` (`265`), `500` (`1`), `1000` (`1`).
  - `tag 54` (patrol distance, signed `int16_t`): positive and negative values (e.g. `100`, `200`, `500`, `65336=-200`, `65436=-100`, `64536=-800`).
  - `tag 140` (idle ms): `1000` (`267` non-turtle), `2000` (`78` turtle).
- **`1119` (`cFishWarrior`):** `141` instances across `10` maps (`tag 139` in `0..4`: `0:62, 1:6, 2:52, 3:9, 4:12`).
  - `tag 53` (initial delay ms): `0..4000`.
  - `tag 54` (horizontal distance, signed `int16_t`): `-500..700`.
  - `tag 55` (bob/oscillation half-period or step, signed `int16_t`): `-50..100`.
  - `tag 67` (`100..2000`).
  - `tag 140` (idle/delay ms): `0` (`89`), `500` (`52`).
  - `tag 141` (swim/cycle ms): `1500` (`76`), `2000` (`51`), `2500` (`2`), `3000` (`9`), `4000` (`3`).
  - `tag 142` (attack/pause ms): `0` (`135`), `250` (`4`), `300` (`2`).
  - `tag 146` (vertical amplitude/jump, signed `int16_t`): `0` (`120`), `-300` (`6`), `-200` (`3`), `250` (`12`).
- **`1122` (`cBombBird`):** `34` instances across `7` maps (`tag 139` in `0..2`: `0:20, 1:8, 2:6`; variant `3` exists in binary switch).
  - `tag 53`: `0` (`34`).
  - `tag 54` (signed `int16_t`): `100` (`15`), `65436=-100` (`19`).
  - `tag 55` (signed `int16_t`): `30` (`34`).
  - `tag 140` (`uint32_t`): `0` (`6`), `1000` (`8`), `3000` (`20`).
  - `tag 141` (`uint32_t`): `1000` (`6`), `3000` (`28`).

---

## 2. `cWarrior` (`1107`) Evidence

| Function | Address | Evidence ID | Summary |
|---|---|---|---|
| `cWarrior::Init` | `0x0044a530` | `ev_2d31636b050dd...` | Reads mirror bit `proto_flags & 0x80` (`+0x2b9`). Switches on `tag 145` (`+0x93` dwords = `+0x24c`): `0=dog.ini` (scale `0x3f99999a` = `1.2f`), `1=panda.ini`, `2=hiena.ini` (scale `0x3fa66666` = `1.3f`), `3=archer.ini`, `4=hippo.ini`, `5=beaver.ini`, `6=hedgehog.ini`, `7=turtle.ini`, `8=bars/bars.ini`. Loads `[sound]` keys and for `6=hedgehog` loads `snd_run` (`HEDGEHOG_ATTACK`). |
| `cWarrior::Reset` | `0x0044a7a0` | `ev_8d8f3c38fd4b9...` | Restores spawn position, sets initial phase `0` (Sleep) if `sleep_dist > 0 && sleep_clip != null && delay_ms == 0`, else `3` (Idle) with `initial_delay = (delay_ms != 0)`. Sets `left`/`right` patrol bounds from signed `int16_t` `tag 54` (`+0x228`), direction `-1` if `tag54 <= 0` else `+1`, flipped if `mirrored`. |
| `cWarrior::Update` | `0x0044f080` | `ev_60b1118c6ac49...` | 10 ms tick (`+0x2b0 += 10`). States: `0=Sleep`, `1=SleepOut`, `2=IdleIn`, `3=Idle`, `4=Move`, `5=Run`, `6..12=Melee/Hit`, `13=ThrowIn`, `14=ThrowOut`, `15=ThrowDelay`, `16=Defeated`. In `Idle`, waits `initial_delay_ms` or `idle_ms`, checks attack/throw range, flips direction at patrol bounds, and enters `Throw` (`0x44e970`) or `Move` (`0x44e840`). |
| `cWarrior::Throw` | `0x0044e970` | `ev_59328b8d65656...` | Faces hero if `throw_rapid == 0`, plays `throw_in` (state `13`) if present, else spawns projectile via `0x44aec0` and enters `throw_out` (state `14`). |
| `cWarrior::SpawnProjectile` | `0x0044aec0` | `ev_852f941b86e15...` | Switches on `throw_id`: `2` (archer) spawns `DATA\OBJECTS\OTHER\arrow.tga` with `vx = dir * 10.0f`, `vy = 0.0f`, `gravity = 0`, `damage = 1.0f`; `1` (hippo) spawns `DATA\DESIGN4\stone1.tga` with `vx = dir * 5.0f`, `vy = -7.0f` (`-0x3f200000` = `0xc0e00000`), `gravity = 0.5f` (via `0x476030`), `damage = 1.0f`. Plays `[sound] fire`. |
| `cWarrior::PatrolCheck` | `0x0044efb0` | `ev_d7d5b20771248...` | Checks patrol bounds (`tag 54 != 0`) and wall/ledge block (`FUN_00441380`), reversing direction before entering `Move`. |
| `cWarrior::Idle` | `0x0044f750` | `ev_f3df8837bf4c7...` | Thunk to `FUN_0044e750`. |

---

## 3. `cFishWarrior` (`1119`) Evidence

| Function | Address | Evidence ID | Summary |
|---|---|---|---|
| `cFishWarrior::Init` | `0x00443040` | `ev_fa31f90af3c04...` | Switches on `tag 139`: `0=fish/fish.ini` (`0.9f`), `1=shark/shark.ini`, `2=fly_bird/fly_bird.ini`, `3=fish/jump_fish.ini` (`1.0f`), `4=fly_bird/kamikaze.ini` (`0.65f`). |
| `cFishWarrior::Reset` | `0x00443150` | `ev_4929a6ff6adac...` | Sets bounds `left`/`right` from `tag 54`, `direction` (`-1` if `< 0` else `+1`), phase `1`/`4` (or `2` with delay if `tag 53 != 0`), and initial vertical sine offset from `tag 55` and `tag 141`. |
| `cFishWarrior::Update` | `0x004438d0` | `ev_1ca5c96b6f172...` | 10 ms tick (`+0x25c += 10`). Swim/fly horizontal patrol with `move_damp_x`, `max_velocity_x`, sine/bob vertical motion, attack/dive/jump states (`5`/`6`) when hero is within `attack_dist` (`can_jump_attack`, `delta_jump_attack`), and defeat state `7` (`vy = 5.0f` fall). |
| `cFishWarrior::Defeat` | `0x004442d0` | `ev_398627dce6b6d...` | Returns `0` if already state `7`; otherwise increments defeat counter, plays `[sound] stun`, sets state `7`, `vy = 5.0f` (`0x40a00000`), clears solid/contact flags, returns `1`. |
| `cFishWarrior::OnSignal` | `0x00444350` | `ev_bda80d403ef6c...` | Dispatches action codes `0x43`, `0x8b..0x92` to `FUN_00440950` / helpers. |
| `cFishWarrior::CanRide` | `0x00447b00` | `ev_4469e28786629...` | Returns `1` for variants `0, 1, 3` (`fish`, `shark`, `jump_fish`), `0` for `2, 4` (`fly_bird`, `kamikaze`). |

---

## 4. `cBombBird` (`1122`) Evidence

| Function | Address | Evidence ID | Summary |
|---|---|---|---|
| `cBombBird::Init` | `0x0043b950` | `ev_afbf1fbf7a6ae...` | Switches on `tag 139`: `0=RIDE_BOMB/ride_bomb.ini`, `1=RIDE_BOMB/ride_bird.ini`, `2=FISH/ride_fish.ini` (`0.9f`), `3=SHARK/ride_shark.ini`. |
| `cBombBird::Reset` | `0x0043ba70` | `ev_e6ce69ebeb374...` | Restores spawn position, clears flags, calls `0x43bab0`. |
| `cBombBird::Launch` | `0x0043bab0` | `ev_5410e1c5b2d40...` | Spawns off-edge (`left` or `right` depending on `tag 54` sign), sets `vx = ±start_accel` / flight speed, vertical sine phase from `tag 55` and `tag 141`, sets `has_bomb = (bomb_path != "" && tag 142 != 0)` (or `[param] bomb`), plays `fly_bomb` or `fly_empty`. |
| `cBombBird::Update` | `0x0043bd50` | `ev_896833cfa1c18...` | 10 ms tick (`+0x264 += 10`). When inactive (`+0x254 == 0`), waits `tag 140` ms then re-launches via `0x43bab0`. When active, flies horizontally with vertical sine bob (`tag 55` / `tag 141`), drops bomb via `0x43da30` when hero is below (`0x43d950`), and deactivates on leaving map bounds (`0x43bd00`). State `2` is defeated (`vx *= 0.98`, `vy += 0.01` or fall). |
| `cBombBird::DropBomb` | `0x0043da30` | `ev_ce1d3ed84fd92...` | Clears `has_bomb`, spawns `cBullet` with `[param] bomb` (`DATA\OBJECTS\RIDE_BOMB\bomb.tga`), `gravity = 0.3f` (`0x3e99999a`), `damp_x = 0.98f` (`0x3f7ae148`), `damp_y = 0.98f`, `vx = bird.vx`, `vy = bird.vy`, `damage = 1.0f`, plays `[sound] attack` (`BOMBER_ATTACK`). |
| `cBombBird::Defeat` | `0x0043dbc0` | `ev_f8c413e213d4d...` | Sets state `2`, `vy = 5.0f`, plays `[sound] stun`. |
| `cBombBird::CanStomp` | `0x0043e110` | `ev_832bfa860ff3f...` | Returns `0` only for variant `3` (`ride_shark`), `1` for `0, 1, 2`. |

---

## 5. `cBullet` & `cBox::Contact` Evidence

- **`cBullet::Update` (`0x0043e550`, `ev_1d11ed98100cd...`):** Integrates `vx += ax`, `vy += ay`, applies `damp_x`/`damp_y`, checks world bounds (`FUN_00406230`), checks terrain collision (`+0x276`), expires after lifetime (`+0x2a8`), and emits `[sound]` / particle cues.
- **`cBullet::Contact` (`0x004401e0`, `ev_216f17214b137...`):** Ignores owner (`+0x278`/`+0x27c`), applies directional knockback impulse from `damage` (`+0x28c`) and `1.0f` damage (`-1.0f` = `0xbf800000` via vtable `+0x94`).
- **`cBox::Contact` (`0x00456420`, `ev_94805f0713a2e...` in `recon/b8c1_evidence_27.json`):** Breaks box, bounces hero (`vy = -1.7f` = `0xbfd9999a`), spawns `1..3` drops (`min=1, delta=3`) via `FUN_0045d350`.

---

## 6. Provisional Portable Approximations

- **Enemy melee/attack timing & lunge curves:** Exact sub-functions `0x44e6e0`–`0x44ee90` and `0x443670`–`0x4438a0` were not separately decompiled; portable `enemies.cpp` models sleep wake, patrol, melee windup/hit, and fish jump/dive using the `.ini` `[param]` thresholds (`attack_dist`, `hit_dist`, `throw_dist`, `throw_rapid`, `can_jump_attack`, `delta_jump_attack`) and `[damage]` values.
- **Step/run ambient sounds (`[snd_step]`):** Periodic enemy footstep sounds are omitted in B8c2 (consistent with `turtles.cpp` / `b6f_audio_evidence.md`), while `[sound]` `stun`, `attack`, and `fire` events are forwarded to `GameplayAudio`.
- **Bomb explosion particles:** `cBombBird` bomb impact plays `BOMBER_ATTACK` / despawns the bullet cleanly without a separate particle emitter (particles remain B8e).
