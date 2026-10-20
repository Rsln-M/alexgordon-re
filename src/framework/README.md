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
| `SexyAppFramework/SexyAppBase.h` | **member layout patched to the binary** (Phase 4e): `BYTE unk_0x564[4];` inserted before `mDemoLength`; the tail reordered to `mOldWndProc` (+0x630) + `DWORD unk_0x634`; `#include <stddef.h>` and a block of `typedef char ...` layout assertions appended after the class | the binary's `SexyAppBase` is the 1.33 header's layout **with four extra bytes at +0x564**, so every member from `mDemoLength` to `mResourceManager` is shifted by +4 (F-058, Phase 4e). The shift is proven by the constructor's constants (`mDemoNeedsCommand=true` @+0x578, `mDemoCmdOrder=-1` @+0x580, `mSyncRefreshRate=100` @+0x5AC, `mMinVidMemory3D=6` @+0x5C8, `mRecommendedVidMemory3D=14` @+0x5CC, `mScreenBounds=0,0,0,0` @+0x5D4). The member **names** are unchanged — only their offsets move — so the framework sources compile unchanged. |

Everything else is byte-identical to `b2daf5a`; verify with

```
git -C sexy show b2daf5a:source/SexyAppFramework/<file> | diff - src/framework/SexyAppFramework/<file>
```

(`SexyAppBase.h` is the only file that now differs beyond `Image.h`/`DDImage.h`.)

## Known deviations of the binary's framework from this tree

1. `Sexy::Image` +4 virtuals (above) — the only *structural* delta found.
2. `SexyAppBase::LoadResourceManifest` takes a **file name** in the binary
   (0x516bf0, `RET 0x1C` = a `std::string` by value, `this` in ESI) and
   immediately calls `mResourceManager->ParseResourcesFile(...)`
   (0x4f8710).  The 1.33 header declares a no-argument
   `LoadResourceManifest()`.  See NOTES F-030.
3. `SexyAppBase`'s member list: the binary has **four extra bytes** in the demo
   zone (+0x564), so everything from `mDemoLength` onwards is shifted by +4
   and the tail order differs (`mOldWndProc` at +0x630, an unknown 4-byte
   member at +0x634 — `mZylomGameId` is a candidate, but the `ZYLOM` build
   switch can no longer be concluded from the layout).  `sizeof(SexyAppBase)`
   is 0x638 in both.  See NOTES F-058 (Phase 4e) and
   `../../recon/sexyappbase_layout.md`.

## Toolchain note (Phase 4e)

The layout assertions in `SexyAppBase.h` encode the **VS2005/VS2008**
container layout (`std::string` 0x1C, `std::vector` 0x10, `std::map`/`list`/
`set` 0x0C — the compressed-pair layout with the `_SECURE_SCL` leading word).
`_ITERATOR_DEBUG_LEVEL` is a **VS2010+** switch; the release container layouts
of VS2005/VS2008 are the ones the binary uses.  The assertions are therefore
only expected to pass when the framework is compiled with **VS2005 or VS2008**;
a VS2010+ build with `_ITERATOR_DEBUG_LEVEL=0` uses different container sizes
and will fail the assertions (which is the intended failure mode).


## Not copied

`ImageLib/`, the DirectX SDK headers (`d3d.h`, `dguide.h`), the Windows SDK and
`jinclude` are still external build dependencies: the framework headers
`#include "../ImageLib/ImageLib.h"` and `<d3d.h>`.  Phase 10 (Windows build)
must supply them; Phase 4c did not compile anything.