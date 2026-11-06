# B5f2 secret/tutorial evidence — 2026-11-05

Fresh static REA/Ghidra12.1.4 observations against the expected immutable
executable; not original runtime observations. Full37-record bundle:
`b5f2_evidence_03.json`; IDs and bounded historical reproduction comparison:
`b5f2_evidence_index.md`. Ghidra closed without annotations or retained database
edits. Three exact selectors from `b5a_evidence_03.json` reproduce identical
normalized results. Navigation probes resolving to unrelated constructor or
destructor bodies are explicitly listed in the index and support no behavior.

## Secret

- High confidence: initialization `0x428d30` sets armed byte+1c0 and clears
  contact masks+6c. Update `0x428d50` tests strict hero dynamic-bounds overlap
  against the authored instance rectangle; touching edges alone do not fire.
  On overlap it clears armed before calling context virtual+38, then clears
  same-type212 siblings obtained through its parent folder if present.
- Context table `0x5ffe34` binds+38 to `0x47cdd0`. This increments context+13fc
  and requests `secret1`/`secret2` presentation and further helpers. The port
  implements the one-shot counter/event, with terminal feedback. Original audio,
  message styling and those additional presentation helpers are not reproduced.
- Corpus secret3387 is unparented, world(-750,-708), local(-32,-32,200,200).
  Parent-linked guidance configurations reject explicitly; sibling-group
  semantics are not silently approximated for other maps.
- Retry `0x47d9a0` restores hero/vitals and selected controller fields without
  reinitializing map actors. Portable retry preserves discovered secret state;
  fresh-session R resets it. Synthetic session contact/lifecycle fixture verifies
  this separately from the unmodified full-route fixture.

## Tutorial

- High confidence: property reader `0x478700` handles tag97 string and otherwise
  forwards to base. Initialization `0x478350` obtains preset through `0x478960`,
  which loads `DATA/OBJECTS/TUTORIAL/tutorial.ini`. Preset table `0x5ff908`
  binds loader `0x478870`: idle, speak0..5, direct_left/right/up. Ten external
  strips and masks load through existing map image probing.
- Update `0x4783f0` advances animation, obtains hero position and current dynamic
  bounds through virtual+60/+68, and tests the authored tutorial rectangle
  expanded150 while inactive,170 while the context reports an active prompt.
  Assembly confirms strict comparisons; bytes `0x60d440` and `0x60d528` are
  double150 and170. Runtime marker bounds from idle INI do not replace this
  authored proximity rectangle.
- A nearby marker requests speech feedback (`0x496f90`) and submits its tag97
  through context+3c. Context table binds this to `0x47e290`, which writes the
  pending key when virtual+58 permits; `0x47e5d0` implements an original global
  mode/time restriction. The portable normal session has no corresponding
  time-limited mode and permits guidance. That gate remains outside this slice.
- Context+40=`0x47e2b0` reports active prompt pointer+157c. `0x47b020` assembly
  updates map via `0x410590` then calls UI `0x4888d0` with outer+15dc. Thus its
  pending+3c and active+40 correspond to context-relative+1578/+157c after
  outer+0xa0 adjustment. `0x4888d0` increments/clamps accumulator30 while pending,
  consumes pending, selects content via `0x488920`; absent a new request it
  decrements while positive and clears active on the following zero tick.
- `0x4783f0` chooses1..9 using `(rand15*9)>>15` on initial idle or animation
  completion, with MSVC LCG constants343fd/269ec3; away from the region it returns
  to looping idle at the next completed speech cycle. The port uses a separate
  seed1 tutorial stream; exact interleaving with the original global stream is
  unknown. Speech audio is omitted. General animation selection/bounds helper
  `0x40e840`/`0x4015e0` was reread; no CRT/library internals reconstructed.

## Portable implementation and limits

`guidance.cpp` decodes and validates the eight supported unparented markers and
one secret, retains original identities/layers and localized DTM strings, updates
local numeric rules and emits actual runtime marker quads. Non-solid markers use
a separate source-order list with strict authored-viewport visibility. Original
spatial-grid registration order, grace/reentry and cross-object RNG sequencing
are not claimed equivalent, particularly for overlapping tutorial regions. The
existing solid-contact registration lists and all prior CLI schemas are retained.

`guidance_overlay.cpp` is a small self-authored ASCII presentation with English
instructions adapted to actual portable controls, plus original Russian UTF8
text in the terminal. Its typeface, layout, timing/fade appearance and panel are
provisional; full original fonts/dialogs/audio remain B6. Life-lost/game-over/
completion instructions use the same panel so keyboard progression is visible.
No original font/image was copied into the repository.

Pure and corpus tests cover strict edges,150/170 hysteresis,30-tick accumulation/
decay, random clip range, frozen offscreen marker, actual masked vertical strip,
text lookup, one-shot secret and reset/retry, malformed identity/links/geometry/
missing keys and rejected parent groups. Existing bounded scene/resource reader
tests retain framing/truncation coverage. Full-route tests independently encounter
all eight keys; optional secret reachability from spawn is not proved by them.
