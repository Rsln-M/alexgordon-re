# Phase 4d — verification round on `src/` (no new reverse engineering except where noted)

Session date: 2026-10-20. Target: `~/re/alexgordon/AlexGordon.exe`
(SHA-256 `425f60b1…d767b`). Provider: REA / **Ghidra**.

**No compiler exists on this machine** (`g++`, `gcc`, `clang++`, `cl`, `tcc`,
`cc`, `i686-w64-mingw32-g++` all absent). **Nothing in `src/` was compiled.**
The layout assertions added in Phase 4c are therefore still unevaluated by a
compiler.

---

## 1. The ten items

### 1.1 The `unk_0x628B04` branch sense (F-050 was wrong, the code was half wrong)

`GameApp::Init` 0x47F7D0, the block 0x47FAA9–0x47FAE6 (ev_0e30f9db, re-read
byte-for-byte — the same evidence ID as Phase 4):

```
0x47faaf: CMP dword ptr [0x00628b04], EBX      ; EBX == 0
0x47facf: JNZ 0x0047fadf
0x47fad1: MOV dword ptr [EAX + 0x90], 0x1       ; the byte is ZERO
0x47fadb: PUSH 0x1
0x47fadd: JMP 0x0047fae6
0x47fadf: MOV dword ptr [EAX + 0x90], EBX       ; the byte is NONZERO
0x47fae5: PUSH EBX                             ; pushes 0
0x47fae6: CALL 0x0047ff60
```

`CMP`/`JNZ` are adjacent to the stores, and no instruction between them
modifies the flags (all four are `MOV`s). Therefore:

| byte 0x628B04 | CFade+0x90 | argument to 0x47FF60 |
|---|---|---|
| **zero** | 1 | 1 (`PUSH 0x1`) |
| **non-zero** | 0 | 0 (`PUSH EBX`) |

* **F-050 was wrong**: it said "(byte@0x628b04?1:0)", i.e. non-zero → 1.
* **The Phase 4c code was half wrong**: the `+0x90` values were right, the
  `FadeTo` argument was inverted.

Fixed in `src/GameApp.cpp`; F-050 corrected in NOTES.md.

### 1.2 `0x480AF0` is an APPEND, not an assign

`0x480AF0` (ev_53e613da):

```
0x480b40: MOV EAX, dword ptr [ESI + 0x14]   ; _Size
0x480b5c: MOV EDI, dword ptr [ESI + 0x14]   ; _Size
0x480b5f: ADD EDI, EBP                      ; new size = _Size + len
0x480b6b: MOV EAX, dword ptr [ESI + 0x18]   ; _Res
0x480b79: CALL 0x00403c60                   ; copy at the END of the string
```

