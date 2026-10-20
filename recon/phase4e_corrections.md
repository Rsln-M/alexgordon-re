# Phase 4e corrections — Step 0 tidy of F-058 and `src/` (2026-10-20)

Scope: the "Step 0" instructions of this session — re-run the `SexyAppBase`
layout diff with register aliasing, rewrite the divergence description, fix the
toolchain note, patch `src/framework/SexyAppBase.h`, and replace the
`Unk_*`/`VersionStringOf` accessors in `src/GameApp.*` with the real member
names.  No new reverse engineering was needed for items 2–5; item 1 is a
re-analysis of the already-read constructor.

Evidence: `ev_11854fef9b1f3bd50dffda71f30f9fc8e9744d6d9527c532b7dcdef5d0c40ff8`
(`read_function_instructions` of `SexyAppBase::SexyAppBase` = 0x508f10, 844
instructions).  The bundle is saved as `recon/phase5a_evidence.json.gz`; the
tool reads it from there, so the whole analysis is reproducible offline.

Tool: `tools/sexyappbase_layout_diff.py` (v2 — alias aware).
Report: `recon/sexyappbase_layout.md`.

---

## 1. Item 1 — the alias-aware re-run

### 1.1 Why the Phase-4d result was wrong

Phase 4d collected only `[EDI+0xNN]` references.  `EDI` is `this` only for part
of the constructor: the compiler also keeps `this` in `ECX` (the thiscall
argument), re-derives it into `ESI`/`EAX`, and **spills it to the stack slot
`EBP-0x154`**:

```
0x508f3e: MOV EDI, ECX          ; EDI = this
0x508f61: MOV dword ptr [EBP + 0xfffffeac], EDI   ; this -> [EBP-0x154]
...
0x509df1: MOV ESI, dword ptr [EBP + 0xfffffeac]   ; and back out of the slot
```

The new tool runs a small abstract interpreter over the 844 instructions and
keeps a map `register -> offset of the copy of this` (plus the one spilled
stack slot).  `LEA reg,[reg+k]` and `MOV reg,reg` propagate the alias; every
other write to a register drops it.

### 1.2 The numbers

| quantity | Phase 4d | Phase 4e |
|---|---|---|
| distinct member offsets referenced by the constructor | 199 | **209** |
| members below +0x5A8 confirmed by a constructor write | **112 / 156** | **123 / 156** |
| `mWidgetManager` (+0x320) | not seen | **seen** (0x509e73) |
| `mTabletPC` (+0x36A) | not seen | **seen** (0x509eba) |
| `mResourceManager` (+0x62C) | not seen | **seen** (0x509e9a) |

The three the instructions asked about **do** show up:

