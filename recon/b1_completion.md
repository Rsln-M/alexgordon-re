# B1 completion and B2 proposal — 2026-11-02

**B1 DONE. B2 NOT STARTED; the proposal below needs separate authorization.**
This report supersedes B1's blocked status in [B1b results](b1b_results.md).
The earlier report and raw failure logs remain unchanged as session history.

## Verification and provenance

The user reported executing the graphical smoke test directly in a normal WSL
terminal, outside the Codex sandbox, and supplied these verified results:

| External smoke item | User-reported result |
|---|---|
| SDL video driver | x11 |
| OpenGL ES / Mesa | 3.2 / 26.0.8 |
| Renderer | llvmpipe |
| Image | 800×600 |
| GL_MAX_TEXTURE_SIZE | 16384 |
| Window 800×600 | PASS |
| Window 1200×600 | PASS |
| Window 600×900 | PASS |
| Window 1024×768 | PASS |
| Completion | Graphical smoke PASS; clean exit |

This is accepted external verification, not a graphical run performed by Codex
in this finalization session. The supplied output is summarized here; no raw
external log, screenshot or external executable hash was supplied. **llvmpipe
is software rendering.** A visible GLES rendering path passed; hardware GPU
acceleration and performance on Android remain unverified and are not B1 gates.

Local re-verification on `path-b1`, HEAD `a7cd2e8`:

- Reviewed current CMake, public header, asset/codec/viewport implementation,
  renderer, smoke checks and tests; no implementation files changed.
- CMake configuration PASS; Ninja build PASS (`no work to do`).
- CTest **2/2 PASS**, 23.67 seconds: **293** synthetic checks and **2,934**
  corpus checks. All **2,023** images decoded (950 JPG, 858 TGA, 215 GIF);
  all **907** mask/base pairs passed across the five documented combinations.
- Original asset mount still reports read-only. No original execution,
  Git mutation, package installation or host configuration change performed.

Persistent evidence: [configure](b1_finalize_configure.log),
[build](b1_finalize_build.log), [tests](b1_finalize_tests.log),
[reviewed source SHA-256 manifest](b1_finalize_sources.sha256).
The manifest identifies locally reviewed files; it does not independently bind
the user's external run to a particular executable.

## Acceptance decision and limits

| B1 requirement | Evidence / result |
|---|---|
| C++17, CMake, SDL2/image, direct GLES2 API | Source review, successful configure/build |
| External assets, useful missing-file diagnostics | Read-only mount, source review, synthetic path/error checks |
| loading_back.jpg on 800×600 canvas | Corpus dimension check and external graphical smoke PASS |
| Aspect ratio and resizing | Synthetic viewport checks; all four external resize/framebuffer checks PASS |
| Correct logical input conversion | Synthetic center/corner/bar/DPI checks; external smoke checks center conversion at each size |
| Explicit image/mask loading | Synthetic channel/orientation/error tests and full image/mask corpus PASS |
| Visible graphics and clean exit | User-reported normal WSLg X11 smoke PASS |

The successful X11 run resolves the previous visible-graphics acceptance
blocker. The earlier offscreen run passed only its initial size and failed a
resized framebuffer sample; its cause remains unknown. The sandbox's explicit
X11 attempt also failed initialization (`x11 not available`). These failures
remain recorded in [initial graphics log](b1b_graphics.log) and
[sandbox X11 log](b1b_wslg.log); the offscreen failure did not reproduce in the
user's normal X11 smoke run. No cause or host fix is inferred from this contrast.

Manual click-event delivery, physical high-DPI display behavior and Escape/close
interaction were not separately reported. Conversion mathematics is tested,
and smoke clean exit is verified externally; do not describe these additional
manual interactions as observed. B1 completion establishes the scoped viewer
capability, not original runtime equivalence, GPU acceleration or Android support.
Saved binary-derived references remain those in B1b results; no fresh REA work.

## Proposed B2: resource foundation

Scope follows the approved [Path B roadmap](path_b_transition.md):

- Add bounded portable C++ DTM parsing for the module tree, index, image
  definitions and localized strings; preserve raw metadata and expose lookup.
- Decode CP1251 deliberately to UTF-8 while retaining source bytes needed for
  later bitmap-font mapping; read INI and the separate `data/data.xml` manifest.
- Cross-check DTM against `Resources.xml`; connect resource image keys to the
  existing decoder with documented prefix-mask handling and reusable caching.
- Provide a resource-inspection path and tests; defer level bodies, gameplay,
  UI/font rendering, audio playback, saves and Android packaging.

Proposed acceptance criteria:

- DTM parsing agrees with the Python oracle and XML references: 29 index
  records, 293 module nodes, 170 image definitions and 290 strings; compare
  properties/values, not just totals. Respect the root entry's own-record extent
  separately from its recursive children; validate block consumption.
- Resource lookups resolve `loading_back` and representative localized strings;
  Cyrillic conversion passes byte/Unicode checks. Inspect all manifest entries
  and INI files, with reference-value tests for documented lookup semantics.
- Reject truncated/bad offsets, lengths, counts and excessive nesting with
  bounded allocations and useful diagnostics; cover missing/ambiguous assets.
- Exercise image lookup/cache and mask selection on available definitions;
  account for unresolved references explicitly and retain B1 regressions.
- Keep originals external/read-only and outputs ignored or under recon/.
  Review any XML dependency requirement separately before installation; no
  implicit downloads. Use saved reports first, with focused RE only if needed.

## Documentation review and uncommitted files

Current authority: NOTES B tracker and completion session entry, RESUME handoff,
and this report. Earlier setup/implementation reports retain their historical
blocked statuses. No B2 implementation has been started.
Documentation diff/whitespace review and completion-report link checks PASS;
all seven reviewed port file hashes still match. No protected-tree diff.

Uncommitted work includes the previously uncommitted B1 implementation:

- Modified: `NOTES.md`, `RESUME.md`.
- Untracked `port/`: `.gitignore`, `CMakeLists.txt`, `README.md`,
  `include/alexgordon/viewer.hpp`, `src/core.cpp`, `src/main.cpp`, `tests/tests.cpp`.
- Untracked prior reports/logs: `recon/b1b_results.md`, `recon/b1b_configure.log`,
  `recon/b1b_build.log`, `recon/b1b_build_final.log`, `recon/b1b_tests.log`,
  `recon/b1b_tests_final.log`, `recon/b1b_graphics.log`, `recon/b1b_wslg.log`.
- Untracked finalization evidence: this report, `recon/b1_finalize_configure.log`,
  `recon/b1_finalize_build.log`, `recon/b1_finalize_tests.log`,
  `recon/b1_finalize_sources.sha256`.

Git operations remain manual. Stop here; await B2 authorization.
