# B4 normal hero movement/integration — 2026-11-03

Static evidence-based normal keyboard/static-WRF slice, high confidence for
individual arithmetic operations, medium for the restricted state-machine
composition. Original runtime equivalence is untested. Immutable-source
REA/Ghidra12.1.4; no executable run, annotations or retained-database edits.
Cumulative fresh evidence: b4_evidence_13.json. Timing, collision and animation
details have separate b4_*_evidence reports.

## Recovered operations

| Function | Rule | Fresh evidence |
|---|---|---|
| 0x40d460 / 0x4114f0 | Factory type1001 constructs cHero; constructor installs its vtable | ev_a8a070fd07498faade280953a11fd4769c7a1a7b2f52b3725df315dedba6126d / ev_683950617868b7f20d28f7e7d88d7b9f7181c1f0b02525b827031d04b09ea186 |
| 0x5fce14 / 0x41f3a0 | Hero reader slot4 uses base0x408360; property slot0 jumps to0x408410. Thus base30-byte header and geometry tags apply to hero | ev_9fc81b5b45cd76c9c0e9b74401de7e11a732ea441a5c96c095df7d9e6d83de95 / ev_2e71898887e0a491c0945d59389a97d88ef80c64d5ca5500f0008b76fefc78e6 |
| 0x411960 / 0x40e940 | Save initial x/y and load cat.ini; bound geometry comes from animation definition through0x4015e0 | ev_52c5839ef6bb8c81ced3271798b1027455acfd2a7e4750f156754435c1925e29 / ev_a3559c58c30b81d13f3224968c64dc1fa4958e36369225f42b5b8e6f6fd2e15e |
| 0x412310 | Reset velocities, floor counter, prior direction, air flags, jump stage and normal state | ev_8fee9846ca226832f793c5a4d4d190c6987619ea9d172e9fbf5795d045c81545 |
| 0x4126b0 | Tick animation first; save old velocity; resolve controls; invoke normal or special state; cap total speed50 before collision | ev_86304c7ec711f50e2e93d74b8a23b5b177cd12577f83382a2316ec1a6b17b590 |
| 0x411110 | Controls copy prior values and resolve current directional/jump values from recorded inputs | ev_842039b40343ac60304f36d7f2468696621c7699a424f055b95e03a96ba45984 |
| 0x414420 | Airborne flag sets when floor counter>6; clears when counter0. Other water/fall branches exist outside normal slice | ev_06a56e671581f5c94e5bb0e2b3d93fe5a2b8ac1b7f8337b279041833390237a0 |
| 0x4131d0 | Normal damping .9 on both velocity components; icy path .99 when external predicate false. Direction change clears vx off ice; run acceleration1 cap3; walking acceleration.1 cap1.5; crouch acceleration.1 cap.75; airborne acceleration1 cap3. Ground ice scales acceleration by.04. Add gravity.6 per tick | ev_d07f0fc59b551fa26fcbde043e5fcb38e5ebdb20a4105391e6af951df10d01a8 |
| 0x41fa00 | Accelerate only while abs(vx)<cap, then clamp result; no forced reduction of an already higher speed | ev_4cdde47f698e833e6867750e2a63280f56068d2a52f2888ae377700e40b9c10f |
| 0x41bf70 / 0x4131d0 | Initial jump subtracts3 and sets50 boost ticks, state8 jump_up. Subsequent ticks add(-1.7*remaining)/50 and decrement. A new jump edge with remaining<40 and double flag clear subtracts2, resets50, uses-1.3 boost and state10 jump_double. Initial branch returns before boost; double branch boosts on same tick. Release does not cancel boost | ev_80327f9462e37b2fd3277e59d166c050ef4ef626673016af2b03e780c8f97686 / ev_d07f0fc59b551fa26fcbde043e5fcb38e5ebdb20a4105391e6af951df10d01a8 |
| 0x4146c0 / 0x414540 | Pre-collision increments floor counter and clears per-tick flags; contact normal.y<-.2 resets counter, flags2/4 set surface bytes | ev_e094ef1d1a9e7e75b335f6d58e4e926aa5751392cd5d5ad8603188ea206ac88b / ev_63643bd4e2ab36b8750fcae5391b46ce3ce7da894c5fd8f51c0f20c0bd3eeb2f |
| 0x412fd0 | After collision add final vx/vy directly to x/y, no dt scaling. Attached-object branches are outside slice | ev_78ed94e6a255b51fac733a8cf6b232e999a5b5a06ac1b3ee1f5b37eed242329b |

The normal ice predicate0x47e660 tests two game fields for nonzero
(ev_d124b33d6cbffa29e9b5c2ec04579eebd0e743c88ae186cdb2d62e3be434705c).
This restricted port assumes that predicate false; no corresponding special
game modes implemented. Map1-1 WRF has no ice flag4 (asset observation).

Static flag2 callback0x41c590 sets effect-emitter fields; it does not directly
write the movement fields in its observed body (ev_3b2900551ece29a87fff47ddf5620c0b01b321647ad228f0c34348f38ca619d5).
Its water predicate0x41ce50 checks map flags/hero bottom (ev_87592b89070fc85b5396f53b2f213b449a39f9a220c47b125d53ae6414b3b8f0).
Particle production remains omitted; no claim about uninspected emitter internals.

## Portable composition and limits

HeroSimulation exposes movement then collision/integration; HeroLevel advances
animation, selects required clip, supplies its bounds, resolves static contacts
then integrates. Rendering uses the actor's decoded layer (map1-1 layer26),
between earlier scenery and later foreground. Existing B3 coverage remains a
static-viewer ledger; the B4 actor is a separate supported overlay in that layer.

Keyboard mapping and last-pressed resolution of simultaneous keys are portable
input policy. Normal state selection implements stand/run/walk/crouch/jump_up/
jump_double/jump_down; brake/random idle variants, sounds, particles, run bob,
water, ropes, attached/moving objects, damage and death are omitted. Detailed
original state selection and effects therefore remain partial. Shift walk and
Ctrl crouch are convenience bindings, not recovered default keys.

Camera follows hero with vertical offset90 and map clamping, explicitly portable
policy. Fresh0x437e60 has deadzones/smoothing and other effects
(ev_95a8045df52dfd9833142da3a96339419dd643709e5e716cef0de791e9c65345);
these are not reproduced. 0x409f70 sets map camera and rectangle from center
(ev_151535ab5e902bd0b6fc6c3ea2cfe00208dcf6df6011ddc952fc7d2de8c3f866).
Desktop focus pauses,250ms catch-up limit, restart key and integer nanosecond
accumulator are portable policies. Trace mode drops no ticks. Float32 storage
with selected double intermediates is not x87 equivalence.

## Tests and traces

Hero unit scenarios check run speeds1/1.9/2.71/3 and four-tick displacement8.61,
reversal/release, jump initialvy=-2.4 then-3.26 then-4, double jump, release
boost retention, landing, walk/crouch caps, floor grace and terminalvy6.
Every tick's physics state matches across20-second simulated30/60/100/120/144Hz
render schedules. Corpus checks decode actual hero instance42 at(-5831,-57),
use animation bounds and settle at(-5831,-33), rejecting truncated headers.

CLI trace compares physics **and animation** for1000 ticks on map1-1 at the
same five simulated schedules; all five TSVs are identical. See
b4_trace_results.json and b4_trace_*.tsv. These are deterministic software
schedules, not actual GPU-rate measurements or original-game observations.
