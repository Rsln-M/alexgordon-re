# B5e2 turtle contact, defeat and drops — 2026-11-05

**B5e2 DONE; B5 remains OPEN.** User approved “Implement the plan.” The user
also accepted B5e1 turtle visuals. Pending B5d1/B5d2/B5e1 changes were preserved
on path-b5 at b9a8634; Git remains user-managed, with no Git mutations.

## Completed units

- Focused immutable-source REA/Ghidra investigation: contact/dispatch, direct
  defeat, hero bounce, drop generation/selection, dynamic pickup lifecycle and
  numeric conversion. Final cumulative b5e2_evidence_10.json has49 records;
 41 distinct earlier selectors reproduce equal normalized results, none differ.
  Evidence contract and old/fresh ID index are b5e2_contact_evidence.md and
  b5e2_evidence_index.md. Session explicitly closed without annotations,
  snapshots or retained database edits. No original execution.
- Hero/turtle bodies now enter ordered contact detection. Above-threshold
  contacts defeat a normal turtle and bounce Alex; side/below contacts use
  recovered damage/impulses and existing immunity/death. No downward-speed
  requirement or special double-jump attack is invented. Actor masks require
  no new physical-response solver. Defeat retains clip/facing, launches vy=-10,
  clears terrain/contact behavior and disables when the current image leaves
  the viewport. Offscreen reentry cannot resurrect it.
- One-time defeat creates5..11 collectible rewards: small/big coins, health
  or life, with recovered count/selection/angle/velocity formulas. Owner-touch
  suppression, .98 drag, gravity/water gates, WRF restitution/friction/decay,
 1000-tick expiry and flashing are implemented. Life/health have zero gravity
  but the same expiry. Collection updates existing count/score/health/lives.
  Enter preserves actors/rewards/RNG; R creates a fresh session.
- Separate combat diagnostics, independently testable simulation helpers,
  real-map fixtures, documentation, tracker and Linux build handoff completed.
  Each work unit is recorded in NOTES.md §11.22.

## Verification

Final configure and clean Debug build PASS without warnings:
b5e2_configure_final.log / b5e2_build_final.log. Full **37/37 CTest PASS**,
retaining all35 existing entries: b5e2_tests_final.log. No old tests removed
or weakened. Two new entries are turtle_combat_unit/turtle_combat_corpus.

**52280 combat checks PASS** (b5e2_combat_checks_final.log): strict height
threshold, above/side/below and velocity/double-jump independence; signed
impulses, immunity, lethal damage,24-tick bounce arithmetic; all five turtles'
defeat physics; one-time spawning, four reward kinds, fractional-health weight
truncation, life/health effects, owner delay/separation, expiry/water/flash
boundaries, WRF bounce/friction/decay, reentry/reset and paired same-tick
Enter-retry preservation. Malformed combat definitions reject explicitly.

A1300-tick real-map combat fixture defeats a turtle, collects spawned rewards
and retires the defeated sprite. Complete session/turtle/combat traces agree
at simulated30/60/100/120/144Hz. b5e2_combat_final_trace_100.tsv interleaves
three rows per tick (session50/turtle3/combat5 columns). These are simulated
render schedules, not GPU timing or original runtime observations.

Ordinary1000-tick CLI traces agree at those five schedules and are
**byte-identical to the accepted B5e1 trace**, retaining all50 session columns
and18-column hero baseline. b5e2_final_trace_100.tsv and comparison.json retain
the check. Inspector, help and separate --combat-trace CLI PASS. Exe/frozen
src/prompts hashes, Git branch/HEAD and whitespace checks PASS. Verification
commands, artifact/source hashes and results are in b5e2_verification.json.
No dependency installation, asset copies/writes, host changes or GUI launch.

## Test build and manual acceptance

Run from a normal desktop terminal:

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

A/D or arrows move; Space/Up/W jump; Shift walk; Ctrl crouch; Enter retry after
life lost; R fresh session; Escape quit. Walk right to a turtle. Check side-hit
knockback/immunity, jump onto it from above, observe Alex's bounce and flying
turtle, collect rewards, then check death/Enter and R. Earlier implemented
pickups/checkpoints/water remain included. Combat graphical acceptance is
pending user testing; B5e1 visuals are separately user-accepted.

## Interfaces and limits

New TurtleCombatParameters/contact/drop helpers, HeroSimulation/HeroLevel
bounce, SessionDrop/CombatEvent and read-only LevelSession drops/combat_events
are portable types. CollisionWorld::solve optionally decays restitution per
terrain callback (default1). Separate --combat-trace schema preserves prior
CLI schemas; port/README.md describes its fields and rebuild commands.

Evidence-supported rules link to0x440bf0,0x44aa60/0x44a9f0,0x41bed0,
0x4403d0,0x45d350/0x45d210 and0x45cf90/0x45d140. Build/test success is
separate from evidence-based conformance; runtime equivalence is unestablished.

Top unresolved limits: visual combat acceptance; original RNG seed/shared
consumer ordering (portable count/velocity and kind streams each start at1,
separate from accepted turtle/checkpoint streams); CRT trig identification is
call-site inference, with std::cos/std::sin and float storage rather than CRT/
x87 equivalence. Dynamic drop activity uses current animation bounds with
500-tick grace and a saturated offscreen counter as portable subset policy;
full original dynamic registration/activity geometry is not established.
Static-WRF equal-time order and registered-object/moving-surface terrain remain
provisional/unsupported, as before. Life/health glow overlays and sounds remain
omitted. Camera is existing portable policy. No direct defeat score is added.

Exit/entrance completion B5f1 and full-level route B5f2 remain unfinished and
need separate approval. B6 menus/HUD/audio/saves and Android B7 remain later.
**Stop at B5e2 completion.**
