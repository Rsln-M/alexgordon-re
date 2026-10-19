# Phase 2 evidence export (framework diff) — 2026-10-19

Target: `AlexGordon.exe`, SHA-256 `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b`,
base 0x400000, MSVC 2005, read-only. All binary facts below are fresh REA/Ghidra reads from this
session (2026-10-19) unless marked "prior" (previous Phase-2 session, see `recon/phase2_handoff.md`).

Convention: `ev_<full sha256>` are REA evidence IDs; addresses are VAs.

## 1. Version verdict

**The binary matches the pre-1.34 (b2daf5a) text on every tested point → 1.33-generation framework
build; exact label 1.33 (private 1.33-based fork is possible; the repo has no 1.30–1.33 history).**
All items below are 1.34 changelog changes ("Framework 1.34 Changes.txt", added by b67671a) that
were tested in the binary and found to be absent (i.e. pre-1.34 behavior).

| # | 1.34 change (changelog / diff) | 1.33 (b2daf5a) form | Binary observation | Evidence |
|---|---|---|---|---|
| D1 | "Added Password Support to PAK Files" | per-byte XOR 0xF7 | `XOR AL,0xf7` @0x58a6f2 (FRead 0x58a6b0); second XOR site @0x58a753 | ev_d31ca1566b343fad835d7050027d54341cabf404bd7870a267bd4610fa79a3a6; ev_4d9428b18c09bc1dd6b72d07568c350efd7536b06c83592470335e8ecb4594ed |
| D2 | same (FGetS path) | XOR 0xF7 | `XOR CL,0xf7` @0x58a801 in slot-9 FGetS 0x58a7d0 | ev_71fac1e0297503fe85da2f5b3a93c2385e3b2fc92c1b9585d9881e8cca6575ca |
| D3 | PakInterface ctor sets `mDecryptPassword = "PopCapSexyFramework"` | not present | string search "PopCapSexyFramework": 0 hits | ev_7d4a8682ed26706e98f10de9f49a0e14f95e8aed6f94df5adab2635a3b3ab196 |
| D4 | "Fixed bug in DDImage when trying to access an invalid surface (GetSurface() can return NULL and must be checked)" | `GetSurface()->Lock(...)` unguarded | DDImage::LockSurface 0x4b83a0: Check3D, then memset, then `[GetSurface()]+0x64` Lock — no NULL check | ev_346f04b97b73b30034e901649bac3e6991b36dbf2499bdd5156c09e376f625dd |
| D5 | "Fixed bug in XMLParser where you couldn't have an '=' in the attribute value" (`if (!AttributeVal && c == L'=')`) | `if (c == L'=')` | XMLParser::NextElement 0x4e9d80: `CMP BX,0x3d` @0x4ea4e9 with NO AttributeVal test (AttributeVal = byte[EBP-0x8d] is tested only in the hasSpace chain @0x4ea37e) | ev_532aa6d9cf8a2e8caff645782c1cf80e0e256a7bbf0ffa85ad8052451e0b3dc0 |
| D6 | D3DInterface.cpp PreDraw adds `mD3DDevice == NULL \|\| mDDSDrawSurface == NULL \|\|` guard | direct SetRenderTarget call | PreDraw = 0x4afe10: `(**[mD3DDevice]+0x20)(mD3DDevice, mDDSDrawSurface, 0)`, failed→0x62f259=1/return 0 — no NULL tests | ev_f0c93c4559fce9012b5ab9fc15f9173084bd4c1d063d8cbbc8cc33cd63362546 |
| D7 | "Fixed BassMusicInterface to allow music files loaded from PAK" + BASS stream support rework (`BASS_StreamCreateFile(TRUE, aData …)`, `mMusicLoadFlags`) | `BASS_StreamCreateFile(FALSE, theFileName.c_str(),0,0,0)`; `BASS_MusicLoad(…FALSE, c_str,0,0,BASS_MUSIC_LOOP)` / `BASS_MusicLoad2(…FALSE, c_str,0,0,0x204,0)` | LoadMusic 0x58e780: ext-split `find_last_of('.')`, wav/ogg/mp3 branch calls `[gBass+0x94](0, c_str, 0,0,0)`; else branch p_fopen/read block then `[gBass+0x88](0, c_str, 0,0,4)` / `[gBass+0x8c](0, c_str, 0,0,0x204,0)`, mVersion2 = byte[gBass+8], buffer freed unused (exactly the 1.33 text) | ev_2cd6835571e5af4bc188ba159f442bc67b0e51a030fef9f1d4c95a79c757f9b5 |
| D7b | BASS API strings must exist in 1.33/1.34 | — | "BASS_StreamCreateFile", "BASS_MusicLoad", "BASS_StreamFree", "BASS_SampleLoad/Free/SetInfo/GetInfo/GetChannel/Stop" all present (a prior-session note claiming StreamCreate* absent was wrong) | ev_789898eb940a9bbc2cb323889b598fc6ec38f934f5bb06f9b0dee1da9730b248; ev_419c42272e5f212bb94e196ac35d5c87993f063f1e04e9526d3434eab863dcaa; ev_2e99b8c914666309020931e075f3da5584e02dcd548c90d5df4fece7adda0031; ev_0d78078065a0a909068d8b62e4ae8803635444e8c2aa308b686565d3a4801dee |
| D8 | "Fixed Dialog buttons to look in String Database for ID_YES, ID_NO" | hard-coded DIALOG_YES_STRING etc. | "ID_YES": 0 hits; "ID_OK": 0 hits | ev_b48c65e427bb88bf7ba0fd461dc16e69e544f3e9c250f8b561b9f7f9676f02b7; ev_4901de31a5e67b1b80f834546186570d21c54767a8b5f67d454221003c2b4abb |
| D9 | "Fixed MouseUp() bug in ButtonWidget" (MarkDirty() moved before ButtonDepress) | MarkDirty() after | binary keeps 1.33 order (prior session) | phase2_handoff.md |
| D10 | (lower bound) Widget::ShowFinger NULL-checks mWidgetManager since ≥1.30 | mWidgetManager==NULL → return | slot 38 = 0x521530 tests `[this+0x10]`, then SetCursor(1/0) via 0x518a40 | ev_b4bbfbd457dd6c7b45ffa2d65d19a6a790d2f692473035dd967ba028d7d50cc6 |

