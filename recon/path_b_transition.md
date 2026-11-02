# Alex Gordon — Path B transition

Date: 2026-11-02. B0 documentation transition approved by the user's
"Implement the plan" instruction following the documentation-only proposal.
This approval does not start B1 or authorize software installation.

## 1. Executive summary

The user selected a behavior-equivalent portable C++ implementation, with
Android as the primary target and Linux as the development platform. The
selected renderer is SDL2 plus direct OpenGL ES; portable saves replace the
need for initial legacy-save compatibility; Android assets will initially be
supplied through local staging.

Preserve the historical Phase 0–5a work and old roadmap. All of src/, including
src/framework/ and its README, is frozen. New implementation belongs in port/.
No port directory, implementation code, or Android project is created in B0.

Evidence establishes useful resource containers and class structure. It does
not establish a working game. Reverse engineering continues in small units
as the next playable milestone needs it, rather than reconstructing every
original class first.

Labels used here:

- **Saved evidence:** prior REA/Ghidra conclusions, cited below; not freshly
  re-verified in Ghidra during this transition.
- **Local observation:** source/report inspection or read-only asset checks.
- **Recommendation:** portable design choice, not a claim about the binary.
- **Inference/unknown:** behavior not conclusively established.

## 2. Current verified reconstruction state

Read [Phase 3 formats](phase3_formats.md), the Phase 4b–4e correction reports,
[Phase 5a evidence](phase5a_evidence.md), and the frozen
[framework README](../src/framework/README.md) together. Later corrections
take precedence for the claims they explicitly supersede.

| Area | Saved evidence | Remaining limit |
|---|---|---|
| Class inventory | 207 RTTI classes, 243 vtable instances; NOTES §2, Phase 1 L/V/R evidence | Structural inventory is not reconstructed behavior; not every RTTI class has a standalone vtable |
| Startup | Constructor 0x47f2f0; Init 0x47f7d0; loading procedure 0x47fb00 (Phase 4 and corrections) | Destructor 0x47f530 and many collaborators remain incomplete |
| Logical resolution | Dispatcher 0x48b4a0 and constructor 0x47f2f0 copy the DTM Arcade resolution, 800×600 (F-042) | Camera and world transforms unknown |
| DTM | Loader 0x48a5d0, lookup 0x48d6d0, child builder 0x48d5a0, factory 0x4945f0 | Remaining widget/property and specialized sprite semantics unknown |
| Image/string tables | Readers 0x48a790 / 0x48d210 and builders 0x48cc30 / 0x48ca80 (F-067) | Lookup/loading behavior is only partly reconstructed |
| Maps | Loader 0x40ab30, section parser 0x40b1d0, type factory 0x40d460 (F-034/F-043) | Class-specific bodies, transforms, layers and collision remain incomplete |
| WRF | Reader 0x4045e0, writer 0x404200, create/load branch 0x404130 | Fifth float and flag semantics unknown; derived-cache interpretation remains an inference |
| sObject | Constructor 0x48fd70, vtable 0x601494 and slot bodies (F-065/F-066) | Behavioral names are analyst labels, not original symbols |
| sSprite | Constructor 0x494560, draw dispatch 0x48dd40, dispatcher 0x48b4a0 (F-068/F-069) | Embedded object at +0x74 unidentified; callbacks 0x48a430/450/460/470/480 not reconstructed |
| Saves | Profile reader 0x494e10, highscore reader/writer 0x495d70 / 0x495e10, record reader 0x495440 | Profile/record payload semantics incomplete |

**Local observations:** Nothing in src/ has been compiled. LoadImageByKey is
a null-returning stub; sprite callbacks are empty; many factory classes and
GameApp collaborators are placeholders. Existing C++ is reference material,
not a verified portable implementation.

Read-only checks during transition planning reproduced:

- All 51 maps parse to exact EOF and satisfy N2 prototype-index and count
  invariants using parse_map.py's walk function.
