# B5d1 focused water review — 2026-11-04

Intermediate review of fresh `b5d1_evidence_03.json`; current authority is
`b5d1_hazard_evidence.md`, which resolves the later evidence gates below.
No new REA calls or original
execution. Static instruction contracts, not runtime equivalence. High confidence
for the decoded arithmetic/branches below; restricted keyboard composition must
still be tested. Root investigation owns health/context binding and map loading.

## Evidence

| Address | Operation / evidence ID |
|---|---|
| 0x413900 | assembly `ev_dc05139d821511083e0c0d0e8ac5ed79b233db0f77324bbfc135fc454f5fc954`; pseudo `ev_9e2ac2a2d953591e2da574fc6fdaa4fb8234bf7700aafa7154a459b93c11e8e0` |
| 0x4111f0 | assembly `ev_4715598a2bfaa0343582f5a0c9ca31e9c3c0abd29bf7295415637d86200f9bf6` |
| 0x5fcc44 | bytes `ev_35478ee080aff7c3489a02e163b91e160a8cd1924e29f6f2162174e88cfa8c9d` |
| 0x412310 | assembly `ev_8fee9846ca226832f793c5a4d4d190c6987619ea9d172e9fbf5795d045c81545`; pseudo `ev_66e310cba5b5f1088db75213a10972ff2ca625eb4aa8349d7d7bac83b67fbe0b` |
| 0x4126b0 | pseudo `ev_38c0e562bace716ae6049458996a9a68a189bc74031c4fcf8b13d21f4637e233` |
| 0x41ce90 | pseudo `ev_547180cd028fe6675070968df024bdb390492b6531325902d9b142210b1fd83e` |
| 0x41c010 | pseudo `ev_edb25735f5bc3abd448f5a0f80f64f5924a6e10be918e92e5dd654db65e7a6f1` |
| 0x41c050 | pseudo `ev_e28e7ef2e0cb9b62d7a23e8623bc6b723ecde84b189913a07f3a2cdd04dedeba` |
| 0x41c080 | pseudo `ev_7f06a5560d22273c2404025581b8419445f657926925b9c117d10be18a5d352e` |
| 0x41fa00 | pseudo `ev_23cbde2cef3f30fc65a01d0009fafcd1f1e98b751021ae21611717bff36fff3a` |
| 0x40e840 | pseudo `ev_af16649a9e4d584bd3d89c9ce61d992f54aedc9e45e9012c718bf28e0b4dd43e` |
| 0x4015e0 | pseudo `ev_4d61d83fdfdb28685da2ea8a51444e633497989e4366eed81425331428d2c4e2` |
| 0x41bf70 | pseudo `ev_b928ab2e7794a4513469597f32ffe9463d4d9c3a1db4f7ee3b40704d3e9b64ec` |

## Clip IDs and endpoint transitions

0x4111f0 initializes 28-byte animation definitions from hero+0x290. The
definition offsets and bytes at0x5fcc44 establish ID11=`swim` (+0x3c4),
ID12=`swim_idle` (+0x3e0), ID13=`swim_idle_in` (+0x3fc).
0x40e840 takes the index in CL and reverse in AL, which its pseudocode call
sites omit. Its stack arguments are actor, loop, force-reset.

0x413ce9..0x413d66 selects after water arithmetic/air processing/drag:

| Horizontal keyboard direction | Current ID | Result |
|---|---|---|
| nonzero | 12 | 13, nonloop, reverse=true |
| nonzero | 13 and cycles==previous_cycles | Retain transition/phase |
| nonzero | other, or13 after endpoint | 11, loop, reverse=false |
| zero | 11 | 13, nonloop, reverse=false |
| zero | 13 and cycles==previous_cycles | Retain transition/phase |
| zero | other, or13 after endpoint | 12, loop, reverse=false; set+0x551=1 when previous ID was not12 |

All selection calls here have force=false. Endpoint comparison uses the cycle
change from the tick-start animation advance. Continuing ID13 must retain its
existing direction; input reversal midway through13 does not reverse playback
until an endpoint changes the decision. Reset0x4124d8 selects ID12 looping,
reverse=false, force=true for initial water spawn; normal reset selects ID1.

Read-only `cat.ini` observation: swim and swim_idle_in bounds are
(-56,-67,130,40); swim_idle inherits default(-20,-130,40,130). Therefore interaction
bounds change at the transition to idle, independently of visual scaling.
Swim has15 frames/1000ms; idle15/1000ms; transition3/150ms. The file also has
swim_boost, but the preset does not load it into this ID11 slot; use recovered
animation-time scaling rather than switching to that section by filename.

## Entry, reset and exit

0x41ce90 tests map flags&2 and, when flags&1 is set, strict positivity of
`bounds_y + position_y + bounds_height*0.5`. With normal bounds this is y>65.
The normal branch in0x4126b0 calls normal movement first and then enters water
through0x41c010 only if this predicate is true and jump-state+0x574 is zero.
0x41c010 clears attack timer+0xec0, sets swimming+0x552, refills air via context
virtual+0x10 to its maximum+0x78, and sets the charge marker+0x1070. It does
not select an animation; that occurs on the next water movement tick.

Reset0x412310 decides swimming from flags&2 and (clear flags&1 OR stored
respawn_y>0), not the current-animation midpoint. It sets swimming, current and
previous water flags, refills air, and selects idle12. Final reset writes hero
position from stored respawn+0x1d8/+0x1dc. Charge marker+0x1070 is subsequently
cleared in the common reset tail.

