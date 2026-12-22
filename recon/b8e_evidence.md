# B8e Audio Evidence — 2026-12-09

Synthesized from existing read-only Ghidra 12.1.4 evidence in [b6f_evidence_03.json](file:///home/user/re/alexgordon/recon/b6f_evidence_03.json) (indexed in [b6f_evidence_index.md](file:///home/user/re/alexgordon/recon/b6f_evidence_index.md)) and shipped configuration (`data/sound/sound.ini`, `data/objects/hero/cat.ini`). No new Ghidra session was opened and `AlexGordon.exe` was not executed.

---

## 1. Sound Definition Loader (`0x4964d0` / `0x4965d0`)

- **Evidence ID:** `ev_8c07cde9756edbfe11e1eb96339aad6a5604a02202c6b61872aa219c20b0c992` (`procedure_pseudo_code` `0x4965d0` → `FUN_004964d0`).
- **Fields populated from `data/sound/sound.ini`:**
  - `+0x1c`: `pan` coefficient (default `0.0`).
  - `+0x20`: `vol` base volume (default `1.0` when `0.0` or missing).
  - `+0x24`: `min_vol - vol` (`min_vol` default `0.0`).
  - `+0x28`: `range * range` (default `range = 400.0`, `range_sq = 160000.0`).
  - `+0x30`: `y_scale` vertical attenuation modifier (default `0.0`; absent from all 537 lines of shipped `data/sound/sound.ini`).
  - `+0x2c`: `pan_range` horizontal pan normalization distance (default `400.0`).
  - `+0x34`: resolved `SOUND_<key>` resource ID.

---

## 2. Positional & Non-Positional One-Shot Dispatchers

### Positional Dispatcher (`0x496b60`)
- **Evidence ID:** `ev_6fd164893eedae3d2399c01a9036d9a7c825ce2837394b736afb09a598364b17` (`FUN_00496b60`).
- **Relative offset:** `(dx, dy) = (sound_x - listener_x, sound_y - listener_y)` (caller `0x496fe0` subtracts camera/listener X).
- **Effective squared distance:** `dy_eff = (1.0 - y_scale) * dy` (`= dy` for all shipped sounds); `dist_sq = dx * dx + dy_eff * dy_eff`.
- **Distance cull:** if `dist_sq > range_sq` (`160000.0` for default `range = 400.0`), the cue is skipped without allocating a voice.
- **Volume attenuation:**
  ```
  gain = clamp((vol + (min_vol - vol) * (dist_sq / range_sq)) * scale, 0.0, 1.0)
  ```
- **Stereo panning:**
  ```
  norm_x = clamp(dx / pan_range, -1.0, 1.0)
  pan    = clamp(pan_coeff * norm_x, -1.0, 1.0)
  ```
  Original calls `SetPan(round(pan * 100.0))`. In SDL2_mixer `Mix_SetPanning(channel, left, right)`:
  - `left  = (pan > 0.0) ? round(255.0 * (1.0 - pan)) : 255`
  - `right = (pan < 0.0) ? round(255.0 * (1.0 + pan)) : 255`

### Non-Positional Dispatcher (`0x496ad0`)
- **Evidence ID:** `ev_f3e9bf186bcc90236e8a76abcca83de2e508b5814913b7f21399bafddde22ac2` (`FUN_00496ad0`).
- Plays at `vol` with `pan = pan_coeff` (`0.0` = centered for UI/global cues in `sound.ini`).

---

## 3. Continuous Loops & Hero/Water Cues

- **Loop start (`0x496c80`):** `ev_cf8d3d7d518916fa8d57fb7e469e80fb0742e74997d86b5e561bf8b6ead6d88e` — acquires sound instance via `+0x20` and calls `+0x1c(1, 0)` (looping playback).
- **Loop spatial update (`0x496de0`):** `ev_958f0796f4e277fb7d7860725a34cc3ef4fda17e6b2e69d50e33c1f7426eb57a` — updates active loop volume and panning using the same attenuation/pan formula as `0x496b60`.
- **Hero resource loader (`0x4111f0`):** `ev_c5c800e4bf02bc98fd74e9e016ac9c3aea019877d4b0144897abc1218b9f87f5`:
  - Loads `HERO_AIR_CHARGE` (`+0x1074` / `+0x1078`) and `HERO_WATER_IDLE` (`+0x107c` / `+0x1080`).
  - Loads `[snd_*]` periodic feedback entries from `data/objects/hero/cat.ini`:
    - `snd_run`: `HERO_RUN`, `period=300`
    - `snd_walk`: `HERO_RUN`, `period=600`
    - `snd_crouch`: `HERO_RUN`, `period=600`
    - `snd_stair`: `HERO_STAIR`, `period=260`
    - `snd_rope`: `HERO_ROPE`, `period=260`
    - `snd_clime`: `HERO_CLIME`, `period=260`
    - `snd_air_warning`: `HERO_AIR_WARNING`, `period=500`
    - `snd_swim`: `HERO_SWIM`, `period=300`
- **Swim update (`0x413900`):** `ev_9e2ac2a2d953591e2da574fc6fdaa4fb8234bf7700aafa7154a459b93c11e8e0`:
  - `HERO_WATER_IDLE` (`+0x1080`) loops via `0x496c80` while hero is in underwater idle/swim state (`state == 12`) and stops immediately via vtable `+4` when leaving.
  - `HERO_AIR_CHARGE` (`+0x1078`) loops via `0x496c80` while `+0x1070 != 0` (air recharging) and stops immediately when not recharging.
- **Water entry splash (provisional edge mapping):** `HERO_WATER_DROP` is present in `data/sound/sound.ini` and `data/data.xml`; mapped in `GameplayAudio` on `in_water` false→true transition while not dying (portable edge projection).

---

## 4. Music Loading & Fade Transitions

- **Menu track (`0x47ee30`):** `ev_ef5395c856f88ea8aadcc2ea6f9331b7781825b61250ea436f12a41cff2e4522` — loads `data/music/menu.ogg` as track `0` and fades in with `theSpeed = 0.005` (`0x3f747ae147ae147b`) per 100 Hz tick (`2000 ms`).
- **Gameplay tracks (`0x47ef00`):** `ev_5dcbf9afc68e89a2632b1ca6967d013c5a220df9a62ccbe5cb22f469a771f13b` — loads `theme1.ogg`..`theme5.ogg` (`1..5`) and `bonus.ogg` (`6`).
- **Gameplay selector (`0x47f160` / `0x47f1d0`):** `ev_4b95f1ce2dd586efcb75846ea24bd07d94d15e65cc5b74e298f25737eec104c8` — calls `BassMusicInterface::FadeOut` (`+0x30`) and `FadeIn` (`+0x2c`) with `0.005` per tick.
- **Portable policy (provisional):** `LevelCatalog` deterministically selects `theme1..5.ogg` per world and `bonus.ogg` for bonus levels (preserving deterministic non-RNG music selection); `AudioBackend::music_fade(path, fade_ms)` uses `Mix_FadeInMusic(..., fade_ms)` (`500 ms` in `hero_main.cpp`) for smooth transitions while keeping `AudioBackend::music(path)` immediate for unit-test compatibility.
