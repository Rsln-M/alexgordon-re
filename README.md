# Alex Gordon — Reverse Engineering & Portable C++17 Port

A study and preservation project reverse-engineering *Alex Gordon* (`AlexGordon.exe`, v1.0.3 RUS, built on PopCap SexyAppFramework) and reproducing its observable behavior in a portable C++17 implementation targeting **Linux** (development) and **Android** (`arm64-v8a`).

> **Note:** No original game binary or copyrighted game assets are included in this repository. You must provide your own copy of the game's `data/` directory at runtime.

## Current Status

- **Reverse Engineering (Phases 0–5a — complete):** PE recon, 207-class MSVC RTTI/vtable map, SexyAppFramework 1.33 diff, binary format documentation (`.dtm`, `.map`, `.wrf`, `.ini`, `.xml`), and frozen reference reconstruction in `src/`.
- **Portable Port — Path B (`port/`):**
  - **B1–B6 (complete):** C++17 / SDL2 / OpenGL ES 2.0 renderer, resource & map/collision loaders, deterministic hero physics & animation, water, pickups, checkpoints, turtles, persistent portable saves (`continue.ags`) and settings (`settings.agc`), and `SDL2_mixer` audio.
  - **B7 (complete at user-accepted scope):** Asset-free Android `arm64-v8a` APK (`minSdk 26`, `targetSdk 35`) with manual ZIP asset import, multi-touch D-pad/action overlay, stay-paused lifecycle/audio-focus handling, and GLES context-loss recovery.
  - **B8 (in progress):** Full 50-level campaign & overworld (`map.map`), Island Shop, RU/EN localization, all World 1–5 interactive platforms, enemies, hazards, visual effects/particles, spatial audio & loops, and binary-verified M1–M5 parity fixes. Automated desktop tests and offline APK verification pass; final desktop/Android playtest acceptance is in progress.

## Repository Layout

| Path | Description |
| --- | --- |
| `port/` | Portable C++17 engine, CMake build, unit & corpus CTest suite, and Android project (`port/platform/android/`). |
| `recon/` | Reverse-engineering reports, binary evidence bundles, decompilations, and verification logs. |
| `tools/` | Development helpers (`dev.py`), binary format parsers (`parse_map.py`, `parse_wrf.py`, `parse_dtm.py`), and Android build/verification scripts. |
| `src/` | Frozen historical MSVC reference reconstruction (not compiled). |
| `NOTES.md` | Persistent project memory, class table, findings, and session log. |
| `RESUME.md` | Latest handoff notes and next steps. |
| `ENVIRONMENTS.md` | Host profile configuration (`home` / `work`). |

## Building & Running (Linux)

### Prerequisites

- C++17 compiler, CMake (≥ 3.16), Ninja, `pkg-config`, Python 3
- Development headers for `sdl2`, `SDL2_image`, `SDL2_mixer`, `tinyxml2`, `egl`, and `glesv2`

For example, on Arch / CachyOS:

```sh
sudo pacman -S --needed cmake ninja sdl2_image sdl2_mixer tinyxml2
```

### Using `tools/dev.py`

Select a host profile once per clone (stored in gitignored `.environment.local`), or override the game directory with `ALEXGORDON_ASSET_ROOT`:

```sh
python3 tools/dev.py select home   # or: work
python3 tools/dev.py status
python3 tools/dev.py build
python3 tools/dev.py test
python3 tools/dev.py run
```

### Building Directly with CMake

```sh
cmake -S port -B port/build -G Ninja -DCMAKE_BUILD_TYPE=Debug \
  -DALEXGORDON_TEST_ASSET_ROOT="/path/to/Alex Gordon"
cmake --build port/build
ctest --test-dir port/build --output-on-failure
./port/build/alexgordon_hero --asset-root "/path/to/Alex Gordon"
```

The asset root must contain the game's `data/` directory (opened read-only). Useful runtime flags for `alexgordon_hero`:

- `--asset-root <dir>` — Path to game root containing `data/` (overrides `ALEXGORDON_ASSET_ROOT`).
- `--save-dir <dir>` — Override directory for portable saves (`continue.ags`) and settings (`settings.agc`).
- `--unlock-all` — Unlock all 50 levels on the overworld for testing.
- `--smoke-test` / `--inspect` — Run automated rendering smoke check or headless inspection.

See [port/README.md](port/README.md) for detailed module documentation and inspection tools.

## Android Build

The Android wrapper builds an asset-free `arm64-v8a` debug APK (`org.alexgordon.study`) that imports a user-prepared ZIP of the game's `data/` folder via the system document picker.

```sh
bash tools/android_build.sh --offline
```

See [port/platform/android/README.md](port/platform/android/README.md) for toolchain pins, APK verification, and asset ZIP preparation (`tools/b7c_prepare_assets.py`).

## Legal & Preservation Notice

This repository contains only clean-room portable C++ code, analysis notes, and tooling. Original binaries (`AlexGordon.exe`, DLLs) and game assets (`data/`) are excluded via `.gitignore` and remain the property of their respective copyright holders.
