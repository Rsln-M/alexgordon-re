# Linux viewer and resources (B1–B2)

C++17, SDL2, SDL2_image and direct OpenGL ES 2.0. No dependency downloads.
Original assets stay outside this repository and are opened for reading only.

Current hero controls are documented in the B6b section below; they supersede
the historical B4–B6a Escape/R recovery instructions.

```sh
cmake -S port -B port/build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build port/build
ctest --test-dir port/build --output-on-failure
port/build/alexgordon_viewer --asset-root "/path/to/game root"
```

`--asset-root` takes precedence over `ALEXGORDON_ASSET_ROOT`. The root must
contain `data/`. Default image: `data/images/menu/loading_back.jpg`.
Use `--image data/path/base.jpg --mask data/path/_base.tga` for an explicit
pair. Mask selection is explicit in B1: resource-driven discovery uses `--resource-image KEY` (below). JPEG, TGA and GIF are supported; GIF uses its first image.
Mask blue replaces base alpha, without premultiplication. Different dimensions
are an error (portable policy). No suffix-mask fallback is implemented.

The resizable window uses an 800×600 logical canvas with black letterboxing.
Click to log logical mouse coordinates and whether the click is inside the
canvas; Escape or the close button exits. Drawable scaling is included.
`--smoke-test` renders at several window sizes, checks framebuffer pixels and
input transforms, and exits automatically. It still needs working WSLg/display
access. Offscreen/dummy backends are rejected. Initialization failures return
nonzero and print diagnostics. For an explicit WSLg X11 attempt, prefix the
command with `SDL_VIDEODRIVER=x11` (process-local selection only).

Optional read-only external corpus tests:

```sh
cmake -S port -B port/build -G Ninja \
  -DALEXGORDON_TEST_ASSET_ROOT="/path/to/game root"
cmake --build port/build
ctest --test-dir port/build --output-on-failure
port/build/alexgordon_viewer --asset-root "/path/to/game root" --smoke-test
```

Synthetic test fixtures are generated in the ignored build directory; original
images are never copied into the repository. Limits of 128 MiB encoded files
and 64M decoded pixels are viewer policy, not recovered game limits. SDL_image
allocates during decoding before the post-decode pixel check; this viewer is
intended for local owned assets, not a hardened untrusted-image service.

Evidence links: [formats](../recon/phase3_formats.md) §1.4 (`0x5892b0`, F-040)
for mask composition; [NOTES](../NOTES.md) F-042 (`0x47f2f0`, `0x48b4a0`) for
800×600. These are saved reports, not fresh binary verification. Passing builds
and tests does not establish original runtime equivalence. No gameplay or Android packaging is included.


## B2 resource foundation

Requires installed TinyXML2 (tested 11.0.0, distribution packages
11.0.0+dfsg-1build1). CMake never installs or downloads dependencies. With an
external test root configured, Python 3 is also required for the development
oracle; it is not a runtime dependency.

```sh
port/build/alexgordon_resources --asset-root "/path/to/game root" --summary
port/build/alexgordon_resources --asset-root "/path/to/game root" --module Arcade
port/build/alexgordon_resources --asset-root "/path/to/game root" --string lost_life
port/build/alexgordon_resources --asset-root "/path/to/game root" --image loading_back
port/build/alexgordon_resources --asset-root "/path/to/game root" --validate
port/build/alexgordon_viewer --asset-root "/path/to/game root" --resource-image loading_back
```

The inspector needs no display. It accepts the same asset-root environment
fallback as the viewer. Select one inspection command; the default is summary.
`--dump` emits canonical tab-separated records with hex-encoded text for the
Python oracle. Inspection succeeds with exit 0; usage/read/decode failures
return 1. `--validate` reports all image and manifest path failures and returns
1 for errors, XML differences or undefined DTM text bytes. In this corpus it
returns 1 because two explicit DTM paths are absent:

- `welcome_board`: `data/images/menu/welcome_board.gif`
- `battons`: `data/images/map/battons.gif`

The exact absence ledger is covered by corpus tests; the inspector does not
suppress these failures. All other 168 image definitions decode; 110 use masks.
No replacement file is inferred for either missing reference.

`ResourceDatabase` exposes indexed modules, image/string definitions and raw
ordered properties. Its source bytes, table preambles, type/subtype values and
record extents are retained. Resource keys are case-sensitive byte strings;
asset paths use the existing case-insensitive filesystem index. Lookups fail
explicitly when missing or ambiguous. Duplicate indexed names and resource
keys are rejected; duplicate raw module properties remain available. Typed
property access rejects duplicates rather than choosing a value.

