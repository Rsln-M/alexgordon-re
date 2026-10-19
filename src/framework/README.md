# src/framework -- the framework as shipped with AlexGordon.exe

These directories are a **verbatim copy** of the 1.33-generation baseline used
throughout this project:

| directory | source | revision |
|---|---|---|
| `SexyAppFramework/` | `./sexy133/source/SexyAppFramework` | `b2daf5a` (1.33) |
| `PakLib/` | `./sexy133/source/PakLib` | `b2daf5a` (1.33) |

`./sexy133` is never modified. To re-create this directory:

```
mkdir -p src/framework
cp -r sexy133/source/SexyAppFramework src/framework/
cp -r sexy133/source/PakLib src/framework/
```

Why this baseline: Phase 2 established that the binary's framework is the
pre-1.34 generation on 8 binary-verified discriminators (NOTES.md §3.1, D1-D8).

## The only edits made after copying

| file | edit | why |
|---|---|---|
| `SexyAppFramework/Image.h` | added four virtuals (`ForkBlt17..ForkBlt20`) after `StretchBltMirror` | the binary's `Sexy::Image` vtable (0x60592c) has 21 slots, this header declares 17. Slots 17..20 are a game-side fork addition (F-016/F-017). Names and parameter types are unknown, so the four are placeholders with default arguments that only fix the argument count. |
| `SexyAppFramework/DDImage.h` | comment only | records that DDImage is the only class that overrides the four (0x4d2130/0x4d21a0/0x4d2220/0x4d2270) and that they are deliberately left unimplemented here. |

Everything else is byte-identical to `b2daf5a`; verify with

```
git -C sexy show b2daf5a:source/SexyAppFramework/<file> | diff - src/framework/SexyAppFramework/<file>
```

## Known deviations of the binary's framework from this tree

1. `Sexy::Image` +4 virtuals (above) — the only *structural* delta found.
2. `SexyAppBase::LoadResourceManifest` takes a **file name** in the binary
   (0x516bf0, `RET 0x1C` = a `std::string` by value, `this` in ESI) and
   immediately calls `mResourceManager->ParseResourcesFile(...)`
   (0x4f8710).  The 1.33 header declares a no-argument
   `LoadResourceManifest()`.  See NOTES F-030.
3. `sizeof(SexyAppBase)` in the binary is ~0x630-0x638 (see NOTES F-058 for how
   that bound was obtained); a header walk of this tree
   (`../../tools/sexyappbase_offsets.py`) reproduces the binary exactly up to
   `mWidgetManager` (+0x320) but drifts by up to 0x30 in the tail, so the two
   builds' member lists differ somewhere after +0x320.  `mResourceManager` is
   at +0x62c in the binary.

## Not copied

`ImageLib/`, the DirectX SDK headers (`d3d.h`, `dguide.h`), the Windows SDK and
`jinclude` are still external build dependencies: the framework headers
`#include "../ImageLib/ImageLib.h"` and `<d3d.h>`.  Phase 10 (Windows build)
must supply them; Phase 4c did not compile anything.