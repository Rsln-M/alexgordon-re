# B5f1 exit presentation correction — 2026-11-05

User reported an initially crystal-shaped exit/raised flag followed by a
transformation that removes the exit. This correction replaces the B5f1 visual
handoff's instruction to expect the entire doorway to disappear. Historical
reports remain intact. B5f2 is unstarted.

## Findings and changes

Fresh read-only REA/Ghidra observations: `b5f1_visual_evidence_02.json`,10
records. `b5f1_visual_evidence_index.md` records old/fresh IDs: all7 repeated
selectors have identical normalized results;3 selectors are new. This is fresh
static verification against the expected immutable executable SHA-256, not an
original runtime observation. Ghidra closed without annotations or snapshot.

- **High confidence:** drawing `0x4614b0` tests entrance state at +0x398.
  Assembly `0x4614c2..0x4614dc` sends states0/1 to `0x468b47` (outer door),
  state2 to crystal composition then mesh, state3 to persistent crystals.
  Initialization `0x4604c0` binds +0x218 to crystal/back and +0x224 to gate/front.
  The port had drawn these crystal images over the idle door, then omitted
  them during destruction and once open. It now uses the recovered branches:
  intact door initially; crystal back/front beneath breaking door cells; both
  crystal pieces retained after the outer door retires and during completion.
- **High confidence:** the idle/raising drawing tail in `0x4614b0` centers
  each pupil by integer half image size and draws eyelids last. The port now
  follows that order and placement, rather than placing pupils after eyelids
  with their top-left corners on the authored centers.
- **High confidence:** mesh draw `0x4707e0` calls cell draw `0x470060`;
  detached-cell alpha is remaining lifetime times255 divided by250ms.
  `0x46ff30` initializes250ms lifetime. Regular portable cells now fade on
  retirement; first post-update detached cells have alpha244, intact cells255.
- **High confidence:** flag initialization `0x45e9d0` zeros state/elapsed/scale;
  update `0x45ead0` and draw `0x45eb60` gate growth/animation/drawing on
  activation. The existing flag simulation/drawing already follows these gates.
  No separate initially raised animated flag was reproduced by the headless
  fixture; the pole is a distinct authored image. Added checks explicitly prove
  bare pole before contact, small flag near the base after contact, full-size
  flag at the top after1000ms, persistence, and reset. Visible acceptance of
  the user's reported flag issue still requires a graphical recheck.

No public interfaces, simulation/contact/completion timing, random streams,
trace schemas or asset loading policies changed. Original movement of jittered
mesh fragments remains provisional: regular cell geometry is retained. Blink,
lighting, particles, sound and shake remain omitted. This work does not claim
complete rendering or runtime equivalence.

## Verification

Focused entrance tests pass after an unchanged reset behavior was reflected in
a new assertion: reset immediately rediscovers visible actors, so the expected
result is an intact door and bare pole immediately, not an empty actor list.
The initial failed assertion and final focused logs are retained.

Hero and affected test builds pass without warnings. Full39/39 CTest PASS;
final focused2/2 PASS after adding the numeric80ms flag position assertion.
Results are recorded in `b5f1_visual_verification.json`,
`b5f1_visual_tests_final.log` and `b5f1_visual_tests_position_final.log`. The expanded corpus fixture passes997 checks,
including image content/order, authored offsets, pupil centering, fade alpha,
flag scale/position, crystal persistence, completed hold and reset. The original
538-tick real-WRF endpoint is retained. Its1600-row two-cycle completion/session
trace agrees at30/60/100/120/144 simulated render Hz and is byte-identical to
the prior B5f1 exported trace (SHA-256
`85a00b68d2700f9741c508f0f97f32634357989011612fa42e66513e03d59f61`).

## Manual acceptance

Run the rebuilt `port/build/alexgordon_hero` with the usual external
`--asset-root`. Approach the doorway near world x6019. Before contact expect an
intact outer doorway and bare flagpole; contact raises the flag, then the outer
door breaks/fades away to reveal a persistent crystal doorway. Victory and the
one-shot completion hold follow. R restores the intact door and bare pole.
Graphical acceptance remains pending; stop after this correction. B5f2, menus
and Android are not included.

All233 immutable executable/frozen-source/prompt hashes are unchanged. No
original or GUI execution, installation, asset writes/copies, host changes,
Git mutations or pushes occurred. Pending work on path-b5 is preserved.
