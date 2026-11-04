# B5c1 pickup contact and registration evidence — 2026-11-04

Fresh Ghidra12.1.4, immutable original SHA-256
425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b.
Cumulative authority: b5c1_contacts_05.json (98 records); exact query/old/fresh
IDs: b5c1_contact_evidence_index.md. Session closed without annotations,
snapshot, saved-database edits or original execution. Confidence high for the
instructions/contracts below; portable implementation is separate validation.

## Tick, geometry and masks

- Map tick0x40acc0 runs paired virtual slots9/10 for eligible entries, object
  collision0x439ed0, slot11 pass, then slot12 pass. Fresh hero vtable0x5fce14
  binds slots11/12 to0x414100/0x412fd0.0x414100 calls static solver0x439960.
  **Object contacts therefore precede static-WRF solving and integration.**
  Post-movement position/velocity and selected animation bounds feed contacts.
- Fresh pickup vtable0x5fecfc binds actor-query slot17(+0x44) to zero-return
 0x59bf90. Hero slot17 is0x406020; assembly returns ECX. Pickup animation data
  at+0x218 is NOT a kinematic interest mask. Category+0x6c is8 from0x45b450
  (parent evidence), hero category1 from0x411960. Hero reset0x412310 writes
  interest+0x218=0xffff and response+0x21a=0x0b72. Response does not include8.
- Shared bounds-query0x40d2f0 copies+0x1c0/+0x1c4 and size+0x1c8/+0x1cc;
  polygon-query0x40d360 emits four axis-aligned corners, independent of angle.
  Roll does not rotate the interaction polygon. Animation helper0x4015e0
  supplies these bounds; its optional scale flag is distinct from sprite flip.
- Activity/grid geometry is a separate serialized rectangle.0x408030 computes
  serialized local geometry's rotated AABB at+0x58..+0x64.0x429200 expands that
  box over old+0x1d8/+0x1dc and current+0xc/+0x10 positions. Initializer
 0x428f30 first derives interaction bounds from serialized geometry; pickup
  custom initialization subsequently selects animation bounds. Retaining the
  serialized box for activity/grid is necessary (e.g. small proxy64 versus
  animation collision44). All181 map1-1 pickups have angle0, no parent and
  layer27 with parallax1/1 (local inventory observation).

## Contact query and callback order

0x439ed0 assembly confirms later entries j>i for each outer list entry i.
Admission is `(outer actor exists && other enabled && other active &&
(other.category & outer.interest)) ||` the symmetric alternative. Do not
require both entries' state bits in each branch. All admitted map1-1 hero/
pickup prototypes are solid (prototype bit1; local flags observation).

Broadphase compares strict overlaps of both velocity-expanded world AABBs.
Exact touching without sweep does not enter narrowphase. Solid/solid calls
0x4389c0 with four polygon points each, relative position and relative velocity.
It tests edge normals in outer-polygon order, then other-polygon order.
Projection helper0x439130 accepts each axis independently: overlap gives the
greater signed negative separation; separation uses velocity projection and
rejects absolute projected speed<1e-7 or a selected fraction outside0..1.
0x4392c0 selects greatest positive fraction, else greatest normalized
penetration (equal penetration prefers a diagonal axis). This is the same
underlying helper family as B4, not a conventional interval-merged sweep.

0x43ac00 retains the first64 detected contacts per outer entry, deduplicates
via0x43ac90, and inserts by ascending time with stable equal-time insertion.
Object records have null segment pointer and counterpart identity, so dedup is
by counterpart pointer.0x439ed0 then invokes counterpart virtual+0x34 first,
outer callback second. A query over unique IDs and each pair once supplies this
dedup invariant without a second duplicate-queue algorithm. Unsupported
one-sided/physical-response paths must be rejected by the B5c1 helper.

## Runtime flags and activity

0x406310 zeros state+0x30. Hero initializer0x411960 ORs3.0x40a580 subsequently
sets enabled bit1 for every original instance in normal mode. Special
map+0x17d mode skips type1103 and remains outside the admitted slice.
0x408560 initializes resources/colors; it does NOT set activity bits.

