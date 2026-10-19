# Phase 4 evidence — WinMain / GameApp / sMain / Resources.dtm loader

> Raw machine-readable bundle for this session: `phase4_evidence.json.gz`
> (585 records, gzip; `gunzip -c phase4_evidence.json.gz | jq .` to read).

Provider: Ghidra 12.1.4 via REA, target `AlexGordon.exe`
(SHA-256 `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b`).
Every address below is a VA in the image (base `0x400000`). Evidence IDs are from
this session (2026-10-19); old IDs from Phase 2/3 that could not be reproduced are
flagged where relevant.

---

## 1. Process startup (CRT skipped per scope)

| Step | Address | Note |
|---|---|---|
| entry point | `0x5c4f92` | `__security_init_cookie(); __tmainCRTStartup();` — ev `ev_9f6c7573` |
| `__tmainCRTStartup` | `0x5c4db2` | last call before `_exit`: `FUN_00481460(0x400000, 0, lpCmdLine, wShowWindow)` — ev `ev_08a2eed1` context `ev_5f...` (same batch) |
| **WinMain** | **`0x481460`** (body `0x481460`–`0x4814cc`, 109 B) | ev `ev_a8b35728` (pseudocode), `ev_1f8af6aa` (instructions) |

WinMain disassembly facts (`ev_1f8af6aa`):

```
0x481460: MOV  EAX, [ESP+4]           ; hInstance (arg 1)
0x48146c: MOV  [0x62e8ec], EAX        ; gHInstance (game copy)
0x481471: MOV  [0x62b984], EAX        ; framework hInstance
0x481465: PUSH 0x7f00                 ; IDC_ARROW
0x48146a: PUSH 0x0                    ; NULL
0x481476: CALL [0x5ed350]             ; LoadCursorA
0x481481: MOV  [0x62b980], EAX        ; gCursor
0x48147c: PUSH 0x698                  ; sizeof(GameApp)
0x481486: CALL 0x5c324a               ; operator new(unsigned int)
0x481493: CALL 0x47f2f0               ; GameApp::GameApp()
0x4814a8: MOV  [0x62f234], ESI        ; gGameApp
0x4814ae: CALL [EAX+0xC4]             ; vtable slot 49  -> GameApp::Init
0x4814ba: CALL [EAX+0xC0]             ; vtable slot 48  -> SexyAppBase::Start
0x4814c5: CALL [EAX+0x44] with PUSH 1  ; vtable slot 17 with arg 1
0x4814ca: RET  0x10                   ; 4 arguments
```

* `sizeof(GameApp) == 0x698` — confirmed twice (the `operator new` immediate here and
  the highest member written in the constructor, see §2).
* Slot 17 is called with the integer 1 and takes **no** stack arguments
  (`0x4814c1: PUSH 0x1` is the only argument). Confidence: medium that this is a
  framework/game hook that only takes a bool-like flag; **unknown** what it is
  (it is *not* `LoadingThreadCompleted`, which is slot 16).

## 2. `Sexy::GameApp`

Vtables (primary, 97 slots each, plus a 2-slot `DialogListener` sub-vtable at +4):

| | address | evidence |
|---|---|---|
| `GameApp` primary | `0x600144` | `ev_589aad04` |
| `GameApp` DialogListener sub-vtable | `0x6002cc` | `ev_d5c7e211` |
| `SexyAppBase` primary | `0x609294` | `ev_74631cb8` |

### 2.1 Slot map and the six overrides