- All 51 WRF files satisfy size = 5 + 21 × count.
- DTM is 92,650 bytes: 29 index records, 293 module nodes, 170 image objects
  with five properties, and 290 string objects with two properties. Recursive
  root parsing reaches block B and both B/C blocks consume exactly.
- The external data directory and data/images/menu/loading_back.jpg exist.
- There are no case-folding collisions among the inspected data paths.

These are structural checks, not gameplay tests or fresh binary verification.
The check results were returned inline during planning; no new REA evidence ID
was generated. The full 2,364-file / 95.6 MiB inventory remains the historical
[inventory report](data_inventory.md).

Correction authority:

- Phase 4b retracts F-045: dialog callbacks exist in secondary vtables
  (0x50b9d0 / 0x50ba20). BASS selection is medium-high confidence, not certainty.
- Phase 4d establishes append semantics at 0x480af0, corrects fade branching
  in 0x47f7d0, and proves cancellation returns from 0x47fb00.
- Phase 4e supersedes Phase 4d's width mismatch / extra +0x5EC explanation.
  Constructor 0x508f10 supports the +4 shift; exact insertion placement in
  the unwritten demo region remains an inference. ZYLOM is not established.
- Phase 5a establishes that sObject +0x20..+0x2C are geometry integers, not
  children, and completes DTM B/C readers. Old open-question lists saying
  otherwise are superseded.
- F-057 corrects blanket namespace assumptions. Inheritance/namespace facts
  must come from the per-class RTTI, not a naming convention.
- Stale NOTES tables still mention deleted SexyPrelude.h and ResVector.
  Preserve those historical entries; inspect actual files before using them.

## 3. Reusable knowledge and tools

Categories: **1** directly reusable tooling/format knowledge; **2** behavioral
or structural reference; **3** additional RE needed; **4** original ABI/platform
work not needed in the port. No reconstructed C++ is classified as ready to copy.

| Component | Category | Portable use |
|---|---|---|
| tools/parse_map.py | 1, 3 | Container oracle, N1/N2 invariants, offsets; does not decode complete object bodies |
| tools/parse_wrf.py | 1, 3 | Framing/count checks; not a collision implementation |
| tools/parse_dtm.py | 1 | Recursive tree and table oracle for new bounded C++ reader |
| phase3_inventory.py / data_inventory.json | 1 | Asset discovery, codec coverage, path indexing |
| Class tables, RTTI/vtable scripts | 2 | Locate methods and inheritance for focused future RE |
| ResourceLoader | 2, 3 | Lookup/property/construction ordering; exclude ABI-shaped containers and stubs |
| sObject / sSprite | 2, 3 | Geometry, flags, properties, callback ordering; rendering behavior incomplete |
| Resources.dtm | 1 | Runtime resource database: modules, image definitions, CP1251 strings |
| Resources.xml | 1, 2 | Inspection and DTM cross-checks; editor-source role is inference (F-033) |
| data/data.xml | 1, 2 | Separate runtime font/sound manifest, loaded via 0x516bf0 / 0x4f8710 |
| INI and bitmap-font descriptions | 1, 2, 3 | Animation/layout data and glyph metadata; recover consumer semantics as needed |
| GameApp | 2, 3 | Startup dependencies/defaults, not its Windows plumbing |
| Hero, collision, enemies, effects, progression | 3 | On-demand behavior recovery for playable slices |
| STL layouts, padding, calling conventions, thunks, vtable order | 4 | Retain as analysis-navigation evidence, not runtime constraints |
| WinMain, registry, DirectDraw/D3D7, DLL backend loading | 4 | Replace with portable/platform services |

The Python scripts remain host-side development tools. parse_dtm.py's main
overwrites recon/dtm_parse.json; phase3_inventory.py overwrites prior inventory
outputs; other historical scripts may also write reports. Inspect side effects
before execution. Use parsing functions or new wrappers/output paths instead.
Do not silently regenerate historical evidence files.

