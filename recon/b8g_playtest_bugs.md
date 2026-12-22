# B8g Live Playtest Bug List (PC — Level 3-5 & General)

**Reported:** 2026-12-15 (user live PC playtest on `path-b8` after M1–M5)  
**Priority:** Fix all items below against exact binary evidence (`rea` / existing `recon/m2_*`, `recon/m3_*`) before proceeding to **M6** or **M7**.

---

## Bug 1 — Enemy AI, Animations & Projectiles (`cWarrior`, `cBullet`, etc.)
**User report:**
- Most enemies do not behave correctly in live play.
- Example 1 (**Panda**): When Panda sees Alex, instead of fast-walking/running, it **slides with no animation** toward Alex, and its speed may be slower than expected.
- Example 2 (**Archer dog**): Archer dog **arrows do not actually exist** (not spawning, immediately culled, or not rendered/colliding).
- General: Audit all `cWarrior` variants (`dog`, `panda`, `hiena`, `archer`, `hippo`, `beaver`, `hedgehog`, `bars`) and `cBullet` live behavior, animations, speeds, and projectile spawning/rendering against the decompiled binary (`recon/m2_decompile_warrior/`, `recon/m2_decompile_fish_bird/`).

**Starting code pointers:**
- `port/src/enemies.cpp`: `warrior_enter_run` (around line 454), `WarriorPhase::Run` / `ThrowIn` / `ThrowOut` / `warrior_spawn_projectile`, `tick_bullet`, `EnemyDefinitions` (`panda.ini`, `archer.ini`, etc.).
- `port/src/level_session.cpp`: `bullets_` update/contact/draw (lines 651, 668–677, 977–986, 1438).

---

## Bug 2 — Launch Platforms (`cJumpad` `1102`) Activate Too Early
**User report:**
- Launch platforms (`cJumpad`) activate immediately whenever Alex is merely near/touching their hitbox from any direction.
- Expected behavior: Normally they should **only launch Alex when his feet land on the upper part of the platform** (verify exact contact/direction/feet-landing gate in `cJumpad::Contact` / `0x470c30` and `cHero` landing logic).

**Starting code pointers:**
- `port/src/platforms.cpp`: `jumpad_contact` / `tick_jumpad` (and binary evidence in `recon/m3_decompile/cJumpad_0x471060.json`, `recon/b8c1_evidence_*.json`).
- `port/src/level_session.cpp`: jumpad contact dispatch inside `hero_.tick(...)`.

---

## Bug 3 — Fragile Ground (`cDestroySurface` `208`) Cracks & Invisible Floor
**User report:**
- Fragile ground platforms that break after a few jumps are completely broken:
  1. **Cracks do not show correctly** while damaged.
  2. When they **"break"**, the visual tiles disappear, **but the invisible solid floor is still there** (Alex can still walk on empty air).

**Likely root cause to verify against binary:**
- Check how `AlexGordon.exe` handles `cDestroySurface` (`208`) collision (`0x41ef80` terrain flag `8` in `recon/m5_decompile_hero2/functions/0x41ef80.c` / `cHero` `0x414540`, plus `cDestroySurface` `ReadTag`/vtable methods!). The static `.wrf` collision segments with flag `8` (or linked to the `cDestroySurface` instance/bounds) are likely NOT disabled in `CollisionWorld` when `g.destroyed` becomes `true`, AND crack drawing (`crack_timer` / `crack_image_` / `cDestroySurface::Draw`) needs direct binary verification.

**Starting code pointers:**
- `port/src/platforms.cpp`: `decode_destroy_surfaces`, `hit_destroy_surface_group`, `tick_destroy_surface_group` (around lines 600–650).
- `port/src/level_session.cpp`: `destroy_surfaces_` landing check (line 1180) and crack quad rendering (lines 1377–1386).
- `port/include/alexgordon/collision.hpp` / `port/src/collision.cpp`: static `.wrf` segment filtering / dynamic disabling when a `cDestroySurface` breaks.
