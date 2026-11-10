# Development environments

Tell Codex **“environment: home”** or **“environment: work”** at session start.
Select it once per clone; selection is ignored by Git and stays on that PC:

```sh
python3 tools/dev.py select home
python3 tools/dev.py status
python3 tools/dev.py build
python3 tools/dev.py test
python3 tools/dev.py smoke
python3 tools/dev.py run
```

Run from the repository root. Use `select work` on the Windows/WSL PC.
Any action also accepts an explicit profile, e.g. `status work`, without changing
the saved selection. The helper prints the selected environment and paths.

| Profile | Host | Default read-only asset root |
| --- | --- | --- |
| home | CachyOS native Linux | `/home/ruslan/Alex Gordon v1.0.3 RUS` |
| work | Ubuntu under WSL | `/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS` |

`ALEXGORDON_ASSET_ROOT` overrides either default. Build trees are separate:
`port/build-home` and `port/build-work`. Existing `port/build` is untouched.
Saves/settings retain the port's existing ignored `port/saves` policy.
The helper does not change shell startup files or install anything. Normal run
uses SDL's default display backend; only try `SDL_VIDEODRIVER=x11` if necessary
on WSL. Smoke requires a working visible display; inspection/tests need no GUI.

On a fresh clone, build outputs, saves, downloaded Android SDK/NDK/Gradle and
native dependency sources are absent because they are ignored. Prior work-PC
toolchain verification does not establish availability on this PC. Recheck
locally before Android work; do not infer installation authorization from a
historical host's setup.

Desktop prerequisites: C++17 compiler, CMake, Ninja, pkg-config, Python3,
SDL2, SDL2_image, SDL2_mixer, TinyXML2, EGL and GLES2 development files.
On CachyOS the missing packages observed on 2026-11-09 can be installed by the
user with:

```sh
sudo pacman -S --needed cmake ninja sdl2_image sdl2_mixer tinyxml2
```

Recheck `status` afterward. Package installation requires user approval.