Useful sexy133 references: Graphics/Image/MemoryImage conventions; ImageFont
and DescParser glyph metrics/kerning; ResourceManager manifest handling;
widget event/modal handling; update scheduling and audio behavior. Compare
against documented fork differences. Do not port the entire framework.
Any future source reuse must preserve its included license and acknowledgment.

## 4. Proposed technology stack

**Recommendation, approved as the roadmap direction:** C++17, SDL2, direct
GLES 2.0, CMake; SDL2_image for JPEG/TGA/GIF, SDL2_mixer with Ogg for audio,
and TinyXML2 for XML. No language or engine switch is proposed.

SDL supplies window/events/audio platform integration. Direct GLES costs more
initial work than SDL's 2D renderer, but supports arbitrary textured quads and
custom effects without a later renderer replacement. Exact requirements for
original skew/water effects remain unknown. Avoid an ECS, scripting system,
editor, general engine framework, or desktop-only GL rendering path.

Android will additionally need SDLActivity/JNI integration, Gradle packaging,
and the NDK CMake toolchain through externalNativeBuild. CMake alone is not an
APK packager. Introduce this wrapper at B7. Pin dependency versions during the
authorized setup proposal, with no implicit downloads during configuration.

Primary documentation consulted during planning:

- [SDL2 Android integration](https://raw.githubusercontent.com/libsdl-org/SDL/SDL2/docs/README-android.md)
- [SDL2_image format support](https://wiki.libsdl.org/SDL2_image/FrontPage)
- [Typed image streams](https://wiki.libsdl.org/SDL2_image/IMG_LoadTyped_RW)
- [SDL2_mixer Ogg/music support](https://wiki.libsdl.org/SDL2_mixer/FrontPage)
- [TinyXML2](https://github.com/leethomason/tinyxml2)
- [NDK/CMake integration](https://developer.android.com/ndk/guides/cmake)

## 5. Proposed port architecture

Separate pure core simulation from format/resource readers, presentation, and
SDL/platform services. Keep SDL/GLES types out of gameplay state.

```text
port/
  CMakeLists.txt
  README.md
  src/
    app/
    core/
    formats/
    resources/
    render/
    gameplay/
    ui/
    audio/
  include/alexgordon/
  tests/fixtures/
  platform/desktop/
  platform/android/       # added in B7
  assets/README.md        # documentation; no original assets
```

Minimum interfaces/data flow:

- AssetSource returns read-only bytes for game-relative paths; bounded format
  readers produce portable definitions rather than ABI-shaped runtime objects.
- Resource lookup/cache supplies decoded images, text and animation definitions.
- Renderer consumes sprite/quad commands; InputActions exposes held/pressed/
  released actions; SaveStore writes versioned portable state separately.
- Prefer modern ownership and portable structures. Original class inheritance
  guides discovery but is not a mandatory architecture for the port.

Desktop configuration:

```text
--asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

The root contains data/. Explicit --asset-root wins over fallback environment
variable ALEXGORDON_ASSET_ROOT. Normalize slash direction and use a
case-insensitive index mapping to actual paths. Report missing/ambiguous assets
with the requested resource name; do not modify files to resolve spelling.
Never treat the local root profile.dat/data.txt as shipped game content.
Desktop saves, caches and builds go to ignored workspace-local paths, never the
original directory. First Android assets are a user-supplied staged copy in
app-private storage; no original assets or generated packages enter Git.

Presentation recommendations:

- Maintain an 800×600 logical canvas, aspect-preserving letterboxing, and the
  inverse input transform. Test drawable/window scaling as well as aspect ratio.
- Separate simulation ticks from display refresh; pause/reset accumulated wall
  time on lifecycle suspension. Rendering interpolation must not advance state.
- The sexy133 scheduler defaults to mFrameTime = 10 ms and has Update/UpdateF
  paths. A 100 Hz shell default is provisional reference-based design, not
  proof of this game's effective timing. Recover cadence before B4 acceptance.
- Support sprite rectangles/origins, clipping, tint and blending. Validate
  original callback semantics before claiming visual fidelity.
- Compose documented underscore-prefix masks (0x5892b0, F-040); do not add the
  baseline's unsupported suffix-mask fallback. Normalize decoder pixel formats.
- Decode DTM CP1251 strings deliberately; preserve bitmap-font glyph mapping,
  metrics and kerning rather than substituting a system font.
- DTM remains the runtime database; Resources.xml is a development cross-check.
  data/data.xml is the separate runtime font/sound manifest.

## 6. Revised development roadmap

These phases are separate from historical 0–10 and do not renumber or erase it.
Finish and record small units within an authorized phase; stop at each phase
boundary. Each later phase requires a go-ahead. Refine record-field details
through evidence before implementing them, not by guessing.

| Phase | Objective / knowledge dependencies | Systems and deliverables / acceptance | Unknowns, risks and REA |
|---|---|---|---|
| B0 | Approve/document transition | AGENTS, NOTES, RESUME and this report; documentation-only diff with frozen trees/history preserved | No new REA; complete 2026-11-02 |
| B1 | Linux asset viewer; approved host setup | port/ CMake app, SDL/GLES renderer, external loading_back.jpg; 800×600 resize/input mapping; codec/mask smoke checks and useful missing-file errors | WSL GLES, decoder and texture limits; no new REA expected |
| B2 | Resource foundation; B1 and parser models | Bounded C++ DTM reader, image/string lookup, INI, data.xml manifest and Resources.xml cross-check; counts/values agree with Python/file references | Root indexing, encoding, extension resolution; focused lookup analysis only if blocking |
| B3 | Real level viewer; B2 plus required body semantics | map1-1 first; portable map/WRF readers and selected proto/instance/layer decoding; supported static layers with camera controls, unsupported-type ledger; container checks on all 51 maps/WRFs | Positions, layer order/parallax and body fields; focused REA from 0x40ab30 / 0x40b1d0 to required Read methods |
| B4 | Hero/collision slice; B3, recovered timing and segment semantics | Keyboard hero, required animation, movement/jump/collision/camera; evidence-derived numeric scenarios and deterministic traces at different render rates | State transitions, WRF flags, physics, update order/randomness; focused hero/kinematic/collision REA |
| B5 | Complete one level; B4 and required object behaviors | map1-1 pickups, hazards, checkpoints, required enemies, death/restart and exit; repeatable start-to-exit loop | Object interactions; analyze one required group at a time |
| B6 | Player-facing flow; B5, UI/progression knowledge | Required menus/dialogs, HUD/fonts, audio/music/settings and portable saves; launch/play/pause/save/reload loop | UI properties, audio triggers, progression/shop/story; focused REA as needed |
| B7 | Private Android playable build; stable desktop slice, approved setup/device baseline | SDL activity/JNI, NDK/Gradle wrapper, staged assets, landscape touch controls; multi-touch, suspend/resume, audio-focus and graphics-recovery checks on device | API/ABI/device choice, storage, performance/ergonomics; platform tests, REA only for game gaps |
| B8 | Remaining content/fidelity; proven slice | Expand by level/object family, water/particles/special rendering; corpus/feature coverage and Linux/Android regression reports | Rare objects/effects, numerical differences and memory; targeted REA per feature |

Collision and movement are one acceptance slice, not independent claims of
playability. Required gameplay comes before reconstructing every menu or class.
Shared GLES/platform boundaries apply from B1 although packaging arrives in B7.

## 7. Open technical questions

- Game timing, Update/UpdateF division, movement units, update order and RNG.
- Map-body fields, world-to-screen/camera transforms, sorting and parallax.
- WRF flags and fifth float; collision generation and response.
- Hero states, animation selection, object interactions, enemies and progression.
- Features using extra Image primitives at 0x4d2130/0x4d21a0/0x4d2220/0x4d2270.
- Remaining UI dispatcher branches and specialized sprite/callback behavior.
- Android test device/API/ABI baseline and touch layout, to lock before B7.

Do not infer physics from animation INI values or collision from WRF framing.
Unused/unknown record fields may remain opaque until the milestone needs them.
Legacy-save import is deferred by user choice, not a blocker for playable saves.

## 8. Risks and dependencies

The major risk is mistaking structural knowledge, compiled code, deterministic
tests, or a plausible-looking result for original behavior. Maintain separate
implemented/tested/compared/provisional/unknown records and cite evidence.

Verification requirements:

- Whole-corpus map/WRF/DTM framing and semantic-reference comparisons.
- Malformed/truncated readers, bounded sizes/allocations and missing assets.
- Logical viewport/input round trips across sizes, aspect ratios and DPI.
- JPEG/TGA/GIF decoding, mask composition, text encoding and bitmap metrics.
- Evidence-derived movement/collision expectations with deterministic inputs
  across render rates; later cross-platform comparisons with explicit tolerances.
- Android multi-touch, lifecycle, audio and graphics recovery, plus level memory
  and frame-time checks on the selected device.

Original execution is prohibited. Until independent original observations are
supplied, report evidence-based conformance, not measured runtime equivalence.
No source Verified: no annotation is upgraded by portable tests.

Host discovery during planning: Python available; usual C++ compiler, CMake,
Ninja, pkg-config and Android tools absent from PATH. Display environment
variables exist, but GLES operation is untested. These are PATH observations,
not proof that no tool exists anywhere. Recheck before setup. Installations,
changes outside the workspace, and Ghidra database changes require approval;
never use sandbox bypass. Do not reconstruct third-party codec/library internals.

Git limitation at B0 application: .git was mounted read-only. Creating branch
path-b-transition failed before the checkpoint commit could run. Clean pre-edit
HEAD 011c1d8 on android-port-planning is the review reference. No Git history or
branch was changed, no hooks ran, and no remote action was attempted.

## 9. Recommended first implementation milestone

**B1: Linux asset viewer.** After explicit phase authorization, inspect host
dependencies and GLES support; request approval for needed installs. Create
only the desktop skeleton and small GLES renderer in port/. Load the existing
data/images/menu/loading_back.jpg from the configured read-only game root.
Verify display, aspect-preserving resize, input mapping, missing-file errors,
and representative codec/mask behavior. Keep proprietary fixtures external;
use synthetic fixtures for committed automated tests.

Deliver CMake build/run instructions, relevant tests and verification results.
No gameplay, copied reconstructed code, Android project, or original assets
belongs in this milestone. SDL2_mixer/TinyXML2 can wait for their consumers.

## 10. Exact next-session handoff instructions

1. Read AGENTS.md, NOTES.md, RESUME.md and this report; consult correction
   authority before trusting old summaries. Do not reopen Ghidra by default.
2. Inspect Git status and the B0 documentation diff against 011c1d8. When normal
   Git writes are available, preserve/commit these four documents locally and
   use a separate path-b1 branch for the next phase. Never push or bypass policy.
3. Confirm the user's next instruction authorizes B1; B0 completion alone does
   not. If not authorized, report B0 completion and stop.
4. Inspect compiler/CMake/SDL2/SDL2_image/GLES availability and present only the
   missing installation commands and pinned versions for approval. Do not install
   implicitly or change system/client configuration to get around restrictions.
5. Once authorized and dependencies are available, implement the B1 acceptance
   slice above solely in port/ with necessary ignore rules. Keep src/, sexy/,
   sexy133/, original assets and the executable untouched.
6. Record each small unit in NOTES before continuing. Save persistent results
   as new recon/ artifacts. Update the Path B tracker and session log, summarize
   tests/limitations/open questions, then STOP at B1 completion.

Documentation application scope: AGENTS records the selected path and operating
rules; NOTES appends a separate roadmap/current authority note without changing
old findings; RESUME replaces obsolete next-work instructions; this is a new
report. No previous report, evidence ID, phase completion row or src/ file is
rewritten. B0 approval does not authorize B1 or installation.
