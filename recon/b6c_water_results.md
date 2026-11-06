# B6c water presentation correction — 2026-11-06

## Completed

The desktop hero view previously supplied no actors for the seven authored
map1-1 water objects: one plane, five image reflections and one surface border.
New `WaterScene` restores these original external images and alpha masks,
original source/layer identities, camera-dependent surface geometry, camera-X
texture scrolling, and bounded animated meshes. The existing B3 static viewer
coverage and public static-scene behavior remain unchanged. Root integrates
the water actors with the hero view and owns the final regression milestone.

`water.hpp/.cpp` owns presentation only. `quads(camera, session_tick)` is pure:
pause keeps a frame fixed, fresh-session tick0 restores an undeformed mesh, and
retry retains the existing session clock. No health, swim, collision, rewards,
actor registration or gameplay RNG changes are made here. Russian text is
unchanged.

## Evidence and reproduced numbers

49 fresh read-only Ghidra records are retained in
`b6c_water_evidence_02.json` (03 is an identical final export).
`b6c_water_evidence_index.json` maps all selectors and six repeated old
observations from `b5a_evidence_07.json`; every repeated normalized result
reproduces. No raw original execution was used. The independent immutable-source
session was explicitly closed without annotation or database snapshot.

| Behavior | Original address / fresh evidence |
|---|---|
| Plane constructor/default near-Y parallax1 | `0x434df0`, `ev_cc71a11681c436837fcaee4984ecaa3db12a4f079e47913efefe70d565672813` (same old/new ID) |
| Plane instance tag72 sets near-Y parallax | `0x435180` assembly, `ev_0675adf1750fd0815cec17f2c98f233b6ce8def602b1d8d843e1180b5246a713` |
| Plane uses near/far parallax edges, ignoring authored height for mesh depth | `0x434ec0`, `ev_e0618ff062c89f0547b839fabdc3812589a7a6b42e71a9647a418019182c7a32` |
| Plane init5×5 grid; tick; shared mesh draw | `0x434e40`, `0x435110`, `0x435160`; IDs in index |
| Plane slot association freshly rechecked by root | table `0x5fd48c`, 164 bytes, `ev_912136caf46864f12a68d96948cde9ed438b68f8eb69a99e9b56f383fa567a6c`, `b6c_pickup_evidence_04.json`: slot5 init434e40, slot6 draw435160, slot9 tick435110 |
| Mirror init5×2 grid; authored rectangle geometry; tick | `0x4356a0`, `0x435750`, `0x435710`; table `0x5fd534` fresh164 bytes `ev_0f703ebcb39687dd43dffbc9f2cf0a2184d4ba009f7d77ad3c0397f02385acbd` |
| Border init5×2 grid; authored rectangle geometry; tick/draw | `0x435270`, `0x435360`, `0x4352f0`, `0x435340`; table `0x5fd5dc` fresh164 bytes `ev_c888ac51f546fbb2f60d77088c497432da113ee528636e3c9d971960eb524283` |
| Camera-X texture origin for plane/border; mirror origin0 | call-site assembly `0x435110` / `0x4352f0` / `0x435710`; map camera setter `0x409f70`, `ev_151535ab5e902bd0b6fc6c3ea2cfe00208dcf6df6011ddc952fc7d2de8c3f866` |
| Plane interior-only vertical8; mirror interior-columns below top horizontal16; border all nodes vertical8 | `0x435fe0`, `0x4364e0`, `0x436880` and their fresh assembly |

Mesh helpers add10ms before each update, including flat initialization. Phase
seeds use the game LCG and integer ranges0..1999 (plane/border) or0..999
(mirror). Phase plus unsigned32-bit elapsed is multiplied by promoted float
pi (`0x60d218`:3.1415927410125732), divided by2000 (`0x60d210`) or1000
(`0x60d2c0`), then passed to the opaque CRT helper0x5dedd0. Wave scales are8
(`0x60d0b8`) and16 (`0x60d2b8`). Constants are fresh byte reads in the index.
The **identification of the opaque helper as sine is inference**, consistent
with earlier B5d1 policy; the library routine was not reverse engineered.
The resulting inferred full periods are4000ms and2000ms respectively.

At camera(0,-100), the real plane spans screen y320..400: far layer parallax
Y=.2, near instance tag72=1. At cameraY0 its depth is zero. The mesh is not an
ordinary800×154 rectangle in the world. Mirror authored height116 maps its
800×121 masked image; border authored height48 maps its800×24 masked image.
All original paths and six external image/mask SHA256 hashes are recorded in
`b6c_water_assets.json`, without storing asset bytes. Images are loaded through
the existing binary-supported TGA/JPEG probing and underscore-mask composer.

## Verification

Root CMake integration built the water library/tests without warnings.
Focused CTest **2/2 PASS** (unit and external corpus,2.32s).
`b6c_water_checks.log` records **2044 checks PASS**, including plane near/far
numbers, zero/reversed depth, fixed plane edges, displacement scale/timer,
mirror axis/top-edge behavior, border all-node motion, negative camera texture
wrap, pause/reset/unsigned timer-wrap behavior, simulated render schedules,
source/layer identities, all seven external definitions, finite long-running
mesh coordinates, and rejection of unsupported or invalid geometry/resources.
Full regression and final source/executable hashes belong to root closeout.

## Provisional and unknown

- Original shared RNG seed/other consumers remain unknown; water uses its own
  deterministic visual seed1. This cannot change gameplay randomness.
- Original activity/grid scheduling can freeze some offscreen water updates;
  this presentation uses the session tick for every water mesh. Exact phase
  relative to original object activation is provisional.
- Existing portable camera/zoom policy, nearest sampling, quad triangulation
  and shader `fract` seam wrapping remain renderer approximations. The original
  `0x436c10` explicitly splits texture seams; shader wrapping avoids interpolating
  wrapped vertex UVs but is not a GPU comparison with that original path.
- Mirrors here are the authored static reflection textures. General dynamic
  scene reflections, other water families and GPU/runtime equivalence are not
  established. User visual recheck is required for the reported mismatch.

No original execution, GUI launch, installs, original asset writes/copies,
host changes or Git mutations were performed by this unit.
