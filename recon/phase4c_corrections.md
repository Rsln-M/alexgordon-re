# Phase 4c — fix-up of `src/` (defect list resolved)

Session date: 2026-10-19. Target: `~/re/alexgordon/AlexGordon.exe`
(SHA-256 `425f60b1…d767b`). Provider: REA / **Ghidra**, snapshot re-opened this
session (no snapshot file was reused).

**No compiler exists on this machine** (`g++`, `gcc`, `clang++`,
`i686-w64-mingw32-g++`, `cl`, `tcc`, `cc` all absent; `/usr/bin` has no
`g++|gcc|clang|mingw*`). **Nothing in `src/` was compiled.** Every
`Verified:` field in `src/` therefore reads `no`, and the layout checks added
this session (negative-array-bound typedefs) have never been evaluated by a
compiler — they are written to fail loudly the first time a toolchain *is*
available.

---

## 1. Evidence read this session

All binary facts below were re-read from the instructions or bytes; IDs are
this session's unless marked *(= Phase 4 ID, reproduced byte-for-byte)*.

| address | what | evidence |
|---|---|---|
| 0x47f2f0 | `GameApp` constructor, whole body | ev_614bbff1… *(= Phase 4)* |
| 0x47f4e0 | scalar deleting destructor | ev_7a306c58… *(= Phase 4b)* |
| 0x47f7d0 | `GameApp::Init`, whole body | ev_0e30f9db… *(= Phase 4)* |
| 0x47fb00 | `GameApp::LoadingThreadProc` | ev_94c2c943eba1b70e4ca0de7f50112aa4f357f257399304eff60305efdd2983c1 |
| 0x480850 | title helper A | ev_1f1443e6b98dc6bda294c2ee31a17a11cd6ea67bd8b70bcbe27c0eacba9156e2 |
| 0x480900 | title helper B | ev_acb680dbe4b6f05b64fa984b756e61e1d5c6a09b8f0eda7c041a2b4e7ccbb170 |
| 0x480a00 | `std::string::substr`-style append (0x480900's callee) | ev_ca6bfa3ffe7cd3db48d6778a9136e8de7b1940066d7413a12912dec607e09690 |
| 0x480af0 | `std::string::assign(const char*,size)` | ev_53e613da3f0c94cb9e298d9f6bae00ee126d315ed55f40501870e760131903d3 |
| 0x483470 | `GameAppCheckResources` (ECX = the resource manager) | ev_12e1f497c8325c1426b65697ac78e194685e6100c1f69f3f331cae46f04eec21 |
| 0x48b4a0 | property dispatcher (pseudo code) | ev_c588db398d86c3c641857c1051fdead3d2d97df8c514475f08cfc7b370493e64 |
| 0x48b4a0 | property dispatcher (instructions) | ev_13395bd30d3b8cf9b7634dd3a427211f68672334dc8d2fe4e82efd2918dabde7 |
| 0x48d3e0 | `LoadProperties` | ev_f28dcb3ed1fdcbc34fed379c1644dd8a68e9cc20f4701a6c72fa58538505d0f9 |
| 0x48d5a0 | `BuildChild` | ev_fadca85bdd62366b20bae393ef022c59e8f4bfa5464b1a077079cfcea035dd77 |
| 0x48d6d0 | `LoadModuleByName` | ev_b5b30697cbad83a7e4d11cf905aaf3dda3acbb4dd3845291590b9841139acf55 |
| 0x48dfe0 | property push (inlined) | ev_fadca85b… (xref in 0x48d3e0) |
| 0x48e0f0 | `PushChild` (inlined) | ev_54542bef123d15efcac0f5b12ef4bdd75a7c87b8956608a8e88d6886ce224051 *(= Phase 2/4)* |
| 0x48f940… | `sObject` ctor **0x48fd70** | ev_502a8be3a15256e8df2608d4dbbf24dda2bfca1ec48b387d7005066810b1ce19 |
| 0x48fb40 | `sMain` ctor | ev_76fab00ead0b4820a2cd9ddc2d61c1cf44863e3d4e49ae8acbcd7e67e8470bee |
| 0x48fc00 | sObject vtable slot 0 | ev_a7c62eaf51741cb0916725f2299500db23de6f4845edad82284e17e973138263 |
| 0x48fc40 | sObject vtable slot 13 | ev_4b14846ebc8c8be1c07a81985200d3dfd7750cbe02e1ba4a8b16496fddfe551f |
| 0x508f10 | `SexyAppBase::SexyAppBase` | ev_11854fef9b1f3bd50dffda71f30f9fc8e9744d6d9527c532b7dcdef5d0c40ff8 |
| 0x516bf0 | `LoadResourceManifest(const std::string&)` | ev_f9a51d0bbb7f72f56acd3f3c26df44e87391a38b2a548fb1535eef43cfdf81b4 |
| 0x601494 | `sObject` vtable, 17 slots | ev_dc8a19526e09f5d91ccd4b55ea1475c20c3fc35abaf5c964ea40f8e98d033b31 |
| 0x5fffa0 | "Arcade", " - ", "test.map", "record.dat", … | ev_2eba4b0c969f67b233460ba997f50b75dec1a46f4c241fbb49c2595d4dbc70a9 |
| 0x5ffff8 | "Game", "data\sound\sound.ini", "DATA\DESIGN0\MAP0*.TGA" | ev_69d0597888b4d95687a7c67e2477dcbba93f722a1940f933fbde0ba711a86a83 |
| 0x5fc9f8 | float constant 0x5FC9FC = 0.5f | ev_a7c528059039484ecfdba20f4c53e13839b7f18429d025f1d999d10e91b8b753 |
| 0x60d100 | doubles 0x60D108 = 0.5, 0x60D110 = 200.0 | ev_838ed6af5c7a3faf33e3dba54974b3880a3219aa82c30c59ae80138b8347272c |
| 0x60d178 | double 0x60D180 = 0.3 | ev_ae65247f1eb0d3662924b8f63fa2a8ec114f4811c3b3d71ba4a591a26e4a4a49 |
| RTTI | all 207 `.?AV`/`.?AU` type descriptors | ev_f5861c7cac304b61856b3e6c418517367190a56986a06590c85b0232dd29955f |

Evidence IDs are content-addressed: the four functions re-read for this
session that Phase 4/4b had read (0x47f2f0, 0x47f4e0, 0x47f7d0, 0x48e0f0)
returned **identical** IDs, so every Phase 4 claim re-verified. Nothing this
session contradicted a Phase 4 ID.

---

## 2. The nine defects

### 2.1 `LoadModuleByName`'s second parameter is a LIST, not an `sObject`

`0x47f36d` pushes `ESI = this+0x684`; the constructor zeroes +0x688/+0x68C/+0x690
and reads `*(this+0x688)` as an `sMain*`. `0x48d6d0` stores that pointer in a
local and later loads it into ESI for `0x48e0f0`, whose first act is
`mov ecx,[esi+4] / mov edx,[esi+8] / sar edx,2` — i.e. it dereferences
`_Myfirst/_Mylast` of a **container** (ev_54542bef). `0x48d5a0` does the same
with its own first argument and stores it in the new object's +0x50.

⇒ `LoadModuleByName(name, std::vector<T>* theRootList)`, `BuildChild(theRootList,
…)`, `PushChild(std::vector<T>*, sObject*)`. The reconstruction made these
templates (the original instantiates them at least twice: `vector<sMain*>` from
GameApp and `vector<sObject*>` from CBaseMenu/CBaseDialog) and instantiated
them explicitly.

Phase 4's `PushChild(theRoot->mChildren, …)` also died: the loader never writes
`+0x20`. The parent link is `+0x48`; the flat list is the caller's vector.

### 2.2 `ResVector` deleted; real `std::vector` / `std::string`

* `GetSize()` divided a pointer difference by 4 for a vector of 0x38-byte
  elements. `0x48b4a0` iterates the property vector with `(last-first)/0x38`
  (ev_c588db39) — the count is `(mMylast._Myfirst)/0x38`, not `/4`.
* The template declared `T** mMyfirst` while indexing `mProperties.mMyfirst[i]`
  as a `ResProperty`.
* The container is `0x10` bytes with a 4-byte head word at +0 and the three
  pointers at +4/+8/+0xC (the ctor zeroes exactly +4/+8/+0xC and the head word
  is left alone — ev_614bbff1), i.e. MSVC 2005's `_Compress` vector.
* `std::string` is 0x1C with 4 unused bytes in front (F-051); re-confirmed by
  the empty-string patterns written by every constructor this session.

Both sizes are now asserted:
`AlexGordon_StringIs0x1C`, `AlexGordon_VectorIs0x10`, `AlexGordon_ResPropertyIs0x38`.

### 2.3 `gProdName` → `SexyAppBase::mProdName`

`0x47f3d8` computes `EDI = this+0x44` and calls the assign helper; +0x44 is
`SexyAppBase::mProdName` in the 1.33 header (verified by the layout walk,
§4). The global is gone.

### 2.4 `GameAppSetStringA/B(0,0)` removed; the real calls reconstructed

See §3 below. Both are now ordinary functions with their real inputs.

### 2.5 `Main.cpp`

`theApp->Init(); theApp->Start(); delete theApp;` — the third call is vtable
slot 17 with the flag 1, i.e. the scalar deleting destructor (Phase 4b, Q11).
`SexyAppBase_CallSlot17` deleted.

### 2.6 Globals renamed / merged

`gFullScreen`, `gMusicOn`, `gSfxOn`, `gFlagFullScreen`, `gFlagMusicOn`,
`gFlagSfxOn`, `gFocusSaved`, `gFocusPrev`, `gLoadingDone`, `gIs3DActive`,
`gDtmHeader`, `gDtmBlockA`, `gProfileRecord`, `gGameApp`, `gGameApp2` are all
`unk_<address>` now (no name survived; the comments state what the code does).
`gFullScreen`/`gFlagFullScreen` and friends were the same addresses twice and
are now one declaration each. New globals found this session and added:
`unk_0x62B828`, `unk_0x62F238` (LoadingThreadProc), `unk_0x628AF0` (the
"test.map" probe), `unk_0x62F223` (0x483470).

### 2.7 Compile errors

* `SexyAppBase::SexyAppBase();` in the ctor body → member-initialiser list
  `: SexyAppBase()` (same semantics, compiles everywhere).
* `ResourceManager_LoadGroup` (returned void) → `ResourceManager_Slot15`
  returns **bool**; `0x47FA42` does `TEST AL,AL` / `SETZ`.
* `theProp.mKey.mUnknown_14` (a field that does not exist on `std::string`) →
  the dispatcher now compares with `operator==`, which is what the binary does
  (length test, then the text compare at 0x4283B0).

### 2.8 PostLoad ran twice — real cause found

`0x48b4a0` does **not** call vtable slot 2. Its first statement is
`mov edx,[eax+0x34]; push 1; call edx` — **slot 13**, with the literal 1
(ev_13395bd3). Slot 13 (0x48fc40) is `mov al,[esp+4]; mov [ecx+0x54],al; ret 4`
(ev_4b14846e), i.e. it stores its byte argument in `sObject+0x54`.

`0x48d5a0` (BuildChild) separately calls `mov eax,[edx+8]; call eax` — **slot
2**, whose target is the empty stub 0x50B9C0.

⇒ `ApplyProperties` calls slot 13 (`Setunk_0x54(1)`); `BuildChild` calls slot 2
(`PostLoad()`) once. Phase 4 called slot 2 from both, so it ran twice and never
set +0x54.

The MAIN branch of `LoadModuleByName` calls `0x48b4a0` with **EDX = the object
itself** (0x48d846), not NULL; Phase 4 passed 0.

### 2.9 `sObject::mName` is at **+0x04**, not +0x08 — F-053 corrected

`0x48fd70` writes `[+0x1C]=15, [+0x18]=0, byte [+0x08]=0`. With the 0x1C-byte
`std::string` (F-051: `_Bx` at +0x04, `_Size` at +0x14, `_Res` at +0x18) those
three stores are exactly `_Res`, `_Size` and `_Bx._Buf[0]` of a string whose
**base is +0x04** (ev_502a8be3). The same pattern in the `sMain` constructor
(+0x80/+0x7C/+0x6C for a string at +0x68) confirms the rule.

Phase 4's "+0x08 std::string mName" conflated `_Bx` with the object base, and
therefore also made `sizeof(sObject)` come out 4 bytes too small. The corrected
layout has `mName` ending at +0x20, which is exactly where the child vector
starts — a layout that fits only with +0x04.

---

## 3. New facts (this session)

### 3.1 The title assembly (0x480850 / 0x480900)

| helper | convention | body |
|---|---|---|
| 0x480850 | `out` in ESI, suffix in EDI, base at `[ESP+4]` | `tmp = base` (0x403990); `tmp.assign(suffix, strlen(suffix))` (0x480AF0); `out = tmp`; free `tmp` |
| 0x480900 | `out` in EDI, in at `[ESP+4]`, addend at `[ESP+8]` | `tmp = in` (0x403990); `tmp.append(addend, 0, npos)` (0x480A00); `out = tmp`; free `tmp` |

Call sites in the constructor:

```
0x47f3f8  push &mProdName ;  EDI = 0x5FFFAC (" - ") ; ESI = local ; call 0x480850
0x47f407  push &version    ;  push EAX (&local)     ; EDI = local ; call 0x480900
0x47f420  mTitle = EAX                                                 // SexyAppBase+0x60
```

⇒ **`mTitle = mProdName + " - " + <version string>`**, and the next statement
(0x47f471..0x47f47b) is **`mRegKey = mProdName`** — the registry key is the
product name (a factual statement about the binary, not a design choice).

### 3.2 `GameApp::Init` (0x47f7d0), re-read in full

* `mWidgetManager` vtable **slot 3** (`0x47f9db`) is
  `WidgetContainer::AddWidget(Widget*)` — not a "SetImage".
* `ResourceManager` vtable **slot 15** (`0x47fa38`) takes **one** argument, a
  `const std::string&`, and returns bool.
* The CFade 3D flag is **not** inverted as Phase 4 had it: `0x47fad1`
  (`byte 0x628B04 == 0`) sets `CFade+0x90 = 1` and pushes 0; `0x47fadf`
  (`!= 0`) sets `+0x90 = 0` and pushes 1.
* The `operator new(0x98)` result is checked before the constructor runs
  (0x47f986), and `mCFade` is stored **after** the two `-1` writes.
* `LoadResourceManifest` (0x516BF0) takes `this` in **ESI** and a `std::string`
  **by value** (`RET 0x1C`), then calls `mResourceManager->ParseResourcesFile`
  (0x4F8710) with it; on failure it calls `ShowResourceError(1)`.
* The two volume slots are vtable 60 / 61 with the constants 0.5 (0x60D108) and
  0.7 (0x60D6B0) — the profile path widens the floats at record+0x20 / +0x24.

### 3.3 `GameApp::LoadingThreadProc` (0x47fb00), re-read in full

Phase 4's version had a `GetTickCount()` divisor and invented resource-slot
numbers. The real loop is:

```
0x47fb28  0x48a960(this)
0x47fb2d  if (this[0x680]) { this[0x680]->+0xA0 image, image->vtable slot 21
                                (0x5FC9FC = 0.5f); bar->vtable slot 17 }   -- emitted twice
0x47fb8b  std::string "Game"   (0x5FFFFC, length 4)
0x47fbb0  resourceManager->vtable slot 14 (&"Game")
0x47fc02  0x4f97f0(resourceManager, &"Game") -> int (a resource count)
0x47fc31  while (resourceManager->vtable slot 12())    // LoadNextResource
0x47fc5a      this[0x508]++;
0x47fc61      if (this[0x341]) break;
0x47fc8d      bar: image->slot 21(this[0x508] / count * 0.3 + 0.5)
0x47fcd4  if (!0x4f5ad0(manager)) -> failure
0x47fce9  if (!0x481770())       -> failure
0x47fcf6  0x496450(); 0x47ef00(); 0x42ca60(); 0x480e20();
          new(0x28)+0x480d20 -> [0x62b828], [obj+0x24] = 1
          0x40e3f0("DATA\DESIGN0\MAP00.TGA", 0), (…MAP01.TGA, 0), (0x60004C, 0)
          new(0x48)+0x47fe10 -> [0x62f238]
          0x4869a0(); [[0x62b828]+0x24] = 0; 0x480760();
          bar: image->slot 21(1.0f)
0x47fde2  failure: 0x516c60(0); this[0x4fd] = 1
```

### 3.4 `sObject`'s vtable (0x601494, 17 slots)

Slot 0 is **not** a destructor (`0x48fc00` = `mov eax,[ecx+0x58]; ret`). Phase 4
declared `virtual ~sObject();`, which is wrong. Slot 13 stores a byte at +0x54
(§2.8). Slots 2, 6, 16 point at the shared empty stubs 0x50B9C0 / 0x5215C0 and
slots 4, 5, 10, 11, 12 at 0x521650. The seven unknown slots (1, 3, 7, 8, 9, 14,
15) are declared with TODO bodies.

`sizeof(sObject) == 0x60` — `sMenu`, `sDialog` and `sUnkn` are allocated with
0x60 bytes by the factory (F-055) and add no members; the ctor leaves +0x5C
untouched.

### 3.5 Namespaces and class/struct, straight from the RTTI (F-007 corrected)

The full type-descriptor list (ev_f5861c7c) shows MSVC's two manglings:
`.?AV` = `class`, `.?AU` = `struct`/`union`.

* **Global namespace, `struct`**: the whole base toolkit (`sObject`, `sMain`,
  `sSprite`, `sText`, `sMenu`, `sDialog`, `sButton`, `sObjButton`,
  `sObjCheckbox`, `sObjectBar`, `sUnkn`, `sEditBox`, `sListBox`, `sListener`)
  and the map/world classes (`cXxx`, `cContext`), plus `cTGAImage`/`cFileImage`
  and `PakInterface`/`PakInterfaceBase` (`.?AV`, `class`).
* **`namespace Sexy`, `struct`**: the specialised sprites and effects —
  `Sexy::sSpriteLeaf/Oblako/Water/Horde/Caustic/Wave/Skew/Eyes`,
  `Sexy::cEmitterInterface`, `Sexy::cParticleInterface`, `Sexy::cFishArea`,
  `Sexy::cMapArrow`, `Sexy::cButtonGlow`, `Sexy::cAnimSprite`, `Sexy::cGame`,
  `Sexy::cIntroSplash`.
* **`namespace Sexy`, `class`**: the Widget-derived game UI — `GameApp`, `CFade`,
  `CBaseMenu`, `CBaseDialog`, all 11 `CDialog*`, `CMainMenu`, `CMapMenu`,
  `CShopMenu`, `CLoadLevel`, `CLoadingMenuGame`, `CFinalMenu`, `CSlideMenu`,
  `CWinMenu`, `CGameOver`, `CLevelUp`.

So F-007's "game classes live inside namespace Sexy" was **wrong as a blanket
statement**: the sXxx toolkit is global, and only its derived sprite variants
plus the whole Widget layer are in `Sexy`.

### 3.6 `SexyAppBase` layout (new result, strengthens the Phase 2 verdict)

`tools/sexyappbase_offsets.py` walks the 1.33 header's member list with MSVC
2005 sizes/alignment. Against the binary it reproduces **every** member boundary
from +0x08 to +0x320 exactly (mRandSeed, mCompanyName, mFullCompanyName,
mProdName, mTitle, mRegKey, mWidth, mHeight, mNoSoundNeeded, mWantFMod,
mWidgetManager — 11/11), including the 4-byte hole at +0xCC before the
8-byte-aligned `mMusicVolume`. That is an independent confirmation that the
framework's `SexyAppBase` is the 1.33 header (project rule 6: "match" now rests
on layout **and** bodies, not just names).