0x40e740 zeros activity counter+0x1e0 and grace+0x1e2. Pickup inherited activity
0x4291a0 gets serialized swept bounds through virtual+0x7c=0x429200 and tests
0x406230 against map viewport+0x108..+0x114. Intersection is strict. Visible
resets counter and returns true; otherwise ushort counter increments and
returns `counter < grace`. Grace0 therefore provides no offscreen activity.
0x40acc0 changes bit2 on transitions and invokes virtual+0x84/+0x88. Hero's
activity slot32(+0x80)=0x4061f0 always returns1; pickup uses0x4291a0.

## Spatial registration and viewport

The local prototype flags are hero0x040f, coin-small/big0x240d and health/star
0x040d. Hero has bit2(always registration); pickups lack it. All have bit8
(main tick/contact list), no0x1000 (separate list). Main list order is therefore
NOT global source order.

1. Setup0x40a5d0 creates grids in layer order, sharing one grid among exactly
   equal parallax pairs. It processes source instances in source order, computes
   their serialized swept AABB cell range through0x407ea0, and appends each
   spatial instance to every covered cell in source order. Always entries
   append through0x40a300 in source order. Layer rendering order/grouping inside
   that function does not reorder the main tick/contact list.
2. Each grid has cell size256 per axis unless parallax>1, then
   `ceil(256*parallax)`. Extents are `ceil(map_dimension*parallax)`.
   Constructor0x40c6d0 computes count=`floor(extent/cell)+1`, span=count*cell,
   halfspan=integer span/2. Map1-1 parallax1 dimensions12800×3000 yield51×12,
   halfspan6528×1536. See identification-only CRT evidence below.
3. Object range0x407ea0 floors serialized AABB minima and ceils maxima.
   Each integer coordinate maps to cell0 below−halfspan, last cell at or above
   halfspan, otherwise `(coordinate+halfspan)/cell` integer division.
4. Viewport0x409f70 stores center and center±viewport_size/2. Reset0x409a80
   defaults800×600 and center400/300. There is no added margin in these helpers.
   Grid viewport0x409650 / incremental0x409790 uses x87 FISTP after float
   multiplication `center*parallax`, then ±integer viewport_size/2 and the same
   clamped cell mapping. FISTP depends on control-word rounding (normally
   nearest/even); a portable nearest/even implementation should be explicit.
5. Initial setter0x40a010 updates viewport and dimensions, computes each grid's
   cells with0x409650 (old=current), removes stale registrations0x40a100, then
  0x40c8c0 visits all visible cells y-major then x-major, scanning each cell's
   source-order list. Enabled entries not marked bit4 append0x40a300, then set4.
6. Incremental setter0x40a090 updates viewport, calls0x409790 (old=current then
   calculate new cells) for each grid, removes stale registrations0x40a100,
   then0x40c970 traverses newly visible cells only, same order, and appends
   enabled/unmarked entries. Multiple cells deduplicate through bit4.
7. Removal0x40a100 clears bit4 and layer registration for objects outside the
   current visible cell range only if not tickable(bit8), inactive(bit2 clear),
   or disabled(bit1 clear). It then compacts main list entries lacking bit4
   unless always(bit2 prototype). An active offscreen entry can remain one
   viewport update until activity becomes false during map tick. Collected
   pickups disable themselves and follow the tick's deletion/removal path;
   re-enabling on viewport entry would invent a respawn.

Original camera controller behavior is still outside this query. Feeding these
helpers the portable B4 follow camera preserves the documented camera policy;
it does not establish original camera equivalence or identical global list order
under a different camera trace. Full original lifecycle of other actor types is
outside the hero/pickup slice.

## Identification-only library boundary

