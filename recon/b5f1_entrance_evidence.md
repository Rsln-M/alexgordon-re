# B5f1 entrance/completion evidence

Fresh read-only Ghidra12.1.4 observations against immutable AlexGordon.exe
SHA256 `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b`.
Final bundle: `b5f1_evidence_16.json`,84 records. Exact selectors, old/fresh
IDs and normalized-result comparisons: `b5f1_evidence_index.md`. Static
observations support evidence-based conformance, not original runtime equivalence.
Ghidra explicitly closed without annotations or snapshot.
Confidence is high for the cited normal-map contact gates, state transitions,
timers and callback binding. Composite rendering is provisional; regular mesh
geometry and independent RNG are explicit portable policies. The reused gravity
constant has historical static evidence with the exact provenance below.

## Eligibility, geometry, and ordering

- Hero contact `0x41d3c0` recognizes entrance1105 and only tests win-state==0;
  it calls context+20, writes win-state1 and resets scale/speed to1. It does
  not test coins, stars, health, or death. Context table `0x5ffe34` binds +20
  to `0x47e240`, which stores the selected entrance at context+60.
- Entrance callback `0x46fce0` accepts hero1001 once while entrance-state0.
  It searches its own parent folder for flag1106, activates flag-state1, and
  enters state1. Missing flags and ambiguous links are rejected by the port
  as safety policy; the original first-match/fallback behavior is not generalized.
- `0x43a845..0x43a85a` calls counterpart before outer. The supported session
  registers hero first: entrance callback precedes hero callback. Movement
  precedes contacts (`0x40acc0`). Hero samples readiness before entrance/flag
  movement, with entrance preceding flag in this authored pair.
- `0x404d00` adds prototype tags29..38 to the corresponding authored rectangle
  corners; `0x428f30` derives the contact AABB. These tags are corner offsets,
  not absolute vertices. Corpus door geometry `(5984,-273,-288,-247,576,494,0)`
  yields local doorway `(-8,53,86,194)`, world `(5976,-220)..(6062,-26)`.
  Contact uses this doorway, not the full image. Entrance category8 is set
  by `0x460330`; flag category0 by `0x40df40`. No physical response is requested.
- Folder table `0x5efb0c` binds activity to `0x405920`: OR of child activity.
  `0x409600` resolves activity through the parent; `0x4057f0` registers and
  activates both children. Child activity is strict authored-rectangle viewport
  overlap (`0x4291a0`, `0x429200`, `0x406230`). Reentry activation `0x429290`
  restores position, without resetting entrance/flag progression. The port
  uses the child union for discovery and OR for activity, without assigning a
  spatial position to folder524. Unimplemented folder configurations reject.

Corpus observations: entrance487 and flag488 belong to non-spatial folder524,
in that order, on layers18 and30. Flagstick geometry is
`(6235,-153,-27,-127,55,254,0)`. Map header byte1 is0: collection-goal mode is
disabled. The port rejects collection-goal mode when constructing entrances.

## Flag and destruction timing

- `0x45e9d0` loads entrance.ini/flag, initializes elapsed0, scale0 and state0.
  `0x45ead0` advances the flag animation only in state1, computes
  `min(old_elapsed/500,1)` for both scales, then increments elapsed by10ms.
  `0x45eb60` draws the animated flag above the authored flagstick bounds;
  its vertical rise uses post-update elapsed through1000ms. Zero-scale flag
  draws are skipped safely by the portable renderer.
- `0x460fe0` state1 checks flag elapsed>=1000, then enters destruction-state2.
  The state2 branch starts on the following entrance update. It calls
  `0x460b70` five times per tick and advances its cell system with `0x470770`.
- `0x4604c0` uses a32x32 grid. `0x460970` / `0x460b00` partition the image
  with integer pixel boundaries; a cell participates when its integer mean
  alpha is nonzero. The real576x494 masked door yields785 participating cells.
- `0x460b70` selects a nonempty column with the game LCG, then the first
  remaining row in that column. `0x46ff30` initializes each cell lifetime250ms.
  `0x470770` decrements marked active cells by10ms, retires them at<=0, and
  counts cells active at pass entry, including ones expiring in that pass.
  Readiness therefore occurs one pass after the last retirement. For785
  participating cells,157 batches plus25 further passes give182 state2 updates.
- Readiness predicate `0x410940` is exactly selected-entrance-state==3.

## Hero endpoint and lifecycle

- Win branch `0x4128bc..0x412a48` precedes the death branch. It ignores normal
  input, updates floor/water state (`0x414420`), damps both velocity components
  by double0.9, adds the double containing promoted float0.6 to Y, and still
  allows static-WRF integration. Fresh assembly `0x412910` references
  `0x60d188`; its value comes from saved REA byte read
  `b5d2_evidence_03.json`, ID
  `ev_08c127a1cb53d9dc51d57f43f9bfd452c6e93703824954d1e6efc7eb58841755`,
  bytes `000000403333e33f`. That shared constant is reused historical evidence,
  not a fresh B5f1 byte verification. The numeric unit check distinguishes
  this value from a decimal double0.6 on the second update.
- State1 waits for grounded plus entrance readiness, selecting stand while
  grounded but waiting. Readiness selects nonlooping state23. `0x4111f0`
  assembly maps state23 to `win` (`0x5fcc90`). Corpus cat.ini provides20
  frames/1000ms; fixed step204 reaches the endpoint on advance101.
- State2 consumes the animation endpoint, selects looping stand, enters3
  and resets its wait counter. State3 increments while counter<150; on the
  next update it writes state4 and invokes context+28 when entrance-ready.
  Table `0x5ffe34` binds +28 to `0x47d110` (level-up/game-win UI). The alternate
  collection-goal predicate `0x410920` and +34=`0x47c9b0` are outside this unit.
- Damage `0x41d250` and bounce `0x41bed0` reject a winning hero. A pending
  death does not itself reject entrance contact. If the death endpoint has
  already run, `0x412b67` invokes the life setter before contacts; the port
  preserves that life loss even if entrance contact starts win later that tick.
  This refines the former tick-end publication boundary where the new entrance
  interaction makes the distinction observable. Existing lifecycle regressions
  remain part of final verification.

## Portable policies and limits

- Completion event and terminal `Completed` hold replace the B6 UI callback:
  emit once, retain rendering, freeze gameplay after the current tick, allow R
  fresh reset. Enter remains retry-only. No results menu or persistence.
- Four existing trace schemas remain unchanged; completion has its own schema.
- Destruction uses an independent seed1 LCG stream. Original global sharing,
  other random consumers and mesh initialization stream position are unknown.
  Cell count/retirement timing does not depend on which nonempty column wins.
- Rendering uses regular cells instead of the original jittered mesh
  (`0x470410`). Base/multipart resources and eye/flag transforms use recovered
  definitions, but composite presentation is provisional. Original particles,
  blinking, lighting, sound, and camera shake are omitted. No visual or
  original-runtime comparison is claimed.
- Normal map1-1 only; transformed/reordered/expanded folders, rotated or
  nonrectangular doorway polygons, mirrored entrance assets and collection-goal
  completion reject explicitly instead of silently approximating gameplay.