Two consequences the reconstruction has to respect:

* `0x509e9a` — `SexyAppBase`'s **own constructor** stores `new ResourceManager`
  (0x4F55A0) at **+0x62C**. So `mResourceManager` is a base member, and
  `GameApp::Init` / `LoadResourceManifest` reach the manager through +0x62C.
  Phase 4 had modelled +0x62C as a GameApp member.
* `0x50902b` — the same constructor empty-initialises a `std::string` at
  **+0x398**, and `GameApp`'s constructor overwrites it with the module's
  version string. So +0x398 is also a base member, **not** a GameApp one.

`sizeof(SexyAppBase)` therefore exceeds 0x62C. The header walk drifts after
+0x320 (it predicts `mResourceManager` at +0x600), so the exact size is only
bracketed: **0x630 ≤ sizeof(SexyAppBase) ≤ 0x638** (GameApp's first own member,
`mCFade`, is at +0x638). `GameApp` therefore declares a tail pad of
`0x638 - sizeof(SexyAppBase)` bytes and asserts its own offsets from +0x638 up;
the offsets below +0x638 are accessed through documented accessors and are
asserted to lie inside the base subobject.

---

## 4. What changed in `src/`

| file | change |
|---|---|
| `src/SexyPrelude.h` | **deleted** — replaced by the real framework headers |
| `src/framework/` | **new**: verbatim copy of `sexy133/source/SexyAppFramework` + `PakLib` (`b2daf5a`), plus the four fork virtuals in `Image.h` and a TODO block in `DDImage.h`; `README.md` records exactly what was added and why |
| `src/stubs.h` | rewritten: real framework includes, address-named globals, the loader/game helper declarations, the CFade placeholder, and the per-class namespaces |
| `src/ResourceLoader.h` | `ResVector` gone; `sObject` (17 real slots) / `sMain` with offsets + compile-time assertions; signatures retyped |
| `src/ResourceLoader.cpp` | bodies rewritten against 0x48d5a0 / 0x48d6d0 / 0x48d3e0 / 0x48b4a0 |
| `src/GameApp.h` | real named members at +0x638…+0x694, offset assertions, base-member accessors |
| `src/GameApp.cpp` | constructor re-read and rebuilt (title assembly, mRegKey, the "test.map" probe), `Init` re-read and rebuilt, `LoadingThreadProc` re-read and rebuilt |
| `src/Main.cpp` | `delete theApp;` |
| `src/GameStubs.cpp` | **new**: the globals no other unit owns (0x62F223, 0x62F8BC, 0x62F8C0) |
| `tools/sexyappbase_offsets.py` | **new**: the layout walk of §3.6 |

## 5. Still open after Phase 4c

* `0x47F530` — the `~GameApp` body (the reconstruction's destructor is empty and
  marked TODO).
* `0x48A790`, `0x48D210` — blocks B and C (still `return true`).
* `ResourceManager` vtable slot 15's name (slot 14 in the 1.33 header; the
  binary's table is off by one against the header).
* `sizeof(SexyAppBase)` exactly, and the identity of the base members at
  +0x398 / +0x4FD / +0x508 / +0x5A8 / +0x5C3.
* The seven unknown `sObject` slots and the six dispatcher branches.
* The literal at 0x60004C in `LoadingThreadProc`.
* Nothing compiles: no compiler on this machine, and the tree is deliberately
  incomplete (Phase 5+ supplies the stubbed bodies).