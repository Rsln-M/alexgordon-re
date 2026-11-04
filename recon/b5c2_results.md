# B5c2 checkpoints — 2026-11-04

**B5c2 DONE; B5 remains OPEN.** User approved this bounded unit with “go”.
Pending B5b/B5c1 changes on path-b5 at6f5310d were preserved. No Git mutation,
installation, host change, graphical launch or original execution occurred.

## Completed units

1. Fresh checkpoint initialization, preset, animation/contact and lifecycle
   evidence. Final `b5c2_evidence_04.json` retains53 queries;30 exact saved
   queries reproduce identical normalized results. Index records old/new IDs.
   Ghidra12.1.4 immutable-source session closed without annotations or saved edits.
2. Pure checkpoint definitions/spawns and animation transitions; all three
   actors integrated into the portable LevelSession and existing contact grid.
3. Stable activation events, stored respawn state, layer-aware drawing, terminal
   notification and appended session traces. R creates a fresh portable session.
4. Focused checkpoint/lifecycle/capacity tests, source review, full regressions,
   deterministic traces and preserved hero-baseline comparison.

## Implemented and evidence-supported

High-confidence decoded instruction contract is in `b5c2_checkpoint_evidence.md`.
Factory0x40d460/vtable0x5feacc establish category8 and null actor-query;
initializer0x458f60 selects looping sleep. Preset0x4591a0 loads sleep, wake_up
and idle1..idle6. Callback0x459090 accepts type1001 once, selects nonloop wake_up
and writes its coordinates to context hero+0x1d8/+0x1dc;0x4103d0/0x40b180
establish the hero binding. Subsequent overlap leaves the latest respawn unchanged.
Other activated checkpoints remain activated. No physical response is added.

Tick0x458fe0 advances animation and selects sleep or a random idle at endpoint.
It preserves unchanged animation selection, including repeated RNG draws while
holding an unchanged nonloop idle endpoint. Initial sleep switches from loop to
nonloop after its first endpoint. Definition/animation bounds drive interaction;
serialized bounds drive grid/activity. Offscreen animation freezes, reentry
resumes, activation persists (0x4291a0/0x429200/0x474e30/0x429290).

Read-only corpus: IDs796/798/799 at(-1960,-560),(831,-179),(3409,-82), layer23.
Authored bounds(-60,-57,117,99); INI bounds(-80,-150,160,300). All eight JPEG
strips and companion masks resolve through the existing image loader.

Pickups/checkpoints share source order per grid cell and one first64 contact
queue, using the existing pre-WRF contact stage. Exactly one hero is retained.
Session state adds optional latest checkpoint and float respawn coordinates;
fresh reset initializes them to no checkpoint/initial hero spawn.
`--session-trace` appends checkpoint, respawn float bits, each checkpoint's
activation/activity/registration/clip/phase/cycles/loop, RNG and event identities.
`--trace` retains the accepted hero schema. Drawing uses selected clip offsets,
frame UVs, source identity and layer; terminal output reports activation.

## Tested and compared

- Final Debug configure/build PASS without warnings; full CTest29/29 PASS.
  Logs: b5c2_configure_final.log, b5c2_build_final.log, b5c2_tests_final.log.
- Focused7/7 PASS. Checkpoint unit24 checks; corpus101 checks (including unit).
  Numeric draws, wrapping state, malformed/truncated definitions, invalid
  identity/position/parent/bounds, clip strip dimensions and shared bounds pass.
- Sleep step102 reaches its first endpoint at tick201; wake step204 reaches
  its endpoint after21 ticks. Unchanged sleep and random idle held endpoints
  are checked, along with hero-only/repeated activation and all three stored
  authored coordinates in separate in-memory placement fixtures.
- Simultaneous equal contacts preserve source order; last activation wins;
  no score/count/health effects or peer clearing. Activity strict-edge/nextafter,
  interaction strict-edge/nextafter, larger INI contact box, offscreen stale
  registration/freeze/removal/reentry, fresh reset and draw offsets/UVs pass.
- Mixed capacity fixture: first64 pickups, next64 pickups, remaining53 pickups
  plus3 checkpoints on tick3. No checkpoint family is appended ahead of source
  order; all callbacks share the existing capacity/dedup/order rules.
- Activated fixture full session/RNG traces match at simulated30/60/100/120/144Hz
  over600 ticks; fixed viewport keeps all three idles active. This is a test
  fixture, not a normal gameplay route or runtime observation.
- Real-map CLI1000-tick traces match at the same five schedules. Hero projection
  is byte-identical to b5b_trace_100.tsv, including roll. Final4 pickups/80 points,
  no checkpoint reached by that demonstration route. Saved b5c2_trace_100.tsv,
  b5c2_trace_comparison.json; reusable tools/check_port_session.py refuses to
  overwrite evidence artifacts.
- 39 selected prior C1-recorded artifacts retain their hashes, including B5b
  evidence, original traces and unchanged pickup/contact/session tests. Original
  executable SHA-256 remains expected. No frozen src/, prompts/ or assets changed.
  git diff --check PASS. Final artifact hashes in b5c2_verification.json.

## Provisional and unknown

Original shared RNG seed and excluded consumers are unknown. Portable sessions
explicitly start subset seed1 and reproduce0x45900e..0x45906e game-code draw/
selection arithmetic; this does not establish original idle sequences. B4 camera
policy, renderer/lighting/batching and x87 precision limits persist. Excluded
actor families can affect full-map queues/order/RNG. Graphical checkpoint and
pickup acceptance remains pending; numeric rendering tests are not a visual run.

CHECKPOINT audio routed by0x4086f0 is represented by an event/terminal notice;
audio remains B6. Original death/lives/restart, checkpoint/pickup persistence and
actual respawn application remain B5d2. R is a fresh-session/debug reset only.
No original-runtime equivalence, Android execution or GPU measurement is claimed.

Next proposed bounded unit: **B5d1 water/fall/damage**, per B5a sequence. It needs
separate approval; death/restart stays B5d2, turtles/exit later B5, HUD/audio/saves
B6, Android B7. Stop here.
