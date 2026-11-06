# B5d2 death/lives/checkpoint retry — 2026-11-04

**B5d2 DONE; B5 remains OPEN.** User approved with “Implement the plan”.
Pending B5d1 work on path-b5 at b9a8634 was preserved and extended. Git remains
user-managed; no Git mutation, installation, host change or GUI launch occurred.

## Completed units

1. Fresh immutable-source REA/Ghidra lifecycle investigation:56 records in final
   `b5d2_evidence_07.json`;30 prior exact selectors reproduced identically.
   See `b5d2_lifecycle_evidence.md` and `b5d2_evidence_index.md`. Session closed
   without annotations or retained database edits. Earlier numbered exports
   are cumulative checkpoints, not additional independent observations.
2. Hero death damping/gravity, grounded die selection and one endpoint handoff;
   real die strip/mask; dedicated checkpoint respawn with vitals/motion reset.
3. Session lives/phases and once-only events, explicit Enter confirmation,
   actor/counter/checkpoint persistence, terminal GameOver and trace extensions.
4. Numeric/real-map fixtures, full regressions, five-rate traces and closeout.

## Implemented and evidence-supported

Death update `0x4126b0` ignores normal movement/swim input, stores velocity*.9,
then adds promoted float.6 gravity, while WRF integration continues. Grounded
selection starts state22 die; its changed playback cycle invokes accounting
once. External cat.ini supplies9 frames/1000ms: fixed step92, endpoint101
playback advances after selection, clamped frame8. No arbitrary fall-kill plane
or airborne timeout is added. A hero with no floor can remain dying airborne.

Context table0x5ffe34 binds life setter `0x410880`, lost-life `0x47c350`,
game-over `0x47d660` and reset `0x47d9a0`. Fresh normal sessions use3 lives
(`0x478a90`). Each completed death decrements once; positive remaining lives
await explicit confirmation. `0x47b020` resets after the confirmation tick.

Reset restores health4/max5 and air0/max40000, resets only hero, and applies
stored coordinates via `0x412310`; water respawn supplies full air/swim_idle.
Pickups remain collected, score/count/stars/bits survive, checkpoints stay
activated, and ordinary actor phases/registration/subset RNG are retained.
Facing/angle survive hero reset; diagnostic tick/damage count retention is
portable instrumentation policy. Existing B4 camera policy follows restored hero.

Contacts stay live during death: `0x40acc0`, `0x45b570`, `0x459090` have no
supported pickup/checkpoint death gate. This replaces B5d1's temporary contact
suppression. A post-lethal health pickup can change health without canceling
death. Life notices/events are published at session tick end; original setter
callback ordering is not exposed as an external callback API.

Public API: `SessionPhase`, `LifecycleEvent`, session lives/phase,
`request_retry()`, per-tick `lifecycle_events()`, dedicated hero respawn.
Enter queues retry once while AwaitingRetry; R resets the full portable session.
`--session-trace` appends lives/session_phase/death_complete/lifecycle_events
(50 columns); previous46 columns and18-column legacy `--trace` remain intact.

## Verification

- Final Debug configure/build PASS without warnings; full33/33 CTest PASS,
  preserving all31 prior entries. Historical lethal-hold assertions were updated
  to test death progression. Logs: `b5d2_configure_final.log`,
  `b5d2_build_final.log`, `b5d2_tests_final.log`.
- Lifecycle838 unit/corpus checks: death arithmetic/input/airborne/endpoint
  boundaries; real clip/mask; once-only lives/events; initial spawn; all authored
  checkpoints796/798/799; latest simultaneous checkpoint; water respawn;
  repeated death/game over/fresh reset; retry rejection and duplicate confirmation;
  all181 pickups/counters preserved. Paired retry/nonretry sessions prove same-tick
  actor animation/activation/registration/RNG are unchanged by respawn.
- Two1200-tick fixtures agree at simulated30/60/100/120/144Hz, including all
  lifecycle state/events. Both execute3 deaths,2 retries and1 game over. Second
  fixture relocates hero/pickups to checkpoint796 in memory, retains181 collected
  pickups/2930 points/3 stars across retries. Export2400 rows/52 columns prefixes
  scenario and fixture tick to50 session fields. Final export:
  `b5d2_lifecycle_final_trace_100.tsv`; event audit in
  `b5d2_lifecycle_trace_comparison.json`. Earlier `b5d2_lifecycle_trace_100.tsv`
  is the preliminary normal-spawn-only fixture, not final authority.
- Hazard1597 checks and350-tick water/death fixture still agree across five
  rates: `b5d2_hazard_checks_final.log`, `b5d2_water_trace_100.tsv`.
- Ordinary1000-tick CLI full traces agree across five rates and preserve all46
  B5d1 session columns byte-for-byte, including accepted18-column hero baseline.
  Four pickups/80 points, no hazards/checkpoint/death reached on this route.
  `b5d2_final_trace_100.tsv` / `b5d2_final_trace_comparison.json`.
- Executable hash expected; frozen src/, prompts/, original assets, historical
  reports and Git metadata untouched. `git diff --check` PASS. Commands/hashes
  and preservation checks are recorded in `b5d2_verification.json`.

## Provisional / unknown / next

Enter substitutes for original click/text-readiness gating; GameOver holds the
portable simulation until R instead of implementing B6 menu/profile flow.
No full special-mode/timeout/trigger death states, spawn effects, HUD/audio or
save persistence. Other actors are absent; the context reset does not reset
them, but their complete lifecycle is not claimed. Graphical death/retry and
earlier pickup/checkpoint/water/damage acceptance remain pending. Original
camera/shared RNG/x87/runtime equivalence and Android remain unresolved.

**Next proposed bounded unit: B5e1, the five turtles' definitions, animation,
patrol and terrain response.** Requires separate approval. Contact/defeat is
B5e2; exit and full-level milestone later B5, menus/saves B6, Android B7.
Stop at B5d2 completion.