Not a discriminator: D3DENUM flag value. 0x4e4c40 = D3D8 adapter enumeration;
`GetAdapterIdentifier(0, 2, &id)`; `D3DENUM_NO_WHQL_LEVEL = 0x00000002L` and the call site are in
D3D8Helper.cpp (line 194 / line 244) in **both** baselines — identical in 1.33 and 1.34 (file not in
the 1.34 diff). Resolved: matches source, no version signal.

### 1.34 changed-file list (baseline diffs, for reference)
source/: PakInterface.cpp/.h, BassLoader.cpp/.h, BassMusicInterface.cpp, ButtonWidget.cpp, Common.cpp,
D3DInterface.cpp, DDImage.cpp, DDInterface.cpp, Dialog.cpp, EditWidget.cpp, Graphics.cpp,
HyperlinkWidget.h, PropertiesParser.cpp, SexyAppBase.cpp, XMLParser.cpp.

## 2. Sexy::Image — the one structural delta (game-specific extension)

- Binary Image vtable 0x60592c has **21 slots**; baseline 1.33 and 1.34/HEAD Image.h declare **17**
  virtuals (only 77e4c5f adds `mNumTotal`, no virtuals). Next word after slot 20 (0x4d5320) is
  0x617b48 = COL of the following vtable (MemoryImage) → table length 21 confirmed.
  Evidence: ev_ea174085529ca6695ad636f4606fd82fbc046b648d101a2e7272210e49a17604a.
- The 4 extra virtuals occupy slots 17..20 (after StretchBltMirror). Arg widths and base stubs:

| slot | base Image stub | `ret` width | args (dwords) | DDImage override |
|---|---|---|---|---|
| 17 | 0x4d5300 | 0x38 | 14 | 0x4d2130 |
| 18 | 0x4d5310 | 0x30 | 12 | 0x4d21a0 |
| 19 | 0x4d52e0 | 0x24 | 9 | 0x4d2220 |
| 20 | 0x4d5320 | 0x2c | 11 | 0x4d2270 |

  Base stubs are no-ops returning 0. Evidence (batch): ev_ebdcc17f42b4870e053b124e7eef8d7bbe14b9c16c5f07c7bfa0359141b94b75 (stubs+bodies), ev_d53a9b9d23856c400420975dbda1c6345141eef7825920912ead3a5a4fec0549 (instructions),
  ev_a0cb3c65c1bddbfeddda39d4e7b43ea82cd89a3b409e42421aabda215ba3e02a (vtable/COL).
