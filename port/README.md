# Linux asset viewer (B1)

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
pair. Mask selection is explicit in B1: resource-driven extension discovery
is deferred. JPEG, TGA and GIF are supported; GIF uses its first image.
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
and tests does not establish original runtime equivalence. No gameplay,
resource database parser or Android packaging is included.