In surface maps,0x413900 refreshes previous/current water contact flags from
the current-animation bottom>0. This refresh is conditional on flags&1.
Actual water-mode exit is a held jump action at the surface test below; merely
having bottom<=0 does not clear swimming+0x552 in this function.

0x413c07..0x413c4d uses the **swim definition** bby/height, not the currently
selected idle/transition bounds: `position_y + swim.bby - 1.5*swim.bbys < 0`.
For the supplied INI this is y<127. If flags&1 is set and this holds:

- Held jump resets visual scales and animation time multiplier to1, invokes
  normal jump0x41bf70 with AL=0, sets+0x551=1, clears swimming+0x552, sets air
  to0 through context virtual+0x10 with flag1, stops water sounds and returns.
  This return occurs before .97 drag, clip selection and boost work.
- Without jump, **current** animation ID12 calls0x41c050 to refill air to max;
  other clips drain air. Clip selection to12 later in this tick does not
  retroactively refill it.

At y>=127, or with flags&1 clear,0x41c080 drains air regardless of idle clip.

## Keyboard water arithmetic and ordering

Assume enabled keyboard, no controller analog input, no attached object.
0x413900 updates facing for nonzero horizontal input but does not clear vx on
direction reversal. Define A(v,a,cap) from0x41fa00: only when abs(v)<cap, add a
then clamp to[-cap,cap]; already larger magnitudes are retained.

1. vx=A(vx, float(horizontal*.1), 2).
2. Vertical input is signed keyboard byte+0x22a; the analog fallback applies
   only when that byte is zero and analog-input suppression+0x28a is zero.
3. If flags&1 is clear: vy=A(vy,float(vertical*.1),1.5).
4. Otherwise if y<90: vy=float(vy+.6).
5. Otherwise if y<=120 AND vy<=-.1: vy=float(vy*.4).
6. Otherwise: held jump supplies acceleration-.1; else use vertical*.1;
   apply A with cap1.5.
7. Always vy=float(vy+.001).
8. Perform the surface jump/refill/drain logic above. A surface jump returns.
9. Multiply both velocity components by.97, with float storage per component.
10. Select water clips using the table above.
11. Process water attack timer and boost, then optional presentation state.

Decimal arithmetic here comes from decoded double constants in pseudocode;
assembly shows float input increments passed to A, double intermediate adds/
multiplies and float stores. Confirm constant bytes before numeric conformance
claims. This .97 drag occurs after acceleration, unlike the normal branch.

## Air, attack and visual scaling

0x41c080 subtracts10 through context virtual+0x10. If the resulting air<.01,
it invokes hero virtual+0x94 with health delta-1 and then refills by adding
maximum_air*.33 to the current air. This refill happens even if damage is
rejected by the hero immunity gate. Warning sound has a separate air<max*.25
test before subtraction. Root must verify callback binding, clamp semantics
and hidden damage impulse registers in assembly.

0x413d6b..0x413dcd starts attack timer100 when the keyboard action byte+0x22e
changes (both edges), or—only for flags&1 clear—jump changes to nonzero, provided
unsigned timer<=50. While timer>0, drain another20 air, decrement timer, and
compute a periodic scale. Then unsigned `(100-timer)<50` enables extra thrust
and animation duration multiplier.3; otherwise restore duration multiplier1.
The first started tick decrements100→99 before testing thrust; timer51→50 ends
the thrust interval. Horizontal nonzero adds direction*.3 to vx; otherwise add
vertical*.3 to vy, except zero vertical with clip!=11 adds-.3. Thrust is after
.97 drag and is not clamped by the normal water acceleration caps.

Scale signal calls opaque math helper0x5dedd0; treating it as sine is
**inference**. Library internals are out of scope. Assembly0x413e12..0x413e57 passes `float(timer*C/100)` where C is double
constant at0x60d600; **C remains unverified in bundle03**. Amplitude is separately
float(timer/100). For ID12/13, x scale=1-sine*.25*amplitude and y scale=
1+sine*.5*amplitude. For other clips, x=1+sine*.5*amplitude,
y=1-sine*.25*amplitude. Scale is not automatically restored at timer0 in this
function; signal at the last active tick uses decremented timer0 and gives1.

0x4015e0 always scales sprite dimensions/offsets but only scales interaction
bounds when its param3 is nonzero. Per root's separately established
initializer contract (0x411960 sets hero+0x214=0), hero water attack deformation
is visual only. Do not scale interaction boxes, water-boundary predicates or
WRF geometry using these visual scales. Confirm0x411960 fresh evidence ID in
the root index before presenting this cross-function conclusion as closed.

## Remaining focused queries / limits

- Read bytes for referenced constants, especially0x60d600 and.97/.001/.4/.1,
  caps, thrust/time multiplier; do not decompile sine/runtime libraries.
- Assembly0x41c080: recover explicit zero impulse arguments before virtual
  damage; resolve context virtual+0x10 and health/air clamp policies (root).
- Assembly0x4126b0 normal-water handoff and0x411960 hero+0x214 initialization;
  compare transition ordering to pure simulation integration.
- Reproduce0x40e840/0x401400 flag interpretation if loop/reverse API is changed;
  historical animation report already supplies foundation but is not fresh
  verification by itself.
- Map flags loader and constant provenance are root-owned open gates. No claim
  of full-input/controller compatibility, particle/sound fidelity, original
  runtime equivalence, or death/restart conformance is made here.
