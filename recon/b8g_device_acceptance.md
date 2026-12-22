# B8g Desktop & Android Device Acceptance Checklist

**APK Artifact:** `port/platform/android/app/build/outputs/apk/debug/app-debug.apk`  
**Version:** `versionCode 6 / 0.1-b8g2`  
**SHA-256:** `1e70d1eb6e0e91dee80d6df1442759707d4d5a386332ffdcea705443dc180044`

---

## 1. Desktop Visual & Audible Sign-Off

Run from the repository root:

```sh
python3 tools/dev.py run
```

1. **Language Toggle & Persistence (`settings.agc` v2):**
   - Open **Настройки / Settings**, toggle **Язык / Language** between **Русский** and **English**, click **Применить / Apply**.
   - Verify all menus, settings labels, HUD, and tutorial prompts switch cleanly with no missing glyphs.
   - Quit and relaunch; verify the selected language persists.
2. **Overworld & Progression (`FlowScreen::Overworld`):**
   - Start a game or open the **Overworld / Карта**, navigate across World 1–5 nodes, verify locked/unlocked progression and star-gated bonus levels.
3. **World 1–5 Gameplay, Enemies, Hazards, Platforms & Effects:**
   - Sample levels across Worlds 1–5 (including bonus/wave maps):
     - Moving elevators, jumpads, falling/crumbling surfaces, pushable boxes, stairs/ropes.
     - Non-turtle enemies (`cWarrior`, `cFishWarrior`, `cBombBird`), projectiles, and dynamic coin drops.
     - Hazards/traps (`cSpike`, `cPressUnit`, `cRollingStone`, `cRollingBarell`, `cTrap`, `cMine`, `cLoseTrigger`).
     - Waterfalls, water caustics, blink lights, bubble sources, and particle bursts.
4. **Spatial Audio & Music Fades:**
   - Verify distance attenuation and left/right stereo panning for off-center enemies/pickups/hazards, smooth `500 ms` music fades between menu/worlds/bonus/ending, and `HERO_WATER_IDLE` / `HERO_AIR_CHARGE` / `HERO_STAIR` / `HERO_ROPE` / `HERO_AIR_WARNING` / `HERO_WATER_DROP` cues.
5. **Island Shop, Level Tally, Controls, Credits & Ending:**
   - Complete a level and verify the **Level Complete** tally (`Score`, `Stars`, `Secrets`, `Enemies`, `Time`).
   - Open **Island Shop**, purchase an upgrade tier (`3000`/`9000`/`15000`/`21000`/`27000`), verify coin deduction, and save/reload (`Save` / `Continue`) to confirm `PortableSave` v3 persistence.
   - Check **Controls**, **Credits**, and **Ending** (`final0..6` via `map5-10` or ending flow).

---

## 2. Android Phone Acceptance (`versionCode 6 / 0.1-b8g2`)

1. **In-Place Update:**
   - Transfer `port/platform/android/app/build/outputs/apk/debug/app-debug.apk` and install as an **update** over the existing `0.1-b8g` installation, retaining imported assets and saves.
   - If Android rejects the update due to a debug signing-key mismatch, **stop and report**; do not uninstall or clear app data.
2. **B8 Gameplay, UI & Touch Controls:**
   - Launch with existing imported assets; verify Overworld, Settings RU/EN toggle, Island Shop, and World 1–5 gameplay with landscape multi-touch D-pad/action buttons and Back navigation.
   - Verify `Save` / `Continue` and `settings.agc` v2 persistence across relaunch.
3. **Deferred B7e Step 5 — Real Audio-Focus Interruption:**
   - While actively playing a level, trigger a real audio-focus interruption (e.g., incoming call or another media app requesting audio focus, including ducking requests).
   - Verify playback silences immediately and gameplay pauses; after focus returns, gameplay remains paused until **Resume** is tapped and stale effects do not replay.
   - Repeat with backgrounding and audio-focus interruption overlapping.

---

Report passed/failed items (with phone model and Android version if available) to close **B8g** and **B8**.