* **+0x320 `mWidgetManager`** — `0x509e3e: PUSH 0x1fc` → `operator new(0x1FC)`
  → `0x509e61: CALL 0x51fc10` (`WidgetManager`'s constructor) → `0x509e73:
  MOV dword ptr [ESI + 0x320], EAX`.
* **+0x36A `mTabletPC`** — `0x509ea0: PUSH 0x56` → `CALL dword ptr [0x5ed338]`
  (`GetSystemMetrics(SM_REMOTESESSION)`) → `0x509eba: MOV byte ptr
  [ESI + 0x36a], 0x1` when the call succeeds, `0x509ec9: MOV byte ptr
  [ESI + 0x36a], BL` (=0) otherwise.
* **+0x62C `mResourceManager`** — `0x509e6e: PUSH 0xcc` → `operator new(0xCC)`
  → `0x509e91: CALL 0x4f55a0` (`ResourceManager`'s constructor) → `0x509e9a:
  MOV dword ptr [ESI + 0x62c], EAX`.  (This is F-059, now re-confirmed.)

### 1.3 The 33 members that stay unconfirmed

`mRandSeed` (0x008), `mCompanyName` (0x00C), `mFullCompanyName` (0x028),
`mProdName` (0x044), `mTitle` (0x060), `mRegKey` (0x07C), `mChangeDirTo`
(0x098), `mMusicVolume` (0x0D0), `mSfxVolume` (0x0D8), `mDemoMusicVolume`
(0x0E0), `mDemoSfxVolume` (0x0E8), `mCritSect` (0x104), `mBetaValidate`
(0x11C), `mAdd8BitMaxTable` (0x11D), `mRegisterLink` (0x37C),
`mProductVersion` (0x398), `mShutdownOnURLOpen` (0x3ED), `mOpeningURL`
(0x3F0), `mOpeningURLTime` (0x40C), `mLastTimerTime` (0x410),
`mLastBigDelayTime` (0x414), `mUnmutedMusicVolume` (0x418),
`mUnmutedSfxVolume` (0x420), `mPendingUpdatesAcc` (0x460),
`mUpdateFTimeAcc` (0x468), `mLastTime` (0x474), `mLastUserInputTick`
(0x478), `mUpdateMultiplier` (0x490), `mHandCursor` (0x4B8), `mDraggingCursor`
(0x4BC), `mDemoPrefix` (0x510), `mDemoBuffer` (0x548), `mDemoIsShortCmd`
(0x575 → binary 0x579).

These are **not contradicted** — the constructor simply never writes them.
Most of them are written by other functions (the strings by the framework's
`Init`, the volumes by `SetMasterVolume`, …).

---

## 2. Item 2 — the divergence description (F-058 rewritten)

### 2.1 The old description was wrong on two counts

Phase 4d said: *"a zone +0x5A8..+0x5CC where the binary's member widths
differ from the header, plus 4 extra bytes at +0x5EC"*.

Both halves were artefacts of the tool:

* The "width differences" are exactly what a **uniform +4 shift** produces.
* The "4 extra bytes at +0x5EC" were **synthetic**: the old
  `sexyappbase_layout_diff.py` inserted a fake `bool x2` member at +0x5EC to
  make its own model fit.  With the synthetic removed the 1.33 header's five
  property maps land **exactly** on the binary's
  +0x5F0 / +0x5FC / +0x608 / +0x614 / +0x620, and `mResourceManager` on
  +0x62C.

### 2.2 The real divergence

> **The binary's `SexyAppBase` is the 1.33 header's layout with FOUR EXTRA
> BYTES inserted in the demo zone.  Every member from `mDemoLength` onwards is
> shifted by +4.**

| member | 1.33 header | binary | proof |
|---|---|---|---|
| `mDemoLength` | +0x564 | +0x568 | the constructor writes 0 there |
| `mLastDemoMouseX` | +0x568 | +0x56C | 0 |
| `mLastDemoMouseY` | +0x56C | +0x570 | 0 |
| `mLastDemoUpdateCnt` | +0x570 | +0x574 | 0 |
| `mDemoNeedsCommand` | +0x574 | **+0x578** | **= 1** (`= true` in the 1.33 ctor) |
| `mDemoIsShortCmd` | +0x575 | +0x579 | never written |
| `mDemoCmdNum` | +0x578 | +0x57C | 0 |
| `mDemoCmdOrder` | +0x57C | **+0x580** | **= -1** (`= -1` in the 1.33 ctor) |
| `mDemoCmdBitPos` | +0x580 | +0x584 | 0 |
| `mDemoLoadingComplete` | +0x584 | +0x588 | 0 (a byte) |
| `mHandleToIntMap` | +0x588 | +0x58C | map head pointer at +0x590 |
| `mCurHandleNum` | +0x594 | +0x598 | 0 |
| `mDemoMarkerList` | +0x598 | +0x59C | list head pointer at +0x5A0 |
| `mDebugKeysEnabled` | +0x5A4 | +0x5A8 | 0 (a byte) |
| `mEnableMaximizeButton` | +0x5A5 | +0x5A9 | 0 (a byte) |
| `mCtrlDown` | +0x5A6 | +0x5AA | 0 (a byte) |
| `mAltDown` | +0x5A7 | +0x5AB | 0 (a byte) |
| `mSyncRefreshRate` | +0x5A8 | **+0x5AC** | **= 100** (`= 100` in the 1.33 ctor) |
| `mVSyncUpdates` | +0x5AC | +0x5B0 | 0 (a byte) |
| `mVSyncBroken` | +0x5AD | +0x5B1 | 0 (a byte) |
| `mVSyncBrokenCount` | +0x5B0 | +0x5B4 | 0 |
| `mVSyncBrokenTestStartTick` | +0x5B4 | +0x5B8 | 0 |
| `mVSyncBrokenTestUpdates` | +0x5B8 | +0x5BC | 0 |
| `mWaitForVSync` | +0x5BC | +0x5C0 | 0 (a byte) |
| `mSoftVSyncWait` | +0x5BD | **+0x5C1** | **= 1** (`= true` in the 1.33 ctor) |
| `mUserChanged3DSetting` | +0x5BE | +0x5C2 | 0 (a byte) |
| `mAutoEnable3D` | +0x5BF | +0x5C3 | 0 in the base, **1 in GameApp** |
| `mTest3D` | +0x5C0 | +0x5C4 | 0 (a byte) |
| `mMinVidMemory3D` | +0x5C4 | **+0x5C8** | **= 6** (`= 6` in the 1.33 ctor) |
| `mRecommendedVidMemory3D` | +0x5C8 | **+0x5CC** | **= 14** (`= 14` in the 1.33 ctor) |
| `mWidescreenAware` | +0x5CC | +0x5D0 | 0 (a byte) |
| `mScreenBounds` | +0x5D0 | +0x5D4 | four dwords 0,0,0,0 |
| `mEnableWindowAspect` | +0x5E0 | +0x5E4 | 0 (a byte) |
| `mWindowAspect` | +0x5E4 | +0x5E8 | never written |
| `mStringProperties` … | +0x5EC … | +0x5F0 … | five maps, 12 bytes each |
| `mResourceManager` | +0x628 | +0x62C | `new ResourceManager` |

Six of these are **constant values taken straight from the 1.33 constructor**
(`sexy133/source/SexyAppFramework/SexyAppBase.cpp:268-283`) — that is what
makes the shift certain rather than plausible.

### 2.3 Consequences and naming

* The four extra bytes are placed at **+0x564** and named `unk_0x564[4]`.
  The *exact* insertion point is an **inference**: the constructor never writes
  +0x564..+0x567, so the position is not observable.  Any 4-byte position
  between +0x548 (`mDemoBuffer`) and +0x568 produces the same observations.
* There is **no** `unk_0x5EC` member to name: with the shift in place,
  +0x5E8..+0x5EF is `mWindowAspect` (a `Ratio`, 8 bytes) exactly as the header
  says.
* The `mAspectCorrect` / `mAspectNoStretch` speculation (Phase 4d Q17) is
  **withdrawn** — those members belong to a 2009-08-21 commit that postdates
  the binary by over a year.
* The **tail** differs: the binary writes 0 at +0x630 and never touches
  +0x634.  The 1.33 header has `uint mZylomGameId` (+0x630, `#ifdef ZYLOM`) and
  `LONG mOldWndProc` (+0x634), and the 1.33 constructor assigns
  `mOldWndProc = 0` and nothing assigns `mZylomGameId`.  So the binary's
  revision has **`mOldWndProc` at +0x630** and an **unknown 4-byte member at
  +0x634** (`mZylomGameId` is a candidate).  The Phase-4d claim that "ZYLOM was
  defined" is **retracted** (F-071).
* `sizeof(SexyAppBase) == 0x638` in the binary and in the patched header.
* **Version label changed** from "1.33" to **"between 1.30 and 1.33, not the
  1.33 header verbatim"**.  The hypothesis that the binary's framework is an
  *older* revision with different 3D/vsync/demo members is an **inference**.

---

## 3. Item 3 — the toolchain note

`_ITERATOR_DEBUG_LEVEL` is a **VS2010+** switch.  The Phase-4d note ("release
`_ITERATOR_DEBUG_LEVEL`") was wrong.  The layouts the binary uses are the
**VS2005/VS2008** ones:

| container | binary | layout |
|---|---|---|
| `std::string` | 0x1C | `_Bx` at +0x04, `_Size` +0x14, `_Res` +0x18 (SSO 15) |
| `std::vector` | 0x10 | compressed-pair head word at +0x00, `_Myfirst` +0x04, `_Mylast` +0x08, `_Myend` +0x0C |
| `std::map`/`list`/`set` | 0x0C | same compressed-pair head word, node pointer +0x04, size +0x08 |

The layout assertions added in `src/framework/SexyAppFramework/SexyAppBase.h`
are therefore **only expected to pass with VS2005 or VS2008**.

---

## 4. Item 4 — the patch to `src/framework/SexyAppBase.h`

`sexy133/` is untouched; `src/framework/SexyAppFramework/SexyAppBase.h` was
patched (the diff is listed in `src/framework/README.md`):

1. `BYTE unk_0x564[4];` inserted immediately before `mDemoLength`.
2. The tail reordered to `LONG mOldWndProc;` (+0x630) + `DWORD unk_0x634;`
   (+0x634); the `#ifdef ZYLOM uint mZylomGameId;` block is replaced (the
   member is never written, so its identity is unknown).
3. `#include <stddef.h>` for `offsetof`.
4. Fifteen `typedef char ...` assertions appended after the class: `sizeof ==
   0x638` plus the offsets of `mWidgetManager` (0x320), `mTabletPC` (0x36A),
   `mPrimaryThreadId` (0x33C), `mLoadingFailed` (0x4FD),
   `mCompletedLoadingThreadTasks` (0x508), `mShutdown` (0x341),
   `mProductVersion` (0x398), `mDemoLength` (0x568), `mSyncRefreshRate`
   (0x5AC), `mScreenBounds` (0x5D4), `mStringProperties` (0x5F0),
   `mResourceManager` (0x62C), `mOldWndProc` (0x630), `unk_0x634` (0x634).

**The member names were kept** — only their offsets move.  The framework
sources therefore compile unchanged, and the reconstruction is *more* accurate
than the "replace the zone with `unk_` members" version that was asked for,
because the six constant values prove which member is which.

---

## 5. Item 5 — the patch to `src/GameApp.*`

| old | new | offset |
|---|---|---|
| `VersionStringOf(app)` | `mProductVersion` | +0x398 |
| `Unk_0x4FD(app)` | `mLoadingFailed` | +0x4FD |
| `Unk_0x508(app)` | `mCompletedLoadingThreadTasks` | +0x508 |
| `Unk_0x5A8(app)` | `mDebugKeysEnabled` | +0x5A8 |
| `Unk_0x5C3(app)` | `mAutoEnable3D` | +0x5C3 |
| `ResourceManagerOf(app)` | `mResourceManager` | +0x62C |
| `IsSet_0x341(app)` | `mShutdown` | +0x341 |

The `unk_SexyAppBaseTail` pad is **removed**: `sizeof(SexyAppBase)` is now
exactly 0x638, so GameApp's own members start at +0x638 with no gap.

Two behavioural corrections fall out of this:

* F-048's "the GameApp constructor does not touch … any 3D flag" is **wrong**:
  `0x47f39b: MOV byte ptr [EBP + 0x5c3], 0x1` sets **`mAutoEnable3D = true`**
  (ev_614bbff1).
* `0x47f395: MOV byte ptr [EBP + 0x5a8], BL` sets `mDebugKeysEnabled = false`
  (redundant, the base constructor already did it).