- DDImage overrides: all set `theImage->mDrawn = true` (+4), require `Check3D(this)`
  (0x4b8380: `mDDInterface->mIs3D && mSurface == mDDInterface->mDrawSurface`; mDDInterface +0x6c,
  mIs3D +0x38, mDrawSurface +0x68, mSurface +0x70) and run only in 3D mode; slots 17/18 also call
  `this->vtable[30]` (0x4bdb50) first, then D3D helpers:
  17 → FUN_004b3c60 (→ FUN_004b3d60, matrix/quad core), 18 → FUN_004b3ce0 (→ FUN_004b4110),
  19 → FUN_004b42c0 (→ FUN_004b4330), 20 → FUN_004b4dd0 (→ FUN_004b4e50). All four helpers open with
  `PreDraw()` (0x4afe10) and push float params; 0x4b3d60 takes a matrix-like struct.
- **Names of the 4 extras: unknown.** No symbols/PDB; they are not in any header in `sexy/`
  (1.33, 1.34, HEAD); semantics = extra D3D-only draw primitives used by this game build.
  Phase-2 rule: record as unknown, do not guess.

## 3. RTTI / "novtable" question (cUnit, cTransfer, cBaseStone, cHeroControls, sButton)

All five have TD + CHD + BCA, no COL, no vftable. Two control cases with the *same* footprint exist in
this binary:

| class | TD (name read) | CHD (sig/attrs/nbases/pBCA) | vftable | conclusion |
|---|---|---|---|---|
| Sexy::GraphicsState | `.?AVGraphicsState@Sexy@@` | 0/0/1/0x617a2c | none | source: fields only, **non-polymorphic** (base of Graphics) |
| PakInterfaceBase | (registry `.?AVPakInterfaceBase@@`) | 0/0/1/0x61874c | none | source: **all-pure interface** with inline defaults; vftable simply never referenced/emitted |
| cUnit | `.?AUcUnit@@` | 0/0/5/0x614aa8 | none | `.?AU` = struct; base cBoundInstance |
| cTransfer | `.?AUcTransfer@@` | 0/0/1/0x6146f4 | none | struct; no bases |
| cBaseStone | `.?AUcBaseStone@@` | 0/0/9/0x615c6c | none | struct; base cRollingItem |
| cHeroControls | `.?AUcHeroControls@@` | 0/0/1/0x614c44 | none | struct; no bases; 2nd base of cHero @+552 with no secondary vtable → no virtuals of its own |
| sButton | `.?AUsButton@@` | 0/0/2/0x61648c | none | struct; base sObject |

Evidence: TD names ev_219ebd5b…, ev_b65a5e13…, ev_8f472443…, ev_102a1692…, ev_135b20b0…, ev_db35e111…,
ev_f0c6ccfc7d782bd927f2065514d6646142b910b25d1a8c66677827f7f1a51221 (raw TD layout:
`pVFTable=0x5ed618, spare=0, name inline at +8`); CHDs ev_6bf46b10…, ev_7d09ed04…, ev_e29f4fa3…,
ev_d86bdbfd…, ev_9e03367c…, ev_7df87621…, ev_35ad51e6…, ev_09e47340…; Graphics BCA→BCD→GraphicsState
(BCD @0x617a50: pTD=0x629e04 (Graphics), mdisp 0, pdisp -1, vdisp 0, attrs 0x40, pCHD=0x6179e4)
ev_f313193978bc7c162216d66475ff4bb6fa2eb6cbb0ea67ac5761f12eac2a80e0.

Result: "no vftable" does **not** imply `__declspec(novtable)` — this binary produces the identical
footprint for a non-polymorphic class (GraphicsState) and for an all-pure interface whose vftable is
never emitted (PakInterfaceBase). The novtable hypothesis is therefore unnecessary and not
confirmable; for cHeroControls the missing secondary vtable rules out virtuals. For cUnit, cTransfer,
cBaseStone, sButton: virtual-ness is **indeterminate** (most likely non-polymorphic structs, matching
the `.?AU` descriptors), label **inference**.

