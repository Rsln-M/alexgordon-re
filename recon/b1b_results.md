# B1b implementation and verification — 2026-11-02

**Status: implementation present; B1 BLOCKED on visible graphics verification.**
No B2 work started. These are local build/test observations and saved-report
references, not fresh Ghidra evidence or original runtime comparisons.

## Prerequisites

- Started on `path-b1`, clean working tree, HEAD `a7cd2e8`.
- GCC 15.2.0; CMake 4.2.3; Ninja 1.13.2; pkg-config 2.5.1.
- pkg-config: SDL2 2.32.10; SDL2_image 2.8.8; EGL API 1.5; GLES API 3.2.
  The application requests the ES profile with minimum version 2.0 and uses
  GLES2 headers/functions/shaders only.
- External game root accessible; `/mnt/c` mount reports `ro`. Loading image
  readable, `test -w` false. No original assets copied or modified.
- No Git mutations, installation, escalation, permission or host changes.

## Completed units

1. `port/` C++17/CMake skeleton, installed pkg-config dependencies, ignored
   build artifacts, build/run/test documentation.
2. Read-only `data/` index with ASCII case/slash normalization, missing and
   ambiguous path diagnostics, external-path rejection; CLI root overrides
   environment fallback. Local root saves are excluded.
3. Explicit JPEG/TGA/GIF decode to RGBA bytes, typed TGA streams, optional
   explicit mask path. Blue replaces alpha; RGB is preserved. Dimension
   mismatch is a portable error policy. No automatic resource/extension lookup.
4. SDL resizable window and GLES textured quad, centered 800×600 letterboxing,
   drawable/window mouse conversion, click diagnostics, Escape/close handling,
   resource cleanup. Offscreen/dummy backends rejected in the final viewer.
5. Synthetic automated tests, external full image/mask corpus checks, bounded
   graphical smoke mode with framebuffer samples and four resize/input checks.

Saved evidence consulted: [formats §1.4](phase3_formats.md), F-040,
`ImageLib::GetImage 0x5892b0` (`ev_2cd51d19…`) for alpha composition and
absence of suffix fallback; F-042, `0x47f2f0` / `0x48b4a0` for logical
resolution. No library internals were reverse engineered. Explicit mask
selection, limits, filtering, integer viewport rounding and input boundary
policy are portable design choices, not newly established binary behavior.

## Build and tests

```sh
cmake -S port -B port/build -G Ninja -DCMAKE_BUILD_TYPE=Debug \
  -DALEXGORDON_TEST_ASSET_ROOT="/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
cmake --build port/build
ctest --test-dir port/build --output-on-failure -V
```

- Configuration and compilation PASS, no compiler warnings.
- CTest **2/2 PASS** in 43.76 seconds.
- Synthetic suite: **293 checks** for configuration, malformed options,
  case/slash paths, missing/ambiguous assets, traversal/symlink rejection,
  viewport/input including DPI and zero dimensions, image channels/orientation,
  JPEG tolerance, GIF palette, mask replacement/mismatch, truncated/invalid files.
- External suite: **2,934 checks**; 2,364 indexed files; all **2,023** required
  codec images decoded: 950 JPEG, 858 TGA, 215 GIF. Loading image is 800×600.
- All **907** mask/base pairs decoded with matching dimensions and composed
  with byte checks: 762 TGA/JPEG, 78 GIF/GIF, 47 GIF/JPEG, 19 TGA/TGA, 1 JPEG/JPEG.
- Final renderer-only diagnostic/backend-guard changes rebuilt successfully;
  synthetic suite rerun: **293 checks PASS**. Core/corpus code unchanged.

Logs: [configure](b1b_configure.log), [build](b1b_build.log),
[full tests](b1b_tests.log), [final build](b1b_build_final.log),
[final unit tests](b1b_tests_final.log).

## Graphics attempt and blocker

First attempt with inherited display environment selected SDL `offscreen`,
not WSLg. It created Mesa llvmpipe OpenGL ES 3.2, max texture size 16384, and
passed the 800×600 framebuffer/input check. A later resized framebuffer sample
failed. This is **not** a visible graphics pass; the resize failure's cause is
unknown. Raw diagnostics: [initial graphics attempt](b1b_graphics.log).
Mesa's default cache-directory creation was denied by the read-only filesystem;
no cache was created. No host configuration was changed.

Final viewer now rejects offscreen/dummy backends so they cannot satisfy visible
acceptance. Version logging was also corrected to print numeric SDL_image
components. Explicit WSLg X11 attempt:

```sh
SDL_VIDEODRIVER=x11 timeout 20s port/build/alexgordon_viewer \
  --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS" \
  --smoke-test
```

Exit **1**, `Viewer failure: SDL video: x11 not available`.
Environment: DISPLAY=:0, WAYLAND_DISPLAY=wayland-0,
XDG_RUNTIME_DIR=/run/user/1000. Socket entries existed at
`/tmp/.X11-unix/X0` and `/run/user/1000/wayland-0`; existence does not prove
connectivity. Exact underlying cause is unknown. See [WSLg log](b1b_wslg.log).
Stopped graphics work immediately after this initialization failure.

## Remaining acceptance / next steps

- User can run the documented smoke command from a host terminal with working
  WSLg access. No package/setup changes are proposed by this report.
- Require visible loading background, all four resize/framebuffer checks,
  click mapping inside and outside the canvas, and clean exit. Investigate any
  reproduced visible-backend resize failure before marking B1 complete.
- Actual high-DPI display behavior and visible/manual checks remain unverified;
  headless transform tests passed. No original-runtime equivalence claimed.
- Git operations remain manual. Stop at B1; B2 requires separate authorization.
