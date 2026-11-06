# B5d1 water/fall/damage — 2026-11-04

**B5d1 DONE; B5 remains OPEN.** User approved this bounded unit with “go”.
Started clean on path-b5 at b9a8634; Git remains user-managed. No Git mutations,
installation, host changes, GUI launch or original execution occurred.

## Completed units

1. Focused REA/Ghidra evidence for map flags, water/reset/entry/exit, swimming
   physics/animation/air/boost, damage/health/impulse/immunity and hazard ordering.
   Authority: b5d1_hazard_evidence.md and b5d1_evidence_index.md. Final main
   bundle b5d1_evidence_08.json72 records, plus constants bundle1 record;28
   earlier exact saved queries reproduced identically, with old/new IDs
   recorded. Both immutable-source sessions closed without retained edits.
2. Portable shared health/air context, water/fall/damage simulation and session
   integration, four clips/masks, endpoint/loop/reverse handling, animation time
   scaling, visual-only deformation, immunity blink and terminal damage notices.
3. Dedicated numeric/unit/corpus cases and complete deterministic session traces;
   preserved legacy hero trace, focused review and full regression closeout.

## Implemented and evidence-supported

Map flags come from the header (0x40ab30); bottom and midpoint water tests have
strict zero boundaries (0x41ce50/0x41ce90). Entry follows normal movement and
requires jump-stage0 (0x412cbc..0x412cd4). Reset uses stored spawnY instead.
Swimming (0x413900) has recovered acceleration/drag, Y90/120 surface band,
definition-derived y<127 surface exit, air depletion/refill and49-tick thrust
interval after post-decrement boost. Air starts at maximum40000 in water.

Damage (0x41d250/0x410dd0/0x4108d0) applies additive impulse, negative health
change,100 immunity ticks, blink and a deferred nonloop damage clip. Nonnegative
requests apply impulse only. Bit4 hazard damage-.25 tests current selected
bounds at bottom>-1; map1-1 flags0x0b do not enable it. No arbitrary fall-kill
height was added. Existing ordinary falling remains the B4 floor-counter slice.

LevelSession owns health/air through HeroVitals; HeroLevel supplies decoded
current/swim/normal bounds and endpoint feedback. --session-trace appends14
water/air/boost/immunity/death/visual fields (46 total columns); --trace retains
its18-column schema. Up/W and Down/S swim vertically; Space/Up/W can surface
jump; either Ctrl edge can boost when eligible. Bindings remain portable policy.

## Verification

- Final Debug configure/build PASS, no warnings. Full CTest31/31 PASS, including
  all prior29 entries. Logs: b5d1_configure_final.log, b5d1_build_final.log,
  b5d1_tests_final.log. Independent supported-slice code review found no blocker.
- Hazard unit175 checks; corpus1597 including unit. Covers map flags, strict
  boundaries and adjacent floats, reset-vs-midpoint/delayed entry/jump gate,
  surface bands/exit/refill, .97 drag, reversal/caps, drowning/rejected-damage
  refill, both boost edges and49 thrust ticks, negative/nonnegative impulses,
  source206 protection gate, fractional/zero-clamped health,99/100 immunity,
  six hidden/five visible blink, and selected swim-vs-idle bounds during pulse.
- Real damage clip2 frames/100ms uses fixed step204 and reaches its endpoint
  after11 playback advances; normal selection resumes on session tick12 after
  selection tick1. Water transition3 frames/150ms, looping/reverse/endpoint,
  nearest/even speed conversion, sprite extents and decoded masks are tested.
- Same-tick bit4 damage precedes a health pickup:4→3.75→4.75 in a copied scene
  fixture. Assets and historical map coverage were not rewritten.
- Full350-tick relocated water/damage/lethal-handoff session traces agree at
  simulated30/60/100/120/144Hz. Saved350 rows/46 columns in
  b5d1_water_trace_100.tsv; fixture inputs and damage injection are defined in
  port/tests/hero_hazards.cpp. This is an in-memory placement fixture, not a
  normal gameplay route or original runtime observation. It traverses all
  three water clips and accepts two damage requests before the portable hold.
- Final real-map CLI1000-tick full session traces agree at the same five rates;
  accepted B5b/B4 hero projection remains byte-identical. Four pickups/80 points,
  no water/damage or checkpoint reached. Saved b5d1_final_trace_100.tsv and
  b5d1_final_trace_comparison.json. The earlier b5d1_trace artifacts are
  preliminary checks; final artifacts above are authority.
- Executable SHA-256 remains expected. git diff --check PASS; no frozen src/,
  prompts/, prior recon reports, original assets or Git metadata were modified.
  Artifact/code hashes and reproducible verification commands are recorded in
  b5d1_verification.json. Test exports refuse existing output and asset paths.

## Provisional / unknown / next

A lethal request exposes the B5d2 boundary and holds hero physics/animation on
following updates. That hold is explicit portable inspection policy, not death
simulation. Death animation, lives, restart, checkpoint restore and pickup/actor
persistence remain B5d2. R still makes a fresh session. Other actors continue
under the existing session policy; whole-game death ordering is not claimed.

Opaque CRT helper0x5dedd0 is not reconstructed; std::sin for its visual water
pulse is inference. Water clipping/reflections, particles and audio remain
unimplemented; graphical water/damage/pickup/checkpoint acceptance is pending.
Existing B4 normal-state simplifications/camera/x87 limits and checkpoint subset
RNG-seed limits remain. No original runtime equivalence, Android execution or
GPU-rate validation is claimed.

**Next proposed bounded unit: B5d2 death/lives/restart and checkpoint restore.**
It requires separate approval. Turtle/exit work remains later B5, HUD/audio/saves
B6 and Android B7. Stop at B5d1 completion.
