# B5d2 death/retry contract — 2026-11-04

Fresh static REA/Ghidra 12.1.4 evidence: `b5d2_evidence_07.json` (56 records).
Exact query IDs and 30 prior-query comparisons: `b5d2_evidence_index.md`.
All compared old IDs reproduced identically. Original executable SHA-256 is
425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b.
The source-immutable ephemeral session was closed without annotations or edits.
These are static behavioral contracts, not original runtime observations.
Confidence: high for the cited control flow, table binding and asset-derived
numbers; medium for integrated supported-subset conformance under the existing
camera/RNG/numeric limits. Portable policies below are not binary-verified facts.

## Death and accounting

- `0x41d250` sets hero+ee8=1 when clamped controller health is <=0; resets
  visual scale and animation speed to1. Existing death rejects further damage,
  including impulse-only requests. The lethal request's enclosing tick can finish.
- `0x4126b0`, assembly `0x412aab..0x412b99`: tick-start playback and immunity/
  flash update still execute. Death bypasses normal input/swim movement, calls
  floor/water status `0x414420`, stores vx*.9 and vy*.9, then stores vy+gravity.
  Constants: double .9 at0x60d288 (assembly operand); promoted float .6 at
  0x60d188 (`000000403333e33f`, fresh byte read). No normal speed50 cap here.
- When airborne=false, select state22 nonlooping unless already selected.
  Already-selected state22 can finish even if the hero subsequently leaves
  ground. `0x4111f0` assembly loads `die` string0x5fcc8c into hero+4f8;
  (4f8-290)/1c=22. Pseudocode call order alone would give the wrong index.
- `0x40e840` / `0x401450` retain/select/advance animation. On changed cycle
  count for state22, `0x412b67` writes death state2 BEFORE invoking context.
  Thus the callback occurs once even though clamped nonloop playback continues
  to increment cycles on later ticks. WRF solving/integration continue through
  `0x40acc0` / `0x414100` / `0x412fd0`; `0x4146c0` increments floor age.
- Context table0x5ffe34+8 binds `0x410880`. For normal mode, `0x412b8e` sends
  old lives-1. Setter invokes +24 for positive remaining lives, +2c for <1,
  then stores max(requested,0). Special mode+1419 bypasses decrement; that
  mode is already rejected by LevelSession and is not implemented here.
- Table+24=`0x47c350` creates lost_life/try_again notices and sets context+1474=1;
  +2c=`0x47d660` creates game_over/try_again and sets2. `0x478a90` initializes
  a fresh normal profile's lives to3 and loads them into context; persistent
  profile values are outside this portable fresh-session capability.

## Confirmation and reset

`0x47b020` runs the map tick before notice handling. Case1 waits for text-ready
and click-edge flags, calls `0x47cd80` to clear text, then context virtual0 for
normal mode. `0x47c100` sets the click edge. There is no automatic respawn.
Game-over case2 transitions out through `0x47ff00`; full menus/profile behavior
remain B6. The portable replacement uses Enter / `request_retry()` for case1,
without reproducing text-readiness timing, and exposes terminal GameOver for2.
GameOver holds all simulation until R; that hold is explicit portable policy.

Context virtual0=`0x47d9a0`: health4/max5, air0/max40000, clears context notice
and transient presentation fields, calls only hero virtual+a0. It does not
reload the map, iterate/reset enemies or pickups, clear totals/star bits, change
checkpoint objects, reseed RNG, or rebuild spatial registration. Supported
actors continue ordinary ticks while dying/awaiting retry. Other actor families
are still absent; this is not a claim of complete enemy lifecycle conformance.

Hero virtual+a0=`0x412310` clears movement/input/status/immunity/death state,
sets clip speed/scales1, selects initial stand or swim_idle from stored spawnY
and flags, supplies full air if swimming, and copies stored +1d8/+1dc to x/y.
It does not clear facing+534 or angle+24. Portable diagnostic tick/damage totals
remain monotonic across respawn; their retention is instrumentation policy.
Original spawn effects (`0x41f5f0`) and mouse-input details are not reproduced.

Checkpoint activation `0x459090` changes stored spawn and retains its once-only
flag. Neither that callback nor pickup callback `0x45b570` rejects a dying hero;
`0x40acc0` keeps dispatching contacts. Accordingly B5d2 removes B5d1's temporary
contact suppression: a post-lethal health pickup can heal vitals but cannot
cancel the already-set death state. Fresh reset R remains separate and resets
all supported actors/counters/lives, as an explicit portable fresh-session action.

## Asset-derived numbers and limits

External cat.ini `[die]`: 9 frames,1000ms, sprx=-87/spry=-135, inherited normal
bounds. At100Hz and unit speed, length9216/100 -> step92; endpoint on101st
playback advance after selection, clamped to frame8. The existing image loader
resolves the strip and alpha mask without copying assets into the repository.

Timeout/special-trigger death states3/4, win state, original shared RNG/camera,
spawn/death audio/effects, UI text timing, profiles and x87 bit equivalence remain
outside this unit. No arbitrary fall-kill plane or underwater death exception
was introduced. A dying hero without a floor can remain airborne indefinitely,
as the recovered grounded-animation gate requires; no timeout is fabricated.
