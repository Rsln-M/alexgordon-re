# B5e1 turtle patrol and Linux build — 2026-11-05

**B5e1 DONE; B5 remains OPEN.** User approved “Implement the plan.” Pending
B5d1/B5d2 changes on path-b5 at b9a8634 were preserved; no Git mutations.

## Completed units

1. Focused immutable-source REA/Ghidra turtle investigation:96 records in
   final nonempty `b5e1_evidence_14.json`;24 exact prior queries reproduce the
   same normalized results. Evidence contract/index retain addresses and IDs.
   Earlier bundles are cumulative; after continuation the live ledger was
   empty (export15), and explicit close returned null. No annotations or
   original execution occurred.
2. External turtle definitions and portable idle/move simulation: signed
   distances, strict timers, facing, acceleration/damping/gravity, terrain probes
   and reset snap. New WRF swept-line query reuses established SAT primitives.
3. Level session integration for all five original identities/layers: patrol
   activity extent, offscreen grace, activation reset, retry preservation,
   presentation and separate diagnostic trace. Each unit is recorded in NOTES.
4. Malformed-input, numeric, corpus and cross-rate verification; final Linux
   build, launch documentation and phase handoff.

## Verification and build

- Final Debug configure and clean build PASS without warnings; handoff rebuild
  also PASS without warnings. `ninja -C port/build -n` reports no work.
  Logs:`b5e1_configure_final.log`, `b5e1_build_final.log`,
  `b5e1_build_handoff.log`.
- Final full **35/35 CTest PASS**, retaining all33 prior tests and adding
  turtle_unit/turtle_corpus. Final-source authority:`b5e1_tests_handoff.log`.
  Earlier `b5e1_tests_final.log` also passes35/35, before the last truncated-tag
  validation tightening. No tests were removed or weakened.
- **10102 turtle checks PASS**:`b5e1_turtle_checks_handoff.log`. Tests cover
  all five identities and signed extents, numeric reset floors, idle2000 vs
  move2010ms, cap.7, turn/coast/damping, animation tick71 boundary, wall/edge/
  step probes, zero-time unit-diagonal support, malformed/truncated definitions,
  four real alpha masks, offscreen699/700 boundary, removal/reentry, R reset,
  and same-tick control comparison proving Enter preserves turtle state/RNG.
- A3000-tick changing-viewport fixture exercises movement of every turtle and
  reentry, producing identical complete turtle traces at simulated
  30/60/100/120/144Hz. Final trace:`b5e1_turtle_final_trace_100.tsv`;
  comparison:`b5e1_turtle_final_trace_comparison.json`. Three columns, five
  actors per row,23 fields per actor. These are simulated render schedules,
  not GPU timing or original runtime observations.
- Ordinary1000-tick CLI traces agree at five schedules and preserve **all50
  B5d2 session columns**, including the18-column hero baseline, byte-for-byte.
  `b5e1_final_trace_100.tsv` / `b5e1_final_trace_comparison.json`. The final
  handoff binary was checked against that accepted baseline again. This route
  collects four pickups/80 points and does not activate turtles.
- `--inspect` / `--help` PASS:181 pickups,3 checkpoints,5 turtles, correct
  controls. `b5e1_inspect_final.log` / `b5e1_help_final.log`.
- Original exe and frozen src/prompts hashes unchanged; Git HEAD/branch
  unchanged; `git diff --check` PASS. No installation, host changes, escalation,
  asset copies/writes, GUI launch or original run. Final input identities in
  `b5e1_asset_hashes.json`; commands/hashes/checks in `b5e1_verification.json`.

The test build is `port/build/alexgordon_hero`, a Linux x86-64 Debug executable
using installed SDL/GLES libraries and read-only external game assets. Run
from any terminal directory:

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

A/D or arrows move; Space/Up/W jump; Shift walk; Ctrl crouch; Enter retry after
life lost; R fresh session; Escape quit. Walk right to find the first turtle;
watch idle/patrol/turn, leave it offscreen and return. Existing pickup,
checkpoint, water, damage and death/retry behavior is included. Check window
resize and presentation of those capabilities in the normal desktop session.
Visual acceptance remains pending; no graphical pass is claimed here.

## Interfaces and limits

New `TurtleDefinitions`, `TurtleSimulation`, definition readers and spawn
decoder are independent of SDL/GLES. `LevelSession::turtles()` exposes read-only
actor state, `turtle_trace_row()` supplies the separate CLI `--turtle-trace`
schema, and `CollisionWorld::sweep_line()` supplies WRF probes. HeroLevel offers
read-only access to its existing collision world. Prior trace formats remain
unchanged. Trace fields and rebuild commands are documented in port/README.md.

Evidence-supported normal behavior is documented in
`b5e1_turtle_evidence.md`: initialization/reset0x44a530/0x44a7a0,
update0x44f080, patrol0x44b460, probes0x441380/0x440700,
activation0x474e30. The supplied preset does not enable ordinary sleep/chase/
attack branches. Combat bodies are excluded from the pickup/checkpoint queue
until B5e2; turtles currently pass through the hero.

Top unresolved questions: graphical acceptance; original shared RNG seed and
consumer ordering (portable turtle stream is separate seed1); collision on
registered object surfaces/moving platforms and equal-time WRF ordering.
Camera/x87/runtime equivalence limits remain. Context powerups, sleep/freeze
effects, combat/defeat/drops and audio are excluded from this capability.

**Next proposed bounded unit: B5e2 turtle/hero contact, damage/defeat and any
reachable drops.** It requires separate approval. Exit/full-level completion
remain later B5; menus/HUD/audio/saves B6 and Android B7 remain unstarted.
Stop at B5e1 completion.
