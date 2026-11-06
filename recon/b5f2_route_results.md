# B5f2 deterministic route unit — 2026-11-05

Implemented `port/tests/level_route.cpp` against the real, unmodified external
`map1-1.map`. This is portable implementation verification, with no new binary
claims and no original execution. Route inputs are test fixtures, not recovered
original demos or AI. Neither scenario edits the scene, relocates the hero,
injects damage, changes the viewport, or bypasses gameplay.

## Acceptance reached

- Real spawn `(-5831,-57)` to completion in5047 ticks, with health4/lives3.
  The first route reaches checkpoints796/798/799 at zero-based input ticks
  1318/2498/3428; win begins4510 and completes5046. Reset repeats the same full
  trace, including actor state and events.
- Recovery uses the same real route through tick3699, then waits underwater.
  Natural air depletion/drowning starts death11663, life-lost11765, and an
  Enter-style request retries at11766. Retry restores checkpoint799 exactly,
  health4/lives2, and preserves session collection/actor state through the
  existing lifecycle. Continued input reaches win12821/completion13357.
- Both scenarios agree tick-for-tick at simulated30/60/100/120/144Hz. Each
  schedule also repeats the normal route after reset. Exactly one completion
  event occurs per run, each run reaches all three checkpoints, and the
  completed hold remains stable.
- Final integrated routes encounter all eight tutorial keys: `tu_checkpoint`,
  `tu_exit`, `tu_hit`, `tu_money`, `tu_star`, `tu_turtle`, `tu_water`, and
  `tu_water_jump`. The optional secret is not on this main route: secret count
  remains0 and no false secret event occurs. Reset clears guidance state.

The route deliberately descends the central staggered platforms by moving
right toward x-1300, left toward-1380, then right onto the lower path. Near
x4000 it swims down beneath the wall, then surfaces near x4900. Simple
uninterrupted right+jump input is insufficient; exploratory logs preserve those
blocked attempts rather than calling them gameplay defects.

## Verification and evidence

Build `level_route_tests` without warnings, then:

```sh
port/build/level_route_tests \
  '/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS' recon
```

PASS216354 checks, recorded in `b5f2_route_checks.log`.
`b5f2_route_verification.json` records SHA-256 identities and state milestones.
Inputs are in `b5f2_route_inputs.tsv` and
`b5f2_route_recovery_inputs.tsv`. Compact100Hz traces preserve exact float bits,
phase, lives, health, checkpoint and a fingerprint of the complete rich trace.
The test compares complete session/turtle/combat/completion/guidance strings directly in
memory; equality does not rely on the compact fingerprints. The inputs in the
test are fixed tick-indexed controls, not adaptive state-based navigation.

This route proves reachability and deterministic lifecycle integration of the
portable slice. It does not prove original runtime equivalence, Android/GPU
behavior, all collectible reachability, optional secret access, or graphical
visibility. Guidance integration is included in the focused rerun; secret
behavior is covered by the parent's separate tests. Milestone regression and
graphical acceptance remain the parent B5f2 work.