CP1251 text exposes source bytes, UTF-8 and positions of undefined byte 0x98
(replaced by U+FFFD). DTM diagnostics include source offsets. Original bytes
remain available for later bitmap-font glyph mapping; no font rendering is
implemented. INI preserves original line content, recognizes section/key
whitespace and trims values without quote, escape or semicolon processing.
Lookup uses the first matching section and first key; integer access accepts
a signed decimal prefix, returns zero for no digits and rejects overflow.
INI grammar outside saved evidence is provisional, including bracket handling
in comment-like lines. UTF-8 manifest parsing preserves attributes and applies
sequential path/ID defaults across groups, following the framework reference.
Only Font/Sound entries are supported; extensionless sounds resolve as Ogg.

`ResourceStore` returns shared immutable decoded images. The source/database
must outlive the store and remain unchanged while it is used. Successful loads
are cached until `clear()` or store destruction; failures are retried. External
image handles remain valid after clearing. Explicit base extensions are kept;
extensionless bases and underscore-prefix masks probe TGA, JPEG, GIF in order.
Case collisions and mask-size differences are errors. Cross-codec mask probing,
cache lifetime and lazy loading are portable policies; original preload timing
is not implemented. Preload, columns and rows are retained as metadata.
`--resource-image` cannot be combined with `--image` or `--mask`.

Format-reader defaults are 16 MiB input, 65,536 nodes/objects, 1,000,000
properties/lines and nesting depth 128. TinyXML2 also enforces its internal
parsing limits before post-parse budgets are checked. DTM readers validate the
observed header/block ordering and exact extents, including the root's own
record versus recursive subtree. These are bounded local-asset readers, not
a claim of complete compatibility with arbitrary historical file variants.

The corpus oracle imports `tools/parse_dtm.py` without calling its report-writing
main and compares every field/property and extent, not only totals. XML remains
a development cross-check; DTM is the runtime database. See
[completion and limitations](../recon/b2_completion.md) for results and saved
evidence addresses. Compilation and format agreement do not establish original
runtime equivalence.

## B3 static level viewer

```sh
port/build/alexgordon_level --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
port/build/alexgordon_level --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS" --inspect
port/build/alexgordon_level --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS" --coverage
```

The default map is `data/maps/map1-1.map`; `--map` selects another relative
path, although body/render acceptance is scoped to map1-1. The environment
fallback remains `ALEXGORDON_ASSET_ROOT`. Arrow keys/WASD pan, +/- or mouse
wheel zoom, Home resets to the left-center inspection view, F shows the map
overview, and Escape exits. Clicking prints camera-plane coordinates; other
parallax layers have different world coordinates. These are inspection controls.

The viewer prepares 3,053 plain static instances. Its coverage ledger accounts
for all 3,730 records: 206 decoded metadata, 3,053 provisional draw candidates
and 471 skipped instances (462 derived bodies and nine secondary-image paths).
Secondary RGB lighting is omitted on 2,432 candidates; shader repetition is
provisional on 1,807. Layer order/geometry/parallax have binary evidence;
image batching, sampling, trig precision, lighting and wrap edge interpolation
do not establish original visual fidelity. The viewer adds no gameplay.

`--inspect` prints counts without initializing video; `--coverage` emits the
complete TSV ledger to stdout. Unsupported records are expected and explicitly
accounted for; these modes return success when inspection completes. Missing
images appear as skipped records with their load errors; no automatic replacement
assets are generated. Originals remain external and read-only.

`alexgordon_maps --map PATH` or `--wrf PATH` inspects containers; `--dump` emits
byte-preserving canonical records. `--dump-corpus` is the development oracle
interface. MAP/WRF defaults are 64 MiB and 1,000,000 records. MAP accepts the
observed version4, validates tallies/indices and exact EOF. Unknown WRF flags,
first byte and float bits remain opaque. Decoding/framing is not collision.

Map image resolution uses fresh 0x5892b0 evidence: basename TGA then JPEG,
even for an explicit extension; GIF is additionally probed only for GIF or
extensionless requests. Prefix masks use the same probing. PNG/J2K and
mask-only image construction are outside this subset. B2's `ResourceStore`
retains its explicit-extension policy. Its historical `welcome_board.gif` and
`battons.gif` misses have existing JPG bases and GIF masks and resolve through
the map loader; see [fresh corrections](../recon/b3_map_evidence.md).

Run visible acceptance in a normal WSL terminal:

```sh
SDL_VIDEODRIVER=x11 port/build/alexgordon_level \
  --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS" --smoke-test
```

This checks synthetic framebuffer pixels for texture order, alpha, mirroring,
tint, repetition, clipping, letterboxes and input transforms at four sizes,
then draws the real scene at five camera positions and exits. It requires a
visible backend. Automated unit/corpus tests do not run graphics. B3 acceptance
was subsequently user-reported; see [B3 completion](../recon/b3_completion.md).

## B4 hero/static collision slice

Build also produces `alexgordon_hero`. Assets remain external and read-only;
the same `--asset-root` / `ALEXGORDON_ASSET_ROOT` configuration applies.

```sh
port/build/alexgordon_hero --asset-root "$ALEXGORDON_ASSET_ROOT" --inspect
port/build/alexgordon_hero --asset-root "$ALEXGORDON_ASSET_ROOT"
```

Left/right or A/D move; Space/Up/W jump; press again after the double-jump
gate to jump again; Shift walks, Ctrl crouches, R resets, Escape exits.
These bindings and simultaneous-key policy are portable choices. Resizing
retains the800×600 logical canvas. The camera follows with a portable vertical
offset; original smoothing/deadzones remain unimplemented. Losing focus pauses
simulation; host stalls above250ms are discarded. Simulation uses10ms ticks.
The viewer submits its first frame before checking focus and keeps drawing
while unfocused. Startup prints `initial_frame`, drawable size and window flags
to distinguish frame submission from desktop visibility; `swapped` alone does
not prove the window is visible on the host.

`--smoke-test` runs existing synthetic pixel checks then120 actor ticks/draws.
User reports general smoke PASS. The subsequent double-jump correction adds
the missing tick-driven rotation and centered pivot; the user accepted the correction.
Use the normal terminal command in [roll correction](../recon/b4_roll_correction.md).

`--trace --ticks 1000 --render-hz 60` emits tick-indexed physics float bits,
state flags, animation frame/phase, cycles and roll angle bits. This uses a deterministic
built-in input sequence and simulated rendering schedule, without video.
`tools/check_port_hero.py` compares all tick rows at30/60/100/120/144Hz;
optional `--output-dir recon/b4_roll` persists traces and a hash report. CTest runs
this comparison when the external corpus root is configured.

The implemented scope is normal keyboard movement/jumping and static WRF
segments, required animation and actor placement in its decoded layer. Other
derived objects remain static/skipped. Dynamic collision, water/rope states,
damage/death/progression, detailed idle/brake selection, sounds, particles and
run bob are outside this slice. Collision corner ordering, original rendering
and x87 precision remain provisional. Tests establish evidence-based subset
conformance and determinism, not original-runtime equivalence. See the four
B4 evidence reports linked from [results](../recon/b4_results.md).

## B5b structural object definitions

`decode_object_scene` adds bounded decoding for the16 verified map1-1 derived
types. Definitions keep original file indices, raw tags and geometry-presence
bits; `position()` distinguishes missing x/y from explicit zero. Relationship
metadata resolves folder parents and last-assigned layers without applying
transforms or spawning actors. Folder524 has no position or layer; entrance487
and flag488 link to it. Unknown types/capabilities remain explicit, and unsafe
parents/tag streams are diagnosed. Raw prototype flags are separate from
runtime activity and interaction masks.

The B5b milestone consumed these definitions while retaining the B4
hero/static-collision behavior. B5c1 below adds the first nonhero interactions.
Secondary images remain unimplemented. Default `decode_scene` and the B3 coverage ledger retain
their historical scope. New `object_scene_unit` and `object_scene_corpus` tests
check framing, malformed inputs, stable IDs, links and all471 historical skips.
See [B5b results](../recon/b5b_results.md) for fresh addresses, evidence and gates
that were resolved for B5c1 pickups. No new dependency is required.

## B5c1 pickups and portable level session

The normal `alexgordon_hero` launch now includes map1-1's181 animated pickups:
148 small coins,29 big coins, one health pickup and three stars. Small/big
coins add10/50 points; health adds1 (initial4, maximum5); stars increment a
counter and preserve their independent identities. Collected pickups disappear
and fire once. Collection feedback is printed in the terminal; HUD/audio remain
B6 work. R starts a fresh portable session, restoring pickups/counters. It does
not implement the original death/checkpoint restart flow.

```sh
port/build/alexgordon_hero --asset-root "$ALEXGORDON_ASSET_ROOT" --session-trace --ticks 1000 --render-hz 100
```