Supporting scan: no `_purecall` (0x5c564e) slots in the primary vtables of cInstance (ev_9a04c888…),
cDynamic (ev_8ac7f795…), cBoundInstance (ev_7ae135f5…), cActionUnit (ev_ddad20bc…), cBox
(ev_95b8ef8f…), cKinematic (ev_7165026c…), cProto (ev_e70903de…), cLaunchStone (ev_33f00c8c…),
sObjButton (ev_1ac89f57…), sObjCheckbox (ev_c0f87273…), cHero (ev_49ee453c…), cRollingStone
(ev_41c78a69…) — none of these classes is abstract at the recovered level.

## 4. Per-class body spot-checks (this session)

Batch of 16 slot-0 (dtor/entry) probes, ev_d4e2eefda4689ff7db1537173881f0ec5c1cb80925d9552a873800cec92aca12:

| vtable | slot 0 | shape |
|---|---|---|
| ButtonListener 0x609264 | 0x480c50 | overload forwarder `ButtonPress(theId,theClickCount){ButtonPress(theId);}` → `[vptr+4](theId)` — matches header (7 virtuals, pair reversed); [1] = 0x521650 empty 1-arg stub |
| D3DTester::TestException 0x605a80 | 0x4ac6a0 | generated dtor destroying a std::string @+0x10; same function used by ResourceManagerException (ICF); [1] = 0x5c2e3e watching `what()` |
| DSoundInstance 0x60a738 | 0x58d9e0 | scalar deleting dtor → 0x58da10 |
| DescParser 0x6082dc | 0x4fb400 | [1] 0x4fb420, [2] purecall handle-command, [3] 0x4fb340 dtor — matches header order (Error, Dereference, HandleCommand=0, ~DescParser) |
| Dialog 0x60966c | 0x522af0 | scalar deleting dtor → 0x522b20 |
| DialogButton 0x6098ec | 0x521c30 | scalar deleting dtor → 0x521c60 |
| DialogListener 0x609284 | 0x5215c0 = `ret` | both slots = same empty stub (header: two inline-empty methods; ICF) — vt dump `c0155200 c0155200` ev_8eb2eb55… |
| Font 0x605a8c | 0x4d22e0 | scalar deleting dtor → 0x4d2330 |
| FontData 0x605ae4 | 0x4d5f80 | override (big body, parsed strings); [1] inherited 0x4fb420; [2] 0x4d63d0 |
| MemoryImage 0x605984 | 0x4da810 | scalar deleting dtor → 0x4dab10 |
| MusicInterface 0x60a7cc | 0x591020 | scalar deleting dtor → 0x591050 |
| ResourceManager::BaseRes / SoundRes 0x6082a0/0x6082b8 | 0x4f5290 | shared dtor → 0x4f5070 |
| ResourceManager::FontRes 0x6082c4 | 0x4f52c0 | dtor → 0x4f5410 |
| ResourceManager::ImageRes 0x6082ac | 0x4f51d0 | dtor → 0x4f52f0 |
| SoundInstance 0x60a6b8 | 0x58b680 | dtor stores `Sexy::SoundInstance::vftable`, then optional free; [1] = purecall 0x5c564e |
| SoundManager 0x60a6ec | 0x58b640 | dtor stores `Sexy::SoundManager::vftable`, then optional free; [1] = purecall 0x5c564e |

Single-slot class dtors (worklist + probes): D3DInterface 0x4af870 (→ 0x4af8b0), DDInterface
0x4ac8e0, Graphics 0x4d2550, NativeDisplay 0x4d4b20, HTTPTransfer 0x4f0380, XMLParser 0x4e9530
(→ 0x4e9560 stores `Sexy::XMLParser::vftable`, frees member strings) ev_42240892…; D3DTestImage
0x4b5920, D3DTester 0x4b6090, Buffer 0x4f49a0, BASS_INSTANCE 0x58e300, FMOD_INSTANCE 0x58fae0,
ActiveFontLayer 0x4d9090, DataElement 0x4d5340 (all prior session).

## 5. Anchor globals / members learned this session (useful for later phases)

- `gSexyAppBase` = 0x62f2f0 (`mPhysMinimized` @+0x4d0) — from PreDraw 0x4afe10.
- `gD3DInterfacePreDrawError` = 0x62f259 (written 1/0 by PreDraw).
- `gBass` (BassLoader instance) = 0x62f534; resolved fn ptrs: BASS_MusicLoad @+0x88,
  BASS_MusicLoad2 @+0x8c, BASS_StreamCreateFile @+0x94; `mVersion2` @+8.