No library implementation is reconstructed. Metadata labels0x5c3510 and
0x5dec60 generically. Bounded entry/fallback signature reads identify MSVC
SSE/x87 rounding wrappers. First wrapper fallback0x5cec4c pushes control word
at0x624e30=0x1b3f (RC0x0800, toward+infinity): label ceil. Second fallback
0x5e1c08 pushes0x62a8f0=0x173f (RC0x0400, toward−infinity): label floor.
Exact read IDs respectively ev_6dbb9afbaa0bf848adc16fa413d05d540e9a1966663fa1928d785add0aa6cea6,
ev_4c3ef4591379d10496b24e474bd1ce9d9976adaf0ab89e811b727ec6fb724802,
ev_3dd9d3b4d94ec49f3ae80a8f9053387d037f84bdcbf9eba228a0376cb9b380e4,
ev_2aeab0f48a1630573ff9ae57128f0b22440615ced8564c5b970fc4a09e136cd1.
Earlier provisional floor/ceil direction prose was corrected by0x407ea0
assembly and is not authority. Mistaken selectors0x409b70/0x409b20/0x409bc0
resolve0x409a80;0x411050 resolves unrelated container cleanup0x411010;
0x40a020 resolves0x40a010;0x40e980 resolves0x40e940. These retain enclosing
routine identities and do not establish functions at the interior selectors.

## Implementation handoff

New pure helper files object_contacts.hpp/.cpp implement only the supported
solid rectangle/no-response query and explicit invalid/unsupported policies.
Tests and build integration belong to the parent unit; this report alone makes
no compilation or behavioral-conformance claim. No spatial runtime code was
written by this evidence worker. Parent owns session/camera registration and
definition/effect binding. All resolved contracts above need focused numeric,
queue-limit/order, edge, viewport-entry/leave and repeated-contact tests.

## Follow-up: activation, animation and restricted registration review

Fresh second immutable-source Ghidra session is exported separately as
b5c1_contacts_06.json (11 records), closed without edits/snapshot. Pickup
vtable read164 bytes at0x5fecfc has fresh ID
ev_d33bbdde2cb9ca9004b87cee6ecb7d454061e2021efe1fb18c7146f17ad53c62;
its prefix agrees with the earlier168-byte read, new ID reflects new length.
Activation+0x84=0x474e30 jumps to virtual+0xa0=0x429290, which copies original
position+0x1d8/+0x1dc to current+0xc/+0x10. It does not reset animation or
interaction geometry. Exact assembly IDs are respectively
ev_c2f5c3f9249f4654d9d2d7a1a4e50b12b6c2e5d0fe2254f8713d4f6567a61235
and ev_92b75eea0f16760abb54777558474746b30646dc6761b955bbe4e47ace410123.
For an immobile pickup this position reset has no observable movement effect.
Deactivation+0x88 and paired tick-slot10(+0x28) are0x50b9c0, exact RET
(assembly ev_65ab7bdd0e1425a00a8a520dd649bc190a5dfa784b1f5ce0a8756f6513bf8b5a).
Tick-slot9(+0x24)=0x45b5d0 passes animation+0x1ec to0x401450, then increments
counter+0x240 (assembly ev_3ad08a43eeebfc16d6123b530580e82fc245c4c1af88359b29ece0ce007c0d8e).
The fresh0x40acc0 query reproduces earlier ID/result, confirming these ticks
run only when enabled and active. Inactive pickup animation freezes and resumes
its phase on reactivation.

End-tick disabled handling0x40acc0 calls virtual+0x1c (pickup RET), then
0x40a490 with removal flag=state bit8. For collected spatial pickups bit8 is
clear;0x40a490 removes from the main list, leaving original definitions/storage
and layer references. Exact assembly ID
ev_e7b823bb895207f3a4d634522d699a3cd2cf2173f55496b8738a00c5d88365bc.
Portable disabled tombstones with no further rendering/registration are
equivalent for this slice; do not infer complete original destruction behavior.

Source review of LevelSession::discover/tick (implementation review, not fresh
runtime observation): rescanning all currently visible cells preserves the
newly-visible-only registration sequence for the admitted stationary pickups,
because every enabled object in a retained visible cell is already marked;
removal only happens outside the visible cell range; and collection never
re-enables objects. Thus retained-cell scans append nothing. This equivalence
does not generalize to moving/re-enabled actors. Removing disabled pickup main
entries at end tick agrees with the recovered normal spatial path. Animation
ticks only on strict authored-bounds activity, while contacts use animation
bounds, which agrees with the recovered separation. No implementation edits
were made in this follow-up review.
