# B5e1 turtle patrol contract — 2026-11-04/05

Authority: fresh static REA/Ghidra12.1.4 reads of the immutable original
SHA256 `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b`.
Final nonempty cumulative bundle: `b5e1_evidence_14.json`,96 records. Earlier
exports are cumulative checkpoints. See `b5e1_evidence_index.md` for exact IDs
and saved-query reproduction. No original execution or database annotations.

## Recovered behavior

- Variant7 selection `0x44a530` chooses `w_turtle` / external
  `data/objects/turtle/turtle.ini`. Loader `0x44f920` maps idle0..3 and move;
  the supplied file has idle0/1/2 and move, with no idle3. All three idle strips
  have7 frames/700ms; move has15/700ms. Bounds are(-17,-72,34,72).
  `0x401450` / existing animation contract gives steps102/219; idle wraps on
  tick71, not70. `0x4100c0` mirrors when direction is positive.
- Property handlers `0x44b580` / `0x440950` assembly bind variant145 to+0x24c,
  idle milliseconds140 to+0x2ac, initial delay53 to+0x22c, signed horizontal
  distance54 to+0x228 and vertical55 to+0x22a. The local map has IDs
  73/162/361/412/730, distances-200/-100/-100/-200/+100, initial delay0 and
  idle2000 for every turtle. These counts/values are local asset observations.
- Reset `0x44a7a0` restores authored spawn and zero velocity; selects a present
  idle clip; initializes direction/endpoint selector according to distance
  sign, reversing both for authored mirror. It sets collision masks0x72,
  category4, ordinary gravity enabled, and timer0. `0x44a710` uses the MSVC-form
  LCG and present-clip count to select idle0/1/2.
- Reset `0x44a93f` calls `0x43a8e0` with downward150, verified constant at
  `0x5fca04`. Sweep the current horizontal top edge downward by height+150;
  on hit, y becomes old_y+(height+150)*fraction-height. The five local floors
  are-81/-513/+63/-561/-273. The public simulation tests these exact values.
- Update `0x44f080` first advances animation (`0x441410` -> `0x401450`), then
  adds10 to timer. Idle damps horizontal speed by `idle_damp`. It changes state
  only when timer **exceeds** initial/ordinary delay:2000ms remains idle,
  2010ms selects move. Idle animation endpoints can choose another idle
  without resetting the state timer. There is no movement acceleration on the
  tick that switches from idle to move.
- `0x44b2b0` tests which endpoint is nearer (strict comparison; ties select
  left), then `0x44f080` targets the opposite endpoint and probes that direction;
  a blocked probe reverses the selector before setting direction/move clip.
- Move `0x44b460` turns only after the selected endpoint is strictly passed or
  its forward probe is blocked. A turn reverses facing, selects idle, and zeros
  timer, retaining that tick's horizontal velocity. Subsequent idle ticks damp
  it. Otherwise velocity is multiplied by `damp`, then accelerated through
  `0x41fa00` only while abs(vx)<cap. External values:accel1, cap.7, damp.9,
  gravity.5, idle_damp.5. Gravity is appended after state logic.
- Terrain helper `0x441380` first calls `0x440580`: sweep the leading vertical
  edge horizontally by maximum speed, ignoring one-sided WRF. If clear,
  `0x440700` performs two downward sweeps by bounds height, one at bottom
  support and one ahead by directional support extent+4*speed. Each swept
  shape is a **unit diagonal segment from base to base+(1,1)**, established by
  assembly `0x440839..0x4408f8`. The first implementation incorrectly used
  displaced point probes; real-map tests caught the resulting stationary
  turtles. The corrected segment admits current-floor contact at fraction0.
  Both hits must exist with exactly equal fractions (tolerance0).
- WRF probe chain `0x43b5b0` / `0x43acf0` / `0x43b660` / `0x43ae50` /
  `0x438520` uses line-line swept SAT (`0x439130` / `0x4392c0`), excludes
  flag0x10, restricts one-sided queries, orients the normal to the target
  segment and requires inward motion. Actor terrain collision uses the same
  `0x439960` stage already supported by the port; `0x439ba0` integrates the
  resulting velocity. No library routines were reconstructed.
- Activity `0x4291a0` uses `0x4409d0`, unioning patrol extent and
  initial/current image extent. `0x407ea0` uses that extent for grid membership.
  `0x4404f0` sets grace700: offscreen counters1..699 remain active;700
  deactivates. `0x40acc0` calls activation slot+0x84, bound to `0x474e30`,
  which calls reset slot+0xa0 (`0x44a7a0`). Reentry therefore resets patrol.
  Movement passes precede object contacts, then terrain and integration passes.

## Implemented subset and confidence

High confidence: variant/tags, normal idle/move control flow, scalar constants,
signed endpoints, timer boundaries, animation selection, probe shapes and
activation/reset dispatch. Medium confidence: portable projection onto the
existing WRF solver, registration and image-extent subset. Build/tests are
recorded separately from evidence-based conformance.

The external turtle preset has no watch/run/attack/throw distances enabling
sleep/chase/attack branches (`0x44a7a0`, `0x450140`, `0x44ab10`, `0x44abc0`,
`0x44ac70`, `0x44ee90`). Context powerup/freeze reactions from `0x441410`
are not exposed in this capability. Unsupported variant, vertical patrol or
expanded preset behavior is rejected explicitly.

`0x43b5b0` also queries registered object geometry through `0x43b030`.
This implementation covers static WRF probes, not those object surfaces or
moving platforms. Equal-time WRF selection uses deterministic file order,
retaining B4's provisional ordering. Authored map1-1 patrol tests cover every
turtle; this does not establish arbitrary-map or runtime equivalence.

Turtle/hero and turtle/actor contacts, damage, defeat/drops, audio and powerup
effects are deferred. Turtle bodies are excluded from the pickup/checkpoint
contact queue until B5e2. Camera remains B4 portable policy.

The original global RNG seed/complete consumer ordering is unresolved. A
separate portable turtle stream starts at1 and survives Enter retries; accepted
checkpoint RNG remains unchanged. All three idle clips are present, so the
selected count is3. Inactive construction has inspectable idle data using a
scratch stream and no terrain snap; actual activation executes recovered reset
using the session stream. Diagnostic ticks/turn counts are portable metadata.