Slot names are derived from `sexy133/source/SexyAppFramework/SexyAppBase.h`
(declaration order; MSVC 2005 reverses same-name overload groups and assigns the
group to the first declaration's slot). Nine slots were **verified against the
binary** by body inspection or by an indirect vtable call inside a known function:

| slot | name | base `SexyAppBase` | `GameApp` | how verified |
|---|---|---|---|---|
| 0–6 | `ButtonListener` (7 slots) | `0x480c50`,`0x521650`×5,`0x591080` | same | equals `ButtonListener` vtable `0x609264` |
| 7 | `Process(bool)` | `0x5161d0` | same | `UpdateAppStep` calls slot 7 with `PUSH 1` (`0x516790`) |
| 9 | `DoUpdateFrames()` | `0x5103f0` | same | `UpdateAppStep` calls slot 9 (`[ecx+0x24]`) |
| 10 | `DoUpdateFramesF(float)` | `0x5103c0` | same | same site, arg `0x3f800000` |
| 16 | `LoadingThreadCompleted()` | `0x50b9c0` | **`0x47fe60`** | override writes `this+0x4fd`, the field `LoadingThreadProcStub` sets |
| 17 | `~SexyAppBase()` | `0x509ef0` | **`0x47f4e0`** | scalar deleting dtor: `FUN_0047f530(); if (p&1) _free(this);` |
| 18 | `CreateMusicInterface(HWND)` | `0x517c20` | same | body selects on `+0xf0`/`+0xf1` |
| 22 | `LoadingThreadProc()` | `0x50b9c0` | **`0x47fb00`** | base is empty, exactly like `sexy133` `SexyAppBase.cpp` |
| 25 | `NewDialog(...)` | `0x50b590` | same | called from `DoDialog` via `[ecx+0x64]` |
| 49 | `Init()` | `0x517d10` | **`0x47f7d0`** | Phase-3 F-030 + body |
| 67/68/69 | `SwitchScreenMode(bool,bool,bool)/(bool)/()` | `0x515cd0`/`0x515d90`/`0x515dc0` | same | slots 68/69 call slot 67 through `0x10c` |
| 70 | `SetAlphaDisabled(bool)` | `0x515df0` | same | writes `+0x370` and calls the DD interface |
| 71 | `DoDialog(...)` | `0x50b610` | same | calls slots 76, 25, 74 |
| 72 | `GetDialog(int)` | `0x50b660` | same | `mDialogMap` find + `mDialogList` compare |
| 73/74 | `AddDialog(Dialog*)` / `AddDialog(int,Dialog*)` | `0x50b9a0` / `0x50b890` | same | 73 calls slot 74 through `0x128` |
| 75/76/77 | `KillDialog(Dialog*)/(int)/(int,bool,bool)` | `0x50b860`/`0x50b840`/`0x50b6d0` | same | 75 → slot 76, 76 → slot 77 (reverse-order overload group confirmed) |
| 78 | `GetDialogCount()` | `0x50b880` | same | `return this[0x32c]` |
| 81 | `GotFocus()` | `0x50b9c0` | **`0x47fea0`** | base stub is empty; override is `RET` with no argument |
| 82 | `LostFocus()` | `0x50b9c0` | **`0x47fed0`** | idem |
| 83 | `IsAltKeyUsed(WPARAM)` | `0x514200` | same | `tolower(wParam)==0xd \|\| ==0x72` |
| 85 | `DebugKeyDownAsync(...)` | `0x48fc30` | same | identical to the ICF'd `sObject` stub at `0x6014f4` |
| 90 | `DrawDirtyStuff()` | `0x5110e0` | same | `UpdateAppStep` calls slot 90 through `0x168` |
| 92 | `InitPropertiesHook()` | `0x50b9c0` | same | empty, as in `sexy133` |
| 93/94/95/96 | `DoMainLoop()` / `UpdateAppStep(bool*)` / `UpdateApp()` / `AppCanRestore()` | `0x516750`/`0x516790`/`0x516900`/`0x50abc0` | same | 93 calls slot 95, 95 calls slot 94, 96 returns `!this[0x4d1]` |

**Six overrides total**: slots **16, 17, 22, 49, 81, 82**
(`ev_74631cb8`, `ev_589aad04`).

> **CORRECTED 2026-10-19 (Phase 4b) — see `recon/phase4b_corrections.md`.**
> The paragraph below (previously finding F-045) is **RETRACTED**. The slot table above is
> correct and unchanged; only the conclusion drawn from slots 79/80 was wrong.

Framework deviation claimed here (since retracted): the binary's `SexyAppBase` primary vtable has
**90 own virtuals**, not the 92 in `sexy133`'s `SexyAppBase.h`. Slots 79/80 hold the
shared empty stub `0x50b9c0`, which is the shape of `ModalOpen()`/`ModalClose()`;
`DialogButtonPress(int,int)` / `DialogButtonDepress(int,int)` have loop bodies in
`sexy133` and would not be empty, and slots 81/82 are **argument-less** (`RET`, no
stack cleanup) so they cannot be the two-`int` dialog callbacks. Conclusion:
**`DialogButtonPress` / `DialogButtonDepress` are not virtuals (or do not exist) in
the binary's `SexyAppBase`** — a further deviation from `b2daf5a`. Confidence:
medium-high. See F-045.

**Why it was wrong:** the two dialog callbacks *are* virtual and *do* exist — in the
**secondary `DialogListener` sub-vtable**, where a two-base class must put them. Both
`SexyAppBase` (`0x60941c`/`0x609420`) and `GameApp` (`0x6002cc`/`0x6002d0`) hold
`[0x50b9d0, 0x50ba20]`, whose bodies reproduce `sexy133/SexyAppBase.cpp:1016-1030` exactly
(`ID_YES`=1000 → `ButtonPress(2000+id)`, `ID_NO`=1001 → `ButtonPress(3000+id)`).
`sexy133/SexyAppBase.h` declares 92 `virtual`s = 90 primary + these 2, so
`7 (ButtonListener) + 90 = 97` primary slots. `SexyAppBase` is **not** a fork delta;
the only structural fork delta is `Sexy::Image` +4 virtuals (F-016).

### 2.2 `GameApp::GameApp()` — `0x47f2f0` (body to `0x47f4d3`, `RET 0x4`)

ev `ev_2ad3284d` (pseudocode), `ev_614bbff1` (instructions).

```
0x47f31d: CALL 0x508f10                       ; SexyAppBase::SexyAppBase(this)
0x47f32e: MOV  [EBP],      0x600144           ; vptr  = Sexy::GameApp::vftable
0x47f335: MOV  [EBP+0x4],  0x6002cc           ; DialogListener sub-vptr
0x47f33c: MOV  [ESI+0x4],  0                  ; ESI = this+0x684
0x47f33f: MOV  [ESI+0x8],  0                  ; +0x688 / +0x68c / +0x690
0x47f342: MOV  [ESI+0xc],  0
0x47f345: PUSH 0x44 ; LEA EAX,[EBP+0x63c] ; PUSH 0 ; PUSH EAX ; CALL memset
0x47f34f: MOV  byte ptr [ESP+0x64], 1         ; [this+0x5c3] = 1 (before the memset)
0x47f35c: MOV  [EBP+0x638], 0                 // mCFade = NULL
0x47f362: MOV  [EBP+0x680], 0
0x47f368: CALL 0x0048a5d0                     ; LoadResourcesDtm()   (result ignored)
0x47f377: PUSH 0x6 ; PUSH 0x5fffa4            ; "Arcade"
0x47f38b: CALL 0x00403ad0                     ; std::string::assign
0x47f390: CALL 0x0048d6d0                     ; LoadModuleByName("Arcade", &this+0x684)
0x47f395: MOV  byte ptr [EBP+0x5a8], 0
0x47f39b: MOV  byte ptr [EBP+0x5c3], 1
0x47f3be: MOV  ESI, [EDX]                     ; first element of the vector
0x47f3c0: MOV  EAX, [ESI+0x60] ; MOV [EBP+0xc0], EAX   // mWidth  <- sMain+0x60
0x47f3cb: MOV  ECX, [ESI+0x64] ; MOV [EBP+0xc4], ECX   // mHeight <- sMain+0x64
0x47f3cf: LEA  EDX, [ESI+0x68]                // std::string copy source
0x47f3d8: LEA  EDI, [EBP+0x44]                // -> SexyAppBase::mProdName
0x47f3de: CALL 0x00403990
0x47f3e6: ADD  ESI, 0x84                      // second std::string
0x47f3ec: LEA  ECX, [EBP+0x398]
0x47f3f3: CALL 0x00403990
0x47f402: CALL 0x00480850                     // two string helpers (unknown names)
0x47f418: CALL 0x00480900
0x47f42c: CALL 0x00403990
0x47f480: CALL 0x00526620                     // installs the effect/unit factory table
0x47f494: CALL 0x005c41da                     // fopen_s(&f,"test.map","rb")
0x47f4a5: CALL 0x005c429d                     // fclose
```

Settings configured by the constructor:

| Setting | Value / source |
|---|---|
| screen size | copied from `sMain+0x60` / `sMain+0x64` into `SexyAppBase::mWidth` (`+0xC0`) / `mHeight` (`+0xC4`). With the shipped `Resources.dtm` these are 800×600 (Phase 3, F-042). |
| product name | `sMain+0x68` (`_strNameGame`) → `mProdName` at `+0x44` |
| version | `sMain+0x84` (`_strVersion`) → `+0x398` (member name **unknown**) |
| `+0x5a8` | byte, set to 0 |
| `+0x5c3` | byte, set to 1 |
| `+0x638` | `CFade*`, NULL until `Init()` |
| `+0x680` | pointer, NULL |
| `+0x684` | 4-byte word; `+0x688/+0x68c/+0x690` are the `std::vector<sMain*>` triple (see §4.0) |
| debug probe | opens `"test.map"` read-only and closes it again |
| fullscreen / window title / registry key / 3D | **not set here** — no write to `mIsWindowed` (+0x343), `mTitle` (+0x60), `mRegKey` (+0x7C) or `mAutoEnable3D` appears in this body |

### 2.3 `GameApp::Init()` — `0x47f7d0` (body to `0x47fafe`)

ev `ev_2ad3284d` (pseudocode), `ev_0e30f9db` (instructions).

```
0x47f7ff: CALL 0x517d10            ; SexyAppBase::Init()
0x47f804: MOV  [0x62f224], ESI     ; gGameApp = this
0x47f80a: CALL 0x00495440          ; LoadRecordData()      ("record.dat")
0x47f80f: CALL 0x00494e10          ; LoadProfile()         ("profile.dat")
  -- if false (no profile) --
0x47f830: MOV byte [0x6273a6],1    ; gFullScreen
0x47f837: MOV byte [0x6273a7],1    ; gMusicOn
0x47f83e: MOV byte [0x6273ad],1    ; gSfxOn
0x47f81c: FLD  double [0x60d108]   ; 0.5    (ev ev_6a99d8b6)
0x47f845: CALL [EAX+0xF0]          ; SetMasterVolume(0.5)   slot 60
0x47f847: FLD  double [0x60d6b0]   ; 0.7    (ev ev_0bf9714b)
0x47f855: JMP  0x47f930
  -- else (profile present) --
0x47f888: MOV AL, [profile+0x1d] ; MOV [0x6273a7], AL      ; gMusicOn
0x47f8b8: MOV CL, [profile+0x1c] ; MOV [0x6273a6], CL      ; gFullScreen
0x47f8c1: MOV byte [0x6273ad],1                          ; gSfxOn
0x47f8eb: FLD float [profile+0x20] ; CALL [EAX+0xF0]       ; SetMasterVolume
0x47f927: FLD float [profile+0x24] ; CALL [EAX+0xF4]       ; SetMusicVolume
0x47f93a: CALL 0x0047ee30          ; game early init (fonts etc.)
0x47f93f: MOVZX EDX, byte [0x6273ad]      ; gSfxOn
0x47f946: CMP  byte [0x6273a6], 0        ; gFullScreen
0x47f95a: PUSH 0            ; force = false
0x47f95b: PUSH EDX           ; is3d   = gSfxOn
0x47f95c: SETZ DL ; PUSH EDX ; wantWindowed = (gFullScreen == 0)
0x47f960: CALL EAX           ; gSexyAppBase->SwitchScreenMode(wantWindowed,is3d,false)  slot 67
0x47f962: CALL 0x00495d70          ; LoadHighScores()   ("highscore.dat")
0x47f967: PUSH 0x98 ; CALL operator new
0x47f989: CALL 0x00520e20 ; MOV [EDI],0x603b74   ; new CFade
0x47f994: MOV [EDI+0x90],-1 ; MOV [EDI+0x8c],-1
0x47f9b3: PUSH mHeight ; PUSH mWidth ; PUSH 0 ; PUSH 0
0x47f9cb: CALL [CFade vtable + 0xA0]             ; slot 40
0x47f9bb: MOV [ESI+0x638], ECX                   ; mCFade
0x47f9db: CALL [mWidgetManager vtable + 0x0C]    ; slot 3, arg mCFade   ([ESI+0x320])
0x47f9f7: PUSH 0xd ; PUSH 0x5fffe4              ; "data/data.xml"
0x47fa04: CALL 0x00516bf0                       ; LoadResourceManifest(std::string)  [forked signature]
0x47fa0b: PUSH 0x7 ; PUSH 0x5ffff4              ; "Loading"
0x47fa40: CALL [ResourceManager vtable + 0x3C]   ; slot 15, arg &"Loading"   ([ESI+0x62c])
0x47faa0: CALL 0x00483470                       ; ECX = [ESI+0x62c]
0x47fab5: MOV [mCFade+0x88], 0
0x47fac1: MOV [mCFade+0x8c], -1
0x47fad1: MOV [mCFade+0x90], 1      ; if DAT_00628b04 == 0
0x47fadf: MOV [mCFade+0x90], 0      ; else
0x47fae6: CALL 0x0047ff60                      ; arg = (DAT_00628b04 == 0)
   failure path (0x47fa76):
0x47fa7a: MOV byte [ESI+0x4fd], 1 ; PUSH 1 ; CALL 0x00516c60   ; ShowResourceError(true)
```

Note: the `SETZ`/`PUSH` order means `is3d` is fed from the byte at `0x6273ad`
(`gSfxOn` in the naming below) — **inference**, the true meaning of that global is
not established.

### 2.4 Audio backend — `mWantFMod`

`SexyAppBase::CreateMusicInterface` (`0x517c20`, slot 18, ev `ev_5ae285e1`):

```c
if (*(char*)(this+0xf0) == 0) {          // mNoSoundNeeded
    if (*(char*)(this+0xf1) == 0) { operator new(0x18); BassMusicInterface(); }  // 0x58e4b0
    else                        { operator new(0x20); FModMusicInterface(); }    // 0x58fbf0
} else                          { operator new(0x04); 0x591010; }                // dummy
```

`+0xf0 = mNoSoundNeeded`, `+0xf1 = mWantFMod` — matches the member order in
`sexy133/.../SexyAppBase.h:145-146` after the four `double` members at `+0xD0..+0xE8`
(cross-checked against `+0xC0 = mWidth`, `+0xC4 = mHeight`, `+0x44 = mProdName`).

**Nobody sets `mWantFMod`.** `sexy133/.../SexyAppBase.cpp:266` sets it to `false` in
the `SexyAppBase` constructor and nothing else in the framework writes it; a byte
search for the common encodings of `mov byte ptr [reg+0xf1], imm8`
(`c641f101`, `c642f101`, `c646f101`, `c681f100000001`, `c682f100000001`,
`c686f100000001`, `c687f100000001`, plus the `=0` variants) returned **0 hits**
(ev `ev_decaf2af`, `ev_016b31a0`, `ev_12e24915`, `ev_269e387a`, `ev_6d258c84`,
`ev_8e604d67`, `ev_c1e4d5f2`, `ev_f97312c3`, `ev_5b3b4e54`, `ev_1b1c4f63`,
`evxc9b08139`, `ev_6c215e03`, `ev_010130d5`, `ev_953a89ab`).
→ the game always uses the **BASS** backend (F-021 confirmed). The search is
bounded to those encodings; a `memset`-based initialiser would not be caught, but
`SexyAppBase::SexyAppBase` sets it explicitly.

### 2.5 Member offsets observed on `GameApp`

| offset | evidence | note |
|---|---|---|
| `+0x0C0` | `0x47f3c5` | `SexyAppBase::mWidth` ← `sMain+0x60` |
| `+0x0C4` | `0x47f3d2` | `SexyAppBase::mHeight` ← `sMain+0x64` |
| `+0x320` | `0x47f9cd` | `WidgetManager*` |
| `+0x398` | `0x47f3ec` | receives `sMain+0x84` (`_strVersion`); name **unknown** |
| `+0x508` | `0x47fb0x` (LoadingThreadProc) | 32-bit counter, `unk_0x508` |
| `+0x5A8` | `0x47f395` | byte, set to 0 in the ctor |
| `+0x5C3` | `0x47f34f`,`0x47f39b` | byte, set to 1 |
| `+0x62C` | `0x47fa30` | object whose vtable slot 15 is called with `"Loading"`; believed to be `ResourceManager*` |
| `+0x638` | `0x47f35c`,`0x47f9bb` | `CFade*` |
| `+0x678` | `0x47fea0` | object whose virtual 72 `GotFocus`/`LostFocus` call |
| `+0x680` | `0x47f362` | pointer, NULL in the ctor; used in `LoadingThreadProc` |
| `+0x684` | `0x47f328` | 4-byte word preceding the vector |
| `+0x688/8/90` | `0x47f33c/3f/42` | `std::vector<sMain*>` `_Myfirst/_Mylast/_Myend` |
| total | `0x48147c` | `sizeof(GameApp) == 0x698` |

## 3. `sMain` and the property dispatcher

### 3.1 `sObject` layout (base of `sMain`)

`sObject::sObject` — `0x48fd70`, ev `ev_b37cb623` (`ev_25daa202` batch):

```
*this = sObject::vftable                 ; +0x00
*(byte*)(this+8)   = 0                  ; std::string mName ._Bx._Buf[0]
this[6] (0x18)     = 0                  ;   ._Size
this[7] (0x1C)     = 0xf                ;   ._Res
this[8..11]        = 0                  ; +0x20,+0x24,+0x28,+0x2C   children vector
this[0xd..0xf]     = 0                  ; +0x34,+0x38,+0x3C        properties vector
```

MSVC 2005 `std::basic_string<char>` as laid out here (proved by the out-of-line
assign helpers `0x403ad0` / `0x403990`, ev `ev_b5bcf321`): 4 unused bytes at `+0`,
`_Bx` at `+0x04` (16 B), `_Size` at `+0x14`, `_Res` at `+0x18`, `sizeof == 0x1C`.

Set by the loader `0x48d6d0` / `0x48d5a0` (ev `ev_6245b0e4`, `ev_614ae75d`):

| offset | meaning | evidence |
|---|---|---|
| `+0x40` | `mType` (module type 0..6) | `piVar2[0x10] = rec[0x18]`, `obj[0x40] = rec[0x18]` |
| `+0x44` | `mSubTypeId` | `piVar2[0x11] = rec[0x1C]` |
| `+0x48` | direct parent object | `piVar2[0x12] = param_2` |
| `+0x4C` | second parent slot, reset to 0 only when `param_2 == 0` | `piVar2[0x13] = 0` |
| `+0x50` | root/owner pointer (the argument the caller passed down) | `piVar2[0x14] = param_1` |
| `+0x30` | 4-byte word immediately before the properties vector | not initialised by the ctor |

The properties vector at `+0x30` holds 0x38-byte elements; the dispatcher
`0x48b4a0` reads `_Myfirst` at `+0x34`, `_Mylast` at `+0x38` and divides the gap by
`0x38`. Element layout, from the access patterns in `0x48b4a0`:

```
+0x00  DWORD   unk_0x00
+0x04  std::string  key      (._Size at +0x14, ._Res at +0x1C)
+0x18  DWORD   unk_0x18
+0x20  std::string  value    (._Size at +0x30, ._Res at +0x34)
size 0x38
```

### 3.2 `sMain::sMain()` — `0x48fb40`

ev `ev_b83fd52c`:

```
FUN_0048fd70(this);                       ; sObject::sObject()
*this = sMain::vftable;                   ; 0x6014dc
*(byte*)(this+0x6c) = 0 ; this[0x1f]=0 ; this[0x20]=0xf   ;  string at +0x68
*(byte*)(this+0x88) = 0 ; this[0x26]=0 ; this[0x27]=0xf   ;  string at +0x84
*(byte*)(this+0xa4) = 0 ; this[0x2d]=0 ; this[0x2e]=0xf   ;  string at +0xA0
this[0x18] = 0 ;                          // +0x60
this[0x19] = 0 ;                          // +0x64
```

| offset | value | evidence |
|---|---|---|
| `+0x60` | `int` — `_intXResolution` | ctor of the GameApp reads it as the screen width |
| `+0x64` | `int` — `_intYResolution` | idem |
| `+0x68` | `std::string` — `_strNameGame` | copied to `SexyAppBase::mProdName` (`0x47f3cf`) |
| `+0x84` | `std::string` — `_strVersion` | copied to `GameApp+0x398` (`0x47f3e6`) |
| `+0xA0` | `std::string` — `_strCompany` | matches Phase 3 F-042 |
| size | `0xBC` | Phase 3; last string ends exactly at `0xA0+0x1C` |

`sMain::vftable` = `0x6014dc`, **17 slots, identical to `sObject::vftable`
(`0x601494`)** — `sMain` overrides nothing (ev `ev_49fdcd8a`, `ev_78eb8676`).
`_strPathData` (present in `Resources.xml`) has no destination field in `sMain`.

### 3.3 Property dispatcher — `0x48b4a0`

ev `ev_b83fd52c` (same batch). Signature
`void sObject::ApplyProperties(sObject* theParent)` — `ECX` = the object being
filled, `EDX` = the second argument.

It starts with `(**(code **)(*ECX + 0x34))()` (slot 13 of `sObject`'s vtable =
`0x48fc40`), then switches on `this[0x10]` (`mType`, `+0x40`). The branches observed:

| `mType` | keys matched by length | writes |
|---|---|---|
| 0 (MAIN / `sMain`) | 12, 11, 11, 15, 15 | `+0x68`, `+0x84`, `+0xA0`, `+0x60`, `+0x64` |
| 1, 2 | none | — |
| 3 (SPRITE) | 5,5,5,5,9,10,7,13,12 | `+0x20`,`+0x24`,`+0x28`,`+0x2C`, `+0x60`,`+0x64`,`Rect` at `+0x68`, string, function pointer at `+0xC8` |
| 4 (TEXT) | 5,5,9,10,8,9,12,15 | `+0x20`,`+0x24`,`+0x28`,`+0x2C`, strings, `Rect` at `+0xA0` |
| others | — | not characterised |

The MAIN branch key lengths match `Resources.xml` exactly:
`_strNameGame` = 12, `_strVersion` = 11, `_strCompany` = 11,
`_intXResolution` = 15, `_intYResolution` = 15.
**Verification of the two integer keys is direct**: `0x48b8b1` (`_atol` of the value)
writes `*(long*)(obj+100)`, i.e. `+0x64`, and the matching `_intXResolution` case
writes `*(long*)(obj+0x60)` (`0x48b82e`). Confidence high for the two ints, medium
for which of the two 11-character keys is `_strVersion` vs `_strCompany` (resolved
using the GameApp constructor, which copies `sMain+0x84` to the version slot).

**Not reconstructed in Phase 4**: the SPRITE/TEXT/BTN/UNKN branches — they belong to
the sXxx toolkit (Phase 5) and are stubbed in `src/`.

## 4. The `Resources.dtm` loader

### 4.0 Container helper layout

Both `std::vector` uses in the loader are addressed through a pointer whose
`_Myfirst` is at **+4**, `_Mylast` at **+8**, `_Myend` at **+0xC** (see
`0x48e0f0`/`0x48dfe0`, ev `ev_54542bef`, `ev_ad72d2fe`). Verified three times:
`GameApp+0x684` (vector<sMain*>), `sObject+0x20` (children), `sObject+0x30`
(properties). The model used in `src/ResourceLoader.h` reproduces this exactly.

### 4.1 `0x48a5d0` — open and read the container

ev `ev_6245b0e4`:

```c
bool LoadResourcesDtm()
{
    gDtmHeader = malloc(0x24);                       // DAT_0062f240
    fopen_s(&f, "data\\resources.dtm", "rb");        // 0x60130c
    if (gDtmHeader && f) {
        fseek(f, 0, SEEK_SET);
        fread(gDtmHeader, 1, 0x24, f);               // 36-byte header
        if (ReadBlockA(f) && ReadBlockB() && ReadBlockC()) { fclose(f); return true; }
        fclose(f);
    }
    return false;
}
```
The return value is discarded by `GameApp`'s constructor.

Header (`tools/parse_dtm.py`, matches the accesses above):
`magic "DATA"`, `0`, `0x24`, then three `(offset,size)` pairs; block A's `count`
(used as `count * 32` at `0x48d6fc`) is at `+0x10` and its offset at `+0x0C`.

### 4.2 `0x48d670` — block A (module index)

ev `ev_25daa202`:

```c
bool ReadBlockA(FILE* f)
{
    gBlockA = malloc(*(int*)(gDtmHeader + 0x10) * 32);   // DAT_0062f23c
    if (gBlockA) {
        fseek(f, *(long*)(gDtmHeader + 0x0C), SEEK_SET);
        if (fread(gBlockA, 1, count * 32, f) != 0) return true;
    }
    return false;
}
```
Block A record: `char name[24]; u32 offset; u32 size`.

### 4.3 `0x48d6d0` — load a module by name

ev `ev_6245b0e4`. Signature (from the `GameApp` call site and the return handling):
`bool LoadModuleByName(const std::string& theName, sObject* theRoot)`.

```
for (i = 0; i < header.count; ++i, rec += 0x20) {
    if (strcmp(blockA[i].name, theName) != 0) continue;
    fopen_s(&f, "data\\resources.dtm", "rb");
    buf = malloc(blockA[i].size);
    fseek(f, blockA[i].offset, SEEK_SET);
    if (fread(buf, 1, blockA[i].size, f)) {
        if (*(int*)(buf + 0x18) == 0) {              // type == 0 -> MAIN
            sMain* p = new sMain();                  // operator new(0xBC) + 0x48fb40
            *(int*)(p + 0x40) = *(int*)(buf + 0x18);
            *(int*)(p + 0x48) = 0;
            *(int*)(p + 0x4c) = 0;
            LoadProperties(p, buf);                  // 0x48d3e0
            ApplyProperties(p);                      // 0x48b4a0
            PushChild(&theRoot->mChildren, p);       // 0x48e0f0
        } else {
            BuildChild(theRoot, 0, buf, buf + 0x24); // 0x48d5a0
        }
        free(buf); fclose(f); return true;
    }
    fclose(f); break;
}
return false;
```

### 4.4 `0x48d3e0` — read the property list of one module record

ev `ev_25daa202`. Returns the number of property **bytes** consumed (the value the
caller uses to find the first child record); also pushes each `(key,value)` pair into
`obj->mProperties` via `0x48dfe0`.

```
record: char name[24] | u32 type @0x18 | u32 subTypeId @0x1C | u16 nProps @0x20 | u16 nChildren @0x22 | props @0x24
prop:   u16 keyLen | u16 valLen | char key[keyLen] | char value[valLen]
```
(evidence: `*(ushort*)(param_2+0x20)` used as the loop bound, `unaff_EBX + 0x24`
used as the property base, `iVar4 += 4 + keyLen` then `+= valLen`.)

### 4.5 `0x48d5a0` — recursive child build

ev `ev_614ae75d`:

```c
size_t BuildChild(sObject* theRoot, sObject* theParent, ModuleRecord* rec, char* propsBase)
{
    sObject* obj = CreateModuleObject(rec);            // 0x4945f0
    obj->SetName(rec->name);                          // 0x403ad0
    obj->mType      = rec->type;                      // +0x40
    obj->mSubTypeId = rec->subTypeId;                 // +0x44
    obj->mParent    = theParent;                      // +0x48
    if (theParent == NULL) obj->unk_0x4C = 0;
    obj->mRoot      = theRoot;                        // +0x50
    size_t used = LoadProperties(obj, rec);           // 0x48d3e0
    ApplyProperties(obj);                             // 0x48b4a0
    obj->vtable[2]();                                 // 0x50b9c0, empty in this build
    PushChild(&theParent->mChildren, obj);            // 0x48e0f0
    for (uint i = 0; i < rec->nChildren; ++i) {
        used += 0x24 + BuildChild(theRoot, obj, propsBase + used, propsBase + used + 0x24);
    }
    return used;
}
```

### 4.6 `0x4945f0` — type/sub-type factory

ev `ev_b37cb623`. `switch (rec[0x18])`, inner `switch (rec[0x1C])`:

| type | sub | class | ctor | size |
|---|---|---|---|---|
| 1 | – | `sMenu` | `0x48fd70` | `0x60` |
| 2 | – | `sDialog` | `0x48fd70` | `0x60` |
| 3 | 1 | `sObjectBar` | `0x490330` | `0x118` |
| 3 | 2 | `sSpriteLeaf` | `0x497810` | `0x108` |
| 3 | 3 | `sSpriteOblako` | `0x494560` | `0xF4` |
| 3 | 4 | `sSpriteWater` | `0x497fc0` | `0x10C` |
| 3 | 5 | `cEmitterInterface` | `0x494d00` | `0x27C` |
| 3 | 6 | `cParticleInterface` | `0x494d50` | `0x100` |
| 3 | 7 | `sSpriteHorde` | `0x494560` | `0x100` |
| 3 | 8 | `sSpriteCaustic` | `0x494560` | `0x15C` |
| 3 | 9 | `sSpriteWave` | `0x494560` | `0x120` |
| 3 | 10 | `sSpriteSkew` | `0x494d90` | `0x198` |
| 3 | 11 | `sSpriteEyes` | `0x494560` | `0xF4` |
| 3 | 12 | `cFishArea` | `0x494560` | `0xE8` |
| 3 | 13 | `cMapArrow` | `0x494560` | `0xE4` |
| 3 | 14 | `cButtonGlow` | `0x49d6e0` | `0x104` |
| 3 | other | `sSprite` | `0x494560` | `0xDC` |
| 4 | – | `sText` | `0x494dd0` | `0xB4` |
| 5 | 1 | `sObjCheckbox` | `0x491220` | `0x110` |
| 5 | other | `sObjButton` | `0x491220` | `0x10C` |
| 6 | 1 | `sListBox` | `0x491a60` | `0xB8` |
| 6 | 2 | `sEditBox` | `0x492e40` | `0xAC` |
| 6 | other | `sUnkn` | `0x48fd70` | `0x60` |
| 0 | – | handled by `0x48d6d0` (`sMain`) | `0x48fb40` | `0xBC` |

This matches the Phase-3 map in `tools/parse_dtm.py` exactly (agreement on all 23
rows) — a second, independent confirmation from the code side.

## 5. Unverified / unknown in this phase

1. `WinMain`'s third virtual call, slot 17 with argument 1 (`0x4814c5`) — unknown.
2. `GameApp` helpers `0x480850`, `0x480900`, `0x47ff60`, `0x47ee30`, `0x483470`,
   `0x407760`-style helpers — not characterised.
3. Globals `0x6273A6`, `0x6273A7`, `0x6273AD` (`gFullScreen`, `gMusicOn`, `gSfxOn`
   by inference from the profile bytes at `+0x1C`/`+0x1D`), `0x62F219`, `0x62F21A`,
   `0x62F222`, `0x628B04`, `0x62F224`, `0x62F234` — no names recovered.
4. `ResourceManager` vtable slot 15 (`0x4f9690`, called with the group name
   `"Loading"`): believed to be the group-loading entry point; the exact
   `sexy133` method name was not pinned (ev `ev_3bf03d58`).
5. `CFade` vtable slot 40 called with `(mWidth, mHeight, 0, 0)` — name unknown.
6. `GameApp+0x398`, `+0x5A8`, `+0x5C3`, `+0x508`, `+0x678`, `+0x680` — unnamed.
7. Whether slots 79/80 are `ModalOpen`/`ModalClose` (assumed) or
   `DialogButtonPress`/`DialogButtonDepress` (rejected on the `RET` evidence).
8. `sObject+0x20/+0x24/+0x28/+0x2C` is *believed* to be the children vector
   (consistent with `0x48e0f0` and the factory tree), but no direct read of
   `this+0x20` as a child pointer was captured.