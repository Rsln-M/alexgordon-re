# B4 double-jump roll correction — 2026-11-03

Implemented; automated verification PASS. User's earlier smoke PASS is retained;
visual acceptance of this correction is pending. B4 remains open, B5 unstarted.
This report supplements b4_results.md; its original logs/traces remain intact.

## Cause and change

External cat.ini `[jump_double]` has one frame and time400ms. The old port
advanced its frame player but always drew an unrotated rectangle. The saved
map1-1 trace selects that frame for ticks97–132 (36 ticks). This reproduces the
missing visible roll at the portable code/geometry level; no original execution
or Codex-observed display comparison occurred.

Original update0x4126b0 (assembly0x412efb–0x412f22) adds8 degrees when facing
field+534 is1, subtracts8 otherwise, while animation index10 is selected; other
normal states clear angle+24. Original draw0x4146f0 uses a centered frame at
`(hero.x, hero.y - bounds_height/2)` for index10, ignoring ordinary sprite
offsets. It rotates local corners before camera conversion; mirror remains a
texture-coordinate operation. Normal unattached behavior only is implemented.

HeroSimulation now stores/advances this angle at the recovered100Hz cadence;
HeroLevel passes it to make_hero_quad, which emits the centered rotated quad.
Facing changes reverse the increment; descent/reset clear rotation. Trace adds
an `angle_bits` float32 field. Physics arithmetic, collision bounds and clip
transition rules are unchanged. In particular, no invented rule holds the pose
until360 degrees or until the nominal clip duration: existing descent selects
jump_down. The demo's36 roll ticks accumulate288 degrees before becoming
upright for falling. Original full state composition remains partial, as in B4.

## Static evidence

Saved bundles were consulted first. A focused immutable REA/Ghidra12.1.4
session then reread the relevant update/draw pseudocode and matrix helpers.
Target SHA256:425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b.
Export: b4_roll_evidence_01.json (6 records). Session closed without annotations
or saved-database edits. No original executable or assets modified/copied.

| Address | Saved ID → fresh ID | Scope |
|---|---|---|
| 0x4126b0 | ev_38c0e562bace716ae6049458996a9a68a189bc74031c4fcf8b13d21f4637e233 → same | Facing-dependent8-degree update, reset outside state10. Saved assembly ev_86304c7ec711f50e2e93d74b8a23b5b177cd12577f83382a2316ec1a6b17b590 reread from b4_evidence_13.json; not freshly queried. |
| 0x4146f0 | ev_436472295f7ad888561cd8ab59e8f8b0cffb1d4df02c1e824d7e84298be24c70 → same | Centered double-jump quad, rotation call and UV mirror. |
| 0x401790 | no prior ID used → ev_bc3452df181a19efca545003609e1ae387a20aba5fe1ff45bd9186b6d1ed6f15 | Stores row-major matrix arguments. |
| 0x4017e0 | no prior ID used → ev_67179675954fe993ec8b5e2c1767464ca750e7ccd2fa4db940c486fe64771055 | Applies matrix to local corner. |
| 0x401740 | ev_7537460ae64c60bc4a845239f9d7028c8f62820b0b0d1d28a594c6276228127b → same | Trigonometric library wrapper; library not reconstructed. |
| 0x401760 | ev_c16161c0fc9784b3961572d2b366c0b24cd6efbf9360d829dcd41cb37bf26838 → same | Trigonometric library wrapper; library not reconstructed. |

Portable std::cos/sin and y-down matrix convention agree with the existing B3
transform. This establishes numeric geometry checks for the port, not x87 or
original-runtime pixel equivalence. Shadows, particles and secondary lighting
remain omitted. No saved claim above failed reproduction.

## Verification

Build: `cmake --build port/build`, Debug, no warnings. Focused CTest5/5 PASS.
Full CTest20/20 PASS. Logs: b4_roll/build.log, focused_tests_final.log and
full_tests.log. The first focused run exposed an overly tight test tolerance
for float32 screen coordinates; focused_tests.log preserves that failure.
The final full-turn pivot test permits one float ULP at screen500.

New checks cover first-tick angle, continued rotation, facing reversal,
descent/landing/reset, centered zero/quarter/half/full-turn geometry, UV mirror,
camera pan/zoom, finite-angle validation and real-map HeroLevel-to-quad wiring.
A synthetic full-turn test checks geometry closure; it does not prescribe a
360-degree gameplay duration.

All1000 preexisting trace rows retain every old column exactly (including
physics float bits and animation transitions). Angle recurrence is checked
separately; five simulated30/60/100/120/144Hz schedules produce identical
physics/animation/angle traces, SHA256
11cd8d22d5b7c41b5f94c2b48276f06c1b2f5d932bb4a925a10ffe5a2fb1a957.
See b4_roll/baseline_comparison.json, b4_trace_results.json and trace TSVs.
These are software schedules, not GPU measurements or Android comparisons.

To repeat trace comparison without replacing historical artifacts:

```sh
python3 tools/check_port_hero.py port/build/alexgordon_hero \
  '/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS'
```

## Remaining acceptance

Run the rebuilt viewer in the normal terminal, jump then release/repress to
double jump; check the roll in both directions, transition to falling, landing
and reset. Earlier general smoke is user-reported PASS. No new display pass
is claimed; the known sandbox display restriction was not worked around.

```sh
SDL_VIDEODRIVER=x11 port/build/alexgordon_hero \
  --asset-root '/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS'
```

Record the user's correction acceptance before completing B4. Stop there;
B5 requires separate authorization. Git remains user-managed on path-b4.
