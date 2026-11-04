# Linux viewer and resources (B1–B2)

C++17, SDL2, SDL2_image and direct OpenGL ES 2.0. No dependency downloads.
Original assets stay outside this repository and are opened for reading only.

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
Death/respawn integration remains B5d2.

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
