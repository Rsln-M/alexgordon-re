# B4 hero/static collision slice — 2026-11-03

**Implemented; BLOCKED on visible acceptance.** B4 authorization persists.
No B5 work started or authorized. Branch path-b4, base f3057ea. Pending B3
closeout files preserved; user manages Git. No commits, branch changes,
installation, escalation, host changes, original execution or asset copying.

## Completed units

* B4a: fresh normal10ms timing and ordered movement/collision/integration.
* B4b: static WRF endpoint/flag collision, full bounds vs one-sided foot strip,
  swept tests, slope response and recovered integration order.
* B4c: normal hero run/walk/crouch, floor grace, initial/double jump, gravity,
  static collision and deterministic tick-indexed inputs.
* B4d: eight cat.ini clips, fixed-point playback, masks, sprite offsets/mirroring,
  actual map1-1 spawn/player-layer placement, portable follow camera/reset.
* B4e automated milestone: Debug configure/build PASS without warnings;
  CTest20/20 PASS in46.74s, including all13 B1/B2/B3 regressions.

Executable: port/build/alexgordon_hero. New libraries: collision_core,
hero_core, hero_animation, hero_level. B3 static coverage remains unchanged;
B4 adds a separately decoded actor to its original player layer.

## Evidence and verification

Reports: [timing](b4_timing_evidence.md), [collision](b4_collision_evidence.md),
[animation](b4_animation_evidence.md), [movement](b4_movement_evidence.md).
Numbered b4_evidence_01.json through13 are cumulative static reads;13 contains
the complete121-record session. Target SHA-256 matches
425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b.
REA/Ghidra12.1.4 closed without annotations or retained database edits.

Logs: b4_configure_final.log, b4_build_final.log, b4_tests_final.log,
b4_test_detail.log, b4_graphics.log. Source/verification hashes:
b4_verification.json. Frozen src/, sexy133/, prompts/ and assets untouched.

Counts: collision38 synthetic/265 corpus-inclusive checks (51 WRF/8,534
segments); animation206/8,232; hero35/70. Physics expectations cover run
1/1.9/2.71/3, four-tick displacement8.61, jumpvy -2.4/-3.26/-4, double boost,
landing, floor/wall/ceiling/slope, one-sided passage, fast sweep, malformed
queries/headers and frame UVs. Map1-1 hero42 at(-5831,-57), layer26, settles
at(-5831,-33) using animation bounds and124 WRF segments.

Five1000-tick real-map traces compare physics AND animation at simulated
30/60/100/120/144Hz schedules. All TSVs identical, SHA-256
22dd64dc3e0ad1d7e9d8faf3a3bb4aaa5270c93f663f7a3b2fe1b8f838fdb6ef.
See b4_trace_results.json and b4_trace_*.tsv. Physics-only unit traces compare
every tick over20 simulated seconds. No GPU-rate/Android comparison claimed.

## Visible acceptance blocker

Headless --inspect PASS. Sandbox SDL_VIDEODRIVER=x11 smoke loaded/decoded the
slice, then SDL initialization failed with `x11 not available` (exit1).
No framebuffer or actor draw pass observed; no fallback/host workaround/
escalation attempted. B3's user-reported graphical pass remains separate.

Run from the user's normal WSL terminal:

```sh
SDL_VIDEODRIVER=x11 port/build/alexgordon_hero \
  --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS" --smoke-test
```

Then run without --smoke-test. Check left/right or A/D movement, Space/Up/W
jump and release/repress for double jump, Shift walk, Ctrl crouch, R reset,
Escape exit. Check floor/slope contact, mirrored sprites, follow camera,
foreground occlusion, resizing800×600/1200×600/600×900/1024×768, focus pause/
resume and clean exit. Record results with user-reported provenance.
Resolve reproducible failures within existing B4 authorization.

## Conformance limits / open questions

Evidence-derived normal/static subset; original-runtime equivalence untested.
Contact ordering uses file traversal instead of original grid discovery;
corners and x87 precision remain provisional. Camera uses portable offset/
clamping; original smoothing/deadzones, detailed idle/brake selection, run bob
and effects are omitted. Sounds, particles, flag8 reactions, water, ropes,
moving objects, damage/death/progression, enemies and pickups are incomplete.
R is a portable slice reset, not original death/checkpoint behavior.

Fifth WRF float preserved; inspected narrowphase does not use it. Special-mode
ice predicate assumed false in this restricted slice; map1-1 has no ice flags.
Android/touch/lifecycle belong to B7. After visible acceptance, update tracker/
handoff, summarize limits, then STOP. B4 completion does not authorize B5.