`--session-trace` is headless and adds score/health/star values, every pickup's
phase/lifecycle flags, registration order and current-tick event IDs to the
legacy hero columns. `--trace` retains its original schema; the new session's
hero projection matches the accepted B4 trace byte-for-byte. The fixed test
route collects four pickups for80 points; it is not a start-to-exit route.

The supported interaction projection uses source identities, normal-mode
initialization, serialized activity bounds, a51×12 unit-parallax grid,
y-major/x-major discovery, per-cell source order and dedup. Contacts use
animation collision bounds and run before static-WRF solving/integration;
per-hero queue capacity64, stable depth/time sorting and once-only callback
state follow fresh static evidence. Inactive pickup animations freeze/resume.
Other actor families remain unimplemented and can affect future full-map
contact ordering. Unsupported parent/rotation/parallax, one-sided/physical
response or special pickup-spawn map modes are rejected explicitly.

The B4 follow camera and rendering/batching/lighting limits remain portable
policies. Tests establish evidence-based subset conformance, not original
runtime equivalence. No new graphical acceptance or Android/GPU measurements
are claimed. See [B5c1 results](../recon/b5c1_results.md),
[contact evidence](../recon/b5c1_contact_evidence.md) and the definition index.

## B5c2 checkpoints

Normal play includes all three animated checkpoint actors. Hero contact wakes
each once and stores its position as the latest respawn point; activation prints
the checkpoint identity and coordinates in the terminal. Activated checkpoints
stay activated when leaving and reentering the viewport. R creates a fresh
session, clearing checkpoint activation and restoring the initial hero spawn.
Death/respawn integration is provided by B5d2 below.

Sleep/wake/idle clips use recovered tick transitions. Idle selection uses the
recovered game-code formula with an explicit deterministic subset seed1;
the original shared seed and other consumers remain unknown. Activity/grid
registration use authored bounds, contacts use larger INI bounds, and pickups
and checkpoints share per-cell source order and the first64 contact limit.
`--session-trace` appends latest checkpoint, respawn float bits, checkpoint
animation/lifecycle state, RNG and per-tick checkpoint event IDs. `--trace`
retains its hero-only schema. `tools/check_port_session.py` checks full session
traces at five simulated render schedules and compares the hero projection
against a supplied baseline; its output prefix must be new.

Checkpoint presentation is implemented and tested numerically; graphical
acceptance remains pending. No original runtime equivalence is claimed.
See [B5c2 results](../recon/b5c2_results.md) and
[checkpoint evidence](../recon/b5c2_checkpoint_evidence.md).


## B5d1 water, falling and damage

The hero session now uses the decoded map flags for water contact, swimming,
surface jumping, air depletion and boost. Up/W and Down/S control vertical
swimming; Space/Up/W jumps at the surface. Ctrl press or release can start a
water boost when its timer permits. These keyboard bindings are portable policy.
Water transitions and damage use decoded clips and masks. Damage applies the
recovered health/impulse/immunity rules, including blinking; session traces append
water/air/boost/immunity/visual-scale/death-request state. Legacy --trace columns
are unchanged, and the ordinary demonstration remains an outside-water baseline.

A lethal request enters the B5d2 death sequence below. R starts a fresh session.
No arbitrary fall-kill height is added. Water reflection/clipping, particles, audio and visual acceptance
remain pending. The water pulse uses an explicitly provisional sine identification
for an opaque CRT helper; collision bounds do not use that pulse.

Evidence and limits: [B5d1 contract](../recon/b5d1_hazard_evidence.md).
Headless focused checks: `ctest --test-dir port/build --output-on-failure -R 'hero_hazard|hero_animation'`.

## B5d2 death, lives and retry

Fresh sessions start with three lives. A dying hero ignores movement input,
continues damping/gravity/WRF integration, and starts the nonlooping death clip
when grounded. Its endpoint consumes one life exactly once. Enter retries after
the terminal prints “Life lost”; it restores the latest checkpoint or initial
spawn, health4 and appropriate air. Pickups, score/stars, activated checkpoints
and other supported actor state survive retry. Contacts remain live during
death. R creates a fresh session and restores all supported objects and lives.

Enter replaces the original click/text-readiness confirmation as portable host
policy. Game over exposes a terminal session state held until R; full menus,
profile persistence, audio and spawn effects remain later work. There is no
fabricated airborne death timeout. Graphical death/retry acceptance is pending.