- D3DInterface members: `mDDSDrawSurface` @+0x14, `mD3DDevice` @+0x20, `mSceneBegun` @+0x3c;
  `PreDraw` = 0x4afe10; IDirect3DDevice7 vtable offsets seen: +0x14 BeginScene, +0x20 SetRenderTarget,
  +0x50 SetRenderState, +0x94 SetTexture (D3D7, asm `D3DInterface.h`: `LPDIRECT3DDEVICE7 mD3DDevice`).
- DDImage: `mDDInterface` @+0x6c, `mSurface` @+0x70; `mDDInterface->mIs3D` @+0x38,
  `mDDInterface->mDrawSurface` @+0x68; `Check3D(DDImage*)` = 0x4b8380.
- PakInterface (global-scope class): FOpen(char*) 0x589a30/0x58a410, FSeek/FTell/FRead 0x58a6b0,
  FGetC 0x58a730, UnGetC 0x58a790, FGetS(wchar stub) 0x589a40, FGetS(char) 0x58a7d0 (slot map derived
  from the 1.33 header order with MSVC reverse-overload rule; slot 8 = 0x589a40, slot 9 = 0x58a7d0).
- Widget: `mWidgetManager` @+0x10; SetDisabled slot 37 = 0x521440; ShowFinger slot 38 = 0x521530;
  GetColor slots 35/36 = 0x5212e0/0x521270.

## 6. File/class location mapping used in NOTES §3

All 49 "Sexy" classes resolve to framework headers: PakLib/PakInterface.h (PakInterface,
PakInterfaceBase); ActiveFontLayer → ImageFont.h; BASS_INSTANCE → BassLoader.h; BassMusicInterface →
BassMusicInterface.h; Buffer → Buffer.h; ButtonListener → ButtonListener.h; ButtonWidget →
ButtonWidget.h; D3DInterface/TextureData → D3DInterface.h; D3DTestImage/D3DTester/TestException →
D3DTester.h; DDImage → DDImage.h; DDInterface → DDInterface.h; NativeDisplay → NativeDisplay.h;
DSoundInstance → DSoundInstance.h; DSoundManager → DSoundManager.h; DataElement/ListDataElement/
SingleDataElement/DescParser → DescParser.h; Dialog/DialogButton → Dialog.h; DialogListener →
DialogListener.h; FMOD_INSTANCE → FModLoader.h; FModMusicInterface → FModMusicInterface.h; Font/
SysFont → Font.h/SysFont.h; FontData → ImageFont.h; Graphics/GraphicsState → Graphics.h;
HTTPTransfer → HTTPTransfer.h; Image → Image.h; MemoryImage → MemoryImage.h; ImageFont → ImageFont.h;
MusicInterface → MusicInterface.h; ResourceManager + nested *Res + ResourceManagerException →
ResourceManager.h; SexyAppBase → SexyAppBase.h; SoundInstance/SoundManager → SoundManager.h;
Widget → Widget.h; WidgetContainer → WidgetContainer.h; WidgetManager → WidgetManager.h; XMLParser →
XMLParser.h.

## 7. Coverage & limits (Phase 2)

- Covered: all 49 Sexy classes vs the b2daf5a layout (slot counts + direct bases), 10 discriminator
  points, ~20 method bodies, the Image extra-virtuals delta, RTTI footprint analysis for the 5
  no-vtable classes.
- Not covered: a full file-by-file diff of the framework tree against b2daf5a (only the files needed
  for discriminators were diffed); float/ILP-level body equivalence; adjustor thunks (Phase 8);
  exact names of the 4 Image extras (no symbols; treated as unknown).
- The `sexy/` repo is a **personal** framework repo: b2daf5a "Init commit" (2009-08-10) ≈ 1.33 state,
  b67671a "1.34 branch merge into trunk" (2009-08-11) = 1.34 baseline; working tree = 1.34 + personal
  patches (plus later commits, e.g. 77e4c5f). The "1.33" labeling of b2daf5a is supported by the
  1.34 changelog content and by `docs/SexyAppBase_1_33_Code_Reference.chm` being added in the merge.
- Note on `recon/phase2_handoff.md`: its FGetS label ("0x58a790 XOR") is wrong — 0x58a790 is UnGetC
  (slot 7); the XORing FGetS(char*) is 0x58a7d0 (slot 9). Its "no BASS StreamCreate* strings" note is
  also wrong (see D7b).
