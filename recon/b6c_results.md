# B6c visual corrections handoff — 2026-11-06

User approved the three-correction plan with “go”. All three implementation
units and automated checks complete; user visual recheck pending. B6 stays open.

## Changes

- Coins, health, stars and reachable life/dynamic pickups retain a captured
  animated sprite that flies toward its original HUD anchor, then emits the
  original glow_spot/firework_spark/bomb_spark burst. Rewards remain immediate
  and once-only. Collection effects use screen coordinates and a separate visual
  stream; pause freezes them, new game clears them, retry preserves them.
- Exit breakup uses shared jittered geometry, alpha retirement and per-cell
  rocks1..5/dust/dark-spark/additive-blue-ray effects. Existing selection RNG,
  completion timing and accepted persistent crystal doorway are preserved.
- Restores all7 authored water objects (plane,5 image reflections,border) with
  original external images/masks, layers, mesh deformation and camera scrolling.
  Historical static-scene coverage is retained. Water follows the session clock.
- Renderer supports per-quad additive blending for recovered effect images.
  Russian UI unchanged; English option remains a final-project requirement.

## Evidence and verification

Focused reports: [pickups](b6c_pickup_results.md), [exit](b6c_exit_results.md),
[water](b6c_water_results.md). Fresh immutable-source Ghidra bundles54/52/49
records; old/fresh selector reproduction and external asset hashes retained.
Root reviewed fresh exit mesh/detachment/update exports and plane vtable.
All three sessions closed without annotations or database snapshots.

Final build without warnings: `b6c_build_final.log`.
Focused6/6 PASS17.67s: `b6c_focused_final.log`.
Full54/54 CTest PASS162.07s, all50 prior tests retained: `b6c_tests_final.log`.
Six1000-tick prior CLI schemas match at30/60/100/120/144 simulated render Hz
(30 comparisons),233 frozen executable/src/prompts hashes unchanged:
`b6c_trace_final_comparison.json`. Separate pickup and exit visual-state traces
agree at five schedules. Water corpus2044 checks covers authored resources,
geometry/UV/time numbers, malformed configurations and finite mesh coordinates.
Aggregate source/executable hashes: `b6c_verification.json`.

These checks establish build/test success and evidence-based conformance of
the bounded subset, not original runtime or GPU equivalence. No original or
portable GUI execution, installs, asset writes/copies, host/Git mutations/pushes.

## Visual review and remaining questions

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Check pickup flights and arrival bursts, detailed door breakup/final crystals,
and water texture/reflection/surface movement while walking/swimming. Check
pause/resume and fresh-game reset. Exact original shared visual RNG/activity
phases and interpolation/rasterization remain provisional. Initial exit ground
plumes, crystal blink/lighting, shake and sound remain omitted. Static authored
water reflection images are supported; general dynamic reflections are unknown.
Idle special-pickup glows remain outside this collection-trigger correction.

STOP for user graphical recheck. Remaining saves/settings/audio and Android are
not authorized by B6c completion. No dependency setup required in this unit.

## User-managed commit

Existing branch path-b6 at fb2bde9; no branch switch needed. These stage B6c
implementation, evidence and planning/handoff documentation. Original game
assets/executable and ignored build products are excluded.

```bash
git add NOTES.md RESUME.md port recon
git diff --cached --stat
git commit -m "fix: add pickup effects exit details and original water meshes"
```