The public session API adds `request_retry()`, session lives/phase and per-tick
lifecycle events. `--session-trace` appends four columns (50 total): lives,
session_phase (0=Playing,1=Dying,2=AwaitingRetry,3=GameOver), death_complete and
lifecycle_events (0=Death,1=LifeLost,2=Restart,3=GameOver). Existing columns and
the 18-column `--trace` schema are preserved. Diagnostic hero tick/damage totals
survive retry. Evidence: [B5d2 contract](../recon/b5d2_lifecycle_evidence.md).

Focused checks: `ctest --test-dir port/build --output-on-failure -R 'hero_lifecycle|hero_hazard'`.
`port/build/hero_lifecycle_tests <asset-root> [recon/new-trace.tsv]` optionally
exports deterministic fixtures after all checks pass; output must be a new file
directly under workspace recon/. Two 1200-tick scenarios compare complete state
at five simulated rates: initial-spawn retries and relocated checkpoint/pickup
retries. Exported rows prefix the 50 session columns with scenario and fixture
tick. These fixtures are not a normal full-level route or original execution.

## B5e2 turtle combat and current test build

The Linux build includes the hero, pickups, checkpoints, water/damage,
death/lives/Enter retry, and five map1-1 turtles with animation, patrol and WRF
terrain response, hero contact, defeat and collectible coin/health/life drops.
Entrance completion is covered by B5f1 below. Full menus/HUD/audio/saves and
Android packaging remain later work.
Evidence and limits: [patrol contract](../recon/b5e1_turtle_evidence.md) and
[combat contract](../recon/b5e2_contact_evidence.md).

Run the current build from any terminal directory:

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Controls: A/D or arrows move; Space/Up/W jump; Shift walk; Ctrl crouch; Enter
retry after life lost; R fresh session; Escape quit. Walk right through map1-1
to find the first turtle. Side contact costs health and grants brief immunity;
contact from sufficiently above defeats the turtle and bounces Alex upward.
Collect the scattered rewards. Check Enter retry after a death: defeated
turtles stay defeated and existing drops keep their state; R restores a fresh
session. Live turtles still reset patrol on offscreen reactivation. The window preserves an
800×600 logical viewport on resize. B5e1 turtle visuals are user-accepted; combat
presentation remains pending user testing. Automated simulation checks do not
establish original runtime equivalence.

To rebuild with the already installed dependencies, from the repository root:

```bash
cmake -S port -B port/build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DALEXGORDON_TEST_ASSET_ROOT="/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
cmake --build port/build -j 4
ctest --test-dir port/build --output-on-failure
```

New public interfaces are `TurtleDefinitions`, `TurtleSimulation`, read-only
`LevelSession::turtles()`, and `CollisionWorld::sweep_line()` for WRF probes.
`--turtle-trace` is a separate headless trace with three columns: tick,
turtle_rng, turtles. Actor records are comma-separated; each uses colon fields:
original_index, enabled, registered, active, offscreen_ticks, x_bits, y_bits,
vx_bits, vy_bits, left_bits, right_bits, direction, target_right, phase,
timer_ms, initial_delay, grounded, ticks, turns, clip, frame, fixed_position,
cycles. Phase3=Idle/4=Move/16=Defeated; floats are hexadecimal IEEE754 bits. Existing
18-column hero and50-column session trace formats are retained.

Turtle selection has an explicit separate seed1 RNG stream, surviving Enter
retry. Original global RNG sharing/seed remains unresolved. Activity uses
signed patrol bounds,699 offscreen grace ticks, then deactivation at700;
reactivation resets the turtle as the recovered original activation callback
does. R restores a fresh session. WRF tie ordering and object-surface terrain
queries retain documented limits. Focused checks:

```bash
ctest --test-dir port/build --output-on-failure -R turtle
```

`port/build/turtle_tests <asset-root> [recon/new-trace.tsv]` optionally exports
the3000-tick viewport fixture after checking all five simulated render rates.
Choose a new filename under recon/ to preserve prior evidence.


B5e2 adds `TurtleCombatParameters`, `turtle_contact`, the bounded drop helpers,
`HeroSimulation::bounce` / `HeroLevel::bounce`, and read-only
`LevelSession::drops()` / `combat_events()`. `CollisionWorld::solve` accepts an
optional restitution decay (default1); dynamic drops use.92 per terrain
callback. Current actor masks require no physical hero–turtle response.

`--combat-trace` selects a separate five-column schema: tick, drop_rng,
drop_kind_rng, contacts, drops. Contact records: turtle ID, defeated,
hero_damaged, number spawned. Drop records: portable ID, kind, enabled,
active, owner, owner_touch, age, x_bits, y_bits, vx_bits, vy_bits,
restitution_bits. Records use colons, lists use commas. Dynamic IDs start at
map instance count and remain stable for the session. Drop random streams
start at1 separately from turtle/checkpoint streams and survive Enter retry;
original seed/sharing and CRT/x87 numerical equivalence remain unresolved.

Coins have gravity.3; life/health have zero gravity. All expire after1000 active
ticks, with the recovered flashing and owner contact delay. Life/health glow
overlays and sounds remain omitted. Defeated turtles retain their current
animation and fly under gravity until their current sprite leaves the viewport;
they do not return on reentry. No direct defeat-score award is invented.

Focused combat verification and optional persistent diagnostic export:

```bash
ctest --test-dir port/build --output-on-failure -R turtle_combat
port/build/turtle_combat_tests "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS" recon/new-combat-trace.tsv
```

The exported fixture interleaves session50, turtle3 and combat5-column rows for
each tick. It checks1300 ticks at five simulated rendering schedules, including
reward collection. Real GPU timing and original runtime observations are absent.

B5e3: collection feedback distinguishes life (kind12) from star (kind18) and
shows lives. Fresh detection audit supports patrol/contact for the supplied
turtle preset: missing run/attack/throw/watch distances load as zero, so
sight-triggered actions stay disabled. See ../recon/b5e3_detection_evidence.md.

## B5f1 entrance and completion

The normal map1-1 entrance now uses its authored doorway bounds and
folder-linked flag. Contact starts flag growth and door destruction, then Alex
waits to be grounded, plays the victory animation, and finishes the recovered
post-animation wait. No coin or star total is required for this normal entrance.
Completion prints once: `Level complete. R starts a new session.` Gameplay
then holds while the level remains visible. R starts fresh; Enter remains the
existing death/retry control. Menus, results, audio and saving remain B6.

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

`--completion-trace` selects a separate seven-column schema: tick, session
phase, hero win phase, post-win wait, selected entrance ID, entrance/flag state,
and current-tick completion events. Existing hero/session/turtle/combat schemas
are retained. Headless traces stop on terminal completion or game over.
The standard demonstration input is still the accepted1,000-tick baseline; it
does not traverse the whole level. The entrance test uses an in-memory spawn
fixture near the exit and real WRF terrain; this is not a B5f2 full-route claim.

Static evidence and limits: `../recon/b5f1_entrance_evidence.md`, with corrected
state-specific drawing in `../recon/b5f1_visual_correction.md`. Entrance and
flagstick resources, flag animation and alpha-derived destruction timing are
implemented. Door rendering uses a regular grid rather than the original
jittered mesh. Door/crystal visibility and eye layering now follow the recovered
draw branches; original fragment motion remains provisional. Original particles,
blinking, lighting, sound and camera shake are omitted. Destruction has an
independent seed1 RNG stream; original RNG sharing remains unknown.

For manual acceptance, reach the exit doorway around world x6019, watch the
flag grow/rise and the outer door break/fade to reveal the persistent crystal
doorway, then observe victory and the terminal
completion message. Check that movement no longer advances the completed
level and that R restores the intact outer door and bare flagpole for another run. These visual
checks and the full start-to-exit route remain separate from automated tests.

## B5f2 guidance and full-level route

Eight tutorial markers now draw their external runtime animation strips and
request nearby guidance. A small provisional ASCII panel gives English hints
adapted to the actual keyboard controls; original localized Russian strings
are printed to the terminal. The same panel shows Enter retry, game-over and
completion instructions. Original font/dialog appearance, speech audio and
fade presentation remain B6. Tutorial RNG starts at1 separately from other
streams; original shared RNG and spatial ordering remain limits.

The hidden trigger now records one secret event/count per fresh session. Enter
retry preserves it; R rearms it. Grouped/parented guidance configurations are
rejected rather than silently generalized beyond map1-1.

`--guidance-trace` is an independent eight-column schema: tick, secrets_found,
tutorial_rng, prompt identity (or `-`), prompt_ticks, tutorials, secrets,
secret_events. Tutorial records are `identity:visible:clip:frame;`, secret records
are `identity:enabled;`, and event lists are semicolon separated. Existing five
trace schemas retain their pre-B5f2 bytes for the standard demonstration trace.

```bash
ctest --test-dir port/build --output-on-failure -R 'guidance|level_route'
```

The real-spawn full-route test reaches completion in5047 ticks, repeats after R,
and checks natural drowning/Enter/checkpoint799 recovery followed by completion
in13358 ticks. Complete rich traces agree at five simulated render schedules,
including all eight tutorial keys. Route inputs use ordinary gameplay controls
and do not relocate the hero or inject damage. Reports and persistent input
traces: `../recon/b5f2_route_results.md` and `../recon/b5f2_results.md`.