The new length is `_Size + len`, and the copy target is the end of the string;
there is also an aliasing check at 0x480B0D (`CMP ECX, EAX` against the
string's own buffer) with a self-overlap path at 0x480B2E. That is MSVC's
`basic_string::append(const char*, size_type)`.

Phase 4c's `ConcatWithSuffix` used `assign()` and would have produced
`"<version>"` instead of `"<prodName> - <version>"`. Fixed to `append()`.

(`0x480A00`, the other helper, is likewise an append: it computes
`min(n, src._Size - pos)` and copies at `dest._Size` — ev_ca6bfa3f. The
Phase 4c `AppendString` already used `append()`.)

### 1.3 The +0x341 test RETURNS, it does not break

`0x47FB00` (ev_94c2c943):

```
0x47fc61: CMP byte ptr [EDI + 0x341], BL
0x47fc7d: JNZ 0x0047fdf1
...
0x47fdf1: MOV ECX, dword ptr [ESP + 0x50]    ; the SEH scope-table restore
0x47fdf5: MOV dword ptr FS:[0x0], ECX
0x47fdfb: POP ECX / POP EDI / POP ESI / POP EBX
0x47fe00: ADD ESP, 0x4c
0x47fe03: RET
```

0x47FDF1 is the function's **epilogue**, so a set byte at +0x341 makes
`LoadingThreadProc` return immediately — it does not break out of the loop and
continue into the post-load code. Fixed (`break` → `return`).

### 1.4 Vector element types are pointers everywhere

`0x48E0F0` counts the elements with `SAR EDX,2` (ev_54542bef) — the list holds
*pointers*. The Phase 4c templates were parameterised on the *object* type
(`std::vector<T>`); they are now parameterised on the pointer type:

```cpp
template <class T> bool  LoadModuleByName(const std::string&, std::vector<T*>*);
template <class T> void  PushChild(std::vector<T*>* theList, T* theObject);
size_t                  BuildChild(std::vector<sObject*>*, sObject*, ...);
```

with the two instantiations the binary has (`sMain` for GameApp's
`mMainModules`, `sObject` for the CBaseMenu/CBaseDialog lists).

### 1.5 The factory no longer calls hard-coded constructor addresses

Phase 4c's `CreateModuleObject` called `operator new(size)` plus a constructor
*address* cast to a function pointer, which would have produced a working but
wrong build. It now allocates real stub classes:

* one stub per module class, each with the size the factory uses
  (`AlexGordon_Stub(name, size)` in `ResourceLoader.h`, with a compile-time
  `sizeof` assertion per class);
* the stub constructors are empty.

**Known differences from the original** (all Phase 5 work, listed in
`ResourceLoader.h`): the stubs use sObject's 17-slot vtable instead of the
class's own table, the constructor bodies are not reproduced, and the real base
classes are unknown so every stub derives from `sObject`. The original
constructor addresses are kept in a comment next to the factory for Phase 5.

### 1.6 The doubled bar block is two executed blocks, not a loop

`0x47FB2D–0x47FB5B` and `0x47FB5D–0x47FB89` are two identical blocks; the
first is guarded by `0x47FB35 CMP EAX,EBX` / `0x47FB37 JZ 0x47FB5D`, i.e. it is
skipped only when the bar pointer is NULL — and the second block then repeats
the same test and the same two calls. **Both are on the executed path**: when
the bar exists the pair of calls happens twice. The `for (pass < 2)` loop was
replaced by the two explicit blocks.

### 1.7 `Sexy::CFade`'s base chain, from the RTTI

| structure | address | content |
|---|---|---|
| COL | 0x6172EC | pTypeDescriptor 0x629B88 (`.?AVCFade@Sexy@@`), pCHD 0x617300 |
| CHD | 0x617300 | numBaseClasses 3, pBaseClassArray 0x617310 |
| BCD[0] | 0x617320 | pTD 0x629B88 (CFade), numContainedBases 2, mdisp 0 |
| BCD[1] | 0x615F84 | pTD 0x629510 (**Sexy::Widget**), numContainedBases 1, mdisp 0 |
| BCD[2] | 0x615FBC | pTD 0x6294B0 (**Sexy::WidgetContainer**), numContainedBases 0, mdisp 0 |

⇒ **`Sexy::CFade : public Sexy::Widget`**, and `Sexy::Widget : public
Sexy::WidgetContainer`. The `AddWidget` call in `GameApp::Init` therefore casts
to `Sexy::Widget*`, the *direct* base (WidgetManager vtable slot 3 =
`WidgetContainer::AddWidget(Widget*)`, sexy133 WidgetContainer.h:52).

Evidence: ev_e5798358, ev_a2ae30a2, ev_b8d4e357, ev_b3ac7376, ev_2f28e283.

### 1.8 The 0x800-byte scratch buffer is never overflowed

Measured over the whole shipped `data\resources.dtm`
(`/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS/data/resources.dtm`):

| block | objects × properties | longest key | longest value | longest key+value |
|---|---|---|---|---|
| A (module tree) | 29 records / 293 nodes / 5 426 properties | 18 (`_intHideNoiseDelay`) | 20 (`txtClearScoreWarning`) | **38** |
| B (image defs) | 170 × 5 = 850 | 7 (`preload`) | 40 (`data\images\interface\button\btnDown.jpg`) | 47 |
| C (UI strings) | 290 × 2 = 580 | 4 (`text`) | 176 (a Russian sentence) | 180 |

`LoadProperties` (0x48D3E0) copies each key/value into a `memset`-to-zero
0x800-byte buffer and assigns it with `strlen`. The largest pair it can meet
is 38 bytes (block A) — **1.9 % of the buffer**. The buffer cannot overflow
on this data. (The blocks B/C readers, which are still not decompiled, use the
same buffer size; the largest pair there is 180 bytes — also far below 0x800.)

### 1.9 F-048 now records the title and the registry key

Phase 4's F-048 said the constructor "does not touch … the title (+0x60), the
registry key (+0x7C)". That was wrong: the constructor writes both. F-048 is
rewritten (see NOTES.md).

### 1.10 F-058 — the `SexyAppBase` member layout, in full

See NOTES.md F-058 and `recon/sexyappbase_layout.md` (the full 182-row table
generated by `tools/sexyappbase_layout_diff.py`).

**Method.** `tools/sexyappbase_offsets.py` walks the member list of
`sexy133/source/SexyAppFramework/SexyAppBase.h` (b2daf5a) and lays it out with
MSVC 2005 x86 rules. The binary's side is the set of `[EDI+0xNN]` offsets the
constructor touches (EDI is `this` — it stores the vtables 0x609294 /
0x60941C through EDI), extracted from `SexyAppBase::SexyAppBase` (0x508F10,
ev_11854fef, 844 instructions, 199 distinct offsets, saved in
`recon/sexyappbase_ctor_offsets.txt`).

**What has to be right to make the model work** (all measured, not assumed):

| type | size in this build | how it was measured |
|---|---|---|
| `std::string` | 0x1C | the empty-string pattern every constructor writes |
| `std::vector<T>` | 0x10 | `_Myfirst` at +4, `_Mylast` at +8, `_Myend` at +0xC (0x48E0F0) |
| `std::map` / `std::list` / `std::set` | **0x0C** | the sentinel-node pointer at +4 and the null pointer at +8 (0x508FC0–0x508FF9) |
| `Rect` | 0x10 | 4 ints |
| `Ratio` | 0x08 | 2 ints |
| `Buffer` | 0x1C | `ByteVector` (0x10) + 3 ints |

**Result.** The 1.33 header's member list, order and count reproduce the
binary **member for member from +0x08 to +0x5A8** — 155 members at exactly
the predicted offsets — and every value the constructor writes agrees with the
header's semantics:

| member | predicted | in the binary | value |
|---|---|---|---|
| `mRandSeed` | +0x08 | ✓ | — |
| `mCompanyName` / `mFullCompanyName` / `mProdName` / `mTitle` / `mRegKey` / `mChangeDirTo` | +0x0C / +0x28 / +0x44 / +0x60 / +0x7C / +0x98 | ✓ (empty-string pattern) | — |
| `mWidth` / `mHeight` / `mFullscreenBits` | +0xC0 / +0xC4 / +0xC8 | ✓ | 640 / 480 / 32 |
| `mNoSoundNeeded` / `mWantFMod` | +0xF0 / +0xF1 | ✓ | — |
| `mWidgetManager` | +0x320 | ✓ | `new`ed by the ctor |
| `mIsWindowed` / `mIsPhysWindowed` | +0x343 / +0x344 | ✓ | 1 / 1 |
| `mIsScreenSaver` / `mAllowMonitorPowersave` | +0x358 / +0x359 | ✓ | 0 / 1 |
| `mNoDefer` / `mFullScreenPageFlip` / `mTabletPC` | +0x368 / +0x369 / +0x36A | ✓ | 0 / 1 / 1 |
| `mAlphaDisabled` / `mReadFromRegistry` | +0x370 / +0x378 | ✓ | 0 / 0 |
| `mRegisterLink` / `mProductVersion` | +0x37C / +0x398 | ✓ | strings |
| `mCursorImages[13]` | +0x3B4 | ✓ (13 dwords) | — |
| `mLoadingFailed` | +0x4FD | ✓ | — |
| `mNumLoadingThreadTasks` / `mCompletedLoadingThreadTasks` | +0x504 / +0x508 | ✓ | — |
| `mDemoPrefix` / `mDemoFileName` / `mDemoBuffer` | +0x510 / +0x52C / +0x548 | ✓ | strings |
| `mRecommendedVidMemory3D` | +0x5AC | ✓ | 100 |
| `mResourceManager` | +0x62C | ✓ | `new`ed by the ctor (0x509E9A) |
| `mZylomGameId` | +0x630 | ✓ | — |
| `mOldWndProc` | +0x634 | ✓ (not written) | — |

**First divergence: +0x5A8.** The binary has **four byte-sized members** there
(0x5A8, 0x5A9, 0x5AA, 0x5AB — four separate `MOV byte` stores) where the
header has three (`mAutoEnable3D`, `mTest3D`, `mMinVidMemory3D` = DWORD).
The total size coincides, so every offset after it stays in step. A second
difference follows at +0x5B4: the binary writes three dwords (0x5B4, 0x5B8,
0x5BC) and then five individual bytes (0x5C0–0x5C4), where the header has a
16-byte `Rect` followed by two members — so the rectangle-like member in the
binary is 12 bytes, not 16.

**And one difference of a different kind**: the binary has **four bytes
between `mWindowAspect` (+0x5E4) and the first property map (+0x5F0)** that
the header does not have. The shape (two bools + two padding bytes) is
exactly what the personal fork added in 2009-08-21 (`mAspectCorrect`,
`mAspectNoStretch`, commit 58aa461) — but the binary was linked in **June
2008**, ten months before that commit, so it is *not* that commit: it is an
earlier PopCap revision that had the same shape, or an unrelated pair of
members. The name of the member(s) is **unknown**.

**Net effect.** With that 4-byte difference accounted for, the model predicts
`sizeof(SexyAppBase) == 0x638` — and 0x638 is exactly the offset of
`GameApp`'s first own member (`mCFade`), which the binary confirms
independently (`operator new(0x98)` for the CFade, stored at this+0x638).
The Phase 4c reconstruction's `unk_SexyAppBaseTail[0x638 - sizeof(SexyAppBase)]`
is therefore a **zero-length** pad: the base subobject ends exactly where
GameApp's own members begin.

**Is it a code change or a build-macro difference?** Neither, in the sense
that the *game* did not change the framework: the binary's framework is an
**earlier PopCap revision** than the b2daf5a snapshot (August 2009), and the
binary itself was built in June 2008. The member list, order, count, types
and every constructor value agree with the header; only the tail differs
slightly.

**What compiler flags would reproduce it?** The flags that the data already
pins are: 32-bit x86, `/Zp8` (default packing — 155 exact offsets), MSVC 2005
with the **release** `_ITERATOR_DEBUG_LEVEL` (the standard containers are 12
bytes, i.e. *not* the checked-iterator layout), the VC8 Dinkumware STL
(`std::string` 0x1C with the 4-byte leading word, `std::vector` 0x10) and the
static CRT. The one build switch that is *demonstrably* different is
**`ZYLOM`**: `mZylomGameId` sits inside `#ifdef ZYLOM` (SexyAppBase.h:323) and
the binary *has* that member at +0x630, so `ZYLOM` was defined in the build
(or the member had been moved out of the `#ifdef`). No flag reproduces the
four extra bytes at +0x5EC — those are members, not ABI.

---

## 2. Files touched in this session

| file | change |
|---|---|
| `src/GameApp.cpp` | items 1.1 (branch sense), 1.2 (append), 1.3 (return), 1.6 (two explicit blocks), 1.7 (cast comment) |
| `src/ResourceLoader.h` | 1.4 (pointer element types), 1.5 (stub classes + size assertions) |
| `src/ResourceLoader.cpp` | 1.4, 1.5 (factory rebuilt) |
| `src/stubs.h` | 1.5 (toolkit forward declarations removed), 1.7 (CFade RTTI chain) |
| `tools/sexyappbase_offsets.py` | container/array/struct sizes corrected |
| `tools/sexyappbase_layout_diff.py` | **new**: the member-by-member comparison |
| `recon/sexyappbase_ctor_offsets.txt` | **new**: the 199 offsets the ctor touches |
| `recon/sexyappbase_layout.md` | **new**: the generated 182-row table |
| `recon/phase4d_corrections.md` | this file |

## 3. Still open

* No compiler: nothing has been compiled, ever (Phase 4c, Phase 4d).
* `0x47F530` (`~GameApp`'s body), blocks B and C of the `.dtm`, `ResourceManager`
  slot 15's name, the names of the four bytes at +0x5EC and of the tail
  members, and the seven unknown `sObject` slots all remain open.
* Phase 5 (the sXxx toolkit) has not been started.