Manual full-level acceptance is still needed: follow the central staggered
platforms down (briefly backtrack to the left), swim beneath the right-side wall
before surfacing, reach the exit, and check guidance readability, retry and R.
Automated route reachability does not prove graphical visibility or original
runtime equivalence. Detailed exit animation differences remain acknowledged.
# B6a presentation slice

The normal `alexgordon_hero` view now uses external bitmap fonts and HUD images.
`data/game_menu.ini` supplies score, lives, level, stars, hearts and oxygen layout;
`data/tutorial/tutorial.ini` supplies the tutorial panel with static per-key
illustrations and original Russian DTM text. A separate Russian keyboard hint
clarifies the current desktop controls. Enter/R recovery instructions remain
visible. No gameplay state, controls or trace schemas change.

Bitmap-font descriptions are read through a bounded portable subset of the
sexy133 format, including CP1251 slots, widths, bearings, kerning, masks, baseline
metrics and clipping. All eight supplied fonts load. Unsupported commands reject;
missing atlas glyphs visibly fall back to `?` (including some original tutorial
punctuation). Word wrapping and detailed rasterization remain portable policies.
Evidence and limitations: `../recon/b6a_hud_evidence.md` and
`../recon/b6a_font_results.md`. No original runtime-equivalence claim.

Launch with the existing `--asset-root` command. Check HUD counters, heart damage
and recovery, oxygen while swimming, readable Russian panels/illustrations,
Enter retry, completion and R reset at multiple window sizes. B6b menus/pause,
portable saves/settings, audio and Android packaging remain separate units.


# B6b player flow

Normal `alexgordon_hero` launch now opens a Russian main menu. Select New Game
with Enter or a mouse click. Arrows/Tab change the highlighted menu entry;
Space also selects, Escape goes back, pauses gameplay, or resumes a pause.
The original top-right menu plate also opens pause with a mouse click.
A/D or left/right move; Space/Up/W jump; Shift walks; Ctrl crouches.

Pause, focus loss and minimized windows stop simulation and oxygen fade. Resume
requires an explicit menu action, drops accumulated wall time and partial ticks,
and ignores held gameplay keys until released. Losing a life opens Retry;
that action preserves existing session/checkpoint state. Restart asks for
confirmation and resets the session. Completion/game over offer replay or
return to main menu. Returning to main menu and quitting also ask for
confirmation, with Cancel selected by default. R is no longer a reset shortcut.
There is no saving in this slice.

The pause gate follows fresh static evidence at0x4a1000/0x4a12c0/0x47b020;
Escape/menu entry follows0x47bc50/0x4789e0. Original `menu_botton` is resolved
through ResourceStore with its mask and drawn at authored686,0,114,57; its
hit region is restricted to the800px canvas (authored706,9,98,35 ends at804).
The external loading background, FONT_TUTORIAL, labels, reduced screen layout,
confirmation policy and one-level replay are portable presentation choices.
Original profile/world-map routing, original button animation and saving are
not implemented. Details: `../recon/b6b_menu_evidence.md`.

Run the existing `--asset-root` command, then check launch/play, Escape pause,
resume, focus loss/return, held Space release, mouse menu, retry, restart and
cancel/confirm at wide/tall window sizes. Automated checks cover the flow and
external-font geometry; graphical acceptance still requires user observation.
Headless inspect/trace modes and prior smoke mode bypass menus. Save/settings,
audio and Android remain separately authorized units.

## B6c collection, exit detail and water correction

The normal hero view retains collected sprites as screen-space flights to the
original score/life/star HUD targets and emits additive arrival glow/sparks.
The door breaks into irregular shared cells with rock, dust, spark and blue-ray
effects; the final crystal doorway remains. All seven authored water objects
now supply original external textures/masks and animated meshes in their layers.
Pause freezes effects/water; a fresh game resets them; retry retains the clock.
Russian remains the current language; an English option is planned at closeout.

Full54/54 tests and30 gameplay trace comparisons pass; visual recheck remains
required. Original shared random phases/activity, interpolation/rasterization
and some finer exit effects are provisional or omitted. See
`../recon/b6c_results.md` and its focused evidence reports. No original runtime
equivalence is claimed; saving/settings/audio and Android remain later work.

## B6d portable saves

In the hero app, Escape → **Сохранить** writes one portable checkpoint save.
Quit normally and relaunch; **Продолжить** appears on the main menu when the
save validates. Save does not resume gameplay; choose **Продолжить** in pause
to resume. Saving is supported while alive in normal map1-1. There is no
autosave; starting a new game keeps the previous slot until a successful Save.

Continue restores score, lives, health, stars, removed static pickups, activated
checkpoints, defeated-enemy tombstones and secrets at the last checkpoint, or
the original spawn. Movement, clocks, effects and uncollected temporary drops
reset. Undefeated enemies restart. Completion/death cannot be saved. This is an
explicit portable policy; legacy data.txt/profile.dat are never imported.

Default slot is workspace-local `port/saves/continue.ags` (ignored). Optional
`--save-dir` must stay below `port/saves`; symlink paths are rejected. Inspect,
trace and smoke modes do not access save storage. A temporary slot is flushed
and atomically renamed; pre-rename errors retain the previous slot. A stale
`continue.ags.tmp` from an interrupted write blocks later writes safely; with
the app closed, inspect/remove that temporary file before trying Save again.
The old `continue.ags` remains usable. Directory power-loss durability and
concurrent writers are outside this unit. Storage uses POSIX file operations
for Linux/Android; Android storage-root wiring remains B7.

Corrupt/unsupported/incompatible saves leave menus usable with a Russian error
notice; detailed errors go to stderr. Save files are bounded to64KiB with a
version, map/WRF fingerprint, checksum and source-identity validation. Fingerprints
detect accidental changes, not hostile tampering. Tests include a separate
executable process reload; user reports Save/quit/relaunch/Continue works. Contract: [B6d1](../recon/b6d1_save_contract.md).

## B6e settings / B6f audio implementation (2026-11-06)

Normal hero launch offers **Настройки** from the main and pause menus. Up/down
select, left/right adjust volumes by10; clicking the left/right half of a volume
row decreases/increases it. Enter toggles fullscreen or increases the selected
volume. **Применить** switches desktop fullscreen and saves; **Отмена** / Escape
restores committed levels and returns to the originating menu. Gameplay stays
paused. Display changes preserve the800×600 logical viewport.

Settings are separate from progress: versioned8-byte `settings.agc` under the
same ignored workspace-local directory selected by `--save-dir`. Missing files
use windowed mode/music100/effects100; malformed files show a Russian notice
and use defaults. Apply failure leaves the panel open and attempts display
rollback. Stale `settings.agc.tmp` blocks replacement while preserving the prior
file; inspect/remove only with the application closed. Settings storage has the
same no-symlinks/workspace restriction and concurrent-writer/directory power-loss
limitations as portable saves. Headless inspect/trace and smoke modes bypass it.

SDL2_mixer is detected with pkg-config at configure time, with no implicit
installation/download. If absent, the build remains usable and settings reports
**Звук недоступен.** After user-managed installation, run:

```bash
cmake -S port -B port/build
cmake --build port/build -j 4
ctest --test-dir port/build -R '^audio_' --output-on-failure
```

Mixer-enabled builds read the original external Ogg files directly. Music and
effects levels are independent (0=mute). Main menu uses menu.ogg; this supported
level uses theme1.ogg as explicit portable selection. Focus loss and gameplay
pause suspend playback. Opening settings clears transient effects and permits
volume preview while focused; Apply/Cancel restores the originating flow.
Restart/retry/Continue clear transient channels. Missing device/configuration/
clip errors are nonfatal, print details in stderr and mark sound unavailable in
settings. The dummy-driver decode test, registered only with SDL2_mixer present,
checks135 effect clips and7 music tracks without a GUI or physical device.

2026-11-06 continuation: SDL2_mixer2.8.1 is available and the enabled backend
builds. Dummy-device tests now also inspect actual channel/music gains,
active-voice mute, pause/resume, the32-channel limit, clearing and cleanup/reopen.
Missing device, sound key and music file are nonfatal; valid music still starts
after a missing-file failure. This verifies135 effect decodes and7 music
loads/starts, not full streaming-file decoding or audible playback quality.
Current continuation results: `recon/b6f_mixer_results.md`.

Event evidence, fidelity limits and provenance: `recon/b6f_audio_evidence.md`.
The silent test backend checks fixed-tick cue ordering across five render rates;
these tests do not prove audible output, original mixing or runtime equivalence.
Original spatial attenuation, shared audio RNG/music playlist/fades, continuous
water sounds, exact feedback phase and some object/animation sounds remain
incomplete. Android audio-focus/device lifecycle wiring remains B7.
