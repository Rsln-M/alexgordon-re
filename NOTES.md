# AlexGordon.exe Reconstruction: Project Notes

> Persistent memory for the agent. Read this first every session. Update it before finishing.

Host follow-up 2026-11-09: user cloned to CachyOS; current asset root is
`/home/ruslan/Alex Gordon v1.0.3 RUS`. See ENVIRONMENTS.md and ignored
`.environment.local`; historical WSL paths/tool availability are host-specific.
Current B8g automated handoff — 2026-12-10: **B8g** automated verification is
**PASS** on `work` profile (`path-b8`); **B8g** and **B8** remain `IN PROGRESS`
pending user desktop visual/audible sign-off and Android phone acceptance
([b8g_device_acceptance.md](recon/b8g_device_acceptance.md)). Added B8g4 fixes:
removed bogus `ready_enemies` (`EntrancePhase::Open`) gate in `level_session.cpp`
that froze all B8c2/B8c3/B8d enemies/hazards/effects (fixing `map1-3` fishes
not moving or falling on defeat), fixed `distance == 0 && bob_amp != 0` vertical
bobbing in `enemies.cpp`, sorted `cStair` rope chains by parent `cFolder` `tag 48`
(`1=X`, `2=Y`) and used `GetCenter()` (`+0x70`) in `cStair::Draw` (`0x474f80`),
and implemented `cHero::UpdateOnStair` (`0x41e010`, `0x41dc70`) vertical rope
pendulum swinging + horizontal/diagonal rope traversal/sag + swing-jump momentum.
Desktop build PASS (`0` warnings), focused B8g4 CTests PASS, `15/15` Android
importer PASS, offline Android APK `versionCode 8 / 0.1-b8g4` built and verified
(`b7b_verify_apk.py` + `apksigner verify` PASS). See §11.60 and
`recon/b8g_results.md`.
Historical B8f completion — 2026-12-09: B8f DONE on `work` profile (`path-b8`).
RU/EN localization (`localization_core`), `settings.agc` v1/v2 `Language` toggle,
Overworld (`FlowScreen::Overworld`), Island Shop (`shop_core`, `FlowScreen::Shop`,
`PortableSave` v3), Level-Complete tally, Controls, Credits, and Ending (`final0..6`)
are implemented and verified (`76/76` CTest PASS, `0` build warnings). See §11.59
and `recon/b8f_results.md`. **B8g** is next pending user go-ahead.
Historical B8e completion — 2026-12-09: B8e DONE on `work` profile (`path-b8`).
Spatial audio attenuation/panning (`0x4964d0`/`0x496b60`), `music_fade`,
continuous `HERO_WATER_IDLE`/`HERO_AIR_CHARGE` loops (`0x413900`/`0x496c80`),
and remaining `cat.ini`/water-entry cues (`HERO_STAIR`, `HERO_ROPE`,
`HERO_AIR_WARNING`, `HERO_WATER_DROP`) are implemented, wired into
`LevelSession`/`GameplayAudio`/`hero_main.cpp`, and verified (`74/74` CTest
PASS, `0` build warnings). See §11.58 and `recon/b8e_results.md`. **B8f** is
next pending go-ahead.
Historical B8d completion — 2026-12-09: B8d DONE on `work` profile (`path-b8`).
All B8d visual effect & particle families (`cSkewTile` `204`, `cWaterfall` `205`,
`cBlinkLight` `210`, `cEffectSource` `214`, `cBubbleSource` `1120`,
`cWaterCaustic` `1127`, `ParticlePool`, and B8c2/B8c3 deferred bursts) are
registered and implemented in `effects_core`, integrated into `LevelSession` /
`hero_main.cpp`, and verified (`74/74` CTest PASS, `0` build warnings). See §11.57
and `recon/b8d_results.md`. **B8e** is next pending go-ahead.
Historical B8c3 completion — 2026-12-09: B8c3 DONE on `work` profile (`path-b8`).
All 7 World 1–5 hazard/trap/lose families (`cSpike` `206`, `cPressUnit` `1110`,
`cRollingStone` `1111`, `cRollingBarell` `1112`, `cTrap` `1113`, `cMine` `1124`,
`cLoseTrigger` `1126`) are registered and implemented in `hazards_core`,
integrated into `LevelSession` / `GameplayAudio`, and verified (`72/72` CTest
PASS, `0` build warnings). `cCannon` (`1115`) and `cLaunchStone` (`1123`)
confirmed unused. See §11.56 and `recon/b8c3_results.md`. **B8d** is next
pending go-ahead.
Historical B8c2 completion — 2026-12-09: B8c2 DONE on `work` profile (`path-b8`).
Non-turtle `cWarrior` (`1107`, `267` instances), `cFishWarrior` (`1119`, `141`),
`cBombBird` (`1122`, `34`), `cBullet`, and generalized `cDynamicCoin` (`1118`)
drops are implemented in `enemies_core`, integrated into `LevelSession` /
`GameplayAudio` / `PortableSave`, and verified (`70/70` CTest PASS, `0` build
warnings). See §11.55 and `recon/b8c2_results.md`. **B8c3** is next pending go-ahead.
Historical B8c1 completion — 2026-12-09: B8c1 DONE on `work` profile (`path-b8`).
All 7 interactive platform/surface/jumpad/box/stair families (`208`, `209`, `1101`,
`1102`, `1109`, `1116`, `1117`) are decoded, integrated into `LevelSession` /
`HeroSimulation` / `GameplayAudio`, and verified across all 51 maps; full
`68/68` CTest PASS (`0` warnings). See §11.53 and `recon/b8c1_results.md`.
B8c2–B8g remain queued (`B8c2` next).
> Rule: every fact needs an address or evidence ID. Otherwise label it **inference** or **unknown**.

## 0. Target

| Item | Value |
|---|---|
| Binary | `~/re/alexgordon/AlexGordon.exe` (read-only, never modify) |
| Format | PE32, i386, GUI, 2,297,856 bytes |
| SHA-256 | `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b` |
| Image base | `0x400000` |
| Entry point | `0x5c4f92` |
| Toolchain | MSVC 2005 (linker 8.0), static CRT + STL, built 2008-06-16 |
| Framework | PopCap SexyAppFramework, **pre-1.34 generation, but NOT the 1.33 header verbatim**: the binary's `SexyAppBase` is the 1.33 header's layout **with four extra bytes at +0x564** (every member from `mDemoLength` to `mResourceManager` is shifted by +4) and a different tail order. **Label: between 1.30 and 1.33** (the 1.33 header is the closest source, not an exact match). One game-side structural delta: `Image` +4 virtuals — see §3 and F-016/F-058/F-070. (F-045's `SexyAppBase` delta was **retracted** in Phase 4b: the two dialog callbacks exist, in the secondary `DialogListener` sub-vtable) |
| Analysis engine | Ghidra 12.1.4 via REA |
| Packed? | No |
| Game data folder (read-only) | `/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS/data` |

Recon report: `recon/AlexGordon-recon.md`
Framework reference: `sexy/` = **personal** SexyAppFramework repo (not upstream): `b2daf5a` "Init commit" 2009-08-10 = pre-1.34 state (used as the **1.33 baseline**), `b67671a` "1.34 branch merge into trunk" 2009-08-11 = **1.34 baseline**; working tree = 1.34 + personal patches. Always compare via `git -C sexy show <rev>:<path>`. Check `PopCap Framework License.txt` before reusing code.

## 1. Phase status

| Phase | Description | Status | Date | Notes |
|---|---|---|---|---|
| 0 | Recon (compiler, packing, imports, strings) | DONE | 2026-10-16 | See recon report |
| 1 | Class map from RTTI/vtables | DONE | 2026-10-16 | 207 classes, 243 vtables; table in §2 |
| 2 | Framework diff against `sexy/` | DONE | 2026-10-19 | 49/49 Sexy classes checked: 47 match 1.33-generation framework, Image modified (+4 virtuals, fork), DDImage uses them; 8 1.34 discriminators verified in the binary (D1-D8), D9 unverified (no evidence ID), D10 a lower bound only → §3; evidence export `recon/phase2_evidence.md` |
| 3 | Loose-file inventory + game formats (no .pak exists) | DONE | 2026-10-19 | 2,364 files/95.6 MiB inventoried; PAK path compiled but unused (falls back to `fopen`); formats documented: `.ini`, font `.txt`, `data.xml`, `Resources.dtm` (+`Resources.xml` source; full recursive module tree + type→class factory), `.map`, `.wrf`, `profile.dat`, `highscore.dat`, `record.dat`, `.dmo`, `vhw*.dat`, `data.txt` → §4, `recon/phase3_formats.md`, `recon/phase3_handoff.md` |
| 4 | WinMain / GameApp / sMain / resource loader | DONE | 2026-10-19 | Entry 0x5c4f92 → `__tmainCRTStartup` 0x5c4db2 → **WinMain 0x481460** (109 B, 4 args) → `new GameApp` (`operator new(0x698)` = sizeof) → ctor 0x47f2f0 → slots 49/48/17. **GameApp overrides exactly 6 SexyAppBase virtuals: slots 16, 17, 22, 49, 81, 82**. Primary vtable = 7 `ButtonListener` + **90 own** = 97 slots = 92 declared virtuals − 2 `DialogListener` overrides, which live in the secondary sub-vtable (`0x6002cc` = `[0x50b9d0, 0x50ba20]`); F-045 retracted in Phase 4b. Slot 17 is the scalar deleting dtor ⇒ WinMain ends `delete gGameApp`. `mWantFMod` is never set → BASS (**medium-high**; game folder ships `bass.dll`, no `fmod.dll`). `sMain` = 0xBC B, strings at +0x68/+0x84/+0xA0, ints at +0x60/+0x64. Loader chain 0x48a5d0 / 0x48d670 / 0x48d6d0 / 0x48d3e0 / 0x48d5a0 / 0x48e0f0 / 0x48dfe0 / 0x4945f0 reconstructed into `src/`. Evidence: `recon/phase4_evidence.md`, `recon/phase4b_corrections.md` |
| 4c | Fix-up of `src/` (defect list from the Phase 4 review) | DONE | 2026-10-19 | 9 defects fixed: loader root retyped (a LIST, not an sObject), `ResVector` deleted (real `std::vector`/`std::string` + size assertions), `mProdName` fixed, the two string helpers reconstructed with their real inputs, `delete theApp;`, globals renamed to `unk_<address>` and merged, compile errors fixed, the double `PostLoad` fixed (slot 13 vs slot 2), `mName` corrected to +0x04. `src/framework/` = a verbatim copy of `sexy133` (1.33) + the four fork virtuals in `Image.h`. Export `recon/phase4c_corrections.md` |
| 4d | Verification round on `src/` (no new RE except where noted) | DONE | 2026-10-20 | The 0x628b04 branch sense settled (F-050 was inverted), `0x480af0` shown to be an APPEND, the +0x341 test shown to RETURN, vector element types retyped to pointers, the factory's hard-coded ctor addresses replaced by sized stub classes, the doubled bar block made explicit, `CFade`'s base chain read from the RTTI, the 0x800 scratch buffer proven sufficient, F-048 corrected, and F-058 written out in full (SexyAppBase layout: first divergence +0x5A8, `sizeof` 0x638). Export `recon/phase4d_corrections.md` |
| 4e | Step 0: tidy F-058 and `src/` before Phase 5 (register-alias re-run of the layout diff; `src/framework/SexyAppBase.h` patched to the binary; `src/GameApp.*` de-`unk_`'ed) | DONE | 2026-10-20 | The alias-aware re-run of `tools/sexyappbase_layout_diff.py` (844 instructions, `this` tracked in ECX/EDI/ESI/EAX and the stack slot EBP-0x154) raises the confirmed members below +0x5A8 from **112/156 to 123/156** and finds `mWidgetManager` (+0x320), `mTabletPC` (+0x36A) and `mResourceManager` (+0x62C) after all. The divergence is NOT a width mismatch: it is **four extra bytes at +0x564** (proven by six constructor constants) → F-058 rewritten, F-070 added, the `ZYLOM` claim retracted (F-071), the `_ITERATOR_DEBUG_LEVEL` note corrected (F-072). `src/framework/SexyAppBase.h` patched (member names kept, offsets shifted) + layout assertions; `src/GameApp.h/.cpp` now use the real member names. Export `recon/phase4e_corrections.md` |
| 5a | sXxx toolkit foundation: `sObject` (all 17 vtable slots), the `.dtm` block B/C readers, `sSprite` + the SPRITE branch of the property dispatcher | DONE | 2026-10-20 | `sObject`'s layout **corrected** (+0x20..+0x2C are four ints, NOT a children vector — F-065); all 17 slots disassembled and named (F-066); blocks B/C reconstructed with their entry structures and the two global tables (F-067); `sSprite` reconstructed with its 19 slots and the SPRITE branch of the dispatcher (F-068, F-069). Export `recon/phase5a_evidence.md` |
| 5b | `sMenu`, `sDialog`, `sText`, `sButton`/`sObjButton`/`sObjCheckbox`, `sEditBox`, `sListBox`, `sObjectBar` + the MENU/DLG/TEXT/BTN/UNKN branches of the dispatcher | NOT STARTED | | |
| 6 | Menus and dialogs (CBaseMenu, CBaseDialog, CMainMenu, CMapMenu, …, CFade, cGame) | NOT STARTED | | |
| 7 | Map loader (`.map`/`.wrf`, cProto/cContext/cInstance tree) + remaining game classes in frequency order | NOT STARTED | | |
| 8 | Hero and enemies (cHero + cHeroControls, cKinematic/cActionUnit/cUnit, cEnemyUnit and subclasses) | NOT STARTED | | |
| 9 | Water / particles / saves (cWater*, cParticleSystem, cEmitterInterface, profile/highscore/record `.dat`) | NOT STARTED | | |
| 10 | Build in Windows VM + verification | NOT STARTED | | |

Status values: `NOT STARTED` / `IN PROGRESS` / `DONE` / `BLOCKED`.
Phase map change 2026-10-19: old 5-9 (coins/hazards/hero/menus/world) replaced by the
five-phase plan above. Phase numbering below is the revised one.

### 4a. Reconstruction progress in `src/` (updated after every phase)

| file | contents | status |
|---|---|---|
| `src/SexyPrelude.h` | framework forward declarations + verified `SexyAppBase` member offsets | skeleton |
| `src/stubs.h` | declaration-only stubs for every sXxx / game class not yet reconstructed + named globals | declarations only |
| `src/ResourceLoader.h/.cpp` | `ResVector<T>`, `ResDtmHeader`, `ResIndexRecord`, `ResModuleRecord`, `ResProperty`, `sObject`, `sMain`, `sSprite`, the whole loader chain + factory + **the `.dtm` block B/C readers** | **reconstructed** (blocks B/C done in Phase 5a) |
| `src/GameApp.h/.cpp` | `Sexy::GameApp`: ctor, dtor, and the 6 overrides | **reconstructed** (helpers stubbed); Phase 4e: the SexyAppBase members are now reached by their **real names** (`mLoadingFailed`, `mCompletedLoadingThreadTasks`, `mProductVersion`, `mShutdown`, `mResourceManager`, `mDebugKeysEnabled`, `mAutoEnable3D`) |
| `src/Main.cpp` | `WinMain` | **reconstructed** |
| `src/GameStubs.cpp` | the globals no other unit owns (0x62F223, 0x62F8BC, 0x62F8C0) | definitions only |
| `src/framework/` | **copy of `sexy133/source/SexyAppFramework` + `PakLib` (b2daf5a, the 1.33 baseline)** + the four fork virtuals in `Image.h` (slots 17..20) + the Phase-4e member-layout patch in `SexyAppBase.h`; `README.md` lists every edit | framework, not reconstruction |

## 2. Class table (Phase 1 — recovered from RTTI/vtables)

207 classes recovered from MSVC RTTI: **243 vtable instances** (30 classes have
secondary vtables from multiple inheritance), 243 Complete Object Locators, 207
Class Hierarchy Descriptors / Base Class Arrays / Type Descriptors; 6,058 vtable
slots total. Every one of the 243 vtables resolved COL → TypeDescriptor → class
(no unresolved entries). "Methods" = consecutive code-pointer slots of the
*vtable instance(s)*; the primary vtable is the one whose COL has offset=0 and
cdOffset=0. "(+N)" = N secondary vtables; per-class offset detail in
`tools/class_table_final.json`.

Category: `Sexy` = framework code (name matches `./sexy` source tree);
`Lib` = CRT/STL/ImageLib (identified only, not reconstructed — project rule 3);
`Game` = game code. Note: game classes are compiled **inside namespace Sexy**
(same convention as 1.34 demos, e.g. `sexy/source/demos/Demo3/Board.h`), so the
`Sexy::` prefix alone does not mean framework.
Status: rows are `identified` by default; classes whose bodies were reconstructed
carry the status shown in the table. Phase 4 reconstructed `WinMain`, `Sexy::GameApp`,
`sObject`, `sMain` and the `Resources.dtm` loader; all other rows are still
`identified` (see §4a for what exists in `src/`).

Evidence key: **L** = label inventory `ev_373202eec5977bd2b04683778a67f89298c279569ecd0c095c448e89e65c8fbb`
(list_names, 53,002 entries); **V** = vtable-region bytes `ev_0f593dd1705e13859c7ced403cb79aaa7dbd6e1179104d125e259af81765a0a3`,
`ev_880b2282bac900a1e42b09990056b82592eb94892907775e460309457075f3d3`, `ev_89bbcb40fb08b6e9986bb84ec6015db9996aae21a4134953efd51a34a7adf1ad`;
**R** = RTTI-structure bytes `ev_221f6c9a5fb1da8325429e34822d2fe73faac7b31cd4c62448d2ef00cdcc47e7`.
Spot verification on cHero (fresh reads match the offline walk byte-for-byte):
COL `ev_70442f03d6e29dcfbd72ce0e1a1cbca978a6ba591ad40e254284aeecdd3534bf`,
CHD `ev_ee58ed2b94ef6be94c573169ef80be60541daa528dc6a613669cbd54e2202605`,
vtable `ev_8bddcb0b623ba076fdbfb473d86a63b63114d3885fd615dac5ee8c3188cea462`.

| Class | Category | Vtable addr | Methods | Base class (direct) | Status | Evidence |
|---|---|---|---|---|---|---|
| ImageLib::Image | Lib | 0x609b64 | 1 | none | identified | LVR |
| PakInterface | Sexy | 0x609b74 | 14 | PakInterfaceBase | identified | LVR |
| PakInterfaceBase | Sexy | none | - | none | identified | LVR |
| Sexy::ActiveFontLayer | Sexy | 0x605af8 | 1 | none | identified | LVR |
| Sexy::BASS_INSTANCE | Sexy | 0x60a7c0 | 1 | none | identified | LVR |
| Sexy::BassMusicInterface | Sexy | 0x60a824 | 20 | Sexy::MusicInterface | identified | LVR |
| Sexy::Buffer | Sexy | 0x608224 | 1 | none | identified | LVR |
| Sexy::ButtonListener | Sexy | 0x609264 | 7 | none | identified | LVR |
| Sexy::ButtonWidget | Sexy | 0x6097c4 | 73 | Sexy::Widget | identified | LVR |
| Sexy::CBaseDialog | Game | 0x60233c (+2) | 78 | Sexy::Dialog, sListener | identified | LVR |
| Sexy::CBaseMenu | Game | 0x6024b4 (+1) | 73 | Sexy::Widget, sListener | identified | LVR |
| Sexy::CDialogBuyLevel | Game | 0x60263c (+2) | 78 | Sexy::CBaseDialog | identified | LVR |
| Sexy::CDialogClearScore | Game | 0x6027b4 (+2) | 78 | Sexy::CBaseDialog | identified | LVR |
| Sexy::CDialogControls | Game | 0x60299c (+2) | 78 | Sexy::CBaseDialog | identified | LVR |
| Sexy::CDialogDelete | Game | 0x602c8c (+2) | 78 | Sexy::CBaseDialog | identified | LVR |
| Sexy::CDialogDublicate | Game | 0x602e04 (+2) | 78 | Sexy::CBaseDialog | identified | LVR |
| Sexy::CDialogExit | Game | 0x602f7c (+2) | 78 | Sexy::CBaseDialog | identified | LVR |
| Sexy::CDialogGameMenu | Game | 0x603114 (+2) | 78 | Sexy::CBaseDialog | identified | LVR |
| Sexy::CDialogHighscore | Game | 0x6032e4 (+2) | 78 | Sexy::CBaseDialog | identified | LVR |
| Sexy::CDialogKeyChange | Game | 0x602b14 (+2) | 78 | Sexy::CBaseDialog | identified | LVR |
| Sexy::CDialogName | Game | 0x60366c (+2) | 78 | Sexy::CBaseDialog | identified | LVR |
| Sexy::CDialogOptions | Game | 0x60384c (+2) | 78 | Sexy::CBaseDialog | identified | LVR |
| Sexy::CDialogPlayer | Game | 0x6039fc (+2) | 78 | Sexy::CBaseDialog | identified | LVR |
| Sexy::CFade | Game | 0x603b74 | 70 | Sexy::Widget | identified | LVR |
| Sexy::CFinalMenu | Game | 0x604824 (+1) | 73 | Sexy::CBaseMenu | identified | LVR |
| Sexy::CGameOver | Game | 0x6002dc (+1) | 73 | Sexy::CBaseMenu | identified | LVR |
| Sexy::CLevelUp | Game | 0x6034dc (+2) | 78 | Sexy::CBaseDialog | identified | LVR |
| Sexy::CLoadLevel | Game | 0x603e24 (+1) | 73 | Sexy::CBaseMenu | identified | LVR |
| Sexy::CLoadingMenuGame | Game | 0x603cc4 (+1) | 73 | Sexy::CBaseMenu | identified | LVR |
| Sexy::CMainMenu | Game | 0x603fe4 (+1) | 73 | Sexy::CBaseMenu | identified | LVR |
| Sexy::CMapMenu | Game | 0x6042dc (+2) | 73 | Sexy::CBaseMenu, cContext | identified | LVR |
| Sexy::CShopMenu | Game | 0x6044bc (+1) | 73 | Sexy::CBaseMenu | identified | LVR |
| Sexy::CSlideMenu | Game | 0x6046e4 (+1) | 73 | Sexy::CBaseMenu | identified | LVR |
| Sexy::CWinMenu | Game | 0x60498c (+1) | 73 | Sexy::CBaseMenu | identified | LVR |
| Sexy::D3DInterface | Sexy | 0x605a24 | 1 | none | identified | LVR |
| Sexy::D3DTestImage | Sexy | 0x605a78 | 1 | none | identified | LVR |
| Sexy::D3DTester | Sexy | 0x605a2c | 1 | none | identified | LVR |
| Sexy::D3DTester::TestException | Sexy | 0x605a80 | 2 | std::exception | identified | LVR |
| Sexy::DDImage | Sexy | 0x60584c | 54 | Sexy::MemoryImage | identified | LVR |
| Sexy::DDInterface | Sexy | 0x605a34 | 1 | Sexy::NativeDisplay | identified | LVR |
| Sexy::DSoundInstance | Sexy | 0x60a738 | 12 | Sexy::SoundInstance | identified | LVR |
| Sexy::DSoundManager | Sexy | 0x60a76c | 18 | Sexy::SoundManager | identified | LVR |
| Sexy::DataElement | Sexy | 0x605ac0 | 2 | none | identified | LVR |
| Sexy::DescParser | Sexy | 0x6082dc | 4 | none | identified | LVR |
| Sexy::Dialog | Sexy | 0x60966c (+1) | 76 | Sexy::Widget, Sexy::ButtonListener | identified | LVR |
| Sexy::DialogButton | Sexy | 0x6098ec | 73 | Sexy::ButtonWidget | identified | LVR |
| Sexy::DialogListener | Sexy | 0x609284 | 2 | none | identified | LVR |
| Sexy::FMOD_INSTANCE | Sexy | 0x60a7b8 | 1 | none | identified | LVR |
| Sexy::FModMusicInterface | Sexy | 0x60a87c | 22 | Sexy::MusicInterface | identified | LVR |
| Sexy::Font | Sexy | 0x605a8c | 12 | none | identified | LVR |
| Sexy::FontData | Sexy | 0x605ae4 | 4 | Sexy::DescParser | identified | LVR |
| Sexy::GameApp | Game | 0x600144 (+1) | 97 | Sexy::SexyAppBase | **reconstructed** (Phase 4: ctor/dtor + 6 overrides) | LVR + F-044…F-050 |
| Sexy::Graphics | Sexy | 0x605a3c | 1 | Sexy::GraphicsState | identified | LVR |
| Sexy::GraphicsState | Sexy | none | - | none | identified | LVR |
| Sexy::HTTPTransfer | Sexy | 0x60821c | 1 | none | identified | LVR |
| Sexy::Image | Sexy | 0x60592c | 21 | none | identified | LVR |
| Sexy::ImageFont | Sexy | 0x605b04 | 23 | Sexy::Font | identified | LVR |
| Sexy::ListDataElement | Sexy | 0x605ad8 | 2 | Sexy::DataElement | identified | LVR |
| Sexy::MemoryImage | Sexy | 0x605984 | 39 | Sexy::Image | identified | LVR |
| Sexy::MusicInterface | Sexy | 0x60a7cc | 20 | none | identified | LVR |
| Sexy::NativeDisplay | Sexy | 0x605840 | 1 | none | identified | LVR |
| Sexy::ResourceManager | Sexy | 0x60822c | 19 | none | identified | LVR |
| Sexy::ResourceManager::BaseRes | Sexy | 0x6082a0 | 2 | none | identified | LVR |
| Sexy::ResourceManager::FontRes | Sexy | 0x6082c4 | 2 | Sexy::ResourceManager::BaseRes | identified | LVR |
| Sexy::ResourceManager::ImageRes | Sexy | 0x6082ac | 2 | Sexy::ResourceManager::BaseRes | identified | LVR |
| Sexy::ResourceManager::SoundRes | Sexy | 0x6082b8 | 2 | Sexy::ResourceManager::BaseRes | identified | LVR |
| Sexy::ResourceManagerException | Sexy | 0x6082d0 | 2 | std::exception | identified | LVR |
| Sexy::SexyAppBase | Sexy | 0x609294 (+1) | 97 | Sexy::ButtonListener, Sexy::DialogListener | identified | LVR |
| Sexy::SingleDataElement | Sexy | 0x605acc | 2 | Sexy::DataElement | identified | LVR |
| Sexy::SoundInstance | Sexy | 0x60a6b8 | 12 | none | identified | LVR |
| Sexy::SoundManager | Sexy | 0x60a6ec | 18 | none | identified | LVR |
| Sexy::SysFont | Sexy | 0x605a44 | 12 | Sexy::Font | identified | LVR |
| Sexy::Widget | Sexy | 0x60944c | 70 | Sexy::WidgetContainer | identified | LVR |
| Sexy::WidgetContainer | Sexy | 0x6095ec | 30 | none | identified | LVR |
| Sexy::WidgetManager | Sexy | 0x60956c | 30 | Sexy::WidgetContainer | identified | LVR |
| Sexy::XMLParser | Sexy | 0x608214 | 1 | none | identified | LVR |
| Sexy::cAnimSprite | Game | 0x6022ec | 19 | sSprite | identified | LVR |
| Sexy::cButtonGlow | Game | 0x60229c | 19 | sSprite | identified | LVR |
| Sexy::cEmitterInterface | Game | 0x601964 | 19 | sSprite | identified | LVR |
| Sexy::cFishArea | Game | 0x60224c | 19 | sSprite | identified | LVR |
| Sexy::cGame | Game | 0x5ffcf4 (+2) | 73 | Sexy::CBaseMenu, cContext | identified | LVR |
| Sexy::cIntroSplash | Game | 0x6004bc (+1) | 73 | Sexy::CBaseMenu | identified | LVR |
| Sexy::cMapArrow | Game | 0x601a54 | 19 | sSprite | identified | LVR |
| Sexy::cParticleInterface | Game | 0x6019b4 | 19 | sSprite | identified | LVR |
| Sexy::sSpriteCaustic | Game | 0x6021ac | 19 | sSprite | identified | LVR |
| Sexy::sSpriteEyes | Game | 0x601a04 | 19 | sSprite | identified | LVR |
| Sexy::sSpriteHorde | Game | 0x60215c | 19 | sSprite | identified | LVR |
| Sexy::sSpriteLeaf | Game | 0x6020bc | 19 | sSprite | identified | LVR |
| Sexy::sSpriteOblako | Game | 0x60206c | 19 | sSprite | identified | LVR |
| Sexy::sSpriteSkew | Game | 0x601914 | 19 | sSprite | identified | LVR |
| Sexy::sSpriteWater | Game | 0x60210c | 19 | sSprite | identified | LVR |
| Sexy::sSpriteWave | Game | 0x6021fc | 19 | sSprite | identified | LVR |
| _com_error | Lib | 0x5efa7c | 1 | none | identified | LVR |
| cActionUnit | Game | 0x5f02dc | 41 | cUnit | identified | LVR |
| cBaseStone | Game | none | - | cRollingItem | identified | LVR |
| cBirdPreset | Game | 0x5fd908 | 2 | cEnemyPreset | identified | LVR |
| cBlinkLight | Game | 0x5fd1ac | 39 | cDynamic | identified | LVR |
| cBombBird | Game | 0x5fd914 | 49 | cEnemyUnit | identified | LVR |
| cBoundInstance | Game | 0x5fd104 | 40 | cDynamic | identified | LVR |
| cBox | Game | 0x5fe884 | 41 | cUnit | identified | LVR |
| cBubble | Game | 0x5fe974 | 41 | cUnit | identified | LVR |
| cBubbleSource | Game | 0x5f0044 | 41 | cUnit | identified | LVR |
| cBullet | Game | 0x5fd9dc | 42 | cKinematic | identified | LVR |
| cCannon | Game | 0x5f00ec | 41 | cUnit | identified | LVR |
| cCheckpoint | Game | 0x5feacc | 41 | cActionUnit | identified | LVR |
| cCheckpointPreset | Game | 0x5feabc | 2 | cPreset | identified | LVR |
| cCloud | Game | 0x5feb74 | 39 | cDynamic | identified | LVR |
| cContext | Game | 0x5ffe94 | 23 | none | identified | LVR |
| cDestroySurface | Game | 0x5fe734 | 39 | cDynamic | identified | LVR |
| cDynamic | Game | 0x5efcec | 39 | cInstance | identified | LVR |
| cDynamicCoin | Game | 0x5feda4 | 42 | cKinematic | identified | LVR |
| cEffectSource | Game | 0x5fd25c | 40 | cBoundInstance | identified | LVR |
| cElevator | Game | 0x5fee8c | 41 | cUnit | identified | LVR |
| cEnemyPreset | Game | 0x5fdb00 | 2 | cPreset | identified | LVR |
| cEnemyUnit | Game | 0x5fdb0c | 49 | cKinematic | identified | LVR |
| cEntrance | Game | 0x5fefe4 | 41 | cUnit | identified | LVR |
| cEntranceFlag | Game | 0x5eff9c | 41 | cUnit | identified | LVR |
| cFallSurface | Game | 0x5fe7d4 | 42 | cUnit | identified | LVR |
| cFileImage | Game | 0x60ac14 | 10 | none | identified | LVR |
| cFishPreset | Game | 0x5fddec | 2 | cEnemyPreset | identified | LVR |
| cFishWarrior | Game | 0x5fddfc | 49 | cEnemyUnit | identified | LVR |
| cFolder | Game | 0x5efb0c | 39 | cDynamic | identified | LVR |
| cHero | Game | 0x5fce14 | 42 | cKinematic, cHeroControls | identified | LVR |
| cHeroControls | Game | none | - | none | identified | LVR |
| cInstance | Game | 0x5efbac | 39 | cTransfer | identified | LVR |
| cJumpad | Game | 0x5ff38c | 41 | cUnit | identified | LVR |
| cJumpadBack | Game | 0x5ff434 | 39 | cDynamic | identified | LVR |
| cJumpadPreset | Game | 0x5ff380 | 2 | cPreset | identified | LVR |
| cKinematic | Game | 0x5fd72c | 42 | cActionUnit | identified | LVR |
| cLaunchStone | Game | 0x5ff714 | 43 | cBaseStone | identified | LVR |
| cLayer | Game | 0x5efc4c | 39 | cDynamic | identified | LVR |
| cLoseTrigger | Game | 0x5f0234 | 40 | cBoundInstance | identified | LVR |
| cMapHero | Game | 0x5fd04c | 41 | cActionUnit | identified | LVR |
| cMapPoint | Game | 0x5fcfac | 39 | cDynamic | identified | LVR |
| cMapPointPreset | Game | 0x5fcf9c | 2 | cPreset | identified | LVR |
| cMine | Game | 0x5fdf04 | 41 | cActionUnit | identified | LVR |
| cMinePreset | Game | 0x5fdef8 | 2 | cPreset | identified | LVR |
| cOmni | Game | 0x5efdb4 | 39 | cDynamic | identified | LVR |
| cParticleSystem | Game | 0x5efda0 | 1 | none | identified | LVR |
| cPreset | Game | 0x5fd0f4 | 2 | none | identified | LVR |
| cPressUnit | Game | 0x5fdfd4 | 41 | cUnit | identified | LVR |
| cProto | Game | 0x5efda8 | 2 | cTransfer | identified | LVR |
| cRollingBarell | Game | 0x5ff664 | 43 | cRollingItem | identified | LVR |
| cRollingItem | Game | 0x5ff5b4 | 43 | cKinematic | identified | LVR |
| cRollingStone | Game | 0x5ff7c4 | 43 | cBaseStone | identified | LVR |
| cSecretTrigger | Game | 0x5f0194 | 39 | cDynamic | identified | LVR |
| cSkewTile | Game | 0x5fd3ec | 39 | cDynamic | identified | LVR |
| cSpike | Game | 0x5fe07c | 40 | cBoundInstance | identified | LVR |
| cStair | Game | 0x5ff4d4 | 41 | cWayPoint | identified | LVR |
| cStaticCoin | Game | 0x5fecfc | 41 | cActionUnit | identified | LVR |
| cTGAImage | Game | 0x60ac40 | 10 | cFileImage | identified | LVR |
| cTransfer | Game | none | - | none | identified | LVR |
| cTrap | Game | 0x5fe1bc | 41 | cUnit | identified | LVR |
| cTutorial | Game | 0x5ff914 | 41 | cActionUnit | identified | LVR |
| cTutorialPreset | Game | 0x5ff908 | 2 | cPreset | identified | LVR |
| cUnit | Game | none | - | cBoundInstance | identified | LVR |
| cWarrior | Game | 0x5fe614 | 49 | cEnemyUnit | identified | LVR |
| cWarriorPreset | Game | 0x5fe604 | 2 | cEnemyPreset | identified | LVR |
| cWaterBorder | Game | 0x5fd5dc | 41 | cUnit | identified | LVR |
| cWaterCaustic | Game | 0x5fd684 | 41 | cUnit | identified | LVR |
| cWaterMirror | Game | 0x5fd534 | 41 | cUnit | identified | LVR |
| cWaterPlane | Game | 0x5fd48c | 41 | cUnit | identified | LVR |
| cWaterfall | Game | 0x5efefc | 39 | cDynamic | identified | LVR |
| cWayPoint | Game | 0x5efe54 | 41 | cUnit | identified | LVR |
| sButton | Game | none | - | sObject | identified | LVR |
| sDialog | Game | 0x601884 | 17 | sObject | identified | LVR |
| sEditBox | Game | 0x6017d4 | 23 | sUnkn | identified | LVR |
| sListBox | Game | 0x60173c (+1) | 31 | sUnkn, sListener | identified | LVR |
| sListener | Game | 0x6015bc | 5 | none | identified | LVR |
| sMain | Game | 0x6014dc | 17 | sObject | **reconstructed** (Phase 4: ctor + layout) | LVR + F-054 |
| sMenu | Game | 0x6018cc | 17 | sObject | identified | LVR |
| sObjButton | Game | 0x601684 | 20 | sButton | identified | LVR |
| sObjCheckbox | Game | 0x6016dc | 22 | sObjButton | identified | LVR |
| sObject | Game | 0x601494 | 17 | none | **reconstructed** (Phase 5a: all 17 slots named + layout corrected) | LVR + F-052, F-053, F-065, F-066 |
| sObjectBar | Game | 0x60161c | 24 | sSprite | identified | LVR |
| sSprite | Game | 0x601834 | 19 | sObject | **reconstructed** (Phase 5a: ctor, 19 slots, SPRITE branch) | LVR + F-068, F-069 |
| sText | Game | 0x601aa4 | 18 | sObject | identified | LVR |
| sUnkn | Game | 0x6015d4 | 17 | sObject | identified | LVR |
| std::_Iosb<int> | Lib | none | - | none | identified | LVR |
| std::__non_rtti_object | Lib | 0x5ed60c | 2 | std::bad_typeid | identified | LVR |
| std::bad_alloc | Lib | 0x5ed4d4 | 2 | std::exception | identified | LVR |
| std::bad_cast | Lib | 0x5ed5f4 | 2 | std::exception | identified | LVR |
| std::bad_exception | Lib | 0x5ed844 | 2 | std::exception | identified | LVR |
| std::bad_typeid | Lib | 0x5ed600 | 2 | std::exception | identified | LVR |
| std::basic_filebuf<char,std::char_traits<char>_> | Lib | 0x608178 | 14 | std::basic_streambuf<char,std::char_traits<char>_> | identified | LVR |
| std::basic_fstream<char,std::char_traits<char>_> | Lib | 0x6081b4 | 1 | std::basic_iostream<char,std::char_traits<char>_> | identified | LVR |
| std::basic_ios<char,std::char_traits<char>_> | Lib | 0x60811c | 1 | std::ios_base | identified | LVR |
| std::basic_iostream<char,std::char_traits<char>_> | Lib | 0x608170 | 1 | std::basic_istream<char,std::char_traits<char>_>, std::basic_ostream<char,std::char_traits<char>_> | identified | LVR |
| std::basic_istream<char,std::char_traits<char>_> | Lib | 0x608160 | 1 | std::basic_ios<char,std::char_traits<char>_> | identified | LVR |
| std::basic_ostream<char,std::char_traits<char>_> | Lib | 0x608168 | 1 | std::basic_ios<char,std::char_traits<char>_> | identified | LVR |
| std::basic_streambuf<char,std::char_traits<char>_> | Lib | 0x608124 | 14 | none | identified | LVR |
| std::codecvt<char,char,int> | Lib | 0x60827c | 8 | std::codecvt_base | identified | LVR |
| std::codecvt_base | Lib | none | - | std::locale::facet | identified | LVR |
| std::ctype<char> | Lib | 0x6081d8 | 11 | std::ctype_base | identified | LVR |
| std::ctype_base | Lib | none | - | std::locale::facet | identified | LVR |
| std::exception | Lib | 0x5ed5d4 | 2 | none | identified | LVR |
| std::ios_base | Lib | 0x608114 | 1 | std::_Iosb<int> | identified | LVR |
| std::ios_base::failure | Lib | 0x608208 | 2 | std::runtime_error | identified | LVR |
| std::length_error | Lib | 0x5ed4ec | 2 | std::logic_error | identified | LVR |
| std::locale::_Locimp | Lib | 0x5ed538 | 1 | std::locale::facet | identified | LVR |
| std::locale::facet | Lib | 0x5ed530 | 1 | none | identified | LVR |
| std::logic_error | Lib | 0x5ed4e0 | 2 | std::exception | identified | LVR |
| std::num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>_>_> | Lib | 0x60923c | 9 | std::locale::facet | identified | LVR |
| std::numpunct<char> | Lib | 0x609220 | 6 | std::locale::facet | identified | LVR |
| std::out_of_range | Lib | 0x5ed4f8 | 2 | std::logic_error | identified | LVR |
| std::runtime_error | Lib | 0x6081cc | 2 | std::exception | identified | LVR |
| type_info | Lib | 0x5ed618 | 1 | none | identified | LVR |

Medium-confidence category calls: `cFileImage`, `cTGAImage` (Game; could relate
to bundled ImageLib); sXxx toolkit — `sListener`, `sObject`, `sUnkn`, `sMain`,
`sDialog`, `sMenu`, `sButton`, `sObjButton`, `sObjCheckbox`, `sEditBox`,
`sListBox`, `sText`, `sSprite`, `sObjectBar` (Game; absent from the 1.34 tree,
could be an older framework generation's widget set); `Sexy::GameApp` (Game;
1.34 has GameApp only in demos). `Sexy::CDialogDublicate` is spelled as in the
binary (sic) — do not "fix".

Classes with RTTI but **no standalone vtable** in the image (abstract or never
most-derived): `PakInterfaceBase`, `Sexy::GraphicsState`, `cBaseStone`,
`cHeroControls`, `cTransfer`, `cUnit`, `sButton`, `std::_Iosb<int>`,
`std::codecvt_base`, `std::ctype_base`.

## 3. Framework diff (Phase 2) — DONE 2026-10-19

**Verdict: framework = a pre-1.34 generation of this tree, close to (but NOT
byte-identical to) the 1.33 header: the binary's `SexyAppBase` has FOUR EXTRA
BYTES in the demo zone (F-058/F-070, rewritten in Phase 4e), and `Sexy::Image`
has 4 extra virtuals.**  The exact label is therefore **"between 1.30 and
1.33"**; the 1.33 header (b2daf5a) is the closest source tree but is not the
binary's header verbatim.
Exact public label: 1.33 (or a private 1.33-based build). Baselines: `b2daf5a` pre-1.34
("1.33") vs `b67671a` 1.34. Full evidence with IDs: `recon/phase2_evidence.md`.
Short IDs below are REA evidence (`recon/` has the full 64-hex IDs).

### 3.1 Version discriminators (8 verified in the binary: D1-D8; D9 unverified, D10 lower bound only)

Every item is a change listed in `Framework 1.34 Changes.txt` (added by the 1.34 merge).
Verification status: **D1-D8 are verified in the binary with evidence IDs below. D9 is
unverified (no evidence ID; it rests on the prior handoff note only). D10 is a lower bound
(≥1.30), not a 1.34 discriminator.**

| # | 1.34 change | 1.33 (b2daf5a) form | Binary says | Evidence |
|---|---|---|---|---|
| D1 | "Password Support to PAK Files" | per-byte XOR 0xF7 | `XOR AL,0xf7` @0x58a6f2 in FRead 0x58a6b0 (2nd site @0x58a753) | ev_d31ca156, ev_4d9428b1 |
| D2 | same (FGetS) | XOR 0xF7 | `XOR CL,0xf7` @0x58a801 in FGetS(char*) 0x58a7d0 (slot 9) | ev_71fac1e0 |
| D3 | PakInterface ctor sets `mDecryptPassword="PopCapSexyFramework"` | absent | string search: 0 hits | ev_7d4a8682 |
| D4 | "DDImage invalid surface (GetSurface() can return NULL and must be checked)" | unguarded Lock | LockSurface 0x4b83a0 locks with no NULL check | ev_346f04b9 |
| D5 | "XMLParser '=' in attribute value" | `if (c == L'=')` | NextElement 0x4e9d80: `CMP BX,0x3d` @0x4ea4e9, no `!AttributeVal` test | ev_532aa6d9 |
| D6 | D3DInterface PreDraw NULL guard | direct SetRenderTarget | PreDraw 0x4afe10: `[mD3DDevice]+0x20(...)` with no NULL tests; error flag 0x62f259 | ev_f0c93c45 |
| D7 | BassMusicInterface PAK/memory loading (`BASS_StreamCreateFile(TRUE,aData,…)`, `mMusicLoadFlags`) | `(FALSE, theFileName.c_str(),…)`, flags 4 / 0x204 | LoadMusic 0x58e780 calls `[gBass+0x94](0,c_str,0,0,0)`; `[gBass+0x88](0,c_str,0,0,4)`; `[gBass+0x8c](0,c_str,0,0,0x204,0)`; mVersion2 @gBass+8 | ev_2cd68355, ev_789898eb |
| D8 | Dialog buttons use `GetString("ID_YES"/"ID_OK")` | hard-coded DIALOG_*_STRINGS | "ID_YES": 0 hits, "ID_OK": 0 hits | ev_b48c65e4, ev_4901de31 |
| D9 | ButtonWidget MouseUp: `MarkDirty()` moved before ButtonDepress | after | 1.33 order (prior session) | phase2_handoff.md |
| D10 | (lower bound) Widget::ShowFinger NULL-checks mWidgetManager since ≥1.30 | check present | slot 38 = 0x521530: test [this+0x10], then SetCursor(1/0) via 0x518a40 | ev_b4bbfbd4 |

Not a discriminator: D3DENUM flag. D3D8 enumeration 0x4e4c40 calls
`GetAdapterIdentifier(0, 2, ...)`; `D3DENUM_NO_WHQL_LEVEL = 2` at D3D8Helper.cpp:194/244 in
**both** baselines → matches, no version signal (prior session, ev_9ecc828b).
Also: BASS `StreamCreate*` strings ARE present (an earlier handoff note said they weren't — wrong).

### 3.2 The one structural delta: Sexy::Image +4 virtuals

Binary vtable 0x60592c = **21 slots** vs 17 in Image.h (1.33, 1.34, HEAD). Extras = slots 17..20
(after StretchBltMirror); base stubs no-op (`ret 0x38/0x30/0x24/0x2c` = 14/12/9/11 args at
0x4d5300/0x4d5310/0x4d52e0/0x4d5320); **DDImage** is the only class with real bodies
(0x4d2130/0x4d21a0/0x4d2220/0x4d2270): set `theImage->mDrawn`, require `Check3D()` (0x4b8380),
3D-only, call D3DInterface helpers (FUN_004b3c60, FUN_004b3ce0 → FUN_004b4110, FUN_004b42c0 →
FUN_004b4330, FUN_004b4dd0 → FUN_004b4e50) which run after `PreDraw()`; slots 17/18 first call
`this->vtable[30]` (0x4bdb50). **Names unknown** (no symbols; not in any `sexy/` header).
Evidence: ev_ea174085, ev_ebdcc17f, ev_d53a9b9d, ev_a0cb3c65.

### 3.3 Per-class results (49 Sexy classes)

"slots" = primary vtable slots; "+N" = secondary vtables. "(prior)" = verified in the previous
Phase-2 session (`phase2_handoff.md`); other checks re-run 2026-10-19.

| Class | File in `sexy/` | vtable [slots] | Result | Checked / differences | Evidence |
|---|---|---|---|---|---|
| PakInterface | PakLib/PakInterface.h | 0x609b74 [14] | match | FRead XOR 0xF7 @0x58a6f2; FGetS(char) 0x58a7d0 (slot 9), wchar stub 0x589a40 (slot 8); slot map = header order + reverse-overload rule | ev_d31ca156, ev_71fac1e0 |
| PakInterfaceBase | PakLib/PakInterface.h | none (TD+CHD+BCA) | match | all-pure interface; vftable never emitted (control case, §3.5) | ev_09e47340, ev_219ebd5b |
| Sexy::ActiveFontLayer | ImageFont.h | 0x605af8 [1] | match | dtor 0x4d9090 | prior |
| Sexy::BASS_INSTANCE | BassLoader.h | 0x60a7c0 [1] | match | dtor 0x58e300; gBass global 0x62f534, fn ptrs @+0x88/+0x8c/+0x94, mVersion2 @+8 | prior, ev_2cd68355 |
| Sexy::BassMusicInterface | BassMusicInterface.h | 0x60a824 [20] | match | LoadMusic 0x58e780 = 1.33 form (D7) | ev_2cd68355 |
| Sexy::Buffer | Buffer.h | 0x608224 [1] | match | dtor 0x4f49a0 | prior |
| Sexy::ButtonListener | ButtonListener.h | 0x609264 [7] | match | 7 slots = header's 7; slot0 0x480c50 = `ButtonPress(int,int)` forwarder to `[vptr+4](id)`; slot1 0x521650 = ICF'd empty 1-arg stub | ev_d4e2eefd |
| Sexy::ButtonWidget | ButtonWidget.h | 0x6097c4 [73] | match | MouseUp MarkDirty order = 1.33 (D9) | phase2_handoff.md |
| Sexy::D3DInterface | D3DInterface.h | 0x605a24 [1] | match | dtor 0x4af870 (→0x4af8b0); PreDraw 0x4afe10 = 1.33 (D6) | ev_f0c93c45 |
| Sexy::D3DTestImage | D3DTester.h | 0x605a78 [1] | match | dtor 0x4b5920 | prior |
| Sexy::D3DTester | D3DTester.h | 0x605a2c [1] | match | dtor 0x4b6090 | prior |
| Sexy::D3DTester::TestException | D3DTester.h | 0x605a80 [2] | match | dtor 0x4ac6a0 (frees string @+0x10, ICF-shared with ResourceManagerException); `what()` 0x5c2e3e | ev_d4e2eefd |
| Sexy::DDImage | DDImage.h | 0x60584c [54] | **modified** (via new base virtuals) | inherits 4 extra Image virtuals and overrides all four; LockSurface 0x4b83a0 (D4); slot30 0x4bdb50; mDDInterface +0x6c, mSurface +0x70 | ev_a0cb3c65, ev_346f04b9, ev_ebdcc17f |
| Sexy::DDInterface | DDInterface.h | 0x605a34 [1] | match | dtor 0x4ac8e0 | worklist |
| Sexy::DSoundInstance | DSoundInstance.h | 0x60a738 [12] | match | dtor 0x58d9e0 (→0x58da10); DSound backend 0x58dce0 | prior, ev_d4e2eefd |
| Sexy::DSoundManager | DSoundManager.h | 0x60a76c [18] | match | DSoundManager1 0x58bce0 | prior |
| Sexy::DataElement | DescParser.h | 0x605ac0 [2] | match | dtor 0x4d5340; `Duplicate()` pure | prior, ev_d4e2eefd |
| Sexy::DescParser | DescParser.h | 0x6082dc [4] | match | [0]0x4fb400 [1]0x4fb420 [2] purecall 0x5c564e (=`HandleCommand=0` as declared) [3] dtor 0x4fb340 — header order preserved | ev_d4e2eefd |
| Sexy::Dialog | Dialog.h | 0x60966c [76] +ButtonListener[7] | match | dtor 0x522af0 (→0x522b20); no ID_YES/ID_OK (D8) | ev_d4e2eefd, ev_b48c65e4 |
| Sexy::DialogButton | Dialog.h | 0x6098ec [73] | match | dtor 0x521c30 (→0x521c60) | ev_d4e2eefd |
| Sexy::DialogListener | DialogListener.h | 0x609284 [2] | match | both slots = ICF'd empty stub 0x5215c0 (header: two inline-empty methods) | ev_8eb2eb55, ev_d4e2eefd |
| Sexy::FMOD_INSTANCE | FModLoader.h | 0x60a7b8 [1] | match | dtor 0x58fae0 | prior |
| Sexy::FModMusicInterface | FModMusicInterface.h | 0x60a87c [22] | match | LoadSample overloads [20]/[21] = 0x5902b0 (4-arg) / 0x590190 (3-arg); file identical in 1.33 and 1.34 | ev_9ecc828b, prior |
| Sexy::Font | Font.h | 0x605a8c [12] | match | dtor 0x4d22e0 (→0x4d2330); Duplicate [7] 0x4d23a0 | prior, ev_d4e2eefd |
| Sexy::FontData | ImageFont.h | 0x605ae4 [4] | match | [0] override 0x4d5f80; [1] inherited 0x4fb420; [2] override 0x4d63d0 | ev_d4e2eefd |
| Sexy::Graphics | Graphics.h | 0x605a3c [1] | match | dtor 0x4d2550; base GraphicsState (Graphics.h:56) | worklist |
| Sexy::GraphicsState | Graphics.h | none (TD+CHD+BCA) | match | non-polymorphic control case (§3.5) | ev_219ebd5b, ev_f0c6ccfc |
| Sexy::HTTPTransfer | HTTPTransfer.h | 0x60821c [1] | match | dtor 0x4f0380 | prior |
| **Sexy::Image** | Image.h | 0x60592c [21] | **modified** | +4 virtuals slots 17..20 (§3.2); 21 vs 17 | ev_ea174085, ev_ebdcc17f |
| Sexy::ImageFont | ImageFont.h | 0x605b04 [23] | match | spot checks 0x4d9090 / 0x4e40f0 / 0x4d9ac0 | prior |
| Sexy::ListDataElement | DescParser.h | 0x605ad8 [2] | match | clone 0x4d58e0 | prior |
| Sexy::MemoryImage | MemoryImage.h | 0x605984 [39] | match | dtor 0x4da810 (→0x4dab10); slot30 fallback 0x4dca70; leaves the 4 extras as base stubs | ev_d4e2eefd, prior |
| Sexy::MusicInterface | MusicInterface.h | 0x60a7cc [20] | match | dtor 0x591020 (→0x591050); slot19 `Update` per SexyAppBase reconciliation | ev_d4e2eefd, prior |
| Sexy::NativeDisplay | NativeDisplay.h | 0x605840 [1] | match | dtor 0x4d4b20 | ev_d4e2eefd |
| Sexy::ResourceManager | ResourceManager.h | 0x60822c [19] | match | LoadNextResource 0x4f9510; res subclass slots | prior |
| Sexy::ResourceManager::BaseRes | ResourceManager.h | 0x6082a0 [2] | match | dtor 0x4f5290 (→0x4f5070; ICF-shared with SoundRes) | ev_d4e2eefd |
| Sexy::ResourceManager::FontRes | ResourceManager.h | 0x6082c4 [2] | match | dtor 0x4f52c0 (→0x4f5410) | ev_d4e2eefd |
| Sexy::ResourceManager::ImageRes | ResourceManager.h | 0x6082ac [2] | match | dtor 0x4f51d0 (→0x4f52f0) | ev_d4e2eefd |
| Sexy::ResourceManager::SoundRes | ResourceManager.h | 0x6082b8 [2] | match | dtor 0x4f5290 (ICF with BaseRes) | ev_d4e2eefd |
| Sexy::ResourceManagerException | ResourceManager.h | 0x6082d0 [2] | match | dtor 0x4ac6a0 (ICF with TestException) | ev_d4e2eefd |
| Sexy::SexyAppBase | SexyAppBase.h | 0x609294 [97] +DialogListener[2] | match | 92-virtual reconciliation incl. CreateMusicInterface backend choice | prior |
| Sexy::SingleDataElement | DescParser.h | 0x605acc [2] | match | clone 0x4d54a0 | prior |
| Sexy::SoundInstance | SoundManager.h | 0x60a6b8 [12] | match (abstract) | [1] = purecall 0x5c564e; dtor 0x58b680 stores SoundInstance vftable | ev_d4e2eefd |
| Sexy::SoundManager | SoundManager.h | 0x60a6ec [18] | match (abstract) | [1] = purecall 0x5c564e; dtor 0x58b640 stores SoundManager vftable | ev_d4e2eefd |
| Sexy::SysFont | SysFont.h | 0x605a44 [12] | match | Duplicate 0x4e4910; SysFont10 0x4e40f0 | prior |
| Sexy::Widget | Widget.h | 0x60944c [70] | match | ShowFinger 0x521530 (mWidgetManager NULL check, ≥1.30, D10); mouse block slots 53..69; SetDisabled 0x521440; GetColor 0x5212e0/0x521270 | ev_b4bbfbd4 |
| Sexy::WidgetContainer | WidgetContainer.h | 0x6095ec [30] | match | MarkDirty chain | prior |
| Sexy::WidgetManager | WidgetManager.h | 0x60956c [30] | match | overrides slots 0/6/8 | prior |
| Sexy::XMLParser | XMLParser.h | 0x608214 [1] | match | dtor 0x4e9530 (→0x4e9560 stores `Sexy::XMLParser::vftable`); NextElement 0x4e9d80 = 1.33 '=' form (D5) | ev_42240892, ev_532aa6d9 |

Summary: 47 match, 2 modified — but both stem from **one** structural delta: `Image` +4 virtuals,
which `DDImage` then overrides (§3.2). Game classes are out of
scope for Phase 2 and are not in this table. (Reported as "49/49 checked".)
Phase 4b retracted the second candidate delta (`SexyAppBase` dialog pair, F-045); see §4b.

### 3.4 Framework classes present in `sexy/` but absent from the binary

84 of the 126 framework-derived names in `tools/class_table_final.json` have no RTTI/vtable in the
binary. Most are non-polymorphic utility types (Color, Insets, SexyVector2/3, SexyMatrix3,
SexyTransform2D, MTRand, CritSect, PFILE, ...) or header/include artifacts (DISPPARAMS, EXCEPINFO,
IOleObject etc. from Flash Widget headers). Notably **polymorphic** classes that are entirely absent:
widget-toolbox/format classes `EditWidget`, `HyperlinkWidget`, `ScrollbarWidget`/`ScrollbuttonWidget`,
`Slider`, `TextWidget`, `ListWidget`, `CursorWidget`, `FlashWidget`, `Checkbox` (all derive from
Widget/ButtonWidget in the tree) and `PropertiesParser` — i.e. this game does not compile/include
that toolbox (or never instantiates it). Caveat: unused classes emit no RTTI, so "absent" =
"not compiled in or completely unused". `XMLElement` is non-polymorphic in the source
(only `XMLParser` has a virtual dtor), consistent with its absence from RTTI.

### 3.5 No-vtable-with-RTTI classes (the "novtable" question) — resolved as inference

`cUnit` (struct: `.?AUcUnit@@`), `cTransfer`, `cBaseStone`, `cHeroControls`, `sButton` have TD+CHD+BCA
but no vftable. Two control cases produce the **identical footprint** in this binary:
`Sexy::GraphicsState` (source: non-polymorphic, fields only) and `PakInterfaceBase` (source: all-pure
interface; vftable simply never referenced). Therefore "no vftable" does **not** imply
`__declspec(novtable)`; the novtable hypothesis is unnecessary and unprovable here. For
`cHeroControls`: it is the 2nd base of `cHero` at +552 with no secondary vtable in `cHero` → it has
no virtuals of its own. For the others: most likely non-polymorphic structs (matching `.?AU`),
virtual-ness otherwise indeterminate — **inference**. Supporting scan: no purecall (0x5c564e) slots
in the primary vtables of cInstance/cDynamic/cBoundInstance/cActionUnit/cBox/cKinematic/cProto/
cLaunchStone/sObjButton/sObjCheckbox/cHero/cRollingStone (ev_9a04c888, ev_e70903de, ev_49ee453c,
ev_41c78a69 — all 12 IDs in `recon/phase2_evidence.md`); none of those is abstract.

### 3.6 Coverage & limits

Covered: all 49 Sexy classes vs b2daf5a layout (slot counts, direct bases), 10 discriminators, ~20
method bodies, the Image delta, RTTI-footprint analysis. Not covered: a full file-by-file diff of
the whole framework tree vs b2daf5a; float/ILP-level body equivalence; adjustor thunks (Phase 8);
exact names of the 4 Image extras (no symbols → unknown).

## 4. File formats (Phase 3)

Full detail: `recon/phase3_formats.md`; validators: `tools/parse_map.py`, `tools/parse_wrf.py`,
`tools/parse_dtm.py`; inventory: `recon/data_inventory.md`.

### 4.0 No `.pak` — loose-file path is the real one

- `SexyAppBase::Init` 0x517d10 calls `gPakInterface->AddPakFile("main.pak")` once (call site
  0x518040; string `main.pak` @0x6091d8). No `main.pak` exists in the distribution, and no other
  `AddPakFile` call site exists → the pak is empty.
- `PakInterface::FOpen` 0x58a410: for read modes it builds a normalized lookup key with
  `FixFileName` 0x58a300 (`/`→`\`, uppercase, strip `X:`+CWD, resolve `..`), looks the key up in the
  pak map; **if absent it calls `_fopen` with the original path string**. Non-read modes call
  `fopen` directly.
- Path convention: relative DOS paths, mostly backslash (`DATA\MAPS\map%d-%d.map` @0x603fc0,
  `DATA\STORY\story%d-%d.ini` @0x5ff9d8, `data\objects\hero\cat.ini` @0x5fcd34); one mixed path
  `data/data.xml` @0x5fffe4. Resolved against the process CWD (= exe folder on a normal launch).
  Windows `fopen` is case-insensitive, so `DATA\` vs `data\` is not a problem.
- Alpha-mask convention: `ImageLib::GetImage` 0x5892b0 (matches `sexy133/.../ImageLib.cpp:1554`
  except for the suffix fallback, see F-040) loads `<dir>_<name><ext>` (literal `"_"` @0x609b5c)
  when `lookForAlphaImage` is set, and applies its low byte as the alpha channel. Data: 915
  `_`-files, 907 with a sibling base (762 `.tga` mask over `.jpg` base, 78 `.gif`/`.gif`,
  47 `.gif`/`.jpg`, 19 `.tga`/`.tga`, 1 `.jpg`/`.jpg`); 8 without a sibling base. Suffix form
  `<name>_` occurs 0 times and is not implemented in this build.

### 4.1 Formats

| File | Parser function addr | Structure | Status | Evidence |
|---|---|---|---|---|
| `.map` (`DATA\MAPS\map%d-%d.map`) | 0x40ab30 loader, 0x40b1d0 section parser, whole-file read 0x401850 | `"MAP_V3.0"` + ver byte 4 + 64-B hdr + name[128] + W/H u32 + N1 proto records (`u16 typeId`) + `N2a+N2b` object records (`u16 protoIndex`, interleaved; N2a=non-200, N2b=type-200) + N3 layer record **pairs** (u32 size framing; sizes 212–279 / 44–215 / 60–26,588) | verified on all 51 files (exact EOF) | `ev_14f26417…`, `ev_a4438e26…`, `ev_bc4498f4…` |
| `.wrf` (sibling of each `.map`) | create/load 0x404130, writer 0x404200, reader 0x4045e0, name builder 0x4040f0 | u8 version (all 3) + i32 count + count × 21 B `{float x1,y1,x2,y2,c; u8 flag}`; generated if missing | verified on all 51 (size==5+21n, 8,534 recs) | `ev_49e72dad…`, `ev_85c77126…`, `ev_3880c397…` |
| `.ini` (82 files) | whole-file 0x48a3b0, get 0x48ffd0, section 0x48fe80, key 0x48ff20, int 0x4901a0 | `[section]` + `key=value`; values trimmed at CR/LF, no quotes; `;` comment lines only in hippo.ini; layout/animation/dialogue data | verified (all 82 parse, usages cited) | `ev_ca382ec4…`, `ev_190017c2…` |
| font `.txt` (8) | framework `FontData::HandleCommand` 0x4d5f80, `DescParser` vtable 0x6082dc | `Define CharList/WidthList/RectList/OffsetList/Kerning*`; ISO-8859-1/CP1251, CRLF | identified (framework) | Phase 2 (0x4d5f80) |
| `data/data.xml` | `GameApp::Init` 0x47f7d0 → 0x516bf0 → `ParseResourcesFile` 0x4f8710 | `<ResourceManifest>`: 2 `<Resources>` groups (`Loading`: 8 Fonts; `Game`: 135 Sounds), 2 `<SetDefaults>`; **no Image entries** | verified | `ev_3ffc2837…`, `ev_714453e8…` |
| `Resources.dtm` | 0x48a5d0 (blocks 0x48d670/0x48a790/0x48d210, entries 0x48d3e0, lookup 0x48d6d0, child build 0x48d5a0, class factory 0x4945f0) | 36-B header `"DATA",0,0x24` + 3 (offset,size) block pairs; A=29×32 B index `{name[24],off,size}` over a 58,459-B **recursive module tree** (293 nodes: MAIN 1, MENU 11, DLG 17, SPRITE 129, TEXT 66, BTN 67, UNKN 2; node = name[24],type,subTypeId,nProps,nChildren,props,children); type→class via factory (see F-032); B=170 objects × 5 key/value props (image defs); C=290 objects × 2 props (CP1251 UI strings) | verified byte-exact (28/29 entries + root own record) | `ev_e366c625…`, `ev_00bd9871…` |
| `Resources.xml` | none (no binary reference) | editor source XML: MAIN/MENU/SPRITE/TEXT/BTN/DLG/IMAGE/STRING modules | identified (tool source, not loaded) | string search |
| `profile.dat` (root) | read 0x494e10, write 0x495240, entry ctor 0x495860 | 28-B hdr `{u32 count; char name[20]; u32 recSize=0x6E0}` + count × 1,760-B records (record starts with name) | verified on shipped file (1 rec, 1,788 B) | `ev_1cd42668…`, `ev_533ed902…` |
| `highscore.dat` (runtime) | read 0x495d70, write 0x495e10 | fixed 0xF0 B = 10 × 24-B entries `{char name[20]; u32 score}` sorted descending; reader trusts file size; writer inserts current profile and rewrites on change | verified | `ev_ad29de41…`, `ev_3bc30a46…` |
| `record.dat` (runtime) | read 0x495440 | flat array of 32-B records; no writer in this binary | verified | `ev_79b58b61…` |
| `.dmo` demo files | framework `ReadDemoBuffer` (strings 0x609074 `*.dmo`, 0x60907c `%d.dmo`) | `0x42BEEF78`, version, rand seed, product string, marker list, bit-packed input stream | identified (framework; none shipped) | strings |
| `vhw.dat` / `vhwb.dat` | 0x4b66f0 (`D3DTester::IsSupportedCard`) | plain text: whitelist/blacklist of display-driver substrings; fallback heuristic (`nvidia`, `radeon`, `ati `, driver year ≥2002) | identified (framework; none shipped) | `ev_8cb29041…` |
| `data.txt` | none | external `FullName`/`Length` listing with absolute paths; 2,368 lines = inventory | verified (no binary reference; mtime 2026-10-08) | filesystem |

No shipped file is XOR-ed, compressed, or custom-packed; `.dtm`/`.map`/`.wrf` and the three `.dat`
files are the only containers and are documented above.

## 5. Confirmed findings

Format: `[F-nnn] claim (address / evidence ID) [confidence]`

- [F-001] Binary is MSVC 2005 C++, not packed, SexyAppFramework-based (recon report, evidence `ev_73781eb8...`) [high]
- [F-002] 207 polymorphic classes with MSVC RTTI recovered; 243 vtable instances / 243 COLs; 6,058 vtable slots (L,V,R) [high]
- [F-003] All 243 vtables resolve COL→TypeDescriptor to a labeled class; zero unresolved (L,R) [high]
- [F-004] 30 classes have secondary vtables (multiple inheritance), e.g. CBaseDialog family: primary(78 slots) + ButtonListener@136(7) + sListener@336(5); cGame/CMapMenu: +sListener@136(5) + cContext@160(23); Sexy::Dialog: +ButtonListener@136(7); SexyAppBase/GameApp: +DialogListener@4(2); sListBox: +sListener@96(5) (L,V,R) [high]
- [F-005] 10 classes have RTTI but no standalone vtable: PakInterfaceBase, Sexy::GraphicsState, cBaseStone, cHeroControls, cTransfer, cUnit, sButton, std::_Iosb<int>, std::codecvt_base, std::ctype_base (L,R) [high]
- [F-006] Composition: Game 127, Sexy 49, Lib 31 (L + `sexy/` tree) [high]
- [F-007] ~~Game classes live inside namespace Sexy~~ — **WRONG as a blanket statement,
  corrected 2026-10-20 (Phase 4d, F-057)**: the RTTI type descriptors show that the sXxx
  toolkit (`sObject`, `sMain`, `sSprite`, `sText`, `sMenu`, `sDialog`, `sButton`,
  `sObjButton`, `sObjCheckbox`, `sObjectBar`, `sUnkn`, `sEditBox`, `sListBox`, `sListener`)
  and the map classes (`cXxx`) are in the **GLOBAL** namespace and are declared as
  `struct` (`.?AU…@@`), while only the derived sprite variants (`Sexy::sSpriteLeaf` …) and
  the whole Widget layer (`Sexy::GameApp`, `Sexy::CFade`, `Sexy::CBaseMenu`,
  `Sexy::CBaseDialog`, `Sexy::CDialog*`, `Sexy::CMainMenu` …) are inside `namespace Sexy`
  and are `class` (`.?AV…@@`). The original observation (the 1.34 demos put their game
  code in `namespace Sexy`, `sexy/source/demos/Demo3/Board.h`) is true of the demos but
  not of this game [high]
- [F-008] sXxx UI toolkit (sListener/sObject/sUnkn/sMain/sDialog/sMenu/sButton/sObj*/sEditBox/sListBox/sText/sSprite/sObjectBar) absent from 1.34 tree → game code (category confidence medium) [medium]
- [F-009] `PakInterface`/`PakInterfaceBase` are global-namespace in the binary and in 1.34 `sexy/source/PakLib/PakInterface.h` (no namespace there) — layout matches (source ref) [high]
- [F-010] Tables before the first labeled vtable (0x5ed3d4 45 addrs, 0x5ed490 7 addrs) are NOT class vtables: no COL pointer at table-4 (reads 0), targets are mid-function labels / 0x10-stride thunk ray; no hidden RTTI classes remain (V, ev_ec5bc3a3dfb5450fc9e255af04af037e4c924df50444747507d247e3c3dcfebf, ev_f58669b71bc38d87edceb3bf4b6b675d0395bac834a2f622864883a840a2b5ad, ev_063aa0e73c62e2f174b423355d4adb84b8ff8583c10a90200b6336d8ce5fd59d, L) [medium-high]
- [F-011] Method counts: largest vtables are Sexy::GameApp and Sexy::SexyAppBase (97 slots), dialog family 78 slots; no empty vtables (V,R) [high]
- [F-012] cHero spot check: fresh Ghidra reads of COL/CHD/vtable match the offline walk byte-for-byte; 42 primary slots (ev_70442f03, ev_ee58ed2b, ev_8bddcb0b) [high]
- [F-013] Vtable layout verified across the 0x605a1c–0x605b00 cluster: every vtable's -4 slot is its COL pointer and each vtable's slots end exactly at the next vtable's meta slot (ev_d9c7fe07fc9cc90a28676623db9411a9711d0907839a563c637ccc6a7175c3a9, V, R) [high]
- [F-014] Framework version = **pre-1.34 on 8 binary-verified discriminators** (PAK password/XOR D1/D2/D3, DDImage LockSurface guard D4, XMLParser '=' D5, PreDraw NULL guard D6, BassMusicInterface PAK loading D7, Dialog ID_YES/ID_OK D8) — plus D9 (ButtonWidget MouseUp) **unverified** and D10 (ShowFinger) a **≥1.30 lower bound, not a 1.34 discriminator**.  **Label refined in Phase 4e: "between 1.30 and 1.33"** — the 1.33 header is the closest source tree but is *not* verbatim (the binary's `SexyAppBase` has four extra bytes at +0x564, F-058/F-070).  Table in §3.1 [high for the 8; D9 unsupported, D10 out of scope as discriminator]
- [F-015] Lower bound: framework ≥ 1.30 — `Widget::ShowFinger` (slot 38 = 0x521530) NULL-checks `mWidgetManager` (+0x10) before `SetCursor` (0x518a40); that check was added in 1.30 (ev_b4bbfbd4) [medium-high]
- [F-016] `Sexy::Image` vtable 0x60592c has **21 slots** vs 17 virtuals in Image.h (1.33, 1.34, HEAD): 4 extra virtuals at slots 17..20 — a game-specific extension, not in any `sexy/` revision (ev_ea174085, ev_a0cb3c65) [high]
- [F-017] The 4 extra Image virtuals take 14/12/9/11 dwords, have no-op `ret 0` stubs in Image/MemoryImage and real 3D-only bodies only in **DDImage** (0x4d2130/0x4d21a0/0x4d2220/0x4d2270; set `theImage->mDrawn`, require `Check3D()` 0x4b8380, call D3DInterface helpers after `PreDraw()`; slots 17/18 first call `this->vtable[30]` = 0x4bdb50). **Names unknown** (ev_ebdcc17f, ev_d53a9b9d) [high for behaviour, names unknown]
- [F-018] RTTI footprint "TD+CHD+BCA, no vftable" is produced both by a source-verified **non-polymorphic** class (Sexy::GraphicsState) and by an all-pure interface whose vftable is never emitted (PakInterfaceBase) → this footprint does **not** indicate `__declspec(novtable)` (controls in §3.5; ev_219ebd5b, ev_09e47340, ev_6bf46b10) [high]
- [F-019] `cHeroControls` is non-polymorphic: it is `cHero`'s 2nd base at +552 and `cHero`'s vtable set (0x5fce14 +…) contains no secondary vtable group for it; also TD `.?AUcHeroControls@@`, CHD numBases=1 (ev_135b20b0, ev_7df87621) [inference, high]
- [F-020] `cUnit`/`cTransfer`/`cBaseStone`/`sButton` TDs are struct-name `.?AU…@@`; CHD numBases = 5 / 1 / 9 / 2; virtual-ness otherwise indeterminate — best explained as non-polymorphic structs (ev_b65a5e13, ev_8f472443, ev_102a1692, ev_db35e111 + CHDs) [inference, medium]
- [F-021] BASS stream support **is** compiled in: strings `BASS_StreamCreateFile`/`BASS_MusicLoad`/`BASS_StreamFree`/`BASS_Sample*` present; `BassMusicInterface::LoadMusic` (0x58e780) uses the 1.33 call forms `StreamCreateFile(FALSE, filename, 0,0,0)` and `MusicLoad(…FALSE, filename, 0,0,4)` / `MusicLoad2(…, 0x204)`, `mVersion2` @gBass+8; FMod + DSound backends also compiled in — default backend still open (ev_2cd68355, ev_789898eb) [high]
- [F-022] Anchor globals/members for later phases: `gSexyAppBase` = 0x62f2f0 (`mPhysMinimized` +0x4d0), `gD3DInterfacePreDrawError` = 0x62f259, `D3DInterface::PreDraw` = 0x4afe10, D3DInterface `mDDSDrawSurface` +0x14 / `mD3DDevice` +0x20 / `mSceneBegun` +0x3c, `gBass` = 0x62f534 (BASS_MusicLoad +0x88, BASS_MusicLoad2 +0x8c, BASS_StreamCreateFile +0x94), `Check3D(DDImage*)` = 0x4b8380, DDImage `mDDInterface` +0x6c / `mSurface` +0x70 (ev_f0c93c45, ev_2cd68355) [high]
- [F-023] PakInterface slot map correction: slot 7 = `UnGetC` 0x58a790, slot 8 = `FGetS(wchar)` stub 0x589a40, slot 9 = `FGetS(char*)` 0x58a7d0; the `phase2_handoff.md` label "FGetS 0x58a790" is wrong (ev_71fac1e0) [high]
- [F-024] `DialogListener` vtable 0x609284 = `[0x5215c0, 0x5215c0]` — both slots point to the same empty `ret` stub (header's two inline-empty methods, ICF-merged); `ButtonListener` vtable 0x609264 = 7 slots incl. the `ButtonPress` overload forwarder 0x480c50 → `[vptr+4]` (ev_8eb2eb55, ev_d4e2eefd) [high]
- [F-025] `sexy/` is a **personal** framework repo: `b2daf5a` "Init commit" 2009-08-10 (1.33 state) → `adb4385` "personal version with bug fixes" → `b67671a` "1.34 branch merge into trunk" 2009-08-11 (adds `Framework 1.34 Changes.txt` and `docs/SexyAppBase_1_33_Code_Reference.chm`); working tree = 1.34 + personal patches [high]
- [F-026] D3D path: `InitD3D` 0x4afbb0 uses **Direct3D 7** (`QueryInterface(IID_IDirect3D7)` +
  `CreateDevice(IID_IDirect3DHALDevice)`); 0x4e4c40 is **only** D3D8 adapter enumeration
  (D3D8Helper), not a rendering path (prior session, ev_f0c93c45 context) [high]
- [F-027] **No `.pak` exists in the game folder** — all 2,364 assets are loose files under
  `data/`; the loose-file path (plain Win32 file I/O) is the real one, the PAK path is compiled
  in but unused at runtime (Phase 3 inventory) [high]
- [F-028] `data/credits` contains `credits_Alawar`, `credits_DayTerium` and `credits_Sands`
  images — a **probable (not confirmed)** hint that Alawar published and DayTerium/Sands were
  involved in development (Phase 3 inventory) [low, inference]
- [F-029] **PAK path is compiled but dead**: `AddPakFile("main.pak")` is called exactly once
  (0x518040, string 0x6091d8) and fails (no file); `PakInterface::FOpen` 0x58a410 then falls back
  to `_fopen(original_path, mode)`, using the normalized key only for the pak lookup
  (`FixFileName` 0x58a300) (ev_7efd5a57…, ev_c9a19c85…) [high]
- [F-030] `GameApp::Init` 0x47f7d0 (vtable 0x600144 slot 49) loads save files
  (`record.dat` 0x495440 → `profile.dat` 0x494e10 → `highscore.dat` 0x495d70), then calls
  `SexyAppBase::LoadResourceManifest(std::string)` 0x516bf0 on `"data/data.xml"` @0x5fffe4 →
  `ResourceManager::ParseResourcesFile` 0x4f8710. This differs from 1.33's no-argument
  `LoadResourceManifest()` (`properties\resources.xml`) — a framework fork deviation; evidence
  also shows the call order (ev_3ffc2837…, ev_714453e8…) [high]
- [F-031] `data/data.xml` is the framework `ResourceManifest`: 2 `<Resources>` groups —
  `Loading` (8 `<Font>` → `data/images/font/*.txt`) and `Game` (135 `<Sound>` →
  `data/sound/*.ogg`), plus 2 `<SetDefaults>`; **no `<Image>` entries** — sprites are not
  registered here (ev_714453e8…) [high]
- [F-032] `Resources.dtm` = compiled resource DB (loader 0x48a5d0, name lookup 0x48d6d0):
  36-byte header (`"DATA"`, 0, 0x24) + three blocks. A = 29 × 32-byte index records
  `{char name[24]; u32 off; u32 size}` tiling a 58,459-byte blob exactly; the blob is a
  recursive module tree `{name[24]; u32 type; u32 subTypeId; u16 nProps;
  u16 nChildren; props{u16 klen,u16 vlen,key,val}; children…}` with types
  0=MAIN/1=MENU/2=DLG/3=SPRITE/4=TEXT/5=BTN/6=UNKN and 293 nodes (1+11+17+129+66+67+2,
  matching `Resources.xml`); 28/29 index entries parse exactly, the `Arcade` root entry's
  size covers only its own 175-byte record (children inline + separately indexed).
  Type→class factory `FUN_004945f0`: MENU→`sMenu`, DLG→`sDialog`, TEXT→`sText`,
  SPRITE→`sSprite` + subtype 1 `sObjectBar`, 2 `sSpriteLeaf`, 3 `sSpriteOblako`,
  4 `sSpriteWater`, 5 `cEmitterInterface`, 6 `cParticleInterface`, 7 `sSpriteHorde`,
  8 `sSpriteCaustic`, 9 `sSpriteWave`, 10 `sSpriteSkew`, 11 `sSpriteEyes`,
  12 `cFishArea`, 13 `cMapArrow`, 14 `cButtonGlow`, 15 `cAnimSprite`; BTN→`sObjButton`
  (subtype 1 `sObjCheckbox`); UNKN→`sUnkn` (1 `sListBox`, 2 `sEditBox`); MAIN→`sMain`
  via 0x48fb40; children built recursively by 0x48d5a0. `subTypeId` = XML `_subType`. B = 170 objects × 5 key/value properties
  (image defs, e.g. `path=data\images\menu\loading_back.jpg`); C = 290 objects × 2
  properties (CP1251 UI strings). All block extents verified byte-exact
  (ev_e366c625…) [high]
- [F-033] `Resources.xml` (120,331 B) is an editor source XML (`MAIN_MODULE`, `MENU_MODULE` 11,
  `DLG_MODULE` 17, `IMAGE_MODULE` 170, `STRING_MODULE` 290, …); its module counts match the
  `.dtm` block counts, and no binary string references it → not loaded at runtime
  (**inference**: source for `Resources.dtm`) [high for "not referenced", medium for source role]
- [F-034] `.map` (MAP_V3.0) layout verified on all 51 files to exact EOF: magic + version 4 +
  64-byte header + name[128] + W/H + N1 prototype records (`u32 size, u16 typeId`; each becomes a
  0x14C-byte `cProto`, typeId at proto+4) + (N2a,N2b) + `N2a+N2b` **interleaved** object records
  (`u32 size, u16 protoIndex`; index into the N1 array) + N3 layer record **pairs**; loader
  0x40ab30 / parser 0x40b1d0 (ev_14f26417…, ev_a4438e26…, ev_bc4498f4…) [high]
- [F-035] `.wrf` is a **generated cache** of per-map segments (create-if-missing in 0x404130;
  writer 0x404200; reader 0x4045e0): `u8 version=3`, `i32 count`, `count × 21 B`
  `{5 float32; u8 flag}`; all 51 files satisfy `size == 5 + 21*count` (8,534 records); flag
  values 0–9, semantics unknown (ev_49e72dad…, ev_3880c397…) [high]
- [F-036] `.ini` files are read by a custom whole-file INI reader, not the framework's registry
  INI: 0x48a3b0 (load/cache), 0x48ffd0 (get value), 0x48fe80 (find section), 0x48ff20 (find key),
  0x4901a0 (get int); whitespace set 0x5fca18 = `"\n\t\r "`; section/key compare is exact
  (0x48fe10) (ev_ca382ec4…, ev_190017c2…) [high]
- [F-037] `profile.dat` = 28-byte header `{u32 count; char name[20]; u32 recordSize=0x6E0}` +
  `count × 1760-byte` records (reader 0x494e10, writer 0x495240, entry ctor 0x495860); shipped
  file = 1 record, 1,788 B, name `ruslan` (ev_1cd42668…, ev_533ed902…) [high]
- [F-038] `highscore.dat` = fixed 0xF0-byte table (10 × 24-byte entries `{char name[20];
  u32 score}`, sorted descending, zero-filled); reader 0x495d70 (no size validation), writer
  0x495e10 inserts the current profile's score/name and rewrites the table only on change;
  `record.dat` = flat array of 32-byte records read by 0x495440, **no writer** in this binary
  (the only `record.dat` string refs and the only name-global ref are inside the loader)
  (ev_ad29de41…, ev_3bc30a46…, ev_79b58b61…) [high]
- [F-039] `data.txt` (257,898 B) is an external `FullName`/`Length` listing of the `data/` tree
  with absolute Windows paths (2,368 lines = 1 blank + 2 header + 2,364 file lines + 1 trailing
  blank; root files are not listed); no binary string reference, mtime 2026-10-08 → not game
  content [high]
- [F-040] Image alpha masks: `ImageLib::GetImage` 0x5892b0 loads `<dir>_<base><ext>` when
  `lookForAlphaImage` is set (`"_"` literal @0x609b5c; the only self-recursive call is 0x58983f,
  second arg 0 — **no `<name>_` suffix fallback**, unlike 1.33 source lines 1601-1603) and copies
  the mask's low byte into the base image's alpha; data has 907 resolved pairs (762 `.tga` over
  `.jpg`, 78 `.gif`/`.gif`, 47 `.gif`/`.jpg`, 19 `.tga`/`.tga`, 1 `.jpg`/`.jpg`) and 8 masks
  without a sibling base (ev_2cd51d19…) [high]
- [F-041] `data/data.xml` is UTF-8 (BOM); font `.txt` descriptors are ISO-8859-1/CP1251 with CRLF;
  `Resources.dtm` block C strings are CP1251; `data.txt` is CRLF [high]
- [F-042] `.dtm` modules are instantiated **by name**: the `GameApp` constructor 0x47f2f0 loads
  `"Arcade"` via 0x48d6d0 (0x47f390), then copies `sMain+0x60`/`+0x64` into GameApp
  +0xC0/+0xC4; the property dispatcher 0x48b4a0 maps `_intXResolution` @0x601380 → `+0x60`
  and `_intYResolution` @0x601390 → `+0x64` (`_strNameGame` @0x601358 → `+0x68`,
  `_strCompany` @0x601368 → `+0xA0`, `_strVersion` @0x601374 → `+0x84`), so
  the copied pair is the 800×600 resolution. The `CBaseMenu`/`CBaseDialog` constructors
  0x49f320 / 0x49e890 also call the by-name loader 0x48d6d0 (their name argument), which
  builds the corresponding `sMenu`/`sDialog` tree through the factory. The factory 0x4945f0 maps
  (type, subtype) → class and 0x48d5a0 recursively builds children (ev_81267760…,
  ev_00bd9871…, ev_33122ccb…, ev_473b2179…) [high]

- [F-043] `.map` N2 objects are prototype **instances**: the record's u16 indexes the N1 prototype
  array (max index < N1 on all 51 files); the prototype's type id selects the class. N2a = number
  of records whose prototype type id ≠ 200, N2b = number whose type id == 200 (exact on all 51
  maps: 41,867 / 269,182). Type 200 → `cInstance` (0x74 B) from a preallocated vector at
  map+0x94/+0x98; all other types go through factory 0x40d460 (switch covering 1, 10, 100,
  201–214, 1001, 1101–1127: cLayer, cOmni, cFolder, cWaterPlane…, cHero, cElevator…cWaterCaustic;
  default `cDynamic` 0x1C0). Every shipped type id is covered
  (ev_3546703d…, ev_bc4498f4…) [high]

## 4b. Phase 4 findings (WinMain / GameApp / sMain / loader) — 2026-10-19

Full evidence: `recon/phase4_evidence.md`. Format as §5: `[F-nnn] claim (address / evidence ID) [confidence]`.

- [F-044] `WinMain` is at **0x481460** (body 0x481460–0x4814cc, 109 B, `RET 0x10` = 4
  parameters). It stores `hInstance` twice (0x62e8ec and 0x62b984), caches
  `LoadCursor(NULL, IDC_ARROW)` at 0x62b980, does `operator new(0x698)` →
  `GameApp::GameApp` 0x47f2f0, stores the pointer at 0x62f234 (`gGameApp`), then calls
  vtable slot 49 (`Init`), slot 48 (`Start`) and slot 17 with the integer 1. The CRT path
  is `entry 0x5c4f92` → `__tmainCRTStartup 0x5c4db2` → `WinMain(0x400000, 0, cmdLine,
  nShowCmd)` (ev_9f6c7573, ev_a8b35728, ev_1f8af6aa) [high]
- [F-045] **RETRACTED 2026-10-19 (Phase 4b)** — the original claim ("binary's `SexyAppBase`
  has 90 own virtuals, not 92; `DialogButtonPress`/`DialogButtonDepress` are not virtuals /
  do not exist") was **wrong**, and `SexyAppBase` is *not* a second fork delta. Both methods
  exist as virtuals and occupy the **secondary `DialogListener` sub-vtable**: `0x60941c`/`0x609420`
  (SexyAppBase) and `0x6002cc`/`0x6002d0` (GameApp) both = `[0x50b9d0, 0x50ba20]`; the standalone
  `DialogListener` vtable `0x609284` = `[0x5215c0, 0x5215c0]` is only the inline-empty bodies.
  Arithmetic: `sexy133/SexyAppBase.h` has **92** `virtual` keywords, of which 2 (lines 479/480)
  override `DialogListener` ⇒ 90 own → primary table `7 + 90 = 97` slots, `2` → secondary table.
  Phase 2's "92-virtual state matches baseline" and Phase 4's "90 own virtuals" were both
  correct; only the interpretation and the slot 79/80 label were wrong. Full evidence:
  `recon/phase4b_corrections.md` §1 [high]
- [F-045b] The two sub-vtable targets are `SexyAppBase::DialogButtonPress` (`0x50b9d0`, 69 B,
  `RET 0x8` ⇒ `this` + 2 ints) and `::DialogButtonDepress` (`0x50ba20`, same), matching
  `sexy133/SexyAppBase.cpp:1016-1030` line for line: `if (theButtonId == ID_YES=1000)
  ButtonPress(2000+id); else if (== ID_NO=1001) ButtonPress(3000+id);` — `0x3E8/0x3E9`,
  `0x7D0/0xBB8`, virtual slots `[vptr+4]` = `ButtonPress(int)` and `[vptr+8]` =
  `ButtonDepress(int)`. The this-adjustment (`ADD ECX,-4` next to `MOV EAX,[ECX-4]`) is folded
  into the callee rather than emitted as a standalone `sub esp,4/pop ecx/add ecx,-4/jmp` thunk;
  functionally identical for a `GameApp*` whose `DialogListener` subobject is at +4 [high for
  behaviour and arguments; "thunk shape" is a codegen detail, see corrections §1.2]
- [F-045c] Independent confirmation of the slot map with the dialog pair removed from the
  primary table: `SexyAppBase` vtable slots 76..86 (`0x6093c4`, `ev_28317f9b…`) = `0x50b840`,
  `0x50b6d0`, `0x50b880`, **`0x50b9c0`×3**, `0x514200`, `0x514230`, `0x48fc30`, `0x50b9c0`.
  Slots 79, 80, 81, 82, 86 are the bare `C3` stub `0x50b9c0` — exactly the five members that are
  `{}` in the header at slots 79/80/81/82/86 (`ModalOpen`, `ModalClose`, `GotFocus`, `LostFocus`,
  `CloseRequestAsync`); 83/84/85 have real bodies. Had 79/80 been the dialog pair they would hold
  `0x50b9d0`/`0x50ba20`. **Slots 79/80 = `ModalOpen`/`ModalClose`** [high]
- [F-046] `GameApp` overrides exactly **6** `SexyAppBase` virtuals: slot 16
  `LoadingThreadCompleted` (0x47fe60), slot 17 `~GameApp` (0x47f4e0, scalar deleting
  dtor), slot 22 `LoadingThreadProc` (0x47fb00), slot 49 `Init` (0x47f7d0), slot 81
  `GotFocus` (0x47fea0), slot 82 `LostFocus` (0x47fed0). The `DialogListener`
  sub-vtable (0x6002cc) is **not** overridden — both slots equal the base
  (ev_74631cb8, ev_589aad04, ev_2bb1e382) [high]
- [F-047] `sizeof(GameApp) == 0x698` — the `operator new` immediate at 0x48147c and the
  highest member written by the ctor (`+0x690`) [high]
- [F-048] `GameApp::GameApp` (0x47f2f0) configures: screen size
  (`mWidth` +0xC0 ← `sMain+0x60`, `mHeight` +0xC4 ← `sMain+0x64`, = 800×600 with the
  shipped `.dtm`), product name (`mProdName` +0x44 ← `sMain+0x68`), version (string at
  +0x398 ← `sMain+0x84`), **the title** (`mTitle` +0x60 ← `mProdName` + " - " (0x5fffac) +
  the version string, via 0x480850 then 0x480900), **the registry key**
  (`mRegKey` +0x7C ← `mProdName`), bytes `+0x5A8`=0 and `+0x5C3`=1, a
  `std::vector<sMain*>` at +0x684, a zeroed 0x44-byte block at +0x63C, `mCFade`=NULL at
  +0x638, `+0x680`=NULL, the 128-entry effect table at 0x62f318 (`0x526620`), and a
  read-only probe of `"test.map"` (which, if the file opens, also stores the name in the
  global `std::string` at 0x628af0). It does **not** touch windowed/fullscreen (+0x343) or
  any 3D flag.
  **Corrected 2026-10-20 (Phase 4d)**: Phase 4's version of this finding claimed the
  constructor "does not touch … the title (+0x60), the registry key (+0x7C)" — that was
  **wrong**; the constructor writes both (0x47f402/0x47f42c and 0x47f47b).
  Evidence: ev_614bbff1, ev_2ad3284d, ev_1f1443e6, ev_acb680db, ev_69d05978 [high]
- [F-049] `mWantFMod` (`SexyAppBase+0xF1`) is **never set to true**: `sexy133` sets it
  false in the ctor and nothing else in the framework writes it, and a byte search for the
  common `mov byte ptr [reg+0xF1], imm8` encodings returned 0 hits. `mNoSoundNeeded` is
  `+0xF0` (both confirmed by `CreateMusicInterface` 0x517c20 reading exactly those two
  offsets, ev_5ae285e1, and by the member order in `SexyAppBase.h:145-146` after the four
  doubles at +0xD0..+0xE8). ⇒ the game always uses the **BASS** backend
  (ev_decaf2af, ev_016b31a0, ev_12e24915, ev_269e387a, ev_6d258c84, ev_8e604d67, ev_c1e4d5f2,
  ev_f97312c3, ev_5b3b4e54, ev_1b1c4f63, evxc9b08139, ev_6c215e03, ev_010130d5,
  ev_953a89ab). **Downgraded high → medium-high on 2026-10-19 (Phase 4b)** and corroborated
  by the shipped-file census: the game folder contains exactly one DLL, `bass.dll`
  (92,216 B, 2006-04-19, sha256 `3627adef7e04dd7aa9b8e116d0afc11dcee40d0e09d573210a4f86bdc81a80b6`),
  and no `fmod.dll` anywhere in the tree. Both backends are nevertheless compiled in and carry
  loader strings (`.\\bass.dll` @0x60a080, `fmod.dll` @0x60a690; ev_5ebe8119, ev_443f39c4), so
  the census is corroboration, not proof; I could not pin the `LoadLibrary` call site — a dword
  byte search for 0x60a080/0x60a690 returns 0 hits (MSVC pooled-string addressing, ev_ea8012de,
  ev_dd02be8c) [medium-high]
- [F-050] `GameApp::Init` (0x47f7d0) order: `SexyAppBase::Init` → global 0x62f224 = this →
  `0x495440` record.dat → `0x494e10` profile.dat → on failure defaults
  (fullscreen/music/sfx flags = 1, `SetMasterVolume(0.5)` from 0x60d108,
  `SetMusicVolume(0.7)` from 0x60d6b0) else profile bytes +0x1C/+0x1D and floats
  +0x20/+0x24 → `0x47ee30` → `gSexyAppBase->SwitchScreenMode(gFullScreen==0, byte@0x6273ad,
  false)` (slot 67) → `0x495d70` highscore.dat → `new CFade` (0x98 B, ctor 0x520e20,
  vtable 0x603b74) stored at +0x638 → CFade vtable slot 40 with (mWidth, mHeight, 0, 0)
  → `mWidgetManager` (+0x320) vtable slot 3 → `LoadResourceManifest("data/data.xml")`
  (0x516bf0, string at 0x5fffe4) → ResourceManager (+0x62c) vtable slot 15 with the group
  name `"Loading"` (string at 0x5ffff4) → `0x483470` → CFade +0x88/0x8C/+0x90 =
  0/-1/**0 if the byte at 0x628b04 is non-zero, else 1**, and the call `0x47ff60` receives
  **1 if the byte is zero, else 0** → failure path: `this+0x4fd = 1; ShowResourceError(true)`
  (ev_0e30f9db, ev_2ad3284d) [high]
  **Corrected 2026-10-20 (Phase 4d)**: this finding said
  `CFade+0x90 = (byte@0x628b04?1:0)` and `0x47ff60(byte@0x628b04==0)`, i.e. the *opposite*
  sense. The instructions are `0x47faaf: CMP dword ptr [0x00628b04], EBX` /
  `0x47facf: JNZ 0x0047fadf`, and the two branches store `+0x90 = 1` and push `1` (byte == 0)
  versus `+0x90 = 0` and push `0` (byte != 0) — the stored value and the argument always
  agree, and both are the inverse of what was written here.
- [F-051] MSVC 2005 `std::basic_string<char>` in this binary is **0x1C bytes**:
  4 unused bytes, `_Bx` at +0x04 (16 B), `_Size` at +0x14, `_Res` at +0x18 (15 = SSO).
  Proved by the out-of-line assign helpers 0x403ad0 / 0x403990 and by every string
  initialisation in the binary (ev_b5bcf321, ev_25daa202, ev_b37cb623) [high]
- [F-052] Every `std::vector` in the loader is addressed through a pointer whose
  `_Myfirst` is at **+4**, `_Mylast` at +8, `_Myend` at +0xC — confirmed three times
  (`GameApp+0x684`, `sObject+0x20`, `sObject+0x30`) from the inlined push_back bodies
  0x48e0f0 and 0x48dfe0 (ev_54542bef, ev_ad72d2fe, ev_6245b0e4, ev_614ae75d) [high]
- [F-053] **CORRECTED 2026-10-20 (Phase 4c)**: `sObject` layout: `+0x00` vptr,
  **`+0x04` `std::string mName`** (NOT +0x08 — see below), `+0x20` children
  vector (first +0x24, last +0x28, end +0x2C), `+0x30` property vector (first +0x34,
  last +0x38, end +0x3C, element 0x38), `+0x40` `mType`, `+0x44` `mSubTypeId`, `+0x48`
  direct parent, `+0x4C` second parent slot (only reset when the parent is NULL), `+0x50`
  root/owner. `sObject::vftable` = 0x601494, 17 slots. Ctor 0x48fd70 (ev_b37cb623,
  ev_614ae75d, ev_6245b0e4) [high for the offsets; the +0x20 children vector is an
  **inference** from the push_back shape + factory tree, not a direct read]
- [F-054] `sMain` (`sizeof == 0xBC`, vtable 0x6014dc — **17 slots identical to
  `sObject`, so `sMain` overrides nothing**) has `+0x60` int, `+0x64` int,
  `std::string` at `+0x68`, `+0x84`, `+0xA0`. Property mapping verified by key length in
  the dispatcher 0x48b4a0 (12 = `_strNameGame` → +0x68, 11 = `_strVersion` → +0x84,
  11 = `_strCompany` → +0xA0, 15 = `_intXResolution` → +0x60, 15 = `_intYResolution`
  → +0x64) and cross-checked against the GameApp constructor copies and F-042. The
  `_strPathData` property present in `Resources.xml` has no destination field in
  `sMain`. Ctor 0x48fb40 (ev_b83fd52c, ev_49fdcd8a, ev_78eb8676) [high for layout and the
  two ints; medium for which 11-char key is version vs company]
- [F-055] The `.dtm` factory 0x4945f0 maps (type, subType) → class on 23 rows; it agrees
  with the independent file-derived map in `tools/parse_dtm.py` on **all 23**, including
  every object size (`sMenu`/`sDialog` 0x60, `sText` 0xB4, `sObjButton` 0x10C,
  `sObjCheckbox` 0x110, `sUnkn` 0x60, `sListBox` 0xB8, `sEditBox` 0xAC, `sSprite` 0xDC,
  `sObjectBar` 0x118, `sSpriteLeaf` 0x108, `sSpriteOblako` 0xF4, `sSpriteWater` 0x10C,
  `cEmitterInterface` 0x27C, `cParticleInterface` 0x100, `sSpriteHorde` 0x100,
  `sSpriteCaustic` 0x15C, `sSpriteWave` 0x120, `sSpriteSkew` 0x198, `sSpriteEyes` 0xF4,
  `cFishArea` 0xE8, `cMapArrow` 0xE4, `cButtonGlow` 0x104, `cAnimSprite` 0xE4)
  (ev_b37cb623) [high]
- [F-056] `LoadModuleByName` (0x48d6d0) special-cases `type == 0`: it always news an
  `sMain` (0xBC B) and pushes it into the caller-supplied child list instead of calling
  `BuildChild`; every other type goes through `BuildChild` (0x48d5a0), which
  recurses through `mChildCount` and returns the total number of property bytes
  consumed. `LoadResourcesDtm` (0x48a5d0) opens `data\resources.dtm` (0x60130c) and its
## 5b. Phase 4c / 4d findings (source fix-up) — 2026-10-19/20

Full evidence: `recon/phase4c_corrections.md` and `recon/phase4d_corrections.md`.
Format as §5: `[F-nnn] claim (address / evidence ID) [confidence]`.

- [F-057] **The namespaces of the game classes are NOT uniform — F-007 was wrong.**
  The complete RTTI type-descriptor list (ev_f5861c7c, 207 names) shows MSVC's two
  manglings: `.?AV` = `class`, `.?AU` = `struct`/`union`. The split is:
  * **global namespace, `struct`**: the whole base toolkit — `sObject` (`.?AUsObject@@`,
    ev_331ee30f), `sMain` (`.?AUsMain@@`, ev_bc7a2700), `sSprite`, `sText`, `sMenu`,
    `sDialog`, `sButton`, `sObjButton`, `sObjCheckbox`, `sObjectBar`, `sUnkn`,
    `sEditBox`, `sListBox`, `sListener` — and the map/world classes (`cXxx`, `cContext`),
    plus `cTGAImage`/`cFileImage`; `PakInterface`/`PakInterfaceBase` are `.?AV` (`class`).
  * **`namespace Sexy`, `struct`**: the specialised sprites and effects —
    `Sexy::sSpriteLeaf/Oblako/Water/Horde/Caustic/Wave/Skew/Eyes`,
    `Sexy::cEmitterInterface`, `Sexy::cParticleInterface`, `Sexy::cFishArea`,
    `Sexy::cMapArrow`, `Sexy::cButtonGlow`, `Sexy::cAnimSprite`, `Sexy::cGame`,
    `Sexy::cIntroSplash`.
  * **`namespace Sexy`, `class`**: the Widget-derived game UI — `GameApp`
    (`.?AVGameApp@Sexy@@`, ev_6fd7d8df), `CFade` (`.?AVCFade@Sexy@@`, ev_4da91916),
    `CBaseMenu`, `CBaseDialog`, the eleven `CDialog*`, `CMainMenu`, `CMapMenu`,
    `CShopMenu`, `CLoadLevel`, `CLoadingMenuGame`, `CFinalMenu`, `CSlideMenu`,
    `CWinMenu`, `CGameOver`, `CLevelUp`.
  ⇒ "game classes live inside namespace Sexy" is wrong as a blanket statement: the sXxx
  toolkit is global, only its derived sprite variants and the whole Widget layer are in
  `Sexy` [high]
- [F-058] **REWRITTEN 2026-10-20 (Phase 4e)** -- `SexyAppBase`'s member layout in
  the binary vs the 1.33 header.  The Phase-4d version of this finding was
  **wrong**: it claimed the divergence was a *width* mismatch in the zone
  +0x5A8..+0x5CC plus "four extra bytes at +0x5EC".  The alias-aware re-run of
  the constructor (see F-070) shows something much simpler and fully
  self-consistent:
  * **The binary's `SexyAppBase` is the 1.33 header's layout with FOUR EXTRA
    BYTES inserted in the demo zone.**  Every member from `mDemoLength` onwards
    is shifted by **+4**:
    `mDemoLength` +0x564 -> +0x568, `mDemoNeedsCommand` +0x574 -> +0x578,
    `mDemoCmdOrder` +0x57C -> +0x580, `mSyncRefreshRate` +0x5A8 -> +0x5AC,
    `mMinVidMemory3D` +0x5C4 -> +0x5C8, `mRecommendedVidMemory3D` +0x5C8 ->
    +0x5CC, `mScreenBounds` +0x5D0 -> +0x5D4, `mWindowAspect` +0x5E4 -> +0x5E8,
    `mStringProperties` +0x5EC -> +0x5F0, `mResourceManager` +0x628 -> +0x62C.
  * The shift is **proven by six constants** the constructor writes
    (0x508f10): `mDemoNeedsCommand = true` @+0x578 (=1), `mDemoCmdOrder = -1`
    @+0x580, `mSyncRefreshRate = 100` @+0x5AC, `mMinVidMemory3D = 6` @+0x5C8,
    `mRecommendedVidMemory3D = 14` @+0x5CC, and `mScreenBounds = 0,0,0,0`
    (four dwords) @+0x5D4..+0x5E0.  All six match the 1.33 constructor's
    assignments (`sexy133/.../SexyAppBase.cpp:268-283`) exactly.
  * **There are NO extra bytes at +0x5EC.**  The Phase-4d claim was an artefact
    of the old tool, which inserted a *synthetic* 4-byte member at +0x5EC to
    make the model fit; with the synthetic removed the 1.33 header's five
    property maps land exactly on the binary's +0x5F0/+0x5FC/+0x608/+0x614/
    +0x620 (head pointer at +4, size at +8, 12 bytes each) and
    `mResourceManager` on +0x62C.  The old "mAspectCorrect / mAspectNoStretch"
    speculation is **withdrawn**.
  * The four extra bytes are at **+0x564** (the header's `mDemoLength` slot);
    the exact insertion point is an **inference** -- the constructor never
    writes +0x564..+0x567, so the position is not observable.  They are named
    `unk_0x564[4]` in `src/framework/SexyAppFramework/SexyAppBase.h`.
  * The **tail differs**: the binary writes 0 at +0x630 and never touches
    +0x634, whereas the 1.33 header declares `uint mZylomGameId` (+0x630, in a
    `#ifdef ZYLOM`) and `LONG mOldWndProc` (+0x634).  The framework's own
    constructor assigns `mOldWndProc = 0` (SexyAppBase.cpp:264) and nothing
    assigns `mZylomGameId`, so the binary's revision has **mOldWndProc at
    +0x630** and an unknown 4-byte member at +0x634 (F-071).
  * `sizeof(SexyAppBase) == 0x638` in the binary and in the patched header,
    and `GameApp`'s first own member is at +0x638 -- confirmed independently by
    `operator new(0x698)` (0x48147c) and the `new CFade` store at +0x638
    (0x47f967).
  * **Members confirmed by the constructor: 123 of the 156 header members
    below +0x5A8** (112 before the register-alias fix).  The 33 that are not
    confirmed are simply never written by the constructor -- they are not
    contradicted.  Full table: `recon/sexyappbase_layout.md`.
  * Tool: `tools/sexyappbase_layout_diff.py` (v2, alias aware; input
    `recon/phase5a_evidence.json.gz`, evidence `ev_11854fef`).
  [high for the +4 shift and the offsets; the insertion point of the four
  extra bytes is an inference; the identity of the +0x634 member is unknown]

- [F-059] `SexyAppBase::mResourceManager` is at **+0x62C** and is allocated by
  `SexyAppBase`'s own constructor (`CALL 0x4F55A0`, `MOV [ESI+0x62C], EAX` at 0x509E9A) —
  it is a **base-class** member, not a GameApp one. `LoadResourceManifest` (0x516BF0) reads
  the same offset. Phase 4 modelled +0x62C as a GameApp member [high]
- [F-060] `SexyAppBase`'s constructor also initialises a `std::string` at **+0x398**
  (0x50902B: `LEA ESI,[EDI+0x398]` + the empty-string pattern) — the string the GameApp
  constructor overwrites with the module's version string. So +0x398 is a base member too,
  not a GameApp one. The member's name is **unknown** (`mProductVersion` is a candidate —
  inference only) [high for the fact, unknown for the name]
- [F-061] `Sexy::CFade`'s base chain, from the RTTI: `CFade : public Sexy::Widget`,
  `Sexy::Widget : public Sexy::WidgetContainer` (COL 0x6172EC → CHD 0x617300 → BCD
  0x617320/0x615F84/0x615FBC, numBaseClasses 3, mdisp 0 for all three;
  ev_e5798358, ev_a2ae30a2, ev_b8d4e357, ev_b3ac7376, ev_2f28e283). The
  `mWidgetManager->AddWidget(theFade)` call (WidgetManager vtable slot 3 =
  `WidgetContainer::AddWidget(Widget*)`) therefore casts to `Sexy::Widget*` [high]
- [F-062] The `LoadProperties` scratch buffer (0x800 bytes, 0x48D3E0) cannot overflow on
  the shipped data: the longest key+value pair is 38 bytes in block A (18 + 20), 47 in
  block B (7 + 40) and 180 in block C (4 + 176), measured over the whole
  `data\resources.dtm` [high]
- [F-063] `0x480AF0` is `basic_string::append(const char*, size_type)`, not `assign` — the
  new length is computed as `_Size + len` (0x480B5C/0x480B5F) and the copy lands at the end
  of the string, with an aliasing check at 0x480B0D (ev_53e613da). Phase 4c's title assembly
  used `assign` and would have produced `"<version>"` instead of
  `"<prodName> - <version>"` [high]
- [F-064] `GameApp::LoadingThreadProc`'s test of the byte at `this+0x341` **returns** from
  the function (the `JNZ 0x47FDF1` target is the epilogue), it does not break out of the
  loading loop (ev_94c2c943) [high]

## 5c. Phase 4e / 5a findings (Step 0 tidy + the sXxx toolkit foundation) — 2026-10-20

Full evidence: `recon/phase4e_corrections.md` and `recon/phase5a_evidence.md`.
Format as §5: `[F-nnn] claim (address / evidence ID) [confidence]`.

- [F-065] **`sObject`'s +0x20..+0x2C are FOUR INTS (`mX`, `mY`, `mWidth`,
  `mHeight`), NOT a `std::vector<sObject*> mChildren`.**  F-053's claim was an
  inference and it is **wrong**.  The SPRITE branch of the property dispatcher
  writes `_intX` -> +0x20, `_intY` -> +0x24 (0x48ba04 / 0x48baa3), `_intWidth`
  -> +0x28 and `_intHeight` -> +0x2C (0x48bc42 / 0x48bc00), and
  `sText::Draw` (0x48de50) assembles those four ints into a Rect before
  calling `Font::DrawString` (ev_1f31437).  `sObject`'s constructor zeroes
  exactly those four words (0x48fda9..0x48fdb2) and only the property vector's
  three words at +0x34..+0x3C (0x48fdb5..0x48fdb8) -- the vector's head word
  at +0x30 is never written, which is what a compressed-pair container looks
  like (ev_502a8be3).  The loader never fills a children vector; the tree
  lives in the caller's `std::vector` (F-056).  **The corrected `sObject`
  layout**: +0x00 vptr, +0x04 `std::string mName`, +0x20/+0x24/+0x28/+0x2C
  `mX`/`mY`/`mWidth`/`mHeight`, +0x30 property vector, +0x40 `mType`, +0x44
  `mSubTypeId`, +0x48 `mParent`, +0x4C `mParent2`, +0x50 `mOwner`, +0x54
  `mFlag`, +0x58 `mValue`, +0x5C `mValue2`, sizeof 0x60 [high]
- [F-066] **All 17 `sObject` vtable slots (0x601494) are now disassembled and
  named from behaviour**: 0 `GetValue()` -> +0x58 (0x48fc00), 1
  `SetValue(int)` -> +0x58 (0x48fc10), 2 `PostLoad()` = empty (0x50b9c0,
  called once per object by BuildChild at 0x48d618), 3 `SetImage(int)` -> +0x5C
  (0x48fc20), 4 `Draw(Graphics*)` (0x521650), 5 `DrawOverlay(Graphics*)`
  (0x521650), 6 `MouseMove(int,int)` (0x5215c0), 7 `MouseDown(int,int,int)`
  -> false (0x48fc30), 8 `MouseUp(int,int,int)` -> false (0x48fc30), 9
  `Scroll(int,int,int)` (0x591080), 10/11/12 empty (0x521650), 13
  `SetFlag(BYTE)` -> +0x54 (0x48fc40; the dispatcher calls it with the literal
  1 at 0x48b4e6), 14 `AttachToParent()` -> `mParent->mParent2 = this`
  (0x48fc50), 15 `CanAttachTo(sObject*)` -> compares `mParent` and then calls
  the ARGUMENT's slot 14 (0x48fc60), 16 empty (0x5215c0).  Evidence:
  ev_a7c62eaf, ev_f15d6a278, ev_f0b9116f5, ev_a4446af0d, ev_8a49b86b7,
  ev_1b3b7b009, ev_23850cba7, ev_57596d862, ev_4b14846e, ev_a02113b29,
  ev_8245184ca; the table bytes: ev_19ad7fdd [high for the bodies; the NAMES
  are behavioural -- the binary has no symbols]
- [F-067] **The `.dtm` block B and C readers are reconstructed.**  Block B
  (0x48a790) is the **image table**: 170 objects x 5 properties (`key`, `path`,
  `preload`, `column`, `row`); the entry builder 0x48cc30 stores the strings
  at entry+0x00 (`key`) and +0x1C (`path`), a byte at +0x38 (`preload` !=
  "0"), and ints at +0x3C (`column`) and +0x40 (`row`) -- a **0x48-byte entry**
  appended to the global `std::vector` at 0x62F8A0 (0x48e2a0).  Block C
  (0x48d210) is the **UI string table**: 290 objects x 2 properties (`key`,
  `text`); the entry builder 0x48ca80 stores the strings at entry+0x00 and
  +0x1C -- a **0x38-byte entry** appended to the global vector at 0x62F890
  (0x48e180).  The game reads the image table through 0x48AC50 (the "load an
  image by key" helper the SPRITE branch calls for `_keyImg`) and the string
  table through 0x48B100.  Evidence: ev_acbbe737, ev_151578da, ev_7532b066,
  ev_6fd3a6ee, ev_28dc189c, ev_a8757cac, ev_931fa25c, ev_3f3cc2b6 [high]
- [F-068] **`sSprite` reconstructed**: vtable 0x601834, 19 slots (the 17
  `sObject` slots plus slot 17 = 0x48dd90 and slot 18 = 0x48ddf0, both of which
  walk a callback vector and call every entry as `(this, int)`); slot 4 is
  overridden (0x48dd40: `if (mFlag && mImage && mDrawCallback) { slot17(arg);
  mDrawCallback(this,arg); slot18(arg); }`).  Layout: +0x60 `Image* mImage`,
  +0x64 `Sexy::Color mColor` (4 ints), +0x74 an **unidentified framework
  object** of 0x44 bytes (constructor 0x4eb350), +0xB8 the draw-callback
  vector, +0xC8 the default callback (0x48a480), +0xCC the second vector;
  sizeof 0xDC.  Constructor 0x494560.  Evidence: ev_74646148, ev_28a2325a,
  ev_6b4779bf, ev_0f142d0, ev_8d8301b, ev_f2b14ff [high]
- [F-069] **The property dispatcher 0x48b4a0 dispatches on `mType` (+0x40)**
  and always calls **vtable slot 13 with the literal 1** first
  (0x48b4dd..0x48b4e6) -- i.e. `mFlag` is set before any property is applied.
  Its property keys are the literals at 0x601358..0x601424: `_strNameGame`,
  `_strCompany`, `_strVersion`, `_intXResolution`, `_intYResolution`, `_intX`,
  `_intY`, `_intWidth`, `_intHeight`, `_keyImg`, `_colorItemSpr`,
  `_intAlphaSpr`, `_strModeDraw` ("NORMAL"/"ADD"), `_keyText`, `_intAlign`,
  `_strFontName`, `_intLineSpacing`, `_colorItem`, `_intDeltaX`, `_intDeltaY`,
  plus the block keys `key`, `path`, `preload`, `column`, `row` and `text`.  The
  property element is `{std::string mKey; std::string mValue;}` = **0x38
  bytes**; the dispatcher compares the key's length first and then the text.
  Evidence: ev_c588db39, ev_13395bd3, ev_95923b40, ev_2dc60561 [high]
- [F-070] **The `SexyAppBase` constructor must be analysed with REGISTER
  ALIASING.**  Phase 4d only collected `[EDI+0xNN]`, but the constructor keeps
  `this` in EDI *and* re-derives it into ECX/ESI/EAX and into the stack slot
  EBP-0x154 (`MOV ESI, [EBP-0x154]` at 0x509df1).  Tracking every alias
  raises the number of distinct member offsets seen from 199 to 209 and the
  number of confirmed members below +0x5A8 from **112 to 123**; the newly
  visible ones are `mWidgetManager` (+0x320, `operator new(0x1FC)` +
  `WidgetManager` ctor 0x51fc10), `mPrimaryThreadId` (+0x33C), `mTabletPC`
  (+0x36A, `GetSystemMetrics(SM_REMOTESESSION)`), the three demo bools
  (+0x50C..+0x50E) and the whole demo/3D zone +0x568..+0x5AB.  The re-run also
  produced the +4 shift of F-058.  Tool: `tools/sexyappbase_layout_diff.py`
  (v2), report `recon/sexyappbase_layout.md` [high]
- [F-071] **The "ZYLOM was defined" claim is retracted.**  F-058 (Phase 4d)
  inferred it from the presence of a member at +0x630 (`mZylomGameId`).  With
  the corrected layout the only write at +0x630 is 0, which is exactly what the
  1.33 constructor's `mOldWndProc = 0` (SexyAppBase.cpp:264) produces, and
  +0x634 is never written at all.  The binary's revision therefore has
  `mOldWndProc` at **+0x630** and an unknown 4-byte member at **+0x634**
  (`mZylomGameId` is a candidate).  Whether `ZYLOM` was defined **cannot be
  concluded** from the layout.  Evidence: ev_11854fef [high for the writes;
  unknown for the +0x634 member]
- [F-072] **Toolchain correction.**  `_ITERATOR_DEBUG_LEVEL` is a **VS2010+**
  switch, so the Phase-4d note that the binary "uses the release
  `_ITERATOR_DEBUG_LEVEL`" was wrong.  The container layouts the binary uses
  (`std::string` 0x1C, `std::vector` 0x10, `std::map`/`list`/`set` 0x0C -- the
  compressed-pair layout with the `_SECURE_SCL` leading word) are the
  **VS2005/VS2008** layouts.  The layout assertions added in Phase 4e are
  therefore only expected to pass when the framework is compiled with **VS2005
  or VS2008**. [high]
- [F-073] `GameApp`'s constructor sets `mDebugKeysEnabled = false` (+0x5A8) and
  **`mAutoEnable3D = true`** (+0x5C3) (0x47f395 / 0x47f39b, ev_614bbff1).  Under
  the Phase-4d layout these were unknown bytes; F-048's claim that the
  constructor "does not touch ... any 3D flag" is therefore **wrong**.  The
  byte at +0x341 (`mShutdown`) is tested by `LoadingThreadProc` and makes it
  RETURN (F-064). [high]

## 6. Inferences (not yet verified)

- Win32 imports suggest HTTP crash reporting and an update check, no multiplayer hosting (recon report sec. 3).
- The non-vtable pointer tables at 0x5ed3d4/0x5ed490 etc. are CRT-internal dispatch/thunk tables (targets sit in the static-CRT tail of .text; base facts in F-010). [medium]
- The sXxx toolkit is likely an in-house UI layer built on Widget (categorised Game; see F-008 footnote in §2). [medium]
- The 4 extra `Sexy::Image` virtuals (F-016/F-017) are fork additions implementing extra D3D-only blit primitives for this title; base stubs return 0 so all 2D paths ignore them. [medium]
- "1.33" as the label for `b2daf5a`: supported by the 1.34 changelog and by the 1.33 code-reference doc added in the merge commit; the repo has no 1.30–1.32 history, so the hard bound is "pre-1.34".  **Phase 4e**: the binary's `SexyAppBase` differs from the 1.33 header by four bytes in the demo zone, so the binary is *not* the 1.33 header verbatim -- the version label is now **"between 1.30 and 1.33"**.  The four extra bytes are consistent with an OLDER framework revision that had different 3D/vsync/demo members; the identity of the revision is **unknown**. [medium for the "older revision" hypothesis, high for the layout]
- `cUnit`/`cTransfer`/`cBaseStone`/`sButton` are plain non-polymorphic structs (from `.?AU` TDs + no secondary vtables anywhere). [medium]

## 7. Open questions / unknowns

1. ~~Which SexyAppFramework version (or fork)?~~ **Answered 2026-10-19, REFINED 2026-10-20
   (Phase 4e)**: of the 10 items in `Framework 1.34 Changes.txt` used as discriminators (§3.1),
   **8 verified in the binary (D1-D8), 1 unverified (D9), 1 a lower bound (D10)**.  The binary
   is therefore **pre-1.34**, and the closest source tree is the 1.33 header — but **not
   verbatim**: `SexyAppBase` has four extra bytes at +0x564 and a different tail order
   (F-058/F-070/F-071).  **Version label: "between 1.30 and 1.33"**.  The hypothesis that the
   binary's framework revision is an *older* one with different 3D/vsync/demo members is an
   **inference**.  One game-specific structural delta (Image +4 virtuals, §3.2).
2. Names/roles of the 4 extra `Sexy::Image` virtuals (F-016/F-017): no symbols; only DDImage
   implements them (D3D-only). Which game feature calls them? (probably the 3D sprite/rideable path)
3. ~~Where is `main.pak` and what is its exact format?~~ **Answered 2026-10-19**: there is no
   `.pak`; the PAK path is compiled in (`main.pak` @0x6091d8, one `AddPakFile` call at 0x518040)
   but always falls back to plain `fopen` (§4.0). Format of a hypothetical pak is therefore moot;
   `PakInterface` still matches 1.33 (FRead/XOR 0xF7 verified in Phase 2).
4. Default audio backend: **BASS unless `mWantFMod` is set** (SexyAppBase::CreateMusicInterface
   selects `new BassMusicInterface` by default, `new FModMusicInterface` when `mWantFMod` is
   true). Who sets `mWantFMod` in the game is a Phase 4 question.
5. ~~Is `data.txt` produced by the game, by a tool, or by the user?~~ **Answered 2026-10-19**:
   external listing, no binary reference, mtime 2026-10-08 (§4.1, F-039) — not game content.
6. Exact original game title and publisher (not present in strings); `Resources.xml`
   `_strNameGame="Алекс Гордон"`, `_strCompany="DayTerium"`, `_strVersion="v.1.0.3"`
   (0x? none — XML file, not binary) and `credits_*` images support DayTerium + Alawar
   (F-028), still **not confirmed**.
7. What are the CRT-side tables at 0x5ed3d4 / 0x5ed490 exactly? (low priority; not classes)
8. Multi-vtable layout details for the dialog classes (adjustor thunks for
   ButtonListener@136 / sListener@336) — confirm in Phase 8.
9. Coverage limit from Phase 2: are there further framework-file deltas vs `b2daf5a` outside the
   ~15 files that were actually diffed? (check opportunistically in later phases, per function
   when reconstructing)
10. Phase 3 format unknowns: `.map` 64-byte header fields and per-class object body fields;
    `.wrf` flag-byte semantics; `.dtm` unused factory branches (sprite subtypes 2/5/15);
    `highscore.dat`/`record.dat`/`profile.dat` record fields (see `recon/phase3_formats.md` §6).

11. ~~The third virtual `WinMain` calls — vtable slot 17 with the integer `1`.~~ **Answered
    2026-10-19 (Phase 4b)**: it is **not** argument-less. `WinMain` pushes the flag
    (`PUSH 0x1` @0x4814c1) and slot 17 is the **scalar deleting destructor** `~GameApp`
    (`0x47f4e0`: `CALL 0x47f530; TEST byte [ESP+8],1; JZ; operator delete 0x5c2ce3; RET 0x4`;
    ev_7a306c58…). So `WinMain` ends with **`delete gGameApp;`** and returns 0
    (`XOR EAX,EAX; POP ESI; RET 0x10`). Base slot 17 = `~SexyAppBase` `0x509ef0`, same shape
    (ev_b37d75ec…). WinMain read reproduces Phase 4's `ev_1f8af6aa` exactly. Q11 answered.
12. ~~Are slots 79/80 `ModalOpen`/`ModalClose` or `DialogButtonPress`/`DialogButtonDepress`?~~
    **Answered 2026-10-19 (Phase 4b)**: slots **79/80 = `ModalOpen`/`ModalClose`** (both the
    bare `C3` stub `0x50b9c0`), and the two dialog callbacks live in the secondary
    `DialogListener` sub-vtable (`0x50b9d0`/`0x50ba20`). Slots 79, 80, 81, 82, 86 are all
    `0x50b9c0` = exactly the five `{}` members at those slots; see F-045b/F-045c. Also settled
    as a side effect: nothing in the binary iterates `mDialogList` calling `Widget::ButtonPress`
    for this purpose — `DialogButtonPress` forwards straight to the `ButtonListener` slots.
    Q12 answered; F-045 retracted.
13. **Partly answered (Phase 4c/4d)**. `+0x398` and `+0x62C` are **SexyAppBase
    members**, not GameApp ones (F-059/F-060); their names are still unknown. `+0x508`,
    `+0x5A8`, `+0x5C3`, `+0x4FD` are likewise base members. The globals are now named
    `unk_<address>`. The helpers 0x480850/0x480900 are **reconstructed** (they build
    `mProdName + " - " + version`); 0x47EE30, 0x483470, 0x47FF60 are still
    declare-only stubs.
14. **Phase 4**: `ResourceManager` vtable slot 15 (`0x4f9690`, called with the group name
    `"Loading"`) -- believed to be the eager group loader; the `sexy13` method name was
    not pinned (ev_3bf03d58). Likewise `CFade` vtable slot 40, called with
    `(mWidth, mHeight, 0, 0)`. Phase 4d re-read the call: slot 15 takes **one**
    argument (a `const std::string&`) and returns bool.
15. ~~**What fills `sObject::mChildren`?**~~ **Answered 2026-10-20 (Phase 5a, F-065):
    there IS no children vector.**  `sObject+0x20..+0x2C` are four ints (`mX`,
    `mY`, `mWidth`, `mHeight`) -- the SPRITE branch of the dispatcher writes
    `_intX`/`_intY`/`_intWidth`/`_intHeight` there and `sText::Draw` builds a Rect
    from them.  F-053's "+0x20 children vector" was an inference and is WRONG.
    The module tree is kept in the caller's `std::vector` (F-056) and the object
    tree is linked through `mParent` (+0x48) / `mParent2` (+0x4C) / `mOwner` (+0x50).
16. **Phase 4**: the SPRITE / TEXT / BTN / UNKN branches of the property dispatcher
    0x48b4a0 were characterised only at key-length level; they are Phase 5 work. Blocks B
    and C of `Resources.dtm` (0x48a790 / 0x48d210) were not decompiled -- only their file
    layout is known (Phase 3).
17. **Phase 4e: RESOLVED and the question was wrong.**  There are **no** "four extra
    bytes between `mWindowAspect` (+0x5E4) and the first property map (+0x5F0)":
    the five property maps sit exactly at +0x5F0/+0x5FC/+0x608/+0x614/+0x620 and
    `mResourceManager` at +0x62C, exactly as the 1.33 header says.  The real
    divergence is **four extra bytes at +0x564** (the demo zone), which shift every
    member from `mDemoLength` onwards by +4 (F-058/F-070).  The
    `mAspectCorrect`/`mAspectNoStretch` speculation is **withdrawn**.
18. **Phase 4e: RESOLVED.**  +0x398 is `mProductVersion`, +0x4FD is
    `mLoadingFailed`, +0x508 is `mCompletedLoadingThreadTasks`, +0x341 is
    `mShutdown`, +0x62C is `mResourceManager` -- all of them are ordinary 1.33
    header members at their 1.33 offsets (they sit below +0x564 and are therefore
    NOT shifted).  +0x5A8 is `mDebugKeysEnabled` and +0x5C3 is `mAutoEnable3D`
    (both shifted by +4).  The identity of the +0x634 member is still unknown
    (F-071).
19. **Partly answered (Phase 5a)**: the seven unknown `sObject` vtable slots are
    **closed** -- all 17 slots are disassembled and named (F-066).  **Still open**:
    `0x47F530` (`~GameApp`'s body), `ResourceManager` slot 15's name, `CFade` slot 40's
    name, the literal at 0x60004C in `LoadingThreadProc`, the base classes of the
    remaining Phase 5b module classes (sMenu/sDialog/sText/sButton/sEditBox/sListBox/
    sObjectBar), the five sprite draw callbacks (0x48a430/0x48a450/0x48a460/0x48a470/
    0x48a480) and the framework class at `sSprite+0x74` (constructor 0x4eb350).
20. **Never done**: nothing in `src/` has ever been compiled — there is no compiler on
    this machine (`g++`, `gcc`, `clang++`, `cl`, `tcc`, `cc`, `i686-w64-mingw32-g++` all
    absent). The compile-time layout assertions added in Phase 4c are therefore still
    unevaluated. Phase 10 (Windows build) is where the first compile will happen.
## 8. Reconstruction conventions

- Reconstructed code lives in `src/`, one `.cpp/.h` per class, named like the original class.
- Every function gets a header comment:
  ```
  // Original: 0xADDRESS  Confidence: high|medium|low  Verified: yes|no
  ```
- Style follows the Sexy framework (types, naming, `Sexy` namespace).
- Do not modernize, fix bugs, or add features. Preserve observed behavior.
- Unknown struct fields: `unk_0xNN` with the offset and a note.

## 9. Verification log

| Date | Unit | Method (behavior test / byte compare) | Result | Notes |
|---|---|---|---|---|
| 2026-10-16 | cHero COL/CHD/vtable | Byte compare: fresh REA reads vs offline walk | MATCH | 42 slots; ev_70442f03, ev_ee58ed2b, ev_8bddcb0b |
| 2026-10-16 | Vtable region 0x605a1c–0x605b00 | Byte compare: meta/COL/slot adjacency (SysFont 12 slots etc.) | MATCH | ev_d9c7fe07…; confirms method counts stop correctly |
| 2026-10-16 | All 207 classes | Parse consistency: every COL→TD resolves to a labeled class; 0 unresolved | PASS | L/R evidence; tools/build_class_table.py |
| 2026-10-19 | Image vtable / FRead / DDImage slot 51 | Byte compare vs 1.33 header: 21 slots, XOR 0xF7, no LockSurface guard | MATCH (pre-1.34) | ev_ea174085, ev_d31ca156, ev_346f04b9, ev_a0cb3c65 |
| 2026-10-19 | 8 independent 1.34 changelog items (D1–D8) | Behavior/byte compare against 1.33 vs 1.34 source forms | ALL pre-1.34 | §3.1; recon/phase2_evidence.md |
| 2026-10-19 | XMLParser::NextElement 0x4e9d80 | Instruction-level: `CMP BX,0x3d` without `!AttributeVal` test | 1.33 form | ev_532aa6d9 |
| 2026-10-19 | D3DInterface::PreDraw 0x4afe10 | Decompile: SetRenderTarget `[mD3DDevice]+0x20` w/o NULL checks | 1.33 form | ev_f0c93c45 |
| 2026-10-19 | 16 slot-0 dtor/entry probes | Decompile shape check (deleting dtors, purecall slots, ICF stubs) | consistent | ev_d4e2eefd, ev_8eb2eb55 |
| 2026-10-19 | 5 no-vtable classes + 2 controls | RTTI TD/CHD/BCA reads + purecall scan of 12 game vtables | footprint explained; no novtable | §3.5; ev_219ebd5b, ev_6bf46b10 |
| 2026-10-19 | No-pak hypothesis | `find` over the shipped tree + `AddPakFile` xref scan (exactly 1 call) | CONFIRMED: 0 pak files, fallback to `fopen` | F-029; ev_7efd5a57…, ev_c9a19c85… |
| 2026-10-19 | `.map` section model | Byte-walk of all 51 maps with the pair-aware model | PASS: 51/51 parse to exact EOF | `tools/parse_map.py`, `recon/map_parse.jsonl` |
| 2026-10-19 | `.map` N2 prototype-index model | Resolve every N2 record's u16 against N1 + check N2a/N2b against proto type 200 on all 51 files | PASS: max index < N1 and N2a=non-200, N2b=type-200 on 51/51 | F-043; `tools/parse_map.py`, `ev_bc4498f4…`, `ev_3546703d…` |
| 2026-10-19 | `.wrf` record model | `size == 5 + 21*count` on all 51 files; first byte = 3 everywhere | PASS: 51/51, 8,534 records | `tools/parse_wrf.py`, `recon/wrf_parse.json` |
| 2026-10-19 | `Resources.dtm` block model | Parse all three blocks; index tiling + property counts vs `Resources.xml` module counts | PASS: block A tiles 58,459 B exactly; B 170×5; C 290×2; exact block ends | `tools/parse_dtm.py`, `recon/dtm_parse.json` |
| 2026-10-19 | `Resources.dtm` block-A module tree | Recursive parse of all 29 entries; node type/subtype vs `Resources.xml`; factory 0x4945f0 class mapping | PASS: 28/29 exact + root own record 175 B exact; 293 nodes match XML counts; subtype ids 0–14 map to `_subType` strings; every type/subtype branch resolves to a named vtable | `tools/parse_dtm.py`, `recon/dtm_parse.json`, `ev_00bd9871…` |
| 2026-10-19 | DTM consumers | Cross-check by-name loading in GameApp ctor 0x47f2f0 and CBaseMenu/CBaseDialog ctors 0x49f320/0x49e890 | MATCH: all call 0x48d6d0; `Arcade` props give 800×600 | ev_81267760…, ev_33122ccb… |
| 2026-10-19 | `profile.dat` header model | Header dword 6 == 0x6E0 check + `28 + count*1760 == 1788` | PASS: 1 record | F-037 |
| 2026-10-19 | Alpha-mask convention | Sibling-pair census over all 2,364 files + `GetImage` decompile | 907 pairs; `_` prefix only; suffix form 0 | F-040; ev_2cd51d19… |
| 2026-10-19 | WinMain identification | Instruction read: `MOV EAX,[ESP+4]` + `RET 0x10`; 3 indirect vtable calls | MATCH: 4-arg WinMain at 0x481460 | ev_a8b35728, ev_1f8af6aa |
| 2026-10-19 | `sizeof(GameApp)` | `operator new` immediate vs highest ctor member | MATCH: 0x698 both | ev_614bbff1 |
| 2026-10-19 | SexyAppBase slot map | 15 slots pinned by body inspection or by an indirect call from a known function; forward and backward counts must agree | PASS: 7 ButtonListener + 90 own = 97 slots | ev_74631cb8, ev_589aad04 |
| 2026-10-19 | GameApp override set | Byte compare of the two 97-slot vtables | PASS: exactly 6 differ (16, 17, 22, 49, 81, 82) | F-046 |
| 2026-10-19 | MSVC2005 `std::string` layout | Out-of-line assign helpers 0x403ad0/0x403990 + every string init site | MATCH: 0x1C B, `_Bx`@+4, `_Size`@+0x14, `_Res`@+0x18 | F-051; ev_b5bcf321 |
| 2026-10-19 | `.dtm` factory vs file map | Code-derived (type,subType)->class,size table vs `tools/parse_dtm.py` CLASS_MAP | PASS: 23/23 agree | F-055; ev_b37cb623 |
| 2026-10-19 | `sMain` property mapping | Key lengths in 0x48b4a0 vs `Resources.xml` MAIN_MODULE attributes + ctor copies | MATCH: 12/11/11/15/15 -> +0x68/+0x84/+0xA0/+0x60/+0x64 | F-054; ev_b83fd52c |
| 2026-10-19 | **F-045 / DialogListener sub-vtable (Phase 4b)** | Byte read of both sub-vtables + full disassembly of both targets vs `sexy133/SexyAppBase.cpp:1016-1030`; `virtual`-count arithmetic | **F-045 RETRACTED**: both callbacks exist in the secondary table; `7 + 90 = 97`, `2` in secondary | F-045b; ev_88201ae0, ev_fba5d69e, ev_acbc56fc, ev_b053350d, ev_31efcd58 |
| 2026-10-19 | `SexyAppBase` slots 79/80 identification (Phase 4b) | Prediction from the header (5 `{}` members at 79/80/81/82/86) vs vtable bytes 0x6093c4 | MATCH 5/5: all five hold the bare `RET` stub 0x50b9c0, 83/84/85 have bodies | F-045c; ev_28317f9b, ev_538b46a9 |
| 2026-10-19 | WinMain slot 17 (Phase 4b) | Instruction read + target body shape (`TEST byte [ESP+8],1` / `operator delete`) | MATCH: scalar deleting dtor, flag pushed at 0x4814c1 ⇒ `delete gGameApp` | Q11 answered; ev_1f8af6aa (reproduced), ev_7a306c58, ev_b37d75ec |
| 2026-10-19 | `LoadCursorA` label at 0x5ed350 (Phase 4b, side check) | `address_name` | MATCH: `PTR_LoadCursorA_005ed350`, called `(NULL, 0x7F00)` | F-044 confirmed; ev_fa2d8b76 |
| 2026-10-19 | `bass.dll` vs `fmod.dll` census (Phase 4b) | Full-tree file census + string search of both backends | bass.dll present (only DLL), fmod.dll absent; both loaders compiled in | F-049 → medium-high; ev_5ebe8119, ev_443f39c4 |
| 2026-10-19 | Loader root parameter type (Phase 4c) | Instruction read of 0x48d6d0/0x48d5a0/0x48e0f0 | The second parameter is a `std::vector<T*>*` (the caller's list), not an `sObject*`; the loader never writes `sObject::mChildren` | F-056; ev_b5b30697, ev_fadca85b, ev_54542bef |
| 2026-10-19 | `sObject::mName` offset (Phase 4c) | Instruction read of the ctor 0x48fd70 vs the 0x1C-byte string layout | **+0x04**, not +0x08 (the three stores are `_Res`/`_Size`/`_Buf[0]` of a string based at +0x04) | F-053 corrected; ev_502a8be3 |
| 2026-10-19 | `ApplyProperties` / `BuildChild` virtual calls (Phase 4c) | Instruction read of 0x48b4a0 and 0x48d5a0 | The dispatcher calls vtable **slot 13** with the literal 1; BuildChild separately calls **slot 2** — PostLoad is NOT called twice | F-053; ev_13395bd3, ev_4b14846e, ev_fadca85b |
| 2026-10-20 | `SexyAppBase` member layout (Phase 4d) | 182-row model of the 1.33 header vs the 199 `[EDI+0xNN]` offsets the binary's ctor touches | 155 members at exactly the predicted offsets from +0x08 to +0x5A8; **first divergence +0x5A8**; 4 extra bytes at +0x5EC; `sizeof` 0x638 = GameApp's first own member | F-058; ev_11854fef; `recon/sexyappbase_layout.md` |
| 2026-10-20 | 0x628B04 branch sense (Phase 4d) | Instruction read of 0x47faaf/0x47facf | byte == 0 → CFade+0x90 = 1 and the argument is 1; byte != 0 → +0x90 = 0 and the argument is 0 (F-050 was inverted) | F-050 corrected; ev_0e30f9db (reproduced) |
| 2026-10-20 | `0x480AF0` semantics (Phase 4d) | Instruction read | `append(const char*, size)` (new size = `_Size + len`), NOT `assign` | F-063; ev_53e613da |
| 2026-10-20 | `LoadingThreadProc` +0x341 test (Phase 4d) | Instruction read of the JNZ target | the target is the epilogue → the function RETURNS | F-064; ev_94c2c943 |
| 2026-10-20 | `CFade` base chain (Phase 4d) | RTTI walk: COL 0x6172EC → CHD 0x617300 → BCA 0x617310 → 3 BCDs | `CFade : public Sexy::Widget : public Sexy::WidgetContainer` (mdisp 0) | F-061; ev_e5798358, ev_a2ae30a2, ev_b8d4e357 |
| 2026-10-20 | `.dtm` key/value lengths (Phase 4d) | Full scan of the shipped `resources.dtm` (29 module records / 5 426 properties, 170×5, 290×2) | longest pair 38 / 47 / 180 bytes ≪ the 0x800 scratch buffer | F-062; filesystem + `tools/parse_dtm.py` |

## 10. Session log

| Date | What was done | What is next |
|---|---|---|
| 2026-10-16 | Recon completed; notes file created | Phase 1: class map from RTTI |
| 2026-10-16 | Session start: NOTES.md read, status reported, no analysis done yet; awaiting go-ahead for Phase 1 | Phase 1: class map from RTTI |
| 2026-10-16 | Phase 1: RTTI/vtable class map. 207 classes (Game 127 / Sexy 49 / Lib 31), 243 vtable instances, 6,058 slots; per-class table in §2; tools/build_class_table.py, classify_classes.py, finalize_table.py; evidence bundle recon/phase1_evidence.json | Phase 2: framework diff vs `sexy/` (pin the framework version first) |
| 2026-10-16 | Phase 1 verification: cHero byte-compare, vtable adjacency check, parse consistency (see §9) | Phase 2 |
| 2026-10-16 | Session start: NOTES.md read, status reported, no analysis done; awaiting go-ahead for Phase 2 | Phase 2: framework diff vs `sexy/` (pin the framework version first) |
| 2026-10-19 | Phase 2 (framework diff): re-verified Image/FRead/DDImage slots; characterized the 4 extra Image virtuals (names unknown); ran discriminators ShowFinger/FGetS/FMod-LoadSample/XMLParser='='; resolved D3DENUM + novtable questions; **version verdict = 1.33-generation, pre-1.34 on all 10 tested points**; §3 rewritten, §5–§7 updated, export `recon/phase2_evidence.md` | Await user go-ahead for Phase 3 (main.pak extractor) |
| 2026-10-19 | Correction: `phase2_handoff.md` had two wrong labels (FGetS 0x58a790 is UnGetC; BASS StreamCreate* strings ARE present) — see F-023, F-021 | Phase 3 |
| 2026-10-19 | Session start: NOTES.md read; Phase 3 (loose files + formats) executed. Confirmed no `.pak` and the `fopen` fallback; documented `.ini`, font `.txt`, `data.xml`, `Resources.dtm`/`Resources.xml`, `.map`, `.wrf`, `profile.dat`, `highscore.dat`, `record.dat`, `.dmo`, `vhw*.dat`, `data.txt`; wrote `tools/parse_map.py`, `tools/parse_wrf.py`, `tools/parse_dtm.py` (incl. recursive block-A module tree + type→class factory 0x4945f0); export `recon/phase3_formats.md`; NOTES §4 rewritten, F-029…F-042 added; block-A module tree + type→class factory 0x4945f0 documented | Await go-ahead for Phase 4 (WinMain + app class); do not start it |
| 2026-10-19 | Phase 3 close-out: corrected `.map` N2 semantics — records index the N1 prototype table (0..N1−1, 51/51); N2a/N2b are non-200/type-200 tallies (51/51, 41,867/269,182); recovered the full prototype-type→class factory table 0x40d460; regenerated `recon/map_parse.jsonl`; NOTES F-034 updated, F-043 added | Phase 3 DONE; await go-ahead for Phase 4 |
| 2026-10-19 | Phase 4 (WinMain/GameApp/sMain/loader): pinned the full `SexyAppBase` 97-slot map (15 anchors), found **6 GameApp overrides** (slots 16, 17, 22, 49, 81, 82), established `sizeof(GameApp) == 0x698`, the MSVC2005 `std::string` layout (0x1C), the loader's 4-byte-prefix vector layout, `sObject`/`sMain` layouts and the property->field map, and the `.dtm` factory (23/23 rows agree with the file-derived map). Reconstructed `src/Main.cpp`, `src/GameApp.*`, `src/ResourceLoader.*`, `src/SexyPrelude.h`, `src/stubs.h`; export `recon/phase4_evidence.md`; NOTES section 4a + F-044...F-056, open questions 11-16 | Phase 4 DONE; await go-ahead for Phase 5 (sXxx toolkit). Do not start it |
| 2026-10-19 | Phase 4c (fix-up of `src/`, no new RE except the re-reads): fixed the nine defects of the Phase 4 review — the loader's root parameter is the caller's `std::vector<T*>` list (not an `sObject*`; Phase 4 read past the end of `GameApp`), `ResVector` deleted in favour of the real `std::vector`/`std::string` with compile-time size assertions, `gProdName` → `SexyAppBase::mProdName`, the two constructor string helpers rebuilt from 0x480850/0x480900 with their real inputs, `delete theApp;` in `Main.cpp`, all guessed globals renamed to `unk_<address>` and de-duplicated, the three compile errors fixed, the double `PostLoad` resolved (slot 13 in the dispatcher, slot 2 in `BuildChild`), and `sObject::mName` corrected to +0x04. `src/SexyPrelude.h` deleted; `src/framework/` created as a verbatim copy of `sexy133` (1.33) with the four fork virtuals added to `Image.h`. **No compiler exists on this machine, so nothing was compiled.** Export `recon/phase4c_corrections.md`; new findings F-057..F-060 | Phase 4c DONE; await go-ahead |
| 2026-10-20 | Phase 4d (verification round, no new RE except where noted): settled the 0x628B04 branch sense (F-050 was inverted), proved `0x480AF0` is an APPEND (the title would have lost the product name), proved the +0x341 test RETURNS, retyped every list to `std::vector<T*>`, replaced the factory's hard-coded constructor addresses with sized stub classes, made the doubled loading-bar block explicit, read `CFade`'s base chain from the RTTI, measured the `.dtm` key/value lengths (the 0x800 buffer is never at risk), corrected F-048, and wrote F-058 out in full (the `SexyAppBase` layout: 155 members match exactly, first divergence at +0x5A8, four extra bytes at +0x5EC, `sizeof` 0x638 = GameApp's first own member). **Still no compiler on this machine: nothing has ever been compiled.** Export `recon/phase4d_corrections.md`; `recon/sexyappbase_layout.md`; new tools `tools/sexyappbase_layout_diff.py` | Phase 4d DONE; **await go-ahead for Phase 5 (sXxx toolkit). Do not start it** |
| 2026-10-20 | `SexyAppBase` layout, alias-aware re-run (Phase 4e) | Abstract interpretation of all 844 constructor instructions, tracking every register and the stack slot that holds `this`, then a byte-level comparison with the 1.33 header model | **+4 shift found**: the binary = the 1.33 header + four bytes at +0x564; 123/156 members below +0x5A8 confirmed (was 112) | F-058, F-070; ev_11854fef; `recon/sexyappbase_layout.md` |
| 2026-10-20 | The +4 shift, independent check | The six constants the constructor writes vs the 1.33 constructor's source assignments (`SexyAppBase.cpp:268-283`) | **6/6 match** (`mDemoNeedsCommand`=true @0x578, `mDemoCmdOrder`=-1 @0x580, `mSyncRefreshRate`=100 @0x5AC, `mMinVidMemory3D`=6 @0x5C8, `mRecommendedVidMemory3D`=14 @0x5CC, `mScreenBounds`=0,0,0,0 @0x5D4) | F-058 |
| 2026-10-20 | The five property maps | Read of the constructor's map initialisation (head pointer at +4, size at +8, 12 bytes each) | **5/5 land on the header's +0x5F0/+0x5FC/+0x608/+0x614/+0x620** -> the "4 extra bytes at +0x5EC" claim is withdrawn | F-058 |
| 2026-10-20 | `sObject` vtable | Disassembly of all 17 slot targets + the vtable bytes at 0x601494 | **17/17 slots resolved**, 11 distinct bodies | F-066; ev_19ad7fdd and 11 body reads |
| 2026-10-20 | `sObject` layout | The SPRITE branch of the dispatcher (four int stores) + `sText::Draw` (Rect assembly) + the constructor's zeroing pattern | **+0x20..+0x2C are four ints**, not a vector -> F-053 corrected | F-065; ev_1f31437, ev_502a8be3 |
| 2026-10-20 | `.dtm` blocks B and C | Disassembly of 0x48a790 / 0x48d210 / 0x48cc30 / 0x48ca80 / 0x48e2a0 / 0x48e180 + the shipped file | PASS: 170×5 and 290×2 objects, the entry layouts (0x48 / 0x38) and the two global vectors match the file exactly | F-067; ev_acbbe737, ev_151578da, ev_7532b066, ev_6fd3a6ee |
| 2026-10-20 | `sSprite` | Constructor + vtable + the two callback slots + the SPRITE branch of the dispatcher | 19 slots, sizeof 0xDC (matches F-055), 8 property keys mapped | F-068, F069 |
| 2026-10-20 | Session start: NOTES.md + both handoff files read; phase status reported; no analysis done until the user's Step-0/5a instructions | Phase 4e (Step 0) then Phase 5a |
| 2026-10-20 | **Phase 4e (Step 0)**: re-ran the layout diff with REGISTER ALIASING (844 instructions, `this` tracked in ECX/EDI/ESI/EAX and the stack slot EBP-0x154) -> 209 distinct offsets (was 199) and **123/156 confirmed below +0x5A8 (was 112)**; `mWidgetManager` (+0x320), `mTabletPC` (+0x36A) and `mResourceManager` (+0x62C) **do** show up.  Found the real divergence: the binary = the 1.33 header **+ four bytes at +0x564** (proven by six constructor constants) -- so the Phase-4d "width mismatch in +0x5A8..+0x5CC" and "4 extra bytes at +0x5EC" were both artefacts of the old tool and are **withdrawn**.  Rewrote F-058, retracted the ZYLOM claim (F-071), corrected the toolchain note (F-072), patched `src/framework/SexyAppFramework/SexyAppBase.h` (names kept, offsets shifted, `unk_0x564[4]`, tail reorder, 15 layout assertions) and re-based `src/GameApp.h/.cpp` on the real member names (F-073).  New tool version `tools/sexyappbase_layout_diff.py`; report `recon/sexyappbase_layout.md`; export `recon/phase4e_corrections.md` | Phase 4e DONE |
| 2026-10-20 | **Phase 5a**: (1) `sObject` -- all 17 vtable slots disassembled and named, the layout CORRECTED (+0x20..+0x2C are four ints, not a children vector -- F-053 was wrong); (2) the `.dtm` block B/C readers reconstructed with their entry structures (0x48 / 0x38 bytes) and the two global tables at 0x62F8A0 / 0x62F890; (3) `sSprite` reconstructed (19 slots, 0xDC bytes) and the SPRITE branch of the property dispatcher (8 property keys + the draw-callback logic).  Export `recon/phase5a_evidence.md`; evidence bundle `recon/phase5a_evidence.json.gz` | Phase 5a DONE; **await go-ahead for Phase 5b. Do not start it** |
| 2026-10-19 | Phase 4b (cleanup, no reconstruction): **F-045 RETRACTED** — `DialogButtonPress`/`DialogButtonDepress` exist and live in the secondary `DialogListener` sub-vtable (`0x50b9d0`/`0x50ba20`, both `RET 0x8`, matching `sexy133/SexyAppBase.cpp:1016-1030` line for line); `sexy133` declares 92 `virtual`s = 90 own + 2 secondary ⇒ `7 + 90 = 97` primary slots; slots 79/80 = `ModalOpen`/`ModalClose` (5/5 hit on the `{}` prediction) ⇒ **one** framework fork delta remains (`Image` +4 virtuals). **Q11 answered**: WinMain's slot-17 call reads the `PUSH 0x1` flag and is the scalar deleting dtor ⇒ `delete gGameApp`. **F-049 high → medium-high** + `bass.dll`-only census. §0 headline, Phase 4 tracker row, F-045 (→RETRACTED), F-045b, F-045c, F-049, Q11, Q12, §9 and §10 updated; export `recon/phase4b_corrections.md`; clarifying comment added to `src/SexyPrelude.h` | Phase 4b DONE; **await go-ahead for Phase 5 (sXxx toolkit). Do not start it** |


## 11. Path B transition — 2026-11-02 (current direction)

**User decision:** Path B, behavior-equivalent portable C++ with Android as the
primary target and desktop Linux for development. This supersedes the former
Path A/B question and old next-phase instructions. The user approved the
transition documentation package with “Implement the plan”. B0 is complete;
B1 implementation and dependency installation are separate authorizations.

All material above this section is preserved as historical project memory.
Phases 0–5a remain complete, and the old 5b–10 roadmap remains intact. New work
uses the separate B tracker below; it does not renumber historical phases.
The entire src/ tree (including framework/ and README.md) is frozen reference.
No portable code or port/ directory has been created during B0.

Full review, classification, architecture, milestone acceptance/risk/REA needs,
and next-session instructions: [Path B transition](recon/path_b_transition.md).

### 11.1 Current authority and reconstruction limits

This section indexes existing corrections; it introduces no new binary facts
or evidence IDs. Saved reports were reviewed, not freshly verified in Ghidra.

- Phase 4b retracts F-045: the dialog callbacks exist at 0x50b9d0 / 0x50ba20.
  F-049's BASS selection remains medium-high confidence.
- Phase 4d corrects append at 0x480af0, fade branching in 0x47f7d0, and early
  return in 0x47fb00. Its later layout explanation is superseded by Phase 4e.
- Phase 4e/F-058/F-070 supersedes the width-mismatch / extra +0x5EC story;
  constructor 0x508f10 supports a +4 shift in the demo region. Exact insertion
  placement is inference; ZYLOM is not established (F-071).
- Phase 5a/F-065 supersedes the sObject children-vector claim: constructor
  0x48fd70 and dispatcher 0x48b4a0 support four geometry integers. F-067 completes
  DTM B/C readers (0x48a790 / 0x48d210). Older open questions remain historical.
- F-057 supersedes blanket namespace claims. RTTI/class/virtual-method knowledge
  guides focused RE, not a mandatory portable class hierarchy.
- Historical tables retain stale references to SexyPrelude.h and ResVector;
  inspect current files rather than assuming those exist.
- Nothing in src/ has been compiled. ResourceLoader is structural/behavioral
  reference; image loading, sprite callbacks, factory classes and GameApp
  collaborators contain stubs. No existing C++ is a verified port implementation.

### 11.2 Reuse and portable defaults

- Reuse parse_map.py, parse_wrf.py and parse_dtm.py as host-side development
  oracles, and inventory/class tables for discovery. Map/WRF record-body and
  collision semantics still require focused analysis. Inspect scripts before
  running: several overwrite historical reports or use hard-coded paths.
- DTM is runtime resource input. Resources.xml is a development cross-check
  (editor-source role remains inference, F-033); data/data.xml is the separate
  font/sound manifest (0x516bf0 / 0x4f8710).
- Stack direction: C++17, SDL2, direct GLES 2.0, CMake; SDL2_image,
  SDL2_mixer/Ogg and TinyXML2 introduced when needed. Android NDK/Gradle/SDL
  activity wrapper arrives later. No full-framework port or new game engine.
- Keep 800×600 logical coordinates and aspect ratio; transform input back into
  that canvas. Simulation is independent of rendering. 100 Hz is a provisional
  framework-reference shell default, not proven game timing; resolve before B4.
- Preserve underscore-prefix alpha masks (0x5892b0, F-040), CP1251 resource text
  and bitmap glyph semantics. Do not assume baseline fork differences are absent.
- Use --asset-root pointing to the game root containing data/, falling back to
  ALEXGORDON_ASSET_ROOT. Index case-insensitive paths to actual filenames.
  Originals stay external and read-only; builds/saves/caches stay in ignored
  workspace-local locations during desktop development.
- User choices: new versioned portable saves, legacy import deferred; first
  private Android assets supplied by local staging into app-private storage.
- MSVC ABI, STL sizes, padding, vtable ordering, thunk shapes, WinMain/registry,
  DirectDraw/D3D7 and Windows DLL setup are not portable implementation goals.

### 11.3 Path B phase tracker

| Phase | Objective / principal deliverable | Status | Date |
|---|---|---|---|
| B0 | Transition documentation and separate roadmap | DONE | 2026-11-02 |
| B1 | Linux asset viewer: external loading_back.jpg, 800×600 viewport/input, codec/mask checks | DONE — local build/tests and user-reported normal WSLg X11 smoke PASS | 2026-11-02 |
| B2 | Resource foundation: bounded DTM, INI, XML readers and lookup | DONE — readers/lookup, corpus/oracle pass; two missing paths recorded | 2026-11-03 |
| B3 | map1-1 level viewer: required prototype/instance/layer decoding, camera, coverage ledger | DONE — build and 13/13 tests pass; user-reported graphical smoke and controls PASS | 2026-11-03 |
| B4 | Hero/collision slice: recovered timing, movement, animation and deterministic traces | DONE — prior build/full20/20 tests PASS; user accepts corrected double-jump animation | 2026-11-04 |
| B5 | Complete one level: required objects/enemies, death/restart/checkpoint/exit | DONE — automated verification PASS; user graphical acceptance | 2026-11-05 |
| B5a | map1-1 gameplay inventory and evidence-backed implementation sequence | DONE — all471 skipped identities reconciled;81 fresh Ghidra records; verification PASS | 2026-11-04 |
| B5b | Derived definitions, stable identities, folder links and dispatch evidence | DONE — 471 historical skips reconciled; 80 fresh records; build/full22 tests and strengthened object tests PASS | 2026-11-04 |
| B5c1 | Mixed static pickups, contact dispatch and portable level session | DONE — all181 pickups; build/full27 tests and deterministic session traces PASS | 2026-11-04 |
| B5c2 | Three checkpoints, activation and stored respawn position | DONE — fresh evidence, build/full29 tests, checkpoint/RNG traces and preserved hero baseline PASS | 2026-11-04 |
| B5d1 | Reachable water/fall/damage and animation/session integration | DONE — fresh73 records, build/full31 tests, hazard1597 checks and five-rate traces PASS; death progression deferred | 2026-11-04 |
| B5d2 | Death/lives, explicit retry and checkpoint restore | DONE — fresh56 records, build/full33 tests, lifecycle838 checks and five-rate traces PASS | 2026-11-04 |
| B5e1 | Five turtles: definitions, animation, patrol/terrain and session rendering | DONE — fresh96 records;10102 turtle checks, five-rate traces, final build/full35 tests PASS; user visual acceptance2026-11-05 | 2026-11-05 |
| B5e2 | Five turtles: hero contact, damage/bounce, defeat and reachable dynamic drops | DONE — fresh49 records;52280 combat checks, five-rate traces, clean build/full37 tests PASS; user reports combat works2026-11-05 | 2026-11-05 |
| B5e3 | Turtle sight-response audit and life pickup feedback correction | DONE — fresh11 Ghidra records support preset patrol/contact; life label corrected, full37 tests PASS | 2026-11-05 |
| B5f1 | Folder-linked entrance/flag, win progression and portable completion | DONE; visual correction tested — full39 tests PASS; user accepts overall animation, detailed fidelity differences remain | 2026-11-05 |
| B5f2 | Full-level route, required guidance/visibility and B5 milestone acceptance | DONE — full43/43 tests PASS; real-spawn/recovery five-rate routes PASS; user graphical acceptance | 2026-11-05 |
| B6 | Menus/HUD/fonts/audio/settings and portable saves | DONE — full61/61 PASS; user graphical/audible acceptance; documented audio fidelity gaps deferred to B8 by user | 2026-11-06 |
| B6a | External bitmap fonts, Russian text, HUD and tutorial presentation | DONE — automated checks PASS; user reports latest additions work, no new HUD/text issue reported | 2026-11-06 |
| B6b | Main menu, pause/modal flow, life retry/completion and desktop navigation | DONE — automated checks PASS; user reports menus work (not a separately itemized manual checklist) | 2026-11-06 |
| B6c | Focused pickup, exit-detail and water presentation corrections | DONE — automated checks PASS; user visual recheck passes | 2026-11-06 |
| B6d1 | Portable checkpoint-save contract | DONE — versioned checkpoint continuation, state boundaries and storage/error policies documented | 2026-11-06 |
| B6d2 | Portable save storage, session continuation and Continue/menu integration | DONE — full56/56 and final focused5/5 PASS; user reports saves work | 2026-11-06 |
| B6e | Persistent portable settings and Russian main/pause settings flow | DONE — full61/61 PASS; user settings/fullscreen/persistence review passes | 2026-11-06 |
| B6f | Audio catalog, event projection and SDL2_mixer backend | DONE at accepted scope — mixer enabled;135 effect decodes/7 music starts, full61/61 PASS; user audible review passes; fidelity gaps deferred to B8 | 2026-11-06 |
| B7 | Private Android packaging, staged assets, touch and lifecycle verification | DONE at user-accepted scope — B7a–e complete; B7e steps 1–4, 6–7 user-reported pass; step 5 audio-focus and Android traces unverified/deferred | 2026-12-07 |
| B7a | Device baseline, approved workspace-local SDK/NDK/dependencies and native build probe | DONE — 5 SDK packages; AGP load PASS; 6 AArch64 shared libraries and 16KiB ELF alignment PASS; ADB host setup remains device-work dependency | 2026-11-06 |
| B7b | Android SDLActivity/CMake wrapper and asset-free private APK | DONE at user-accepted shell scope — user reports notice/Back/relaunch work; full61/61 desktop PASS; device properties/logs unverified | 2026-11-09 |
| B7c | Manual local asset import and app-private saves/settings | DONE at user-accepted scope — user reports all phone checks passed; prior synthetic15/15, desktop61/61 and APK/signature checks PASS | 2026-11-10 |
| B7d | Landscape multi-touch controls and viewport transforms | DONE at user-reported core touch scope; unreported checklist details unverified | 2026-11-16 |
| B7e | Lifecycle/audio/GLES recovery and cross-platform device verification | DONE at user-reported partial phone scope — steps 1–4, 6–7 user-checked; step 5 audio-focus, actual GLES context loss and Android traces unverified/deferred | 2026-12-07 |
| B8 | Remaining levels/object families/effects, deferred B6 audio fidelity and cross-platform fidelity | IN PROGRESS — B8a–B8f DONE; B8g automated checks PASS, pending user desktop/phone acceptance | 2026-12-10 |
| B8a | Corpus-wide inventory, progression & localization audit | DONE — 51 maps/38 n2_types (11 implemented, 6 partial, 21 unimplemented), 29 DTM modules, 2,364 files audited; `recon/b8a_corpus_inventory.md` | 2026-12-08 |
| B8b | Multi-level loading, `header[1]`/`header[5]` modes, overworld catalog & save v2 | DONE — 19 pickup kinds, 50/50 levels load & tick, v1+v2 saves, 66/66 CTest PASS; `recon/b8b_results.md` | 2026-12-08 |
| B8c1 | World 1 completion & interactive platforms/surfaces (`208`, `209`, `1101`, `1102`, `1109`, `1116`, `1117`) | DONE — 41 `rea` bundles, `platforms.hpp/.cpp`, hero/session/audio integration, `68/68` CTest PASS; `recon/b8c1_results.md` | 2026-12-09 |
| B8c2 | World 1–5 enemies (`1107` non-turtle, `1119`, `1122`), `cBullet`, & `cDynamicCoin` (`1118`) drops | DONE — 22 `rea` bundles, `enemies.hpp/.cpp`, session/audio/save integration, `70/70` CTest PASS; `recon/b8c2_results.md` | 2026-12-09 |
| B8c3 | World 1–5 hazards, traps & lose triggers (`206`, `1110`, `1111`, `1112`, `1113`, `1124`, `1126`) | DONE — 44 `rea` bundles, `hazards.hpp/.cpp`, session/audio integration, `72/72` CTest PASS; `recon/b8c3_results.md` | 2026-12-09 |
| B8d | Water, particles & special rendering effects (`204`, `205`, `210`, `214`, `1120`, `1127`, `ParticlePool`) | DONE — `rea decompile-all`, `effects.hpp/.cpp`, session/renderer integration, `74/74` CTest PASS; `recon/b8d_results.md` | 2026-12-09 |
| B8e | Deferred B6 audio fidelity (spatial attenuation/pan, `music_fade`, `HERO_WATER_IDLE`/`HERO_AIR_CHARGE` loops, `cat.ini` cues) | DONE — `b8e_evidence.md`, `audio`/`gameplay_audio`/`level_session`/`hero_main` integration, `74/74` CTest PASS; `recon/b8e_results.md` | 2026-12-09 |
| B8f | English localization, `settings.agc` v2, Overworld, Island Shop (`PortableSave` v3), Tally, Controls, Credits & Ending | DONE — `localization_core`, `shop_core`, `flow_menu`, `76/76` CTest PASS; `recon/b8f_results.md` | 2026-12-09 |
| B8g | Cross-platform regression, offline Android APK rebuild (`0.1-b8g2`) & acceptance handoff | IN PROGRESS — `78/78` CTest PASS, `15/15` importer PASS, offline APK `versionCode 6 / 0.1-b8g2` verified; pending user desktop/phone acceptance | 2026-12-10 |

### 11.4 Portable verification and transition checks

Keep implementation, compilation, tests, behavior comparison, provisional
behavior and unknowns distinct. Portable tests do not upgrade historical
Verified: no annotations or prove runtime equivalence. Use bounded-reader and
malformed-input tests, corpus comparisons, viewport/input/mask/text checks,
evidence-derived movement/collision expectations and input traces across render
rates; later compare Linux/Android with explicit tolerances and device tests.
Original execution remains prohibited. Without original runtime observations,
claim evidence-based conformance only. Reverse engineer on demand using saved
reports first; no database/project changes without approval.

Local read-only checks during transition planning (not new Ghidra evidence):

| Check | Result | Method / limit |
|---|---|---|
| Map containers | 51/51 exact EOF; N2 indices/count invariants hold | parse_map.py walk; bodies not behaviorally validated |
| WRF containers | 51/51 satisfy 5 + 21 × count | Read-only size/count check; flags/fifth float unknown |
| DTM | 92,650 bytes, 29 index records, 293 nodes; B=170×5 and C=290×2 exact | Imported parsing functions without executing the output-writing main |
| Asset location | External data directory and loading_back.jpg exist; no case-folding collisions | Filesystem check, not display test |
| Host tools | Python found; usual C++/CMake/Ninja/pkg-config/Android tools absent from PATH | PATH observation only; display variables set, GLES not tested |

### 11.5 B0 session log and handoff

| Date | Completed unit | Next / limitation |
|---|---|---|
| 2026-11-02 | Reviewed context, formats, corrections, parsers, frozen C++ and framework references; selected renderer/save/Android asset defaults with user; reproduced container checks read-only | No new binary analysis or implementation |
| 2026-11-02 | Applied approved B0 package: AGENTS.md, this appended section, RESUME.md, new recon/path_b_transition.md | B0 DONE; await B1 go-ahead; installation remains separately approval-gated |

Git checkpoint limitation: clean pre-edit HEAD was 011c1d8 on
android-port-planning. Creating path-b-transition failed because .git is mounted
read-only; the chained checkpoint commit did not run. No branch/history change
or sandbox bypass occurred. Review/commit these four documentation files locally
when normal Git writes are available; never push.

Next session: read the four context/transition documents, inspect the diff and
Git state, preserve the local checkpoint when allowed, and confirm B1 is
authorized. Inspect dependencies/GLES before proposing any installation. B1
creates only the Linux viewer in port/, not gameplay or an Android project.
Record units/results and stop at phase completion. Do not resume historical 5b
or open Ghidra merely because an old handoff says to do so.

B0 documentation validation: git diff --check passed; original NOTES bytes
remain an unchanged prefix; exactly AGENTS.md, NOTES.md, RESUME.md and the new
transition report changed/appeared; the report has all ten required sections
and its local links resolve; port/ does not exist. No build tests apply to this
documentation-only unit. src/, prior reports and original inputs are untouched.

### 11.6 B1b authorization and setup attempt — 2026-11-02

The user approved the B1a plan with “Implement the plan”, including the pinned
dependency installation and path-b1 branch. B0 is already checkpointed at
7eceea9 on android-port-planning; the initial working tree was clean. This
supersedes the earlier statement that B0 still needs a checkpoint.

Completed unit: read-only setup recheck and approved setup attempts. Git still
has a read-only metadata mount; path-b1 creation failed without changing any
branch. APT simulation succeeded (131 new packages, no upgrades/removals).
Installation failed first on sandbox `no new privileges`, then the required
elevated retry failed because sudo needs interactive authentication. No software
was installed. Detailed observations and the exact host installation command:
[B1b setup attempt](recon/b1b_setup.md).

B1 is BLOCKED at setup. No port/ implementation or build/test results exist.
Restore Git metadata writes through the workspace policy and install the
approved packages from an authenticated host terminal before resuming. Existing
authorization persists. Visible GLES access remains unverified; do not claim B1
completion or runtime equivalence. Stopped per the project blocked-work rule.

### 11.7 B1b implementation — 2026-11-02

Unit 1: setup rechecked on clean path-b1 at a7cd2e8. GCC 15.2.0, CMake 4.2.3,
Ninja 1.13.2, pkg-config, SDL2 2.32.10, SDL2_image 2.8.8, EGL and GLESv2 are
available. External game root is readable on the read-only /mnt/c mount.
No Git mutations, installation or host changes attempted (user handles Git).

Unit 2: added portable asset/index, explicit JPEG/TGA/GIF decoding and mask
composition, configuration, viewport/input calculations and CMake scaffolding
under port/. Saved F-040/0x5892b0 and F-042/0x47f2f0/0x48b4a0 reports consulted;
no fresh binary verification. Build/tests pending renderer and test harness.
Explicit mask selection and mismatch rejection are portable viewer policy.

Unit 3: added SDL/GLES textured-quad renderer with resize/HiDPI input mapping,
click diagnostics and clean shutdown. Added bounded --smoke-test mode with
resize, letterbox, decoded-pixel framebuffer and input-center checks. Added
synthetic configuration/path/viewport/codec/mask/error tests and optional
read-only full image/mask corpus test. Configuration/compilation now pending.

Unit 4: Debug CMake/Ninja build passed without compiler warnings; CTest 2/2
passed. Synthetic suite: 293 checks. External corpus: 2,364 indexed files,
2,023 decoded images (950 JPG, 858 TGA, 215 GIF), 907 mask/base pairs across
all five documented codec combinations, 2,934 checks. Logs under recon/b1b_*.
These validate reader output and composition, not original runtime fidelity.
Next unit: WSLg graphical smoke; stop on initialization failure.

Unit 5: initial graphics launch selected SDL offscreen/Mesa llvmpipe; 800×600
framebuffer check passed but a later resized sample failed (cause unknown).
This is not visible WSLg verification. Final viewer rejects offscreen/dummy
backends and prints numeric SDL_image versions; rebuild and 293 unit checks
passed. Explicit SDL_VIDEODRIVER=x11 attempt exited 1: "x11 not available".
Stopped graphics work without host changes or escalation. No B2 work begun.

Session outcome: B1 remains BLOCKED on visible graphics acceptance, not setup
or compilation. Full results, limitations, exact commands and persistent logs:
[B1b results](recon/b1b_results.md). Actual resize/render/input display behavior
needs a working visible backend; investigate any reproduced resize mismatch.
Original runtime comparison remains unperformed/prohibited. Frozen src/ and
framework references unchanged; user handles Git operations manually.

### 11.8 B1 finalization — 2026-11-02

Unit 1: reviewed current port source and reran configure/build/CTest on path-b1
at a7cd2e8. Build PASS; tests 2/2 PASS (23.67 seconds), 293 synthetic checks
and 2,934 corpus checks covering all 2,023 images and 907 mask pairs. No code
changes. Source hashes and new logs are linked in [B1 completion](recon/b1_completion.md).

Unit 2: accepted user-supplied external normal-WSL-terminal smoke result:
SDL x11, GLES 3.2/Mesa 26.0.8, llvmpipe, image 800×600, max texture 16384;
800×600, 1200×600, 600×900 and 1024×768 all PASS; graphical smoke PASS with
clean exit. This was not rerun graphically by Codex. llvmpipe is software
rendering; GPU acceleration and Android performance remain unverified.

B1 DONE: scoped viewer acceptance is satisfied by local automated checks and
the supplied external graphical pass. Preserve §11.6/11.7 and prior logs as
history: offscreen resize sample failed, sandbox X11 initialization failed;
the normal X11 smoke passed all sizes. Earlier failure causes remain unknown.
Input conversion inside/outside and DPI scaling are tested automatically;
manual click-event delivery and physical high-DPI behavior were not separately
reported. No original runtime equivalence or fresh binary verification claimed.

Unit 3: updated current tracker/RESUME and added completion report with B2 scope
and proposed acceptance. B2 remains NOT STARTED, awaiting separate go-ahead.
No protected files/assets, host configuration or Git metadata modified. The
uncommitted-file inventory is in the completion report. Stop at B1 completion.

### 11.9 B2 authorization and prerequisite check — 2026-11-02

The user approved the B2 implementation plan with “Implement the plan”. The
selected dependency workflow is host installation first by the user. Unit 1:
read-only setup check on clean path-b2 at cddcabb. TinyXML2 pkg-config lookup
fails; dpkg-query finds neither libtinyxml2-dev nor libtinyxml2-11, and
/usr/include/tinyxml2.h is absent. Local APT metadata offers both packages at
11.0.0+dfsg-1build1. No installation, Git mutation or implementation attempted.

B2 is BLOCKED pending the agreed host prerequisite:
`sudo apt-get install libtinyxml2-dev=11.0.0+dfsg-1build1 libtinyxml2-11=11.0.0+dfsg-1build1`.
After the user installs these, recheck pkg-config/CMake and continue the
approved B2 plan without seeking a new phase authorization. No build/tests
were run for this documentation-only setup result. Stop per the blocked-work
rule; B1 remains complete.

### 11.10 B2 implementation — 2026-11-03

Unit 1: resumed authorized B2 on path-b2; prior setup documentation remains
uncommitted. TinyXML2 pkg-config now reports 11.0.0. Setup blocker cleared;
no installation, Git mutation or host changes performed. Consulted saved
phase3_formats §1.4/3.1/3.3/3.4 and phase5a_evidence §2, plus parse_dtm.py
without running its output-writing main. No fresh binary verification. Next:
bounded DTM and text reader unit, then INI/XML and resource access.

Unit 2: added DTM framing/tree/index/table readers, raw/UTF-8 text and CP1251
undefined-byte positions, portable decimal-prefix conversion, lookup and
canonical comparison output. Source bytes, unknown properties/subtypes and
preambles retained; root own/subtree extents separated. Initial Debug build
and resource_unit PASS (every truncation of synthetic fixture, header/range/
count/extent errors and depth/node/property/byte budgets). One test formatting
warning corrected before next unit. Corpus comparison pending inspector/oracle.
Saved evidence addresses are linked in code; limits/rejection policies are
portable choices, not original behavior. Logs: recon/b2_reader_tests.log.

Unit 3: implemented ordered/raw INI entries, case-sensitive whitespace-tolerant
lookup and decimal-prefix integers; TinyXML2 manifest groups/sequential defaults
and attribute preservation; Resources.xml development comparison. Debug build
PASS without warnings; resource_unit/resource_corpus 2/2 PASS. Corpus: 82 INI
files, manifest 8 fonts/135 sounds with all file paths resolved; DTM/XML module,
property/image/string comparison has zero differences. Initial synthetic test
had an incorrect expected line count (7 instead of 6); corrected and rerun.
INI edge grammar remains provisional where saved reports are incomplete;
SetDefaults modeled against sexy133, not freshly binary-verified. Logs:
recon/b2_resource_tests.log. Next: cached images and inspection/oracle.

Unit 4: added ResourceStore immutable image cache, explicit-path/extensionless
resolution, prefix mask probing, headless resource inspector and viewer
--resource-image. Resource unit/corpus and Python oracle 3/3 PASS. Python check
imports existing parser functions without writing historical outputs and
compares full native canonical output (not counts/samples only). Image coverage:
168/170 decode, 110 masked. Missing explicit paths are welcome_board ->
data/images/menu/welcome_board.gif and battons -> data/images/map/battons.gif;
no substitute paths inferred. Exact missing ledger tested; inspector --validate
returns nonzero and reports both. Initial corpus test expected all paths to
exist and failed; corrected to account explicitly for these observed absences.
Logs: recon/b2_validation_initial.log, recon/b2_resource_tests.log. Next: final
negative tests, B1 regressions, CLI/graphics smoke, documentation and handoff.

Unit 5: completed inspector usage/docs, additional malformed table/duplicate
resource tests, failed-decode retry and explicit-extension/suffix-mask checks.
Final Debug configure/build PASS without warnings; CTest 5/5 PASS (18.98s):
resource synthetic 441 checks, resource corpus run 6,953 checks (includes
synthetic), B1 synthetic 293 and B1 corpus 2,934. Native/Python compare all
4,939 canonical records. INI corpus 82 files/7,701 lines; manifest 8 fonts/135
sounds all resolve. All 170 images accounted for: 168 decoded, 110 masks, exact
two-missing-path ledger. Final logs/source hashes and evidence references:
recon/b2_completion.md, recon/b2_tests.log, recon/b2_test_details.log,
recon/b2_cli.log, recon/b2_sources.sha256.

Visible resource-backed smoke attempted with SDL_VIDEODRIVER=x11: loading_back
resolved/decoded before SDL failed "x11 not available" (exit 1). No graphics
pass claimed; no escalation/host fix. Missing references are used by XML
SPRITE_MODULE welcome and BTN_MODULE btnPlay (local XML observation); original
runtime reachability/absence handling unknown. Cache/probing/budgets are
portable policy; unusual INI grammar and reference-derived manifest defaults
remain provisional. No gameplay/font/audio/Android work, fresh REA verification,
original execution, frozen-tree edits, asset copies, dependency installation or
Git mutation. /mnt/c remains read-only. Updated RESUME and added completion
report. B2 DONE; B3 NOT STARTED and needs separate authorization. Stop here.

### 11.11 B3 implementation — 2026-11-03

The user approved the B3 plan with “Approved”. Initial Git state: clean
path-b3 at e62c195. Existing tools/libraries and map1-1 inputs are available;
no installation, Git mutation, escalation or host changes authorized/performed.

Unit 1 (B3a): added bounded MAP/WRF readers, raw record bodies/offsets,
opaque headers/names and exact WRF float bits, a headless map inspector and
full Python comparison. Debug build PASS without warnings; three new tests
PASS: 331 synthetic checks, 631,858 corpus checks (including synthetic),
51 maps/51 WRFs, 311,049 instances/8,534 WRF records. Independent comparison
agrees on 329,110 canonical rows including every body and float bit.
Logs: recon/b3a_configure.log, b3a_build_final.log, b3a_tests_final.log.
Reviewed implementation/tests after delegated container unit. Saved evidence
phase3_formats §§3.5/3.6 (0x40ab30/0x40b1d0/0x4045e0/0x404200) consulted;
no fresh verification claimed for this unit. Version-4 support, strict EOF,
tally and budget rejection are portable policies; unknown layer kinds,
WRF first-byte/flags and nonfinite bits retained. No gameplay semantics proven.
Next unit: focused read-only Ghidra evidence for required map body fields.

Unit 2: focused Ghidra 12.1.4 static analysis opened the expected immutable
target (matching SHA-256); no annotation/database edits or execution requested.
New bundles recon/b3_evidence_01.json and b3_evidence_02.json preserve reads.
0x40e6a0/0x40e6f0 establish tagged properties; 0x408360 fixed instance header;
0x408410 geometry; 0x408880 variable NUL layer names and 1-based membership;
0x408910 parallax. The historical fixed-32-byte name claim is superseded.
New pure scene decoder preserves tags and leaves derived bodies opaque.
Manual warning-free build and 97 scene checks PASS (recon/b3_scene_tests.log):
map1-1 has 128 prototypes, 3,062 plain instances, 462 opaque derived instances,
39 decoded layers and 3,523 memberships; all 3,730 source records accounted.
Layer grouping/visibility and draw semantics still being traced before scene
rendering; numeric decoding alone is not visual conformance.

Unit 3: reusable multi-texture GLES quad renderer and pure free-camera API
added; Debug build PASS without warnings. Camera tests 470 checks and B1
synthetic 293 checks PASS (recon/b3_camera_tests.log). Camera controls/zoom,
nearest sampling and renderer ownership are portable viewer choices. Renderer
is compiled only; visible texture ordering/tint/alpha smoke remains pending.

Unit 4: integrated static level scene and desktop viewer, map-specific image
probing and wrapping UVs. Initial strict subset produced only 15 sprites;
focused reads resolved the dominant path problem instead of guessing filenames.
**F-074:** 0x5892b0 unconditionally probes basename+.tga then basename+.jpg,
including explicit .TGA requests. The extension guards claimed in the old
phase3_formats §1.4 do not reproduce; new assembly ev_a3dc9dbddb9f00ea001a7d540f9ce5f555fa0ed0a1df7b2643379088cf53859c
supersedes that part of old ev_2cd51d19… . GIF/PNG/J2K conditions remain.
Both B2 explicit-path misses have existing JPG bases and GIF prefix masks
(local observation). B2's exact-path API/tests remain unchanged portable policy;
these are not established missing original-runtime resources. New tests cover
their resolution through the corrected map loader. **F-075:** 0x408880 reads
variable NUL layer names at body offset30, not the historical fixed32 field.
Details/confidence/new IDs: recon/b3_map_evidence.md; complete static reads in
recon/b3_evidence_04.json. REA session closed without retaining database edits.

LevelScene tests before final integration passed 49 checks. map1-1 coverage:
3,053 provisional static candidates; 471 skipped instances (462 derived bodies,
9 secondary-image paths); 206 decoded metadata records = 3,730 total records.
All candidate images resolve; no substitute assets copied or renamed.
Secondary RGB lighting is explicitly omitted; shader repetition, sampling,
within-layer image batching and trig precision remain provisional. No hero,
collision, gameplay, font/audio or Android work. Viewer supports pan/zoom,
headless inspection/coverage, and bounded synthetic/level graphical smoke.
Final build/tests and visible acceptance are pending below.

Unit 5: final Debug build PASS without warnings; CTest 13/13 PASS (26.48s).
Scene decoder 53 synthetic/97 corpus-inclusive checks; static scene 42/51;
camera 470; MAP 331/631,858 and independent 329,110-row comparison. Existing
B1/B2 five regressions all pass. CLI/headless counts/coverage pass; exact
3,730-row ledger is recon/b3_map1-1_coverage.tsv. Final logs/hashes/commands
and limits are indexed in recon/b3_results.md. Corrected image tests verify
both historical B2 explicit-path misses resolve via JPG+GIF masks.

Visible SDL_VIDEODRIVER=x11 level smoke loaded all 3,053 candidates then
failed initialization with “x11 not available” (exit 1); recon/b3_graphics.log.
No framebuffer/real-scene graphical pass claimed. No fallback, host change or
escalation attempted. B3 remains BLOCKED pending normal-terminal external
smoke plus interactive camera/resize/input acceptance; B4 NOT STARTED.
Stop at this blocker. Existing B3 authorization persists after graphics results;
user handles Git. No original execution/assets copies or protected-tree edits.

### 11.12 B3 visible acceptance and completion — 2026-11-03

User reported “The test passed and controls work fine” after receiving the
graphical smoke command and interactive checklist. Recorded as user-reported
smoke/control acceptance, not a Codex-observed run; no detailed output or new
renderer measurements supplied. This resolves the remaining B3 blocker.
B3 DONE; current authority is recon/b3_completion.md. Prior sandbox failure,
logs and provisional rendering limits remain preserved in recon/b3_results.md.
No code changes or test reruns: prior Debug build and 13/13 tests remain the
automated verification record. Initial Git state clean on path-b4 at f3057ea;
no Git mutations, installation, host changes, original execution or asset copies.
B4 NOT STARTED, requires separate authorization. Open dependencies: timing,
WRF collision semantics, hero movement/animation and deterministic traces.
Stop at phase completion.

### 11.13 B4 authorization and timing recovery — 2026-11-03

User approved the B4a–B4e plan with “go”. Initial branch path-b4 at
f3057ea; pending B3 closeout changes in NOTES.md, RESUME.md and untracked
recon/b3_completion.md preserved. Current handoff prohibits Codex Git
mutations, installation, escalation and host changes; user handles Git.
B4 starts with saved timing references and focused read-only REA/Ghidra
queries. Target SHA-256 matches the required immutable executable.
No original execution, annotations or saved-database edits authorized.
Implementation and verification remain pending; 100 Hz is still provisional.

B4a evidence unit: normal-slice fixed100Hz now supported by fresh constructor
0x508f10, scheduler0x5161d0, cGame update0x47b020 explicit10ms timer and
map dispatcher0x40acc0. Hero movement/pre-collision/collision/integration
slots9/10/11/12 run in ordered passes; fractional callback is separate.
Saved timing claims re-read with fresh IDs; relevant sexy133 control flow
compared, no new whole-class match asserted. Full addresses, evidence IDs,
bounded-search limits and unknowns in recon/b4_timing_evidence.md.
Exports b4_evidence_01.json through06 are cumulative static-read snapshots.
No portable code/tests yet. Next: required static WRF collision and hero
normal movement/animation; independent supporting agent scopes use exported
evidence because REA sessions are agent-local.

B4b supporting implementation: static collision_core and hero_animation added
under port/ with focused source-address/evidence reports. First Debug configure
and build warning-clean; focused CTest collision_unit and hero_animation_unit
PASS (38 collision, 204 animation synthetic checks at this point). Collision
uses full body vs bottom8px strip by segment bit0, evidence-derived per-axis
selection/response and later full projected-velocity integration. File-order
candidate traversal replaces spatial-grid order (provisional at ties); dynamic
object collision excluded. Animation reads eight cat.ini sections, fallback
numeric defaults,10-bit fixed-point playback, vertical frame strips and mirror
offsets. Supporting agent reports corpus8230 checks for animation; root full
milestone tests pending. Fifth WRF float is preserved without gameplay meaning.
Reports: recon/b4_collision_evidence.md and b4_animation_evidence.md.
Normal hero movement implementation begun; numeric integration tests pending.

B4c normal movement unit: hero_core implements recovered normal drag,
acceleration/caps, gravity, floor grace, initial/double jump boost and post-WRF
integration. Debug build passes; hero_unit35 checks and corpus including real
spawn/bounds/truncated-header checks PASS. Physics traces match every tick at
simulated30/60/100/120/144Hz rendering schedules. New HeroLevel integration
adds animation/current bounds and decoded player layer; independent CLI traces
of1000 map1-1 ticks match exactly at all five rates (recon/b4_trace_results.json).
Fresh callback0x41c590 sets effect fields without direct movement-field writes;
effect internals remain out of scope. Animation206 synthetic/8232 corpus and
collision38 synthetic/265 corpus supporting checks pass. First full regression
19/19 PASS before final trace/layer-placement additions; final milestone suite
pending. Evidence/limits: recon/b4_movement_evidence.md. Next: final integration
tests, visible smoke, documentation; no B5 work.

B4d integration and B4e automated milestone: added alexgordon_hero CLI,
keyboard movement/jump/double jump/walk/crouch, portable camera follow/reset/
focus pause and actor insertion in the original player layer. Layer tests pass;
trace emits physics bits plus animation phase/cycles. Final Debug configure/
build warning-clean; CTest20/20 PASS(46.74s), including all13 old regressions.
Logs: recon/b4_configure_final.log, b4_build_final.log, b4_tests_final.log,
b4_test_detail.log. Hero35 synthetic/70 corpus checks PASS. CLI --inspect PASS:
hero42/layer26/124 WRF segments/spawn(-5831,-57). Five1000-tick traces identical
SHA25622dd64dc3e0ad1d7e9d8faf3a3bb4aaa5270c93f663f7a3b2fe1b8f838fdb6ef.

Visible SDL_VIDEODRIVER=x11 smoke failed after decoding at SDL initialization:
“x11 not available”(exit1), recon/b4_graphics.log. No frame/graphical pass
claimed; no fallback/escalation/host changes. REA closed without annotations
or retained-database edits. B4 BLOCKED pending normal-terminal external smoke
and interactive acceptance; authorization persists. B5 NOT STARTED. Current
handoff recon/b4_results.md; source/verification hashes b4_verification.json.
Frozen src/, prompts/, sexy133/ and assets untouched; Git user-managed.
Stop at this visible-acceptance blocker.

### 11.14 B4 external smoke and correction plan — 2026-11-03

User reports smoke PASS and interactive behavior working except the double-jump
roll animation does not complete; double-jump movement itself works. This is
user-reported portable acceptance, not an original-runtime comparison or a
Codex-observed display run. Individual resize/focus cases were not enumerated.
The sandbox X11 failure remains historical; general visible acceptance is no
longer the blocker. B4 stays open for the reported animation defect.

Next-phase skill invoked: plan only, then wait for approval. Proposed B4
closeout units: reproduce with tick/frame traces; inspect saved hero state/draw
evidence (focused read-only REA only if needed); correct the supported animation
transition/draw behavior; verify focused regression, cross-rate traces and full
suite; request external roll acceptance and close B4. Root cause unknown.
Portable hero.cpp currently selects jump_down on positive airborne vertical
velocity; whether this explains the report requires reproduction and evidence.
Do not assume that holding the jump_double clip is the original behavior.
B5 remains unstarted and requires separate authorization after B4 completion.
Branch path-b4 has existing tracked/untracked B4 work; preserved, no Git
mutations per current user-managed Git handoff. No code changes or tests in
this planning unit; prior 20/20 result is unchanged.

B4 roll correction, investigation unit: user approved with “go”. Saved
REA/Ghidra bundle b4_evidence_13.json reread (not fresh binary verification).
0x4126b0 assembly/pseudocode explicitly changes angle by facing-dependent
8 degrees each tick while animation index10 is selected; 0x4146f0 has a
centered rotated draw branch for that index. External cat.ini jump_double is
one frame/400ms, so clip playback alone cannot produce the roll. Current
make_hero_quad always emits an unrotated rectangle. This is a demonstrated
portable omission; premature jump_down selection is not yet established as a
separate defect. Next: resolve transform orientation from focused helpers,
implement tick-driven rotation with unchanged physics/transition rules, and
verify. Existing Git work preserved; no commits/branch changes.

B4 roll correction, implementation unit: added angle state driven by the
existing 100Hz movement update (+8 left/-8 right only during jump_double,
zero in other states), passed it through HeroLevel, and emitted centered
rotated frame corners with existing mirror UVs. Trace appends angle_bits.
Focused regression covers direction changes, descent/reset, numeric quarter/
half/full-turn quads, mirror/UV/pivot/zoom and actual map1-1 integration.
Debug build PASS without warnings; focused tests pending at this unit boundary.
Fresh immutable REA/Ghidra reads reproduced 0x4126b0/0x4146f0 pseudocode;
new helper reads 0x401790/0x4017e0 establish matrix storage/application.
Evidence exported to recon/b4_roll_evidence_01.json (6 records), then REA
closed without annotations/database edits. No original execution. Physics
arithmetic, collision bounds and existing animation transition rules unchanged.

B4 roll correction, verification/handoff unit — 2026-11-04: resumed after
interruption; prior completed test results inspected, no code changes or
redundant test reruns. Final focused5/5 PASS; full CTest20/20 PASS(35.37s).
Hero44 synthetic/192 corpus-inclusive checks and animation381/8407 PASS.
The initial rendering test failure was an overly tight float32 pivot tolerance;
its log is retained separately from the final passing run. All1000 old trace
rows match every previous column exactly. New angle recurrence is checked and
all five simulated render schedules match, SHA256
11cd8d22d5b7c41b5f94c2b48276f06c1b2f5d932bb4a925a10ffe5a2fb1a957.
Artifacts: recon/b4_roll/ logs/traces/baseline_comparison.json; current handoff
recon/b4_roll_correction.md, fresh static export b4_roll_evidence_01.json.
Historical reports/traces preserved. Phase tracker and RESUME.md reflect the
implemented correction; user visual recheck of both facing directions and
fall/landing/reset remains pending. B4 stays OPEN; B5 not authorized/started.
No new original execution, REA session, host changes, dependency installation
or Git mutation in this continuation. Frozen src/ and original assets untouched.

B4 viewer launch report — 2026-11-04: user reports the rebuilt window does
not open. Root cause unknown; requested terminal output and whether the process
exits or keeps running. Headless --inspect with the external asset root PASS
(hero42/layer26/124 segments); executable and relevant startup/render sources
match the tested verification hashes. Linked libraries resolve; local DISPLAY
and Wayland socket paths exist, which does not establish usable display access
in the user's terminal. No GUI launch/escalation, host workaround or code change
attempted. Earlier user smoke PASS is historical; current launch and roll
visual acceptance remain unresolved. Next diagnostic: actual terminal error,
then narrow the failing startup stage. B4 OPEN; B5 unstarted.

B4 viewer launch investigation/implementation unit — 2026-11-04: user supplied
normal launch output reaching video=x11/GLES3.2/llvmpipe and controls, without
an error. Source inspection establishes SDL window/context and shader init
completed before those messages. The interactive loop skipped all drawing
until SDL_WINDOW_INPUT_FOCUS, including the first swap. This is a demonstrated
portable startup weakness; whether it causes the reported invisible host
window remains an inference. hero_main now submits an initial frame before
the focus gate and continues rendering while unfocused with simulation paused;
minimized windows still pause. Startup logs frame submission/drawable/flags.
Build/regression verification pending at this unit boundary. No original RE,
GUI launch, dependency installation, host change or Git mutation; existing
user-managed Git instruction in RESUME followed. B4 remains OPEN.

B4 viewer launch verification unit — 2026-11-04: Debug hero executable rebuilt
without warnings (recon/b4_window_build.log). Focused CTest5/5 PASS in6.82s:
hero animation, hero unit/corpus, camera, and deterministic cross-rate traces
(recon/b4_window_tests.log). git diff --check PASS. These checks cover build
and gameplay regressions, not SDL/host visibility. No GUI run attempted;
external retry and new initial-frame/drawable/window-flags output needed if
still invisible. Candidate fix remains unconfirmed; launch and roll acceptance
remain pending. B4 OPEN; B5 unstarted. RESUME updated; no Git mutations.

B4 WSLg diagnostic unit — 2026-11-04: user says window remains invisible and
shows WARN:COPY MODE. Read-only Weston log inspection confirms shared-memory
file open failed with Input/output error, then enable_copy_warning_title=1.
WSLg1.0.73.2. Microsoft WSLg discussion312 explains RAIL/VAIL warning; issue1456
reports matching invisible windows and shared-memory failures. Leading diagnosis
is WSLg display transport failure; earlier focus correction did not resolve the
report. Exact observations, links and next external restart step recorded in
recon/b4_wslg_display_diagnostic.md. No host changes/shutdown/installation,
GUI run, REA or Git mutations; no additional code edits or tests. B4 OPEN.

### 11.15 B4 completion and B5a authorization — 2026-11-04

Unit 1: user confirms the double-jump animation works correctly. B4 DONE,
user-reported correction acceptance; earlier general smoke and automated
20/20 pass retained, no new tests or original-runtime comparison claimed.
Authority: recon/b4_completion.md, supplementing the original results and roll
correction report. Historical window/WSLg diagnostics preserved.

User approved the B4-closeout/B5a inventory plan with “Implement the plan.”
B5a only: inventory all 461 opaque nonhero instances, distinguish the hero and
nine secondary-image skips, inspect focused evidence and prepare independently
testable gameplay subphases. No gameplay changes authorized. Start on path-b4
with existing B4 changes preserved; Git is user-managed, no Git mutations.
Next unit: reconcile corpus inventory with fresh factory/constructor evidence.

B5a unit 2: tools/inventory_b5a.py produced recon/b5a_inventory.json and
recon/b5a_instances.tsv. All 471 original skipped instance identities/offsets
reconcile: hero1, nonhero461, secondary-image9; full map128 prototypes,3524
instances,39 layers. Inventory retains tags, references, memberships, hashes
and explicitly provisional derived geometry. Folder instance524/prototype39
has no layer/position tags; no default location invented. Deterministic
regeneration,11 malformed synthetic cases,4 malformed real-map cases and
CLI fallback/missing-root/overwrite guards passed in the delegated inventory
unit. No gameplay build/test required for this metadata tool. Fresh factory,
constructor and reader evidence is retained cumulatively in b5a_evidence_01
through05.json; report synthesis follows before phase completion.

B5a unit 3: fresh REA/Ghidra factory0x40d460 +14 constructors establish all
15 nonhero types. 181 cStaticCoin instances include177 coin-image variants,
one ARMOR proxy and3 STAR proxies (corpus labels, not class names). Checkpoint
callback0x459090 updates hero respawn coordinates once; entrance0x46fce0
searches its folder for type1106. Raw parent_ref525 on entrance/flag resolves
to folder instance524 using0x40b110/0x405670. Warrior variant7 selects turtle.ini
at0x44a530. Hero0x41d250/0x4126b0 exposes damage/death/win controller dependencies;
map water state0x414420/0x41ce50 prevents treating all water as visual-only.
Detailed behavior remains partial and will be explicitly gated in the handoff.
Final cumulative export b5a_evidence_07.json81 records; session closed without
annotations, snapshot or retained database edits. New evidence index records
prior IDs beside fresh IDs; no compared saved record failed reproduction.
Next unit: dependency plan, independent artifact verification and closeout.

B5a unit 4 / closeout: recon/b5a_results.md inventories all15 nonhero types
and proposes B5b–B5f units with evidence gates, interfaces and acceptance.
Remaining critical gaps: contact/update ordering and context binding; water/
damage reachability and restart persistence; turtle contact/drop outcomes;
exit eligibility/completion. Visual-only classifications remain provisional
and cannot hide a later route blocker. Full menus/HUD/fonts/audio/saves stay
B6, Android B7. No public gameplay API changes in this unit.

Independent final verification PASS: JSON/TSV471 identities/offsets/partition,
deterministic regeneration,11 synthetic malformed and4 real-map malformed
rejections, nonspatial folder524, entrance/flag parent_ref525, CLI missing-root/
environment/overwrite guards, all81 fresh Ghidra evidence IDs indexed. Artifact
hashes and limits in recon/b5a_verification.json. git diff --check PASS. No C++
build/tests rerun because this unit changes no gameplay/C++ code; prior B4
results retained without claiming a fresh pass. Original assets/exe, frozen
src/, sexy133/ and prompts/ untouched; no original or GUI run, dependency
installation, host changes, Git mutations or pushes.

B5a DONE; B5 remains OPEN, gameplay unstarted. Current handoff and RESUME
updated. Next proposed authorization is B5b only; user handles checkpoint and
path-b5. STOP at this completion and wait for go-ahead.

### 11.16 B5b authorization and prerequisite check — 2026-11-04

User approved the proposed B5b-only plan with “go”: focused dispatch/tag
evidence, bounded derived decoding, stable identities/folder links and tests.
Initial Git state is clean path-b5 at6f5310d (B4/B5a checkpoint supplied).
No Git mutations are needed or authorized. Saved B5a handoff/index and the
existing scene/HeroLevel interfaces reviewed. Focused read-only REA/Ghidra
session opened on the expected original SHA-256; no annotations or original
execution. First query targets map loader0x40b1d0. No C++ changes/tests yet.

B5b evidence unit: fresh prefix/vtable and custom forwarding reads cover all
15 nonhero types plus hero. Base geometry tags39–45 forward through custom
handlers; folder slots4/15 use0x4059c0/0x406020 (assembly returns this).
Loader0x40b1d0 links parents after all layer reads and before instance init.
0x428f10 is initialization, not a tick/contact dispatcher. Actual map tick
0x40acc0 uses instance state+0x30 bits1/2, paired slots9/10, collision0x439ed0,
then separate slots11/12 passes. Registration0x40a300 uses prototype+6 bit8,
and bit0x1000 selects a separate list. Collision callback ordering and bounded
dedup/sorting recovered from0x439ed0/0x43ac00/0x43ac90; no interaction runtime
implemented. Cumulative export recon/b5b_evidence_04.json75 records so far.
Two mistaken selectors0x408f30/0x4595a0 resolved containing unrelated drawing
routines; these are retained but excluded from claims. Fresh reads support
structural decoding, not full runtime bounds/defaults or active flag emulation.
Next: additive object-scene API and tests; preserve default B3 decoder/ledger.

B5b implementation unit: added decode_object_scene as an opt-in extension of
the shared bounded scene reader. Known derived definitions carry original file
indices, ordered raw tags and an explicit geometry-presence mask; unknown types
stay opaque. Folder metadata links are separate from spatial placement and
runtime ordering; parent capability gaps get diagnostics, invalid/cyclic refs
are rejected as portable safety policy. Prototype flags are raw definitions,
not runtime active state. Hero CLI consumes the new scene without spawning
another hero or nonhero actors. Default B3 decode/ledger remains unchanged.
Debug configure/build PASS without warnings; focused11/11 tests PASS including
new synthetic/corpus tests and hero cross-rate traces. No graphical/original
run. Next: review, independent evidence/index checks, milestone regressions and
bounded B5b closeout (no B5c gameplay).

B5b verification/closeout: final immutable-source Ghidra export
recon/b5b_evidence_05.json80 records;33 exact prior queries reproduce with
identical normalized results, all new/old IDs indexed in b5b_evidence_index.md.
REA closed without annotations, snapshot or retained database edits. New
recon/b5b_results.md records source/vtable addresses, raw-vs-initialized geometry,
prototype-vs-active flags, registration and callback ordering, exclusions and
remaining per-class interaction gates. No original runtime comparison claimed.

Final Debug configure/build PASS without warnings. Full regression22/22 PASS;
strengthened object tests2/2 PASS include identity/offset reconciliation of all
471 historical skips and10000-folder chain/cycle safety. B4 fallback and new
object definitions produce equal200-tick hero traces/reset. CLI traces agree at
five simulated render rates; new1000-tick trace is byte-identical to accepted
B4 roll baseline including angle (b5b_trace_comparison.json). No new GUI run.
Immutable history/evidence index/artifact checks PASS in b5b_verification.json;
git diff --check PASS. Updated tracker, README and RESUME. Original assets/exe,
frozen src/, prompts/, baseline reports and traces unchanged. No dependencies,
host changes, escalation, Git mutations or pushes. B5b DONE; B5 remains OPEN.
Next proposed authorization is B5c1 only; STOP and wait for go-ahead.

### 11.17 B5c1 authorization and pickup evidence — 2026-11-04

User approved B5c1-only plan with “go”. Pending B5b files on path-b5 at
6f5310d are preserved; Git remains user-managed. No checkpoint/branch mutation,
installation, original execution or host changes. B5c1 starts with fresh
read-only REA/Ghidra on the expected SHA-256, ephemeral immutable import.

Evidence unit in progress: 0x45b650 assembly assigns tag75 to byte+0x234 and
tag157 to ushort+0x23c; 0x45b4d0 selects the context definition table at
+0x9c with stride0x104 and copies its animation. 0x4101c0 assembly binds all19
kind/section names; 0x45b370 loads bonus.ini score and animation. Map constructor
0x409930 stores its supplied context at+0x170; 0x478a90 supplies the game+a0
context and vtable0x5ffe34, whose+0x44 targets0x47dc60. 0x410980 adds score,
increments collected count, adds health for kind13 and a star for kind18;
0x4108d0 clamps health to0..maximum. Fresh bundle b5c1_evidence_02.json retains
39 records, including exact reproduced historical IDs. Remaining contact/list
gates are being resolved separately. No gameplay implementation accepted yet.
One exploratory selector0x403990 resolved an STL string routine; identified
as library code and excluded from gameplay claims, with no further RE of it.

B5c1 definition/numeric unit: pickup_core reads four required bonus.ini kinds
and decodes type1103 spawns, byte/ushort tags and original identities. Synthetic
and corpus pickup tests plus numeric session test PASS3/3. All181 spawns
classify148 small/29 big/1 health/3 stars, star identities0/1/2, defined score
total2930. Numeric callback uses health4/max5 (0x47d9a0), clamped float health
(0x4108d0), unsigned score/count and static-star bits (0x47dc60 assembly).
The latter assembly resolves misleading decompiler branches: kind18 DOES set
the star identity bit. Full parent bundle b5c1_evidence_03.json44 records;
parent REA session closed without annotations or saved-database edits.
Contact work established a critical stage boundary: object collision precedes
hero static WRF solver and final integration (0x40acc0 slots9/10, collision,
slot11, slot12). Pickup registration uses spatial grid visibility, not a
filtered source-order list; this gate remains under focused investigation.
No interaction integration accepted yet. Logs b5c1_configure.log,
b5c1_build_initial.log and b5c1_initial_tests.log.

B5c1 contact/session integration unit: fresh contact exports05/06 resolve
pre-WRF contact placement, hero/pickup masks, axis-aligned animation bounds,
serialized activity bounds, zero grace, spatial registration and activation.
Grid51x12 uses identified standard ceil/floor wrappers (identification only;
no library reconstruction), visible y/x traversal and registration-bit dedup.
Portable follow camera remains B4 policy; other actors are excluded from this
hero/pickup projection and may affect later full-map ordering/capacity.
LevelSession now owns one hero,181 pickup lifecycles, score/health/star state,
fresh-session reset and tick events; CLI draws animated pickups and prints
collection feedback. --session-trace includes all actor phases, flags, list
order and event IDs; --trace retains the B4 schema. R starts a fresh portable
session, not the unimplemented original death/restart flow.
Focused definition, numeric and contact tests PASS; integrated session tests
PASS2/2, including all181 pickups once over64/64/53 callbacks, spatial versus
source order, multi-cell dedup, strict authored viewport edge/nextafter,
inactive retention/removal, reentry phase resume and no collected respawn.
Real-map1000-tick full-session traces agree at30/60/100/120/144 simulatedHz.
Independent source review found rounding precision gaps, corrected to explicit
nearest/even center conversion and float-stored bounds/viewport edges.
One review-test build lacked <cmath>; corrected, clean rebuild and tests PASS.
Current tests: b5c1_session_tests.log; build b5c1_build_review_fixed.log.
Milestone regressions, CLI baseline comparison and closeout remain pending.

B5c1 verification/closeout: final Debug configure/build PASS without warnings;
full27/27 CTest PASS (b5c1_tests_final.log), then strengthened exact half-cell
rounding regression rebuilt and session2/2 PASS (b5c1_session_final2.log).
CLI1000-tick session trace collects IDs604/609/610/605, count4/score80; hero
projection is byte-identical to accepted B4/B5b roll trace including angle.
Parent/contact exports contain149 distinct queries;35 exact saved queries
reproduce with identical normalized results (b5c1_evidence_reproduction.json).
Contact follow-up06 resolves activation as fixed-position restore only and
inactive animation freeze/resume; session closed without edits/snapshot.
All evidence sessions closed. No original or graphical execution, dependency
installation, host changes, escalation, Git mutations or pushes. Prior binary,
frozen trees, historical artifacts/traces and pending B5b decoder/tests unchanged.
New authority b5c1_results.md, contact evidence/index and b5c1_verification.json.
Updated tracker/RESUME/README. B5c1 DONE; B5 remains OPEN. Original camera,
other actor families/full-map contact ordering, restart persistence and visual
pickup acceptance remain unresolved/outside this unit. Next proposed bounded
unit B5c2 checkpoints needs separate approval; STOP here.

### 11.18 B5c2 authorization and checkpoint investigation — 2026-11-04

User approved B5c2-only plan with “go”: three checkpoint actors, activation,
stored respawn coordinates, presentation and deterministic checks. Death/lives/
restart remains B5d2. Pending B5b/B5c1 changes on path-b5 at6f5310d are
preserved; Git remains user-managed. No installation, host changes, original
execution or Git mutation authorized. Saved B5a checkpoint evidence and current
session/contact interfaces reviewed; focused immutable Ghidra import started.

B5c2 evidence/definition unit: final cumulative b5c2_evidence_04.json53
records, index links reproduced old queries and new IDs. Ghidra session closed
without annotations/snapshots/saved changes. 0x458f60 seeds looping sleep;
0x459090 hero-only one-shot activation selects nonloop wake_up and stores x/y
to context hero (0x4103d0/0x40b180). 0x458fe0 assembly resolves endpoint idle
selection among six clips and shared game RNG update/selection; original seed
and other consumers unknown. Explicit deterministic portable subset seed1.
Authored117x99 activity differs from INI160x300 interaction. Full contract in
b5c2_checkpoint_evidence.md. Checkpoint core and mixed source-order session
registration implemented; initial build and existing focused5/5 PASS. New
checkpoint acceptance tests and closeout remain pending. No restart implemented.

B5c2 integration/test unit: checkpoint actors share grid insertion/source order,
activity, pre-WRF contact stage and layer-aware rendering with pickups. Added
latest checkpoint/respawn state, per-tick activation events and appended session
trace columns; legacy hero trace schema retained. New checkpoint tests cover
all three real coordinates, hero-only/repeated contact, wake and sleep fixed
steps, idle draw sequence/unchanged endpoint behavior, authored versus interaction
bounds, strict edge/nextafter, offscreen freeze/reentry, reset and mixed first64
capacity (checkpoint callbacks delayed to third tick after128 pickups). Focused
7/7 PASS, including new checkpoint tests and five-rate activated idle/RNG traces.
Final build/full regression and baseline comparison remain pending.

B5c2 verification/closeout: final Debug configure/build PASS without warnings;
full29/29 CTest PASS (b5c2_tests_final.log); focused7/7 PASS. Checkpoint unit24
and corpus101 checks cover numeric definitions, lifecycle/contact/animation,
mixed-family capacity and draw placement. Activated fixture600-tick complete
session/RNG traces agree at five simulated render schedules; real-map CLI1000
ticks also agree and hero projection is byte-identical to accepted B5b/B4 roll
baseline. Real route collects4/80 points but reaches no checkpoint; fixture
placement is not a gameplay route. Artifacts b5c2_trace_100.tsv and comparison.
39 selected prior C1-recorded artifacts retain hashes; original exe remains
expected SHA-256; frozen src/, prompts/, assets and Git unchanged. Fresh evidence
53 queries,30 exact old queries reproduced identically; REA closed without edits.
No GUI/original execution, installation, host change, escalation or Git mutation.
Current authority b5c2_results.md, checkpoint evidence/index and verification.
Tracker/RESUME/README updated; B5c2 DONE, B5 OPEN. Graphical checkpoint/pickup
acceptance, original shared RNG seed/consumers, camera and actual death/respawn
persistence remain unresolved. Next proposed unit B5d1 water/fall/damage needs
separate approval. STOP here.

### 11.19 B5d1 authorization and water/fall/damage investigation — 2026-11-04

User approved B5d1 with “go”: resolve reachable water/fall/damage behavior,
implement the supported subset and required clips, and verify numeric boundaries,
damage gates and deterministic traces. Death/lives/restart remains B5d2.
Session starts clean on path-b5 at b9a8634 (user checkpoint supersedes older
6f5310d handoff). Git remains user-managed; no Git mutation is authorized.
Reviewed B5c2 handoff, B5a sequence and B4 movement/animation reports. Focused
REA/Ghidra immutable-source session opened for the approved evidence gate;
no original execution, installation, host change or retained-database edit.

B5d1 evidence/animation unit: fresh immutable-source Ghidra export
b5d1_evidence_08.json72 records,28 previously saved query selectors reread;
old/new IDs and exact-query comparisons are explicit in b5d1_evidence_index.md.
Assembly confirms normal movement→midpoint-water entry only when jump-stage0
(0x412cbc..0x412cd4); no immediate clip switch. Water/reset/air/boost contracts
from0x413900/0x412310/0x41c080, health/air callback binding and clamps from
0x5ffe34/0x410dd0/0x4108d0/0x410840; map header copy0x40ab30.
Map1-1 flags0x0b enable water but not bit4's bottom>-1 damage-.25 branch.
No invented fall-kill height.0x41d250 accepts additive impulse, negative health
change,100 immunity ticks and death request; death progression remains B5d2.
New swim/idle/transition/damage clips, playback scaling and presentation-only
quad scaling implemented; animation focused2/2 PASS. Library helper0x5dedd0
only identified as an opaque CRT math candidate; portable sine pulse remains
explicit visual inference, excluded from geometry. Session closed without edits.
Core/session integration and B5d1 acceptance tests remain in progress.

B5d1 integration/test unit: HeroSimulation now has shared-context health/air,
map-flag/current-definition water predicates, delayed entry/jump gate, surface
exit, swimming/boost/air arithmetic, damage/impulse/immunity and death-request
handoff. HeroLevel supplies real definitions and animation endpoint feedback;
LevelSession owns the shared vitals and appends diagnostics to session traces.
Graphical input adds vertical swimming, Ctrl both-edge boost, damage/depletion
terminal notices and recovered immunity blink. Lethal requests hold subsequent
hero movement/animation as explicit portable policy pending B5d2.
Initial build and existing focused9/9 PASS. New hazard corpus1594 checks including
unit PASS in development; numeric coverage includes zero/nextafter water/hazard
boundaries,99/100 immunity,49 thrust ticks,11 playback advances for damage,
source206 gate and hazard-before-health-pickup ordering. Full350-tick relocated
water/damage fixture session traces agree at five simulated rates. Preliminary
real-map CLI1000 traces preserve the accepted hero projection exactly and agree
across five rates. Additional Ghidra constant session1 record closes .1/.6
constant provenance; both sessions closed without edits. Final configure/build,
full31-test regression, artifact capture/review and closeout remain pending.

B5d1 verification/closeout: final Debug configure/build PASS without warnings;
full31/31 CTest PASS, including prior29 regressions. Hazard175 unit/1597 corpus
checks include current-selected bounds under visual pulse, source206 gate,
boost49, immunity100, damage endpoint11 advances and hazard-before-health pickup.
Saved350-tick relocated water/damage fixture trace agrees at simulated five rates;
final CLI1000 full-session traces also agree with unchanged accepted hero projection
(four pickups/80 points; no water/damage/checkpoint on that route). Evidence
73 fresh records across two sessions;28 previous selectors reread/indexed.
Both sessions closed without annotations or retained edits. Opaque CRT pulse
helper remains visual inference; original x87/runtime/graphical equivalence is
not claimed. Executable hash expected; frozen src/, prompts/, assets, old reports
and Git unchanged. Verification/code/artifact hashes in b5d1_verification.json.
Current authority recon/b5d1_results.md and b5d1_hazard_evidence.md. Tracker,
RESUME and README updated. B5d1 DONE; B5 OPEN. Lethal-request hold is portable
policy pending B5d2; death/lives/restart/checkpoint persistence and graphical
water/damage acceptance remain unresolved. Next proposed unit B5d2 requires
separate approval. STOP here.

### 11.20 B5d2 authorization and lifecycle evidence — 2026-11-04

User approved the B5d2 plan with “Implement the plan.” Pending B5d1 work on
path-b5 at b9a8634 is preserved; Git remains user-managed. Fresh immutable-source
REA/Ghidra reads exported in recon/b5d2_evidence_04.json (49 records) reproduce
the saved hero update/life setter and establish context-table binding0x5ffe34,
lost-life0x47c350, game-over0x47d660 and confirmation/reset0x47b020.
Death0x4126b0 damps velocity by.9, adds promoted float.6 gravity, waits for
grounded die(state22) animation endpoint, then decrements lives exactly once.
Context reset0x47d9a0 restores health4/max5 and air0/max40000, resets only the
hero through virtual+a0, and clears notice state; it does not reload map actors
or clear collection totals/checkpoints/RNG. Hero reset0x412310 restores stored
spawn coordinates and water-dependent air. Fresh-session lives3 default comes
from0x478a90; profile import is still excluded. Original confirmation waits for
text readiness and a click edge (0x47c100/0x47b020). Portable Enter retry will
replace that B6 presentation gate explicitly, without automatic respawn.
Implementation/tests and evidence index remain pending. No original run,
database edits, installation, host or Git changes.

B5d2 implementation unit: HeroSimulation now advances death damping/gravity,
waits to select die on ground and exposes its endpoint once. HeroLevel keeps
WRF integration and pickup/checkpoint contacts live during death, verified from
0x40acc0/0x45b570/0x459090 (corrects the temporary B5d1 contact gate). Dedicated
respawn resets motion/input/immunity/animation and applies stored checkpoint,
preserving facing/angle as0x412310 does. Diagnostic tick/damage count persist.
LevelSession adds lives/Playing/Dying/AwaitingRetry/GameOver and once-only events;
Enter queues explicit retry after life lost, consumed after that tick's actors
and hero update. R remains a fresh session. Retry preserves supported actors,
collection totals, checkpoint activation and subset RNG. GameOver is an explicit
portable terminal hold pending B6 flow, not original menu simulation.
First focused4/4 tests PASS; lifecycle784 corpus checks include all three
checkpoints, same-tick actor/RNG control comparisons, latest checkpoint and water
respawn. Trace coverage is being expanded to checkpoint retries before final
milestone checks. Fresh final evidence56 records and30 old selectors indexed in
b5d2_evidence_index.md; immutable-source REA session closed without edits.

B5d2 verification/closeout: final Debug configure/build PASS without warnings;
full33/33 CTest PASS (all31 prior entries retained; provisional lethal-hold
assertions replaced by death progression). Lifecycle838 unit/corpus checks:
step92/endpoint101, input/airborne gates, once-only life/events, all3 authored
checkpoints, latest selection, water respawn, preserved181 pickups/counters,
paired same-tick actor/registration/RNG comparison, repeated death/game over.
Two1200-tick full lifecycle scenarios agree at five simulated rates; final
2400-row trace prefixes scenario/fixture tick to50 session columns. Three deaths,
two explicit retries and one game over in each. Hazard1597 checks/water trace
also pass; ordinary1000-tick five-rate CLI traces preserve all46 B5d1 fields
and accepted18-column hero projection byte-for-byte (four pickups/80 points).
Final evidence56 records;30 exact earlier selectors reproduced. REA closed
without edits. No original/GUI execution, installation, host/Git changes or asset
writes. b5d2_results.md and b5d2_lifecycle_evidence.md are current authority;
verification commands/hashes in b5d2_verification.json. Tracker/RESUME/README
updated. B5d2 DONE; B5 OPEN. Graphical death/retry, prior water/object presentation,
B6 game-over UI/persistence, original camera/shared RNG/x87 limits remain open.
Next proposed unit B5e1 turtles needs separate approval. STOP here.

### 11.21 B5e1 authorization and turtle investigation — 2026-11-04

User approved the B5e1 plan with “Implement the plan.” Preserve pending
B5d1/B5d2 work on path-b5 at b9a8634; Git remains user-managed with no
Git mutations. Scope: five variant7 turtles, animation/patrol/terrain,
session rendering, deterministic tests and a rebuilt Linux executable with
exact launch command. Combat/defeat remains B5e2. Original execution,
asset writes/copies, installation and database edits remain prohibited.
Saved B5a turtle evidence and external turtle.ini reviewed; focused
immutable-source REA/Ghidra investigation started.

B5e1 evidence/definition unit: baseline full33/33 tests PASS. Fresh Ghidra
reads reproduce saved reset/variant/update selectors and resolve tag140 as
idle milliseconds at+0x2ac (0x44b580), strict timer>threshold and nearest-end
selection (0x44f080/0x44b2b0), patrol turn (0x44b460), terrain probes
(0x441380/0x440580/0x440700), reset downward snap150
(0x44a93f/0x43a8e0, constant0x5fca04), activation reset and grace700
(0x474e30/0x4404f0). External preset has three idle clips, move, no normal
sleep/chase/attack conditions. Added turtle definitions/simulation and WRF
swept-line query; compilation and numerical terrain verification pending.
Portable turtle RNG is explicitly separate seed1 to preserve accepted
checkpoint stream; original global sharing remains unresolved.

B5e1 simulation/integration unit — 2026-11-05: five turtles now use external
idle0/1/2 and move strips, original signed patrol/timer and terrain response.
First corpus probe test caught a translation error:0x440700 sweeps unit
diagonal segments from bottom support to+(1,1), not displaced points.
Assembly0x440839..0x4408f8 and a read-only independent evidence audit resolved
it; corrected zero-time support lets every authored turtle patrol and turn.
LevelSession integrates original IDs/layers, expanded patrol grid bounds,
activation reset,700-tick offscreen grace and retry-preserved turtle stream.
Hero/turtle and turtle/actor combat contacts deliberately remain B5e2.
--turtle-trace is a separate3-column schema; old hero/session formats retained.
Focused corpus10099 checks PASS: all five numeric floors, signed extents,
strict2000/2010ms transition, animation fixed-step boundaries, wall/edge/step
probes, malformed definitions, real masks, activation/reentry, R and paired
Enter preservation.3000-tick viewport fixture agrees at simulated
30/60/100/120/144Hz and exercises all five turtles. Final compilation of
focused changes has no warnings. Full regression/build handoff pending.

B5e1 verification/closeout — 2026-11-05: final configure/clean Debug build
PASS without warnings; final input-width hardening rejects truncated turtle
payloads, handoff rebuild without warnings and full35/35 CTest PASS. All33
prior entries retained; final turtle10102 checks PASS. Final3000-tick turtle
fixture agrees at five simulated rates and exercises every turtle plus reentry;
b5e1_turtle_final_trace_100.tsv retains3 columns/five23-field actors. Ordinary
1000-tick five-rate CLI traces preserve all50 B5d2 session columns and18-column
hero baseline exactly; final handoff binary rechecked against that baseline.
Inspector/help PASS;181 pickups/3 checkpoints/5 turtles. Fresh bundle14 has96
records and24 reproduced exact prior queries. After continuation the live
ledger was empty (export15); explicit close returned null. No annotations,
original/GUI execution, installation, asset copies/writes, host changes or Git
mutations. Frozen src/prompts/exe hashes and Git HEAD/branch unchanged.
Build up to date at port/build/alexgordon_hero; exact command and manual check
list in recon/b5e1_results.md and port/README.md. Tracker/RESUME updated.
B5e1 DONE; B5 OPEN. Top unknowns: visual acceptance, shared original RNG,
registered-object terrain/equal-time ordering and earlier camera/x87 limits.
Turtle combat/defeat/drops remains B5e2 requiring separate approval; exit later
B5, B6/Android B7 unstarted. STOP here.

### 11.22 B5e2 authorization and contact investigation — 2026-11-05

User approved the B5e2 plan with “Implement the plan.” User reports turtles
look fine visually, accepting B5e1 presentation; absence of interaction is
the expected B5e1 boundary. Preserve pending B5d1/B5d2/B5e1 work on path-b5;
Git remains user-managed. Scope: five turtles, hero contact/damage, recovered
defeat and reachable rewards/drops, deterministic verification and Linux build.
Saved evidence leaves contact0x440bf0 unresolved; focused immutable-source
REA/Ghidra investigation opened. No original execution, asset writes/copies,
frozen-source edits, installation or database annotations are authorized.

B5e2 evidence unit: baseline full35/35 CTest PASS. Fresh Ghidra contact and
vtable reads resolve normal turtle height-only contact (0x440bf0), direct
one-time defeat (0x44aa60/0x44a9f0), hero bounce (0x41bed0), reachable
life/health/coin drops and their owner-delay/physics (0x4403d0/0x45d350/
0x45d210/0x45cf90/0x45d140). Combat masks do not require physical response
between these supported actors. Contract: recon/b5e2_contact_evidence.md;
checkpoint bundle06 has36 records. Separate seed1 drop streams will remain
explicit portable policy. Implementation and conformance tests pending.

B5e2 contact/reward implementation unit: hero/turtle bodies now participate
in ordered contacts; normal height outcome uses existing damage/immunity and
a new24-tick hero bounce. Turtle state16 clears contact/terrain behavior,
retains clip/facing and flies upward under gravity, then disables offscreen.
Dynamic drops use four reachable reward kinds, owner suppression, expiry,
water-aware gravity, WRF bounce/friction and per-contact restitution decay.
New combat diagnostic schema preserves prior trace layouts. Initial build
without warnings and focused combat unit/corpus PASS, including5-rate1300-tick
real-map defeat/collection traces. Full regressions and evidence audit pending.

B5e2 evidence/implementation audit: fresh0x44f607..0x44f643 checks current
sprite extent for defeated retirement, not patrol/spawn union; corrected and
covered by fixed-camera long fixture. Constructor0x45b6b0 retains1000-tick
expiry for all drops;0x45d350 zeros only life/health acceleration, not expiry.
CRT0x5de530 identified by truncating SSE2 conversion entry (identification only),
correcting initial health-weight rounding. Final evidence bundle10 has49
records; REA explicitly closed without annotations/snapshots. Index links old
IDs and fresh IDs, with no changed normalized prior observations. Final clean
Debug configure/build PASS without warnings; final full regressions pending.

B5e2 verification/closeout: final clean Debug configure/build PASS without
warnings; full37/37 CTest PASS, retaining all35 old entries. Final focused
52280 combat checks PASS;1300-tick real-map defeat/collection fixture agrees
at30/60/100/120/144 simulated rendering rates. Paired same-tick retry preserves
defeat/drop state and RNG; R restores fresh session. Ordinary1000-tick CLI
traces preserve all50 accepted B5e1 session columns byte-for-byte at all five
schedules. Inspector/help/combat CLI PASS. Original exe/frozen src/prompts
hashes, Git branch/HEAD and diff whitespace checks PASS; no Git mutations,
GUI/original run, installation, host changes, asset writes or copies. Final
49-record bundle10 and index retain41 reproduced distinct old selectors, none
differ. REA closed without annotations/snapshot/retained database edits.
Handoff: recon/b5e2_results.md, b5e2_contact_evidence.md, b5e2_evidence_index.md,
b5e2_verification.json. Test build: port/build/alexgordon_hero; exact launch and
manual interaction checks in results/README. Tracker/RESUME updated.

B5e2 DONE; B5 OPEN. User accepted B5e1 visuals; new combat graphical acceptance
remains pending. Top limits: shared original RNG, CRT trig call-site inference
and x87 precision, portable drop activity-bounds/saturated offscreen policy,
static-WRF ordering and registered-object terrain, existing camera, omitted
glow/sounds. No original runtime equivalence claimed. B5f1 exit eligibility/
completion and B5f2 complete-level route require separate approval. STOP here.

### 11.23 B5e3 turtle detection and pickup feedback — 2026-11-05

User approved the correction plan with “go”. User reports combat works, but
turtles do not attack on seeing Alex, and life collection prints star.
Preserve pending B5d1–B5e2 work on path-b5 at b9a8634. Git remains
user-managed per RESUME; no Git mutations. Scope: focused read-only detection
evidence review, supported turtle response correction, life label, deterministic
checks/full regressions and rebuilt Linux handoff. B5f exits remain unstarted.
No original execution, asset writes/copies, dependency installation or database
annotations. External turtle preset lacks explicit detection keys; earlier
report conclusion about disabled branches requires verification of defaults.
REA session opened with Ghidra against the expected immutable exe SHA256.

B5e3 feedback unit: terminal collection labels now explicitly distinguish kind12
life from kind18 star, with an unknown-kind fallback. Feedback includes lives.
No simulation behavior changed. alexgordon_hero target rebuild and --help PASS;
full regression baseline running. Turtle detection evidence gate still open.

B5e3 detection unit: fresh11-record Ghidra bundle verifies zero-on-missing
loader0x44f920, positive-distance chase/attack/throw guards0x44ac70/0x44ab10/
0x44abc0 and watch guard0x450140, via dispatcher0x44ee90/update0x44f080.
Supplied turtle.ini lacks these keys; no hidden positive default found. Static
evidence supports current patrol/contact behavior, so no chase is invented.
Report/index: recon/b5e3_detection_evidence.md; bundle b5e3_evidence_01.json.
Exact prior selectors reproduce equal normalized results; new expanded key read
is separately identified. REA explicitly closed without annotations/snapshot.
User clarification about whether sight attacks were observed in the original is
pending; different presets/releases remain unverified.

B5e3 verification/closeout: user combat report accepts working B5e2 interaction.
Full37/37 CTest PASS, including existing turtle/combat five-rate fixtures and
hero trace-rate regression (b5e3_tests_baseline.log). Worker rebuilt hero target
without warnings after label edit; final target check up to date. No extra
simulation tests added for this presentation-only fix. Label output inspected
in source; no graphical run. Exe/frozen src/prompts manifest unchanged against
b5e2_immutable_hashes.json; git diff --check PASS. Verification and short handoff:
recon/b5e3_verification.json and recon/b5e3_results.md. B5e3 DONE as feedback
correction/detection audit; no turtle chase implementation warranted by current
evidence. Sight-attack behavior in another release/preset remains unknown.
B5 remains OPEN; B5f1/B5f2 require separate approval. STOP here.

### 11.24 B5f1 authorization and evidence gate — 2026-11-05

User approved the B5f1-only plan with “Implement the plan.” Scope: authored
folder-linked entrance/flag, recovered eligibility/contact/win progression,
one-shot portable completion with completed-level hold and R fresh reset.
B5f2/B6/Android remain outside authorization. Preserve pending B5d–B5e work
on path-b5 at b9a8634; Git remains user-managed per current handoff.
Saved B5a exit evidence reviewed; focused read-only REA/Ghidra verification
started against immutable exe SHA256 425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b.
No original execution, dependency installation, asset writes/copies, database
annotations, or Git mutations authorized. Essential evidence gaps gate code.

B5f1 evidence unit: baseline full37/37 CTest PASS (b5f1_tests_baseline.log).
Fresh77 Ghidra records exported in b5f1_evidence_12.json; old/fresh IDs and
exact-selector comparisons in b5f1_evidence_index.md. Entrance contact
0x46fce0 and hero0x41d3c0 have no coin/star gate; context+20 binds0x47e240
via table0x5ffe34. Readiness0x410940 tests entrance state3. Entrance
0x460fe0 waits for flag elapsed>=1000, then detaches5 alpha-selected door
cells/tick (0x460b70), each with250ms lifetime (0x46ff30/0x470770).
Hero0x4126b0 waits grounded/readiness, plays win state23, consumes animation
endpoint then waits150 ticks before normal completion callback+28=0x47d110.
Alternate collection-mode callback+34=0x47c9b0 is outside normal entrance
completion. Damage/bounce reject winning hero (0x41d250/0x41bed0).
Essential evidence gate resolved; implementation follows. Regular tile geometry
and separate seed1 destruction RNG are explicit portable presentation/subset
policies; original jitter/particles/shared RNG remain outside conformance.

B5f1 implementation unit: entrance_core validates authored pair487/488 in
non-spatial folder524; no nearest-flag repair. Fresh additional reads establish
prototype corner offsets0x404d00 and initialized AABB0x428f30: real doorway
local(-8,53,86,194), not the576x494 door image rectangle. Folder activity is
OR of child activity (0x405920), activation registers both (0x4057f0); portable
grid discovery uses their union. Hero win-ready input is sampled before exit
movement; entrance then flag advance before contact callbacks, retaining the
hero-first registered ordering of the supported fixture. Separate completion
trace preserves all accepted existing CLI schemas. Completed holds after the
recovered sequence; R resets; pickup/enemy callbacks remain live while winning.
External door/flagstick/multipart images and growing flag render in authored
layers; regular mesh presentation and omitted particles/blink/lighting/audio
remain explicit limitations. Fresh84-record final bundle b5f1_evidence_16.json;
Ghidra explicitly closed without snapshot or annotations.
Focused tests pass178 checks, including real WRF completion, zero collectibles,
lethal/contact win precedence, two cycles and five-rate traces. Pre-B5f1
1000-tick traces in four schemas are byte-identical at five rates (20/20).
Final clean build/regression/documentation verification follows.

B5f1 audit/verification unit: expanded entrance tests pass181 checks, including
malformed/truncated flag numerics, missing/ambiguous folder links, real alpha
grid, float boundary rounding, safe zero-scale rendering, two reset/completion
cycles at five render rates, and real static-WRF grounded victory. A focused
ordering correction publishes a death-endpoint life callback before contacts
(0x412b67), preserving a life already consumed if entrance contact then starts
win that same tick; ordinary lethal/contact before endpoint still lets win
precede death, as0x4126b0 requires. Gate remains B5f1 only. Clean milestone
build and full39-test regression started; results pending.

B5f1 final numeric review: clean90-step build without warnings and full39/39
CTest PASS (b5f1_build_final.log/b5f1_tests_final.log). Before handoff, reviewed
fresh win assembly0x412910 against saved shared-constant REA evidence
0x60d188 (b5d2_evidence_03.json,ev_08c127a1cb53d9dc51d57f43f9bfd452c6e93703824954d1e6efc7eb58841755).
Corrected win gravity to promoted float0.6 and added distinguishing two-update
check; this byte value is reused historical evidence, not a fresh B5f1 byte
read. HeroLevel also updates animation speed immediately on win contact, as
0x41d3c0 requires. Handoff rebuild and full regression rerun are pending these
last changes. Earlier clean-build and181-check results are preserved.

B5f1 verification/closeout — 2026-11-05: final handoff rebuild without
warnings and full39/39 CTest PASS (all37 prior entries retained).182 entrance
checks PASS;1600-row58-field fixture trace includes two complete/reset cycles
and agrees at30/60/100/120/144Hz. A real-WRF fixture with one offscreen pause
completes at538 ticks; this is relocated test input, not a full-level route.
Four old CLI schemas preserve pre-B5f1 1000-tick bytes at all five rates
(20/20). New completion CLI7-field schema and conflicting-schema rejection
PASS. Final reports: b5f1_results.md, b5f1_entrance_evidence.md and
b5f1_verification.json; final trace b5f1_completion_final_trace_100.tsv.
All233 exe/frozen-src/prompts files unchanged against start manifest; original
map/WRF hashes agree with prior identity. git diff --check PASS. No original or
GUI execution, installations, asset writes/copies, host changes, retained
database edits, Git mutations or pushes. User-managed path-b5 at b9a8634 with
prior pending work preserved. B5f1 DONE; B5 remains OPEN. Top limits: graphical
entrance/flag/victory acceptance, original shared RNG and provisional composite
presentation/regular mesh, earlier camera/x87/object-surface limits. B5f2
full-route/required guidance/visibility milestone needs separate approval; B6
and Android B7 remain unstarted. STOP here.


### 11.25 B5f1 visual correction — 2026-11-05

User reports premature crystal/raised-flag appearance and exit disappearance;
approved the focused correction plan with “Implement the plan.” B5f2 remains
unstarted. Existing path-b5 pending work preserved; Git user-managed.
Evidence unit: fresh read-only Ghidra10 records in
recon/b5f1_visual_evidence_02.json; old/fresh IDs and exact normalized comparisons
in b5f1_visual_evidence_index.md. All7 previously exported selectors reproduced.
0x4614b0 branches states0/1 to outer door, centered eyes then eyelids; state2
draws crystal back/front then outer-door mesh; state3 retains crystal back/front.
0x470060 computes detached-cell alpha from remaining lifetime /250ms.
0x45e9d0/0x45ead0/0x45eb60 confirm zero initial flag scale, activation-only
animation/growth/rise/draw; no evidence supports drawing a raised flag initially.
Ghidra closed without annotations or retained database edits. Prior timing
claims reproduce; correction concerns composite drawing, not reversed timing.
Baseline focused entrance2/2 PASS. Implementation and verification follow.

Implementation unit: LevelSession draws only outer door/pupils/eyelids in
Idle/RaisingFlag, crystal back/front beneath the fading regular outer-door
mesh in Destroying, and persistent crystal back/front in Open/Completed.
Pupils now use centered coordinates and precede eyelids. Detached-cell alpha
uses verified lifetime scaling; existing timers/RNG/contact/trace schemas are
unchanged. Expanded entrance tests cover exact image sequence, offsets,
244/255 alpha on the first detach pass, small-to-full flag rise, open/completed
persistence and immediate reset. Initial focused run exposed a test assumption
that reset delays registration; reset actually discovers immediately. Corrected
the test to assert the immediately restored door/bare pole; no reset code change.
Focused2/2 PASS after rebuild without warnings. Full milestone checks follow.

Verification/closeout unit: rebuilt hero and all affected test executables
without warnings; full39/39 CTest PASS in102.63s. Final focused2/2 PASS after
strengthening the80ms flag assertion with corpus numeric position/size
(6235.5,-52.76),12.6px width.997 entrance checks pass; original538-tick
endpoint retained. Exported1600-row completion/session trace remains byte-for-
byte equal to the prior B5f1 trace and agrees at five simulated render rates.
All233 immutable exe/frozen-src/prompts hashes unchanged; whitespace check PASS.
Current authority: recon/b5f1_visual_correction.md and
b5f1_visual_verification.json. No original/GUI execution, dependency installation,
asset writes/copies, host changes, Git mutations or pushes. B5f1 correction
implemented and tested; graphical recheck pending. A separate initial raised-
flag defect was not reproduced in headless fixtures; initial bare pole and
activation-only growth/rise are explicitly checked. Remaining presentation
limits: regular fragments and omitted particles/blink/lighting/audio/shake.
B5 remains OPEN; B5f2 requires separate approval. STOP here.

### 11.26 B5f2 planning and visual feedback — 2026-11-05

User reports the corrected animation is overall correct but differs in detail.
Treat this as overall graphical acceptance of B5f1, not exact animation fidelity.
Used next-phase skill to review current tracker/handoff and B5a's B5f2 scope.
Next proposal: audit/integrate secret trigger and essential tutorial/visibility,
then deterministic real-spawn start-to-exit route, reset repeat and checkpoint
death/retry coverage; focused checks then full milestone regression and user
graphical acceptance. B5f2 implementation remains unapproved and unstarted.
Git inspected: path-b5 at b9a8634, substantial tracked/untracked pending work;
preserved under current user-managed Git handoff, no commit/branch mutations.
No new binary claims, Ghidra session, build, tests or implementation this turn.

### 11.27 B5f2 authorization and evidence gate — 2026-11-05

User approved B5f2 with “go”: secret trigger, essential tutorial/visibility,
deterministic real-spawn route, reset/death/checkpoint recovery and milestone
verification. Current pending path-b5 work is preserved; Git remains user-managed
per current handoff. REA skill applied; separate portable route investigation
delegated under its parallel-work instruction. Immutable-source Ghidra target
opened with expected SHA256; no annotation or database mutation authorized.
Saved B5a selectors reviewed before fresh evidence. Work in progress.

B5f2 route discovery unit: a real-spawn tick-index input sequence completes
map1-1 in5047 ticks through all3 checkpoints. A second ordinary-input sequence
drowns naturally, retries checkpoint799 and completes in13358 ticks. Initial
route probe/test passes216309 checks across five simulated rates and repeated
reset; guidance integration replay remains pending. No teleport, injected damage
or hero/collision changes. Evidence: recon/b5f2_route_inputs.tsv,
b5f2_route_recovery_inputs.tsv and b5f2_route_checks.log (agent report; root
review/final run pending).

B5f2 evidence/guidance implementation unit: fresh Ghidra confirms original
one-shot strict secret overlap0x428d50 and context+38→0x47cdd0 secret counter;
tutorial tag97 handler0x478700, authored-rectangle150/170 proximity0x4783f0,
context prompt submission0x47e290/active0x47e2b0 and30-tick UI accumulator
0x4888d0. Added separate non-solid guidance system, external ten-strip tutorial
animation/resource text and provisional on-screen ASCII keyboard guidance.
Independent seed1 tutorial RNG and source-order marker scheduling are explicit
portable limits. Baseline39/39 CTest PASS; initial integrated build succeeds
without warnings. Focused boundary/corpus tests and final verification pending.

B5f2 focused verification unit: integrated route fixture PASS216354 checks,
all8 tutorial keys encountered naturally, normal completion5047 ticks and
natural drowning/checkpoint recovery13358 ticks. All full rich rows agree at
five simulated schedules; normal route repeats after reset. Guidance geometry,
150/170 proximity,30-tick decay, external masked strips/text and one-shot secret
checks pass. Extended session fixture separately checks secret retention after
death/retry and fresh reset. Initial focused4/4 CTest PASS; final full43-test
milestone suite running. Ghidra37-record evidence exported/indexed and session
closed without annotations/snapshot. No original/GUI execution, installs,
asset writes/copies or Git mutations. Graphical full-level acceptance pending.

B5f2 verification/closeout: final build without warnings and full43/43 CTest
PASS107.63s, all39 prior tests retained. Guidance13 unit/72 corpus checks,
overlay10395 checks; route216350 CTest checks (216354 with4 export checks).
Real-spawn normal/recovery rich rows include guidance and agree at five rates;
all8 keys encountered. Five old1000-tick CLI schemas retain exact baseline bytes
at every schedule; separate guidance schema also agrees. Inspect/help PASS.
233 immutable exe/src/prompts hashes unchanged; git diff --check PASS.
Reports: recon/b5f2_results.md, b5f2_verification.json, b5f2_guidance_evidence.md,
b5f2_evidence_index.md and b5f2_route_results.md. No original/GUI execution,
installs, asset writes/copies, host changes or Git mutations. Path-b5 pending
work preserved. B5f2 implemented/tested; B5 OPEN pending graphical route/prompt
acceptance. Top limits: provisional fonts/dialogs/audio/exit fragment motion,
original shared RNG/spatial ordering/camera/x87/object surfaces, optional secret
route and all-collectible coverage. B6/B7 unstarted. STOP for graphical acceptance.

### 11.28 B5 acceptance and B6 planning — 2026-11-05

User reports “Accepted” and invokes next-phase. This closes B5f2/B5 graphical
acceptance; documented fidelity limits remain. Existing automated verification
is unchanged and was not rerun for planning. Next phase is B6; proposed bounded
sequence: bitmap fonts/HUD, menus/pause/dialog flow, portable saves/settings,
audio, then integrated launch/play/pause/save/reload acceptance. B6 implementation
awaits plan approval under the next-phase skill. Git inspected read-only:
path-b5 at b9a8634, pending implementation/evidence preserved; Git remains
user-managed. No new binary investigation or implementation in this planning unit.

### 11.29 B6a authorization and font/HUD slice — 2026-11-05

User approves B6a with “go”: external bitmap fonts, Russian text, HUD and
guidance only. B6b menu/pause flow, saves/settings, audio and Android remain
outside this unit. Current user-managed path-b5 pending work is preserved;
no Git mutations. Pre-change baseline recon/b6a_baseline.json records233
immutable hashes and six1000-tick CLI trace schemas. REA skill applied for
focused font/HUD questions; its parallel-work instruction scopes independent
font implementation and read-only HUD evidence tasks. Root owns presentation
integration and final verification. No original execution or installs authorized.

B6a HUD evidence unit (delegated, root review pending): fresh read-only Ghidra41
records in recon/b6a_hud_evidence_02.json, report b6a_hud_evidence.md and index.
Constructor0x478a90 binds game_menu.ini; draw0x47a440 establishes numeric formats,
baseline/right anchors, fractional hearts and oxygen crop. Tutorial0x488550 reads
nested DATA/TUTORIAL/tutorial.ini;0x488750 draws per-key static illustration,
vertically centered wrapped text at20px step;0x4889d0 uses30-tick alpha.
Oxygen0x47b020 uses20-tick water-state alpha. Four selected old exact selectors
reproduce identical normalized results. Ghidra closed without annotations or
snapshot; no original execution, installs, asset writes/copies or Git mutations.
Framework ImageFont23-slot table and StringWidth0x4d9ac0 agree with sexy133
for the checked behavior; detailed font parser implementation review separate.

B6a font unit: bounded bitmap-font script parser/layout and external manifest
atlas loading implemented in new bitmap_font files; all8 shipped scripts parse
and load underscore masks. Focused45 unit/1821 corpus checks and CTest2/2 PASS;
build without warnings. UTF8→CP1251 slots, widths/kerning/bearings/baselines,
wrapping, explicit line_step, clip-adjusted UVs and bounded layout tested.
Actual FONT_TUTORIAL lacks punctuation in some DTM strings (e.g. guillemets);
missing glyphs fall back visibly to `?` and are counted. Detailed font arithmetic
is source-derived from sexy133; bounded fresh framework match is independently
indexed in b6a_hud_evidence.md. Report b6a_font_results.md. Root integration and
full B6a milestone verification remain pending; no asset copies/writes, original
execution, installations or Git mutations in this unit.

B6a integration unit: normal desktop hero view now appends read-only GameplayHud
frames using external game_menu.ini and nested tutorial/tutorial.ini. Seven-digit
score, lives, level, normal-mode stars, whole/fractional hearts and source-cropped
oxygen implemented; visual oxygen counter advances once per simulation update,
caps20, decays on surfacing and resets with R without modifying session state.
Tutorial panel uses all8 static per-key illustrations and original Russian DTM
text, explicit20px line step and30-tick opacity. Portable Russian keyboard
clarification/status instructions replace the runtime ASCII panel; old helper
and tests remain. Focused4/4 tests PASS; HUD18749 checks PASS. Source-based
wrapped-height and ascent-padding correction reviewed; final full regression and
six-schema/five-rate byte comparisons running. No graphical/original run claimed.

B6a focused baseline review: five fresh Ghidra records in
recon/b6a_hud_baseline_evidence_01.json confirm0x4d43a0 return arithmetic erased
by pseudocode: measured wrapped height=fontHeight-padding+(N-1)*20 for ordinary
N lines.0x4d4740 forwards return unchanged; first baseline uses ascent-padding,
centered via signed truncation without clamp (0x488750). Menu metrics give
23+(N-1)*20 and one-line baseline517. Report b6a_tutorial_baseline_review.md
appends fresh verification superseding source-only inference. Ghidra closed
without annotations/snapshot; no original execution or other restricted actions.

B6a closeout: final build without warnings, full47/47 CTest PASS111.03s
(all43 previous tests retained), final focused4/4 PASS2.30s after numeric
tutorial-baseline assertions. All8 font descriptions load;45 unit/1821 corpus
font checks pass. Final rebuilt hero's six1000-tick schemas retain baseline
bytes at allfive simulated render schedules (30 comparisons);233 immutable
exe/src/prompts hashes unchanged. Aggregate b6a_verification.json and
b6a_trace_final_comparison.json bind final source/executable hashes. Handoff:
recon/b6a_results.md. git diff --check PASS; existing user-managed path-b5 at
b9a8634 preserved. No original/GUI run, installs, asset writes/copies, host or
Git changes. B6a implemented/tested pending user graphical acceptance; B6 OPEN,
B6b and B7 unstarted. Top limits: missing font punctuation fallback, detailed
wrapping/rasterization, profile accumulated score/alternate HUD modes and prior
gameplay fidelity limits. STOP after this authorized B6a unit.

### 11.30 B6 next-phase planning — 2026-11-06

User invokes “approved $next-phase”. Reviewed current B6a handoff, Path B
tracker and B6 roadmap. B6 remains the next unfinished phase; proposed next
implementation slice is B6b: focused menu/flow evidence and asset audit,
testable screen/modal state, then desktop launch/pause/retry/completion UI.
Acceptance: simulation frozen while paused/modal, input consumed without
gameplay leakage, resume without catch-up, correct reset/retry routing,
800x600 transformed hit testing, Russian labels, preserved deterministic
gameplay traces and full regression PASS, followed by graphical acceptance.
Saves/settings/audio and Android remain later separately authorized units.
B6a graphical acceptance remains recorded as pending: this planning request
does not supply visual observations. Prior47/47 result is historical, not rerun.
Inspected path-b5 at b9a8634 read-only; extensive pending work preserved under
the current user-managed Git handoff. CMake/Ninja/C++/pkg-config are on PATH;
no dependency setup needed for planning. No implementation or binary session.
Stop after presenting the plan as required by next-phase/SKILL.md.

### 11.31 B6b authorization — 2026-11-06

User authorizes the B6b plan with “go” and requests commit commands at every
phase closeout (recorded in AGENTS.md). Scope: launch/pause/modal/retry/completion
flow, external-font Russian UI, keyboard/mouse navigation and transformed hit
testing. Saves/settings/audio/Android remain outside this unit. Existing
user-managed Git state preserved; no commits/branch mutations. REA skill applied
for focused read-only menu evidence; its parallel-work instruction delegates
that independent question while root owns portable implementation/verification.
Pre-change six-schema trace and immutable baseline: recon/b6b_baseline.json.

B6b flow implementation unit: separate portable PlayerFlow model and external
font/background FlowMenu added. Launch/new game, pause/resume, retry, game-over,
completion, cancel-first restart/menu/quit confirmation implemented. Screen
transitions clear clock remainder, discard transition-frame elapsed time and
suppress held gameplay input until release. Focus loss pauses explicitly;
returning focus does not resume automatically. Desktop keyboard/mouse integrates
through existing800x600/high-DPI viewport transform; CLI traces bypass menus.
Initial build PASS without warnings (b6b_build_initial.log). Independent tests
and fresh evidence review remain in progress. This is portable flow policy,
not a claim of original menu/progression equivalence.

B6b evidence/integration review:42 fresh REA/Ghidra records plus selected DTM
properties/assets retained in b6b_menu_evidence_01/02.json and assets.json;
index/report b6b_menu_evidence_index.md / b6b_menu_evidence.md. Root re-read the
fresh pause update/callback exports. Constructor0x4a1000 sets pause byte62f219;
update0x47b020 returns before gameplay while set; callback0x4a12c0 clears it.
Escape0x47bc50 invokes opener0x4789e0. Three old exact queries reproduced;
new/old IDs indexed. Six selected images exist; no asset copies/writes. Session
closed without annotations/snapshot. Original profile launch and terminal routing
are only partially established; reduced replay/menu remains portable policy.
Mouse pause uses original menu_botton ResourceStore image at686,0,114,57;
authored button706,9,98,35 is clipped to logical800. Old HUD R instructions are
suppressed while the new modal is visible. R direct-reset shortcut removed.
Focused3/3 PASS:143 flow unit checks,379 with real-session corpus,10804 menu
geometry checks. Pause traces agree with uninterrupted session, lethal retry
preserves the consumed life and reset restores a fresh session. Final full
regression and frozen/six-schema comparisons in progress.


B6b verification/closeout: final build without warnings; full50/50 CTest PASS
170.96s, retaining all47 prior tests. Focused3/3 PASS. Final rebuilt executable
retains allsix1000-tick CLI schemas at30/60/100/120/144 simulated render Hz
(30 comparisons),233 frozen exe/src/prompts hashes unchanged. Final executable
and eight implementation/test source hashes in b6b_verification.json; details
b6b_trace_final_comparison.json and b6b_results.md. git diff --check PASS.
No original/portable GUI run, installs, asset writes/copies, host changes,
Ghidra annotations/snapshot or Git mutations/pushes. Existing pending work
preserved on user-managed path-b5 at b9a8634. Tracker/RESUME/README updated.
B6b IMPLEMENTED/TESTED; B6 OPEN pending graphical review and later saves/settings/
audio units. B6a graphical acceptance remains pending in the handoff. Top limits:
portable reduced menu art/layout/replay, original profile/progression/modal
animation gaps, missing original font punctuation and earlier gameplay limits.
Commit commands are supplied in b6b_results.md and final response; they capture
cumulative pending B5/B6 work. STOP after this authorized B6b slice.

### 11.32 User graphical feedback and next-phase plan — 2026-11-06

User reports menus and other latest additions work. Record user-reported
B6a/B6b acceptance at that scope, without claiming each manual checklist item
was exercised. Three reported mismatches: coins/health/stars disappear without
collection animation; final door transformation looks correct but its animation
lacks detail; water texture is incorrect. Existing B5 acceptance remains
historical; these are explicit fidelity corrections, not runtime-equivalence
claims. Keep Russian now; add an English language option at project closeout
(final B8 acceptance requirement). Available English resources/translation scope
are unknown and must be audited then; do not translate current UI in this slice.

Next unfinished phase remains B6. Proposed B6c inserts three independently
testable units before remaining saves/settings/audio: (1) pickup collection
effects; (2) entrance transformation detail, preserving the accepted final door;
(3) water texture/rendering correction. Each unit first checks saved relevant
evidence and external resources, then obtains focused fresh read-only Ghidra
evidence for required binary behavior, implements only supported behavior and
records unresolved details. A shared effects helper is justified only if the
focused findings require it. No broad particle-system reconstruction planned.

Acceptance: evidence-linked effect assets/timing/layering; once-only pickup
rewards with effects that finish; accepted terminal door appearance retained;
correct water image/mask/frame/UV/layer behavior to the extent established;
pause/reset/retry and camera behavior checked; deterministic simulation and
effect timing across simulated render rates; focused tests per unit and full
regression at B6c completion; user graphical recheck of all three mismatches.
Unknown original appearance/timing stays labeled until evidence or user review
resolves it. No original execution, asset edits/copies or installs authorized.

Reviewed next-phase skill, AGENTS/current RESUME, tracker, B6b results and
relevant prior presentation-limit reports; no fresh binary verification claimed.
Git clean on user-managed path-b6 at fb2bde9 before planning documentation;
no Git mutations. Prior50/50 test result is historical, not rerun for this plan.
Only NOTES/RESUME updated. STOP after presenting plan, pending approval per
next-phase/SKILL.md. Saves/settings/audio, Android and English implementation
remain later work.

### 11.33 B6c authorization — 2026-11-06

User approves B6c plan with “go”: pickup collection effects, exit transformation
detail and water rendering, followed by regression and graphical review. Russian
remains current language; English is a final-project requirement. Git remains
user-managed on path-b6 at fb2bde9; existing planning documentation preserved.
Captured six-schema baseline and verified233 immutable hashes in
recon/b6c_baseline.json. REA skill applied: its independent-question instruction
delegates exit and water scopes while root owns pickups/integration. Ghidra
sessions are agent-local, immutable-source imports, without retained database
edits. No original execution, dependency installation or asset copies authorized.

B6c focused evidence unit: pickup callback0x47dc60/0x47db80 and flying-sprite
pool0x42bcb0/0x42be50/0x42c060 freshly read; selected historical callbacks
reproduce their IDs (exports b6c_pickup_evidence_01/02.json). Pickup presentation
is a screen-space homing sprite, separate from immediate rewards. Original HUD
destination binding remains under investigation/portable adaptation. Exit worker
fresh31-record export b6c_exit_evidence_07.json reproduces five old selectors;
0x470410 supports jittered shared mesh vertices and0x460b70 supports rocks,
dust, dark sparks and ray emitters. No arbitrary door-fragment drift warranted.
Water worker fresh evidence identifies skipped plane/mirror/border drawing;
exact mesh/UV/timer contracts are being implemented separately. These are static
observations, not original runtime comparisons. Implementation units now follow.

B6c water evidence follow-up: worker49-query fresh export establishes missing
plane5x5, mirror5x2 and border5x2 meshes, external WATERBACK/W1_B3_REFL/WATERLINE
bindings, camera-dependent surface-band geometry and wrapping. Vertex displacement
uses promoted float pi: amplitude8 with denominator2000ms for plane/border,
amplitude16 denominator1000ms for mirrors (full periods4000/2000ms). Separate
WaterScene keeps historical static-scene coverage intact. Independent visual RNG,
sin identification and all-surface clock remain explicitly provisional policies.

B6c pickup implementation unit: external captured sprites now fly in screen
space toward original score/life/star text anchors; assembly0x47dc60 plus
context game+a0 resolves targets (health shares life). Recovered acceleration,
slow turning ramp, frame progression,100-flight limit and original five-particle
additive arrival burst implemented outside LevelSession. Reset clears effects;
pause stops updates and retry preserves them. Focused pickup tests PASS, including
181 once-only rewards and five-rate exact visual-state traces. Root fresh54
records/13 reproduced old exact selectors, closed without annotations/snapshot;
report b6c_pickup_results.md. Trig/phase interpolation and original shared visual
RNG remain explicit limits. Initial test-only misleading-indentation warning
fixed; final build has no warnings.

B6c exit/water implementation units: root reviewed fresh mesh/detachment/particle
exports and integrated EntrancePresentation independently of gameplay RNG.
Irregular mesh, four per-cell effects and finishing effects after Open retain
accepted final crystals. WaterScene merges all7 authored water objects with
session actors at original layers. Focused6/6 PASS17.67s after final integration;
entrance worker also compared particle state at five rendering rates through two
completion/reset cycles. Root final full regression and30 old-schema comparisons
in progress. Unit reports b6c_exit_results.md / b6c_water_results.md preserve
remaining visual limits. No original/GUI run, installs, asset writes/copies or
Git mutations.

B6c closeout: final build without warnings; full54/54 CTest PASS162.07s,
retaining all50 previous tests. Focused6/6 PASS17.67s. Allsix1000-tick CLI
schemas match baseline byte-for-byte at30/60/100/120/144 simulated rendering
rates (30 comparisons);233 immutable exe/src/prompts hashes unchanged. New
pickup visual-state traces and exit particle state agree at five rates; water
meshes are pure functions of camera/session tick. Final source/executable hashes
and checks in b6c_verification.json, handoff b6c_results.md. git diff --check PASS.
Allthree immutable-source Ghidra sessions closed without annotations/snapshot;
no original/portable GUI run, dependency installs, asset writes/copies, host or
Git mutations/pushes. User-managed path-b6 at fb2bde9 preserved. B6c automated
implementation complete, user graphical recheck pending; B6 remains OPEN.
Top remaining questions: original visual RNG/activity phases, interpolation/
rasterization, omitted initial exit ground plumes/blink/lighting/shake/sound.
Russian unchanged; English remains final-project requirement. Saves/settings/
audio/Android unstarted. Commit commands provided in report/final. STOP here.

### 11.34 B6d1–B6d2 authorization — 2026-11-06

User authorizes the proposed portable-save contract and implementation with
“go”. B6c visual review remains pending; B6e settings/B6f audio/B7 Android
remain outside this unit. Git clean on user-managed path-b6 at18a147e; no Git
mutation. Implement versioned, bounded checkpoint continuation, not legacy
import or an exact active-session snapshot. Retain score/lives/health and
source-identified pickup/checkpoint/defeated-enemy/secret progress; reset
transient movement/effects and uncollected temporary drops. Resume location is
the last checkpoint, otherwise original spawn. Validate before session mutation.
Use explicit pause Save and main-menu Continue with visible error feedback;
atomic replacement preserves the last save on pre-replacement failure. All
writes confined to ignored workspace-local port/saves. No dependency setup
or binary session needed for this portable policy unit. Implementation pending.

B6d1 contract unit complete: recon/b6d1_save_contract.md defines checkpoint
continuation, persisted totals and source-ID ledgers, explicitly discarded
transients, bounded v1 encoding, content binding and workspace-only atomic
replacement. This is portable policy; no new binary-behavior claim or fresh
REA verification. B6d2 implementation now includes codec/storage, validated
LevelSession export/restore, secret ledger restoration and Russian Save/Continue
flow. First focused5/5 PASS15.33s, including fresh-instance corpus continuation,
malformed data and save failure preservation. Final review/regression pending.

B6d2 closeout: living map1-1 progress export/restore and Russian pause Save /
main Continue implemented. Save validates scalars, canonical IDs and map/WRF
fingerprint before mutation. Workspace-only ignored POSIX storage uses bounded
v1 codec and atomic replacement; stale temporary files fail safely, with old
slot retained. Reset/transient-loss policy remains explicit. Final production/
test builds without warnings; full56/56 PASS198.76s retains54 prior entries.
After test-only additions, focused5/5 PASS18.71s includes241 unit/272 corpus
save checks and independent executable-process reload; menu19565 geometry/
feedback checks PASS. All30 prior-schema/five-rate comparisons and233 frozen
hashes PASS. Reports: b6d_results.md / b6d_verification.json. git diff --check
PASS; saves ignored. No GUI/original execution, REA, installs, original asset
changes/copies, host/Git mutations or pushes. B6d1 DONE; B6d2 implemented/tested
pending graphical Save/quit/relaunch/Continue review. B6c visual recheck remains
pending; B6 OPEN. Top limits: checkpoint rather than active snapshot, discarded
uncollected temporary drops, only live map1-1 saves, no directory power-loss/
concurrent-writer guarantees; Android root unimplemented. Settings/audio remain
unstarted; English required at B8. Commit commands in report. STOP here.

### 11.35 B6d acceptance and B6e–B6f authorization — 2026-11-06

User reports “Saves work” and authorizes the settings/audio plan with
“continue”. B6d2 DONE by user-reported acceptance; B6c visual recheck remains
pending; B6 OPEN. Git clean on user-managed path-b6 at192be6a; no Git mutation.
Settings: separate versioned workspace-local storage, Russian main/pause screen,
fullscreen and independent music/effects levels, Apply/Cancel with audio preview.
Audio: focused evidence for supported map1-1 events, SDL2_mixer plus silent
test backend, pause/focus/reset integration, no gameplay/RNG changes. SDL2_mixer
is absent (Ubuntu candidate2.8.1+dfsg-5); user asked to install explicitly in
normal terminal per AGENTS restrictions. No dependency installation by Codex.
Android/English/additional levels remain later phases. Implementation in progress.

B6e1 storage unit: separate8-byte versioned settings.agc format, bounded
fullscreen/volume values, defaults for missing settings, invalid-file errors,
workspace-root/symlink checks and exclusive-temp/fsync/rename persistence.
settings_unit PASS including codec bounds/truncation, separate-process reopen,
stale-temp preservation, invalid write, symlink and rename failures. Initial
build PASS. Portable policy only; no original behavior claim. B6e2 in progress.

B6e2 integration unit: Russian settings from main/pause, draft fullscreen and
music/effects controls, keyboard left/right and half-row mouse adjustment,
Apply waiting for host persistence success, Cancel/Escape restoring committed
values and original menu. Fullscreen failure/write failure keeps settings open
and attempts display rollback. Six focused settings/menu/save tests PASS13.68s;
rebuild without warnings. No GUI run claimed. Audio preview hooks/backend next.

B6f evidence/catalog unit: root fresh66-record Ghidra export in
b6f_evidence_03.json, index and audio contract report saved. Two selected old
selectors reproduce identical IDs. Sound requests for hero/pickup/checkpoint/
turtle/exit recovered; exact music shared RNG/fades/feedback phase and spatial
mixing remain limits.135 external manifest clips resolve (139 loose sound
Oggs); audio_unit/audio_corpus PASS8.58s. Catalog variants use independent RNG;
SDL2_mixer backend source added but cannot yet compile/decode that branch until
user installs dependency. Session closed without annotations/snapshot. No GUI,
original execution, asset copies/writes, installs or Git mutation. Integration next.

B6f2 projection/integration unit: read-only tick snapshots dispatch recovered
hero/pickup/checkpoint/turtle/exit requests; authored pickup sound keys loaded
from bonus.ini, including unexpected lucky_star=BONUS_SLEEP. Feedback cadence
uses authored periods with independent tick clocks; tutorial speech once per
prompt after cooldown, centered mixing and theme1 gameplay music are explicit
portable limitations. Synthetic event ordering/edge/cadence/reset tests and
1000-tick five-render-rate audio traces PASS; audio2/2 PASS17.62s. Normal GUI
wiring previews volumes, pauses on focus/pause, clears channels on settings/
restart/load/retry and reports unavailable audio in settings. No audio device
verification yet: SDL2_mixer still absent. Full regression/frozen hash/30 trace
checks in progress; no original/GUI run.

B6e–B6f checkpoint: final no-mixer build without warnings; full59/59 CTest
PASS690.84s retaining all56 previous tests; final focused8/8 PASS45.75s.
All30 six-schema/five-rate gameplay comparisons and233 frozen hashes PASS.
Results and aggregate hashes: recon/b6ef_results.md / b6ef_verification.json;
repeatable comparison script tools/verify_b6ef.py. git diff --check PASS; settings
ignored. No original/GUI execution, audio-device/decode verification, installs,
asset writes/copies, host/Git mutations or push. B6e implemented/tested pending
visual/fullscreen acceptance; B6f PARTIAL because SDL2_mixer remains absent:
its backend source has not been compiled/decoded. Remaining authorized work
resumes after user-managed installation, then mixer build/dummy decode135 clips/
7 music tracks, unavailable-device checks and user playback acceptance. B6 OPEN;
B6c visual review and documented audio fidelity limits remain unresolved. B7/B8
unstarted. Current handoff and optional checkpoint commit commands saved; stop
at the dependency gate without marking the settings/audio phase complete.

### 11.36 B6 mixer verification continuation — 2026-11-06

User approves next-phase plan with “go”. SDL2_mixer2.8.1 now resolves via
pkg-config; no installation by Codex. User-managed path-b6 at192be6a retains
the prior uncommitted settings/audio work. No Git mutations. Next-phase plan
resumes remaining B6 verification; B7 remains outside this unit.

Mixer compilation unit: first enabled build failed because audio.cpp included
SDL_mixer.h without SDL.h initialization declarations. Added explicit SDL.h;
enabled mixer backend now compiles/links without warnings. Added device-level
checks for independent gains, active-voice mute, pause/resume, bounded channel
exhaustion, transient clearing, seven music starts, missing-file recovery and
device teardown/reopen. Dummy-driver/corpus verification in progress; no audible
or graphical acceptance claimed. Logs use new recon/b6f_mixer_* names.

Mixer device verification unit: initial audio4/4 PASS54.33s; strengthened
dummy-device/unavailable-device2/2 PASS18.80s.135 actual effect decodes and all7
music loads/starts pass; active channel/music gains, mute, pause/resume,32-voice
cap, clearing, missing-key/missing-music nonfatal failure, valid-track recovery,
reopen and complete device/subsystem cleanup pass. Dummy output proves backend
operation, not audible quality or complete streaming-file decode. Full61-test
regression and30 accepted gameplay comparisons/frozen hashes now running.
User asked for visible/audible review while independent checks continue.

B6 verification/closeout: full61/61 CTest PASS217.19s retaining all59 prior
tests; all30 accepted six-schema/five-rate gameplay comparisons and233 frozen
hashes PASS. No further implementation changes after the tested build. New
reports/logs/aggregate hashes: recon/b6f_mixer_results.md,
b6f_mixer_tests_full.log, b6f_mixer_trace_comparison.json and
b6f_mixer_verification.json. git diff --check PASS. User answers “pass” to the
audible/settings/fullscreen/persistence and B6c visual review, then explicitly
selects “Defer these gaps to B8” for distance attenuation, playlist/fades,
continuous water and remaining animation cues. B6c/B6e/B6f and B6 DONE at this
accepted scope; detailed fidelity limits remain documented, not solved.
No original execution or runtime-equivalence claim. No Codex GUI run, installs,
asset copies/changes, Ghidra session, Git mutations or push. User-managed commit
commands in continuation report. B7 Android is next but unstarted; English
option remains final B8 requirement. STOP at B6 completion and await go-ahead.

### 11.37 B7 next-phase planning — 2026-11-06

User invokes `$next-phase`; planning only. Reviewed current B6 completion
handoff, tracker, roadmap Android scope and desktop CMake entry. B6 is DONE
at accepted scope; B7 is next and remains NOT STARTED. Git read-only check:
clean user-managed path-b6 at9191ebd (completed settings/audio checkpoint).
CMake/Ninja/C++/Java/javac resolve on PATH; gradle/adb/sdkmanager/avdmanager
do not. JAVA_HOME points to Java21; Android SDK/NDK environment variables
are unset. These checks do not establish absence of SDKs elsewhere.

Proposed independently checked units: B7a device/API/ABI and exact dependency/
toolchain inventory and setup proposal; B7b Android SDLActivity/JNI/Gradle/CMake
wrapper with pinned dependencies and asset-free APK; B7c explicit local asset
staging and app-private saves/settings; B7d landscape multi-touch controls and
800x600 viewport transforms; B7e suspend/resume, focus/audio, graphics recovery,
Linux/Android deterministic traces and private device acceptance. B7a must
resolve device availability and build-host/SDK location before choosing pins.
Installation, outside-project staging/device operations and SDK license actions
need explicit authorization as applicable; no downloads or installs performed.
Keep all61 desktop regressions and accepted trace/frozen checks; test each
unit before proceeding and record device-only checks separately. English and
accepted B6 audio fidelity deferrals remain B8. No implementation, binary
session, Git mutation or original asset operation. STOP for plan approval.

### 11.38 B7a authorization and prerequisite inventory — 2026-11-06

User says “go” to begin B7a. Confirmed user-managed path-b6 at9191ebd; only
prior planning NOTES change pending. Standard-path read-only inventory finds
no SDK/Gradle/ADB; no device queried. Java21, CMake4.2.3/Ninja1.13.2 and all
four host libraries remain available. Report and reviewable SDK setup commands:
recon/b7a_setup_proposal.md. Proposed workspace-local SDK/cache, AGP8.9.2 /
Gradle8.11.1 / SDK35 / build-tools35.0.0 / NDK28.2.13676358 / CMake3.22.1;
arm64/minSdk26 provisional pending user's actual device. Official docs/release
pages checked for compatibility; this does not prove Android compilation.
Current host pkg-config executable build, compiled workspace save root and
keyboard/mouse loop identified as Android integration work. Preserve61 tests.
No tests rerun for documentation only. B7a remains open pending device/SDK
answer and setup approval required by AGENTS rule10. No downloads, installs,
external/device writes, game asset copies, Git mutation or Ghidra session.

### 11.39 B7a installation authorization — 2026-11-06

User supplies Xiaomi12Lite / Android14, no existing SDK, and explicitly approves
Codex installing proposed tooling/native dependencies. Target remains arm64-v8a,
minSdk26, compile/target35; actual device ABI/page-size query remains pending.
Workspace-local downloads begun; initial sandbox DNS failure required tool
network approval, which was granted. Bootstrap15859902 publisher SHA256 PASS;
CLI reports22.0 (sdkmanager deprecation notice). Gradle8.11.1 publisher hash
PASS, runs on existing Java21. All four native archives downloaded/unpacked;
SHA256 manifest recon/b7a_download_manifest.json distinguishes publisher-checked
tools from locally hashed native archives. Sources/cache remain ignored.
SDK installer waiting at android-sdk-license; license acceptance requested
asynchronously, honoring setup proposal's user license-review reservation.
Toolchain compile/link and AGP-load probes prepared under tools/; no game
implementation changed and no APK/device operation performed. Continue approved
installation after license answer; do not request installation approval again.

Installation unit verification: all6 archive hashes locked; native sources
unpacked without original asset operations. AGP8.9.2 load PASS under Gradle8.11.1 /
existing Java21 (63s); sandbox socket failure retained separately, approved
network execution succeeds. bash syntax and source-preparation rerun PASS;
git diff --check PASS. No Android package installed yet: installer37107 awaits
android-sdk-license acceptance requested asynchronously under the proposal's
user-review reservation. Exact agreement saved in recon/b7a_android_sdk_license.txt.
Cross-compile probe prepared but NOT RUN. Current continuation/report:
recon/b7a_install_progress.md. B7a remains OPEN; no original/runtime/device
verification or desktop implementation changes. User's dependency installation
approval persists; only license response is pending.

### 11.40 B7a SDK license acceptance and installation — 2026-11-06

User replies “accept” to the saved Android SDK agreement. Sent one interactive
`y` to installer37107; approved SDK package installation resumed. No blanket
license acceptance or new dependency request. Existing Gradle/native-source
downloads and cache reused. Target Xiaomi12Lite / Android14, proposed arm64-v8a;
actual device queries remain later device work. Installation/native probe
verification in progress; no B7a completion or Android runtime claim yet.

SDK installation continuation: platform-tools37.0.1, CMake3.22.1 and
NDK28.2.13676358 installed before a transient TLS handshake failure at
build-tools35.0.0. Retrying remaining approved packages with accepted license
reused; log recon/b7a_sdk_install_retry.log. Native probe configuration starts
using installed NDK/CMake while SDK platform/build-tools download proceeds.
ADB37 version initialization attempts host ~/.android despite ANDROID_USER_HOME;
sandbox blocks creation. ANDROID_SDK_HOME trial did not help and was removed.
Do not create outside-project directories or repurpose HOME; device/ADB setup
remains unresolved. No ADB server/device action performed.

SDK install retry PASS: all5 requested packages present; --list_installed PASS
in recon/b7a_sdk_installed.log. Platform35 revision2; build-tools35.0.0;
NDK28.2.13676358; CMake3.22.1; platform-tools37.0.1. First native configure
failed because SDL_mixer defaults also enable WavPack. Disabled that unused
codec in our probe (no upstream-source modification or added dependency).
Original configure failure retained; final configure/build verification next.

B7a completion: final configure PASS; all316 native build steps PASS with one
upstream SDL sensor deprecation warning (no source edits). SDL2/image/mixer/XML
and C++17 filesystem/GLES/EGL probe link using approved local sources. All6
shared libraries, including libc++_shared, are AArch64 with16384-byte LOAD
alignment/congruence; all5 SDK packages verified. Aggregate package/artifact
hashes: recon/b7a_toolchain_verification.json; raw ELF/logs and completion report
recon/b7a_results.md. Prior AGP8.9.2/Gradle8.11.1 load PASS retained. bash syntax,
archive-lock preparation rerun and git diff --check PASS. Desktop61 tests/code
untouched; no unnecessary rerun. B7a DONE at toolchain scope; B7 OPEN, B7b-e
unstarted. ADB host ~/.android initialization, device ABI/page-size/connection,
APK/ZIP alignment and runtime verification remain unresolved. No APK/original
execution, asset operation, outside-project installation, Ghidra or Git mutation.
User-managed checkpoint commands in completion report. STOP for B7b go-ahead.

### 11.41 B7a requested Git checkpoint — 2026-11-06

User explicitly requests “commit”, authorizing the local checkpoint. Initial
branch creation failed because sandbox .git is read-only; requested tool
permission was granted and path-b7 created from9191ebd. Stage only the B7a
reports/probes/helpers and NOTES/RESUME, review staged paths/diff, then commit.
Downloaded tools/native sources/builds remain ignored; frozen-src/assets excluded.
No push or B7b implementation authorized. This explicit checkpoint request
supersedes the earlier user-managed-only Git restriction for this commit.

### 11.42 Home CachyOS environment setup — 2026-11-09

User requests latest desktop retest and an easy host selector. Starting clean
path-b7 at582c7bd; Git remains user-managed/read-only. Added ENVIRONMENTS.md,
tools/dev.py and AGENTS host guidance; ignored .environment.local selects home.
Profiles retain CachyOS and WSL asset roots, separate ignored build trees and
process-only asset override. Helper installs nothing and never runs original.
Home data/ readable; c++/Python/pkg-config/SDL2-compat2.32.74/EGL1.5/GLES3.2
present. CMake/Ninja/SDL2_image/SDL2_mixer/TinyXML2 missing. Local build attempt
blocked at missing cmake; no desktop test or graphical success claimed. User
asked to install the five missing packages in own terminal per rule10, then
reply installed. Profile/status and git diff --check PASS. No phase advancement,
original execution, asset copy/change, outside writes, dependencies or Git
mutations. Old B7a toolchain result remains work-PC-specific; Android ignored
downloads/builds are absent in this clone. Resume desktop build/tests/GUI after
prerequisites, without starting B7b.

Home verification continuation: user reports prerequisites installed. Home
Debug configure/build PASS137 steps, GCC16.2.1/CMake4.4.5, audio enabled with
SDL2-compat2.32.74/image2.8.12/mixer2.8.2/TinyXML2 11.0.0. Full61/61 CTest
PASS45.09s against external home corpus, including dummy audio and hero-rate
determinism. Headless inspection PASS; graphical smoke fails SDL video: No
available video device inside session. Normal-terminal smoke/run requested;
visual/audible home acceptance remains pending. Logs recon/home_cachyos_*.log.
No code fix required, runtime-equivalence claim, phase advancement, original
execution, asset copy/change, outside writes, agent installation or Git mutation.
Explained selection persists once per clone; no per-session repetition needed.

### 11.43 B7 home continuation authorization — 2026-11-09

User invokes next-phase, selects home CachyOS and reports visual/audio desktop
checks both passed. User then requests implementation of the continuation plan.
B7b implementation authorized; home toolchain installation remains a separate
approval gate per the plan and rule10. Starting path-b7 at582c7bd with pending
host helper/docs/logs preserved; Git remains user-managed/read-only.
Rechecked Java/javac/Gradle/sdkmanager/ADB: absent on PATH; workspace Android
tools and standard checked SDK locations absent. Desktop dependencies present.
Concrete home setup proposal: recon/b7_home_setup_proposal.md. JDK installation
is proposed for user's terminal; pinned Android downloads/cache stay workspace
local. No downloads, installations, device operations or Git mutations yet.
Home desktop acceptance is user-reported, not original-runtime comparison.

Home dependency follow-up: user explicitly approves workspace-local toolchain
restoration and reports JDK installed; Java/javac21.0.12.1 verified. Six approved
archive hashes pass; new manifest recon/b7_home_download_manifest.json. Cached
SDK agreement matches previously accepted text exactly (b7_home_license_check.json);
single y sent, no new license acceptance inferred. SDK installation ongoing.
Initial sandbox DNS/manifest downloads failed; explicit network tool approval
allowed workspace downloads. No outside-project installation by agent.

B7b source unit: Gradle/SDLActivity shell and Android dependency/CMake split
prepared; shared native SDL_main target, app-private runtime save/settings root,
asset-free Java notice plus native event wait. This is provisional platform
behavior, not a binary-derived game claim. Desktop build PASS and61/61 CTest
PASS49.77s. All30 accepted gameplay comparisons and231 available frozen hashes
PASS; baseline check INCOMPLETE because AlexGordon.exe and frozen bass.dll are
absent in this clone, not modified. Report recon/b7b_trace_comparison.json.
APK/native Android compilation and device launch still pending. No assets
copied, original/Ghidra run, Git mutations or device operations.

Home restoration unit complete: all5 SDK packages installed (platform35rev2,
build-tools35.0.0, NDK28.2.13676358, CMake3.22.1, platform-tools37.0.1).
AGP8.9.2/Gradle8.11.1 load PASS50s on installed Java21.0.12.1. Native probe
configure/build PASS316 steps; all6 shared libraries AArch64 with16KiB ELF
alignment PASS. One unchanged upstream SDL sensor deprecation warning.
Home-specific evidence: b7_home_sdk_installed.log, b7_home_gradle.log,
b7_home_native_configure/build.log and b7_home_toolchain_verification.json.
No device/ADB setup; home APK compilation is the next authorized unit.

B7b build unit: initial APK compile exposed unavailable floating from_chars in
pinned NDK libc++; replaced the two turtle readers with strict classic-locale
finite_decimal parser, including malformed/NUL/locale/range tests. Focused5/5
PASS5.46s; final Debug build and full61/61 PASS56.85s. All30 baseline traces
and231 present frozen hashes PASS;2 missing baseline files remain unverified.
Final online APK build PASS33s and offline build PASS17s. Exactly6 arm64 native
libraries, exported SDL_main, dependency closure, no game assets/permissions,
16KiB ELF/ZIP alignment and debug signature PASS. SHA256/report in
recon/b7b_apk_verification.json; results/limits/commit commands b7b_results.md.
One upstream SDL sensor warning and Java deprecated-API notes; no port compiler
error remains. Home ~/.android remains absent; no ADB server or device work.
B7b remains OPEN until actual Xiaomi ABI/page-size, launch/notice/Back/relaunch
acceptance. B7c-e unstarted. No original assets copied, frozen-src/Git mutation,
original execution, Ghidra session or runtime equivalence claim.

APK packaging rejection checks4/4 PASS (asset tree, missing library,
compressed native library, extra ABI), b7b_apk_negative_checks.json. Asked user
to choose agent-authorized ADB host initialization/install, user-run documented
commands or deferred device acceptance. No answer/authorization inferred while
waiting. All independent implementation/build/artifact checks are complete.

### 11.44 B7b user-run device acceptance preparation — 2026-11-09

User invokes next-phase, chooses “I run commands” for device checks, then
requests implementation. Prepared recon/b7b_device_acceptance.md with three
units: explicit-serial device properties, install/first-launch notice and logs,
Back/second-launch notice and logs. Commands save evidence under recon/;
actual device properties and visual observations remain unknown. README and
RESUME point to the checklist; B7b stays OPEN and B7c-e stay unstarted.
Fresh existing-APK verifier PASS: asset-free,6 arm64 libraries,SDL_main,
dependency closure,16KiB ELF/ZIP alignment,API26/35 and no runtime permissions;
new recon/b7b_acceptance_apk_verification.json preserves earlier evidence.
Fresh apksigner verify exit0. Documentation-only unit; no desktop tests rerun.
No ADB invocation, host Android initialization, phone operation, asset staging,
app/frozen-source change, original execution, Ghidra session or Git mutation.
Await user-run logs and notice/Back/relaunch results. Full desktop regression
and acceptance closeout remain pending; stop after B7b completion.

### 11.45 B7b user-reported device acceptance and completion — 2026-11-09

User chose manual transfer/install of app-debug.apk. After instructions to
check the missing-assets notice, Back exit and second launch, user reports
“checked, it works”. User approves the closeout plan with “Implement the plan”.
Record those checks as user-reported acceptance only; no device output/logs
provided, actual model/ABI/Android version/page size remain unverified. Prior
APK16KiB alignment checks do not establish16KiB device execution. No fresh APK
or signature inspection claimed in this unit; saved checks remain historical.

Fresh home Debug configure/build PASS, Ninja no work; full61/61 CTest
PASS42.54s. Persistent logs recon/b7b_closeout_build.log and
b7b_closeout_tests.log. No app-code change or APK rebuild required. Updated
tracker, restart handoff and Android acceptance documentation; completion and
user-managed checkpoint commands in recon/b7b_completion.md.

B7b DONE at user-accepted asset-free shell scope; B7 OPEN; B7c-e unstarted.
Staged assets/persistence, touch, lifecycle/audio/GLES recovery and cross-platform
gameplay verification remain later work. No original runtime equivalence claim.
No ADB/phone operation by agent, outside-project setup/dependency installation,
original/Ghidra run, frozen-source/asset modification or Git mutation/push.
Existing pending path-b7 changes preserved at582c7bd. STOP at B7b completion.

### 11.46 B7c manual ZIP import authorization — 2026-11-09

User selects manual ZIP import and requests implementation of the B7c plan.
Home selection retained; path-b7 at582c7bd, existing pending B7/home work
preserved. Git remains user-managed; no checkpoint, branch mutation or push.
B7c IN PROGRESS; B7d/e and B8 remain outside this authorization.

B7c1 archive unit: added user-run data-only ZIP helper with SHA-256/size
manifest, source-change detection, exclusive output and repository/original-root
output exclusion. Read-only corpus check PASS:2364 files/100234932 bytes;
no original files copied or modified. Initial synthetic helper/import tests
11/11 PASS, including helper-to-Java round trip, malformed/truncated input,
hash/size/path/duplicate rejection, cancellation, injected low-space, concurrent
reader exclusion, backup recovery, stale staging symlink and save preservation.
Fixtures only under ignored port/build-b7c-tests. No device run or new binary
facts. Next unit: Android launcher integration, APK build and verification.

B7c2 Android integration unit: launcher uses a system document picker and a
background importer; shows progress, cancellation/retry and explicit Start.
GameActivity is private/singleTask in :game; app-private file lock excludes
asset replacement while native code reads. Assets remain files/game; existing
canonical files/saves settings/checkpoint contracts unchanged. Import verifies
complete ZIP directory, local CRCs, manifest sizes/hashes and startup files,
then promotes with an old-install backup/recovery path. Failed/cancelled
imports preserve the old installation and saves; incomplete staging never
launches. Initial offline Android build PASS10s after approved Gradle socket
retry (first sandbox attempt denied local socket). No dependency install or
device operation. Final artifact checks and regression milestone next.

B7c3/4 automated verification and acceptance handoff: final synthetic15/15 PASS
3.231s; read/hash-only corpus2364 files/100234932 bytes PASS. Home Debug
configure/build PASS (no work), full61/61 CTest PASS46.31s. Final offline APK
build PASS11s. Asset-free six-library arm64 APK/SDL_main/dependency closure,
ELF/ZIP16KiB alignment/API26/35/no-permission/ImportActivity launcher inspection
PASS; apksigner v2 PASS. Evidence recon/b7c_*; results and user-managed commit
commands recon/b7c_results.md. Manual transfer/import and settings/checkpoint
relaunch checklist recon/b7c_device_acceptance.md. No actual asset archive
created/copied by agent, device operation, original/Ghidra run, new dependency,
frozen-source/asset modification or Git mutation/push. B7c remains OPEN until
user phone results; B7d/e unstarted. Device runtime properties remain unknown.

### 11.47 B7c user acceptance and documentation closeout — 2026-11-10

User reports "All checks passed" and requests text progress updates plus
terminal commit commands covering all pending changes; no other development.
Record manual ZIP import, error/cancellation retry, menu/level launch, relaunch
without reimport and save/settings persistence as user-reported acceptance of
the B7c checklist, not agent-observed device execution. No diagnostic logs or
measured device properties supplied; no16KiB device-runtime claim.

B7c DONE at accepted import/persistence scope; B7 remains OPEN. B7d touch and
B7e lifecycle/audio/GLES recovery/cross-platform checks remain unstarted and
require separate go-ahead. B8 deferrals remain unchanged. Updated progress,
restart handoff, Android README and checklist; completion recon/b7c_completion.md
preserves the earlier implementation report. Prior15/15 synthetic,61/61 desktop
and APK/signature results are historical, not rerun in this documentation unit.
No code change, build/test/APK run, device/ADB operation, original/Ghidra use,
asset modification, dependency installation or Git mutation/push. Existing
pending path-b7 changes preserved; commit commands supplied directly in response
as requested, not added to Markdown. STOP at B7c completion.

### 11.48 B7d touch controls — 2026-11-10

User authorizes the B7d plan: D-pad/action buttons and user-run manual APK
acceptance. Git read-only: clean path-b7 at753f462; Git remains user-managed.
Home selection/tool inventory retained. No B7e/B8 authorization.

B7d1 portable controller and primitive overlay implemented as portable UI policy,
not original-game behavior. Device/finger identities, sliding, newest horizontal
press arbitration, multi-touch action aggregation and reset-until-release covered.
Desktop build PASS (recon/b7d1_build.log); focused touch_input_unit PASS.
Coordinate tests include logical/wide/high-DPI/portrait viewports and margins;
synthetic input projections agree at five render schedules. This checks input
mapping, not original runtime equivalence or phone ergonomics.

B7d2 integrated direct SDL finger events, mouse synthesis suppression, existing
menu click dispatch/Back navigation and Android-only overlay. Keyboard actions
merge through the same controller; screen/focus/size transitions clear actions
while retaining blocked fingers. Desktop integration build PASS without warnings
(recon/b7d2_build.log). Phone input/presentation remain unverified.

Final review corrected Android Back routing: trap SDL Back events and route
system/gesture Back through native key down/up instead of Activity finish.
Pinned SDL source inspection confirms ACTION_CANCEL emits pointer-up events;
full platform lifecycle recovery remains B7e. No original binary facts added.

B7d3 final verification: Debug build PASS without warnings; final full62/62
CTest PASS37.42s; focused3/3 PASS;5062 touch checks PASS (including identical
hero physics at five simulated render schedules); importer15/15 PASS3.362s.
All30 accepted traces and231 present immutable hashes agree; baseline remains
INCOMPLETE only for absent original exe/frozen bass.dll, unchanged from home.
Final offline APK build PASS11s; checker/apksigner PASS, six arm64 libraries,
asset-free, SDL_main/closure/API26/35/no permissions and16KiB ELF/ZIP alignment.
VersionCode3/0.1-b7d artifact at the existing app-debug.apk output path.
First sandbox Gradle local-socket failure preserved; explicitly approved offline
retries succeeded. No new downloads/installations. Results/logs recon/b7d_*.
Manual checklist recon/b7d_device_acceptance.md and RESUME/README updated.
B7d remains OPEN for user-run touch/Back/ergonomics/persistence acceptance;
B7e/B8 unstarted. Device model/API/page size and real event delivery remain
unverified; no runtime equivalence/device16KiB claim. No agent phone/ADB,
original/Ghidra run, asset/frozen-source change or Git mutation/push. Stop for
manual acceptance; provide user-managed commit commands directly in response.

### 11.49 B7d acceptance and B7e authorization — 2026-11-16

User selects environment work and confirms phone testing of the on-screen
D-pad/action controls, including movement/jump with separate fingers: "Yes,
tested and worked". B7d DONE at user-reported core touch acceptance scope;
unreported ergonomics/Back/orientation checklist details remain unverified.
Historical automated results and B7b/c acceptance retain their separate scope.
User authorizes the B7e implementation plan, stay-paused interruption policy,
and deferred phone acceptance (phone unavailable). B7e IN PROGRESS; B7 OPEN.
Work profile persisted; read-only asset directory and desktop prerequisites
present. Clean path-b7 at bd504fc; Git remains user-managed (.git read-only).
No Git mutation, original execution, dependency install or device operation.

B7e1 lifecycle/audio unit: added portable independent background/window/audio
interruption reasons and sticky loss detection; SDL integration pauses flow,
blocks old contacts, clears effects and discards wall time. Android AudioManager
requests game focus, pauses on all loss/duck callbacks and abandons on pause;
JNI publishes atomic current/pending-loss state to the SDL thread. Returning
requires explicit Resume. These are portable host policies, not binary facts.
Build/regression verification pending; no device behavior claimed.

B7e2 graphics unit: QuadRenderer can abandon lost GL names without issuing GL
calls and reinitialize in SDL's replacement context; CPU-backed scene images
are uploaded lazily on subsequent frames. SDL_RENDER_DEVICE_RESET also pauses
gameplay and refreshes owned context reference for shutdown. Added surfaceless
EGL regression with three real context destructions/recreations and framebuffer
comparison; lifecycle tests cover overlapping losses and rendering schedules.
VersionCode4/0.1-b7e. Verification pending; phone unavailable.

B7e3 verification/handoff: work Debug145 steps and final incremental builds
PASS without warnings; full64/64 CTest PASS232.99s. Final startup-music adjustment
waits for focus before starting playback; final focused6/6 PASS5.83s. Lifecycle
677 checks; three destroyed/recreated Linux EGL contexts retain identical RGBA
frames (Mesa26.0.8 llvmpipe/GLES3.2). Importer15/15 PASS3.019s. Final30/30 accepted
Linux traces and233/233 immutable hashes agree, no missing files on work clone.
Existing5 SDK package/6 native library pins PASS. Offline APK PASS41s/final10s;
checker/apksigner PASS including JNI export, six arm64 libs, asset-free packaging,
closure/API26/35/launcher/no permissions and16KiB ELF/ZIP alignment. No Android
runtime/page-size/trace claim. VersionCode4/0.1-b7e artifact at normal APK path.

Initial sandbox Gradle daemon-socket failure retained; explicitly approved offline
expanded-permission retries used the local socket. Work cache lacked application
plugin marker/Maven aapt2; resolved existing pinned AGP module directly and used
installed SDK35.0.0 aapt2 (experimental AGP override). No downloads/installations.
Retained SDK metadata and dependency deprecation warnings. All logs/reports under
recon/b7e_*; updated RESUME/Android README and deferred phone checklist. B7e/B7
remain OPEN; phone unavailable, Android traces and device lifecycle/focus/graphics
acceptance pending. B7d core accepted separately, not every checklist detail.
No original/Ghidra run, visible GUI/device/ADB operation, asset copy/change,
frozen-source change or Git mutation/push. Stop at automated handoff; B8 unstarted.

### 11.50 B7e and B7 completion — 2026-12-07

User reports running the `recon/b7e_device_acceptance.md` checks on device:
steps 1–4, 6, and 7 were checked and passed (with the note that not all checks
could be performed reliably), while step 5 (real audio-focus interruption) was
not tested. User also observed that saving at volume 50, changing volume to 80,
and loading the save keeps volume at 80, which is confirmed as intended
behavior (`settings.agc` is stored independently of checkpoint saves in
`continue.ags`).

User approved closing B7e and B7 at this partial phone-acceptance scope
(recording step 5 audio-focus and Android traces as unverified/deferred). See
`recon/b7e_completion.md`.

Preserved historical automated evidence (not rerun in this documentation-only
closeout; see §11.49 and `recon/b7e_results.md`): work Debug build without
warnings, full 64/64 CTest, 677 lifecycle checks, surfaceless EGL 3-context
regression, 15/15 importer tests, 30/30 Linux traces, 233/233 immutable hashes,
and offline `versionCode 4 / 0.1-b7e` APK checker/`apksigner` checks.

Remaining unverified/deferred items: step 5 (Android audio-focus interruption,
ducking, overlapping background/focus, denial/reacquisition), actual Android
GLES context-loss occurrence, Android-side deterministic traces, device model/
Android version/ABI/16 KiB runtime page-size/logcat evidence, and earlier
unreported B7d checklist details.

Documentation-only closeout on clean `path-b7` at `0d78cfa`: no code, `src/`,
`port/`, asset, build, test, APK, ADB, original-executable, Ghidra, or Git
mutations. **B8** remains `NOT STARTED` pending separate approval.

### 11.51 B8a corpus inventory and implementation queue — 2026-12-08

User confirmed `work` environment and approved the B8 subphase plan (`B8a`–`B8g`).
Implemented read-only `tools/inventory_b8a.py` and generated
`recon/b8a_corpus_inventory.json` and `recon/b8a_corpus_inventory.md` from saved
repository evidence (`recon/map_parse.jsonl`, `recon/dtm_parse.json`,
`tools/data_inventory.json`, `recon/phase3_formats.md` `0x40d460`) plus direct
inspection of `port/src/`.

Key findings:
- **51 maps (`map.map` + `map1-1`..`map5-10`):** 38 distinct `n2_types` observed
  (11 `implemented`, 6 `partial`, 21 `unimplemented` in `port/`). `level_session.cpp`
  currently restricts `save_supported_` to `map1-1.map` and rejects `map.header[1]`
  (collection-goal completion) and `map.header[5]` (special pickup-spawn mode).
- **29 DTM `blockA` modules:** 3 `implemented`, 6 `partial`, 20 `unimplemented`.
- **Localization:** Shipped `v1.0.3 RUS` `Resources.dtm` `blockC` stores 290 CP1251
  Russian strings with no shipped English string table; `port/` UI strings are also
  hardcoded UTF-8 Russian. Existing 8 font atlases map UTF-8 to CP1251 slots, so
  B8f needs a portable English string table + `settings.agc` language option.
- **Audio & effects:** 7 music tracks (`menu`, `bonus`, `theme1`..`theme5`), 139 SFX
  `.ogg` + 1 `.ini` in `data/sound/`.

Sandbox note: `/mnt/c/...` and `rea`/Ghidra CLI are outside the current sandbox
mount, so live per-type instance counts and fresh disassembly remain deferred;
`tools/inventory_b8a.py --asset-root <path>` is ready for user-terminal execution.
No `src/` or `port/` code changes were made. **B8b** is next pending approval.

### 11.52 B8b multi-level loading, map modes, progression & save v2 — 2026-12-08

Implemented **B8b** on `work` profile (`path-b8`) using binary evidence in
`recon/b8b_progression_evidence.md` (`0x40a580`, `0x40ab30`, `0x40bee0`, `0x4103d0`,
`0x410590`, `0x410980`) and `ev_181de919faf55e9743937f792152ae3b60246c27ebb30108edaab825d962e081`
(`0x4101c0`/`0x5f0380..0x5f042c`):

- **19 pickup kinds (`0..18`):** Expanded `pickups.cpp`, `pickup_effects.cpp`,
  `gameplay_audio.cpp`, and `hero_main.cpp` to all 19 verified `bonus.ini`
  kinds; updated `tests/pickups.cpp` (`780` checks PASS).
- **Multi-level `LevelSession` & map modes:** Added `skip_other_variants` in
  `turtles.cpp` for non-turtle `cWarrior` variants (`tag 145 != 7` or `tag 55 != 0`);
  enabled `save_supported_` on all maps; implemented `map.header[1]` collection-goal
  completion + `header[2]` bonus countdown and `map.header[5]` wave-spawn mode
  ordered by `(tag 157, original_index)` with `header[4] * 10` tick lifetime;
  allowed `cFolder`-parented actors and nested/unfoldered `map3-7.map` entrances;
  decoded `type 211` (`cMapPoint`) in `scene.cpp`.
- **Overworld catalog & progression:** Added `port/include/alexgordon/level_catalog.hpp`
  and `port/src/level_catalog.cpp` decoding all 50 `cMapPoint` nodes from
  `data/maps/map.map` (`9/10/11/10/10` per world, `theme1..5.ogg` / `bonus.ogg`).
- **Versioned portable saves (v1 + v2):** Extended `PortableSave` with
  `map_path`, `total_stars`, and `completed_levels`, emitting v1 for default
  `map1-1` saves and v2 otherwise (`539` checks PASS).
- **Multi-level flow & tests:** Added `FlowAction::NextLevel` / `ActiveLevel`
  reload in `player_flow.cpp` and `hero_main.cpp`, plus `port/tests/level_catalog.cpp`
  (`31` checks PASS, loading and stepping all 50 levels `map1-1`..`map5-10`,
  `map1-7`, `map2-10` 5-rate determinism, and `map1-2` v2 save/restore).
- **Verification:** `python3 tools/dev.py build` PASS with 0 warnings
  (`recon/b8b_build.log`); `python3 tools/dev.py test` `66/66` CTest PASS in
  `278.68s` (`recon/b8b_tests.log`), including `hero_trace_rates`.
- **Deferred:** `cDynamicCoin` (`1118`) physics/rendering (`B8c2`), `mnMapMenu`
  interactive overworld and `cGame` bonus tally (`B8f`), and remaining `B8c`–`B8g`
  work. **B8c** is next pending user go-ahead.

### 11.53 B8c1 interactive platforms, jumpads, boxes & stairs — 2026-12-09

Implemented **B8c1** on `work` profile (`path-b8`) using binary evidence in
`recon/b8c1_evidence.md` (`recon/b8c1_evidence_01.json`..`41.json`) and
`recon/b8c1_map_tags.json`:

- **Scene & `platforms` module:** Registered `208` (`cDestroySurface`), `209`
  (`cJumpadBack`), `1101` (`cElevator`), `1102` (`cJumpad`), `1109` (`cStair`),
  `1116` (`cBox`), and `1117` (`cFallSurface`) in `port/src/scene.cpp`. Added
  `port/include/alexgordon/platforms.hpp` and `port/src/platforms.cpp` (`platforms_core`
  in `port/CMakeLists.txt`), including `JumpadDefinitions` (15 variants with
  `explode.ini` fallback for the 3 omitted `*_explode.ini` files), `cElevator`
  4-phase state machine/sag/fade/grow, `cFallSurface` shake/fall/5000ms respawn,
  `cDestroySurface` 3-hit folder crack (`crack.tga`), `cBox` break/drop spawn,
  and `cStair` folder chains.
- **Hero, `LevelSession` & audio integration:** Added `HeroSimulation::launch`,
  `apply_platform_carry`, and `set_climbing` (`stair`/`v_rope` clips from
  `cat.ini`) in `hero.hpp/.cpp` and `hero_level.hpp`; wired per-tick updates,
  contacts/landings, death-restart resets, quads, and `platform_sounds`
  forwarding in `level_session.hpp/.cpp` and `gameplay_audio.hpp/.cpp`.
- **Verification:** Added `port/tests/platforms.cpp` (`platforms_unit` and
  `platforms_corpus`, `85` checks PASS, exact counts `208:103`, `209:21`,
  `1101:194`, `1102:328`, `1109:6999`, `1116:722`, `1117:183`, 5-rate determinism
  on `map1-2`/`1-3`/`1-4`/`1-5`/`4-7`/`5-4`). `python3 tools/dev.py build` PASS
  with 0 warnings (`recon/b8c1_build.log`); `python3 tools/dev.py test` `68/68`
  CTest PASS in `712.67s` (`recon/b8c1_tests.log`).
- **Deferred:** `B8c2` (non-turtle `cWarrior` variants, `cFishWarrior`,
  `cBombBird`, `cDynamicCoin`, `cBullet`), `B8c3` (hazards/traps), and `B8d`–`B8g`.
  **B8c2** is next pending user go-ahead.

### 11.54 B8c2.1 enemy/projectile corpus & binary evidence (paused before B8c2.2) — 2026-12-09

Completed read-only **B8c2.1** investigation on `work` profile (`path-b8`):
- **Corpus & `.ini` inventory:** Saved `recon/b8c2_map_tags.json` (`1107`: 345
  across 30 maps with `tag 145` in `0..8` and no `tag 55`; `1119`: 141 across
  10 maps with `tag 139` in `0..4`; `1122`: 34 across 7 maps with `tag 139` in
  `0..2`) and `recon/b8c2_object_inis.txt`.
- **Ghidra `12.2` / `rea@7.0.0` evidence (`recon/b8c2_evidence_01.json`..`22.json`):**
  Decompiled `cWarrior` (`0x44a530`, `0x44f080`, `0x44a7a0`, `0x44f750`,
  `0x44e970`, `0x44efb0`, `0x44aec0`), `cFishWarrior` (`0x444350`, `0x443040`,
  `0x443150`, `0x4438d0`, `0x4442d0`, `0x447b00`), `cBombBird` (`0x43b950`,
  `0x43ba70`, `0x43bd50`, `0x43da30`, `0x43bab0`, `0x43dbc0`, `0x43e110`), and
  `cBullet` (`0x43e550`, `0x4401e0`), plus `cBox::Contact` (`0x456420` in
  `recon/b8c1_evidence_27.json`).
- **Tooling note:** `rea@7.0.0` requires `JAVA_HOME=/usr/lib/jvm/java-25-openjdk-amd64`
  and `GHIDRA_INSTALL_DIR=/home/user/tools/ghidra_12.2_PUBLIC` (installed by
  user; keep system default Java 21 for Android Gradle).
- **State:** No `src/`, `port/`, or asset files were modified; `68/68` B8c1 CTest
  baseline is untouched. Next session writes `recon/b8c2_evidence.md` and
  implements **B8c2.2–B8c2.5**.

### 11.55 B8c2 completion: World 1–5 enemies, projectiles & dynamic coins — 2026-12-09

Implemented **B8c2 (B8c2.2–B8c2.5)** on `work` profile (`path-b8`) from saved
evidence (`recon/b8c2_evidence.md`, `recon/b8c2_evidence_01.json`..`22.json`,
`recon/b8c1_evidence_27.json`):

- **Scene & `enemies_core`:** Registered `1119` (`cFishWarrior`) and `1122`
  (`cBombBird`) in `port/src/scene.cpp`. Added `port/include/alexgordon/enemies.hpp`
  and `port/src/enemies.cpp` (`enemies_core` in `port/CMakeLists.txt`), including
  `EnemyDefinitions` (8 non-turtle `cWarrior` variants `0..6, 8`, 5 `cFishWarrior`
  variants `0..4`, 4 `cBombBird` variants `0..3`, plus `arrow.tga`, `stone1.tga`,
  `bomb.tga`), `BulletState` (`Arrow`, `Stone`, `Bomb`), `spawn_enemy_drops`
  (reusing `DropState` / `turtle_drop_kind`), and full decode/update/contact logic.
  Variant `7` turtles remain untouched in `turtles.cpp`.
- **`LevelSession`, `GameplayAudio` & `PortableSave`:** Integrated enemy/bullet
  ticks, hero contacts, drop spawns, death-retry resets, scaled quads, `enemy_sounds`
  forwarding (`gameplay_audio.hpp/.cpp`), and `PortableSave` defeated-enemy
  persistence/validation/restoration (`level_session.hpp/.cpp`).
- **Verification:** Added `port/tests/enemies.cpp` (`enemies_unit`: `9` checks
  PASS; `enemies_corpus`: `42` checks PASS, exact corpus counts `78` turtles +
  `267` non-turtle `cWarrior` = `345`, `141` `cFishWarrior`, `34` `cBombBird`,
  multi-world determinism on `map1-2`/`1-3`/`1-6`/`3-8`/`4-1`/`5-4`, `PortableSave`
  v2 round-trip, `GameplayAudio`). `python3 tools/dev.py build` PASS with `0`
  warnings (`recon/b8c2_build.log`); `python3 tools/dev.py test` `70/70` CTest
  PASS in `958.21s` (`recon/b8c2_tests.log`), including `hero_trace_rates`.
- **Deferred:** Exact melee/lunge sub-function curves, ambient `[snd_step]`
  footsteps, and bomb explosion particles (`B8e`). **B8c3** (hazards/traps) is
  next pending user go-ahead.

### 11.56 B8c3 completion: World 1–5 hazards, traps & lose triggers — 2026-12-09

Implemented **B8c3** on `work` profile (`path-b8`) from saved corpus scans
(`recon/b8c3_map_tags.json`, `recon/b8c3_object_inis.txt`,
`recon/b8c3_vtables.txt`) and `rea@7.0.0` / Ghidra `12.2` evidence
(`recon/b8c3_evidence.md`, `recon/b8c3_evidence_01.json`..`44.json`):

- **Scene & `hazards_core`:** Registered `206` (`cSpike`), `1110` (`cPressUnit`),
  `1111` (`cRollingStone`), `1112` (`cRollingBarell`), `1113` (`cTrap`), `1124`
  (`cMine`), and `1126` (`cLoseTrigger`) in `port/src/scene.cpp`. Confirmed
  `1115` (`cCannon`) and `1123` (`cLaunchStone`) have `0` map instances and no
  runtime spawners (`0x5f00ec`, `0x5ff714`). Added
  `port/include/alexgordon/hazards.hpp` and `port/src/hazards.cpp` (`hazards_core`
  in `port/CMakeLists.txt`).
- **`LevelSession` & `GameplayAudio`:** Integrated hazard decode, per-tick
  updates, hero contacts (damage/knockback, `cPressUnit` landing carry/crush,
  `cRollingBarell` kick, `cMine` blast, `cLoseTrigger` life-loss / bonus-end),
  death-retry resets, rotated/unrotated quads, and `hazard_sounds` forwarding.
- **Verification:** Added `port/tests/hazards.cpp` (`hazards_unit` +
  `hazards_corpus`, `61` checks PASS: exact 51-map counts `206:505`, `1110:50`,
  `1111:10`, `1112:13`, `1113:276`, `1124:10`, `1126:48`; 5-rate determinism on
  `map1-5`/`1-6`/`2-1`/`2-3`/`2-5`/`2-6`/`2-8`; `GameplayAudio`; `PortableSave`).
  `python3 tools/dev.py build` PASS with `0` warnings (`recon/b8c3_build.log`);
  `python3 tools/dev.py test` `72/72` CTest PASS in `997.15s`
  (`recon/b8c3_tests.log`), including `hero_trace_rates`.
- **Deferred:** Particle/glow emitters (`cSpike` variants `1`/`2`, `cTrap`
  trails, `cMine` explosion particles, barrel/stone debris) deferred to
  `B8d`/`B8e`. **B8d** (water/particles/special rendering effects) is next
  pending user go-ahead.

### 11.57 B8d completion: water, particles & special rendering effects — 2026-12-09

Implemented **B8d** on `work` profile (`path-b8`) from 51-map scan
(`recon/b8d_map_tags.json`), `data/fx/` inventory (`recon/b8d_effect_inis.txt`),
vtable dump (`recon/b8d_vtables.txt`), and `rea@7.0.0` / Ghidra `12.2`
`decompile-all` outputs (`recon/b8d_decompile_img/`, `recon/b8d_decompile_part/`,
`recon/b8d_decompile_obj/`, synthesized in `recon/b8d_evidence.md`):

- **Scene & `effects_core`:** Registered `205` (`cWaterfall`), `210`
  (`cBlinkLight`), `214` (`cEffectSource`), and `1120` (`cBubbleSource`) in
  `port/src/scene.cpp` (`204` and `1127` already whitelisted). Confirmed the 4
  `Image` fork virtuals (`0x4d2130`–`0x4d2270`) are D3D quad/mesh draws requiring
  no FBO extension to `QuadRenderer`, and `cBubble` (`0x456a60`) has `0` map
  instances and no spawner in `cBubbleSource`. Added
  `port/include/alexgordon/effects.hpp` and `port/src/effects.cpp` (`effects_core`
  in `port/CMakeLists.txt`) implementing `SkewTileActor` (`204`),
  `WaterfallActor` (`205`), `BlinkLightActor` (`210`), `WaterCausticActor`
  (`1127`), `BubbleSourceActor` (`1120`), `EffectSourceActor` (`214`), and
  bounded visual-RNG `ParticlePool` (`kMaxParticles = 512`, `kMaxEmitters = 128`).
- **`LevelSession` & `hero_main.cpp`:** Integrated `EffectsScene` decode,
  per-tick updates, death-retry/session resets, and B8c2/B8c3 deferred bursts
  (`BombExplosion`, `MineBlast`, `TrapTrail`, `WoodDebris`, `StoneDebris`) into
  `LevelSession`, and appended `session.effects().quads(camera)` in
  `port/src/hero_main.cpp` alongside `water.quads(...)` (preserving
  `session_corpus` sole-hero quad contract).
- **Verification:** Added `port/tests/effects.cpp` (`effects_unit` `4` checks +
  `effects_corpus` `719` checks: exact 51-map counts `201:12`, `202:31`, `203:19`,
  `204:3846`, `205:44`, `210:505`, `214:1`, `1120:44`, `1127:20`, finite quad
  coordinates/UVs, and reset determinism). `python3 tools/dev.py build` PASS
  with `0` warnings (`recon/b8d_build.log`); `python3 tools/dev.py test`
  **74/74 CTest PASS** in `1216.72s` (`recon/b8d_tests.log`), including
  `water_corpus`, `session_corpus`, and `hero_trace_rates`.
- **Next:** **B8e** (deferred B6 audio fidelity) pending user go-ahead.

### 11.58 B8e completion: deferred B6 audio fidelity — 2026-12-09

Implemented **B8e** on `work` profile (`path-b8`) from [b8e_evidence.md](recon/b8e_evidence.md) (synthesized from `recon/b6f_evidence_03.json` and `data/sound/sound.ini` / `data/objects/hero/cat.ini`):

- **Spatial Audio & Mixer Backend (`port/include/alexgordon/audio.hpp`, `port/src/audio.cpp`):** Extended `SoundCatalog` to parse `min_vol`, `range`, and `pan_range` (`0x4964d0`); added `compute_spatial_mix(...)` implementing squared-distance culling, linear-in-`dist_sq` gain attenuation, and clamped stereo panning (`0x496b60`) via `Mix_SetPanning`. Added `effect_at`, `music_fade` (`Mix_FadeInMusic`), and bounded `set_loop` channel management to `AudioBackend` / `DeviceAudio` / `SilentAudio`.
- **World Positions, Loops & Additional Cues (`level_session.hpp/.cpp`, `gameplay_audio.hpp/.cpp`, `hero_main.cpp`):** Threaded `PositionedSound`, `PickupEvent::position`, `CombatEvent::position`, hero listener position, and `air`/`maximum_air` through `LevelSession` → `audio_tick(...)` → `GameplayAudio`. Added `advance_spatial(...)`, `loops(...)` (`HERO_WATER_IDLE`, `HERO_AIR_CHARGE` per `0x413900`/`0x496c80`), `HERO_WATER_DROP`, `HERO_STAIR` (`260 ms`), `HERO_ROPE` (`260 ms`), and `HERO_AIR_WARNING` (`500 ms`); wired `hero_main.cpp` with `500 ms` `music_fade`.
- **Verification:** `python3 tools/dev.py build` PASS with `0` warnings (`recon/b8e_build.log`); focused `audio` CTests (`4/4`) PASS; `python3 tools/dev.py test` **74/74 CTest PASS** in `1209.05s` (`recon/b8e_tests.log`), including `hero_trace_rates` and `session_corpus`.
- **Next:** **B8f** (English localization & remaining UI/menu/shop flow) pending user go-ahead.

### 11.59 B8f completion: English localization & remaining UI/menu/shop flow — 2026-12-09

Implemented **B8f** on `work` profile (`path-b8`) from [b8f_evidence.md](recon/b8f_evidence.md) (`recon/b8f_evidence_01.json`..`13.json`, `recon/b8f_dtm_strings.json`):

- **Localization & `settings.agc` v2 (`settings.hpp/.cpp`, `localization.hpp/.cpp`):** Added `Language` (`Russian = 0`, `English = 1`) with backward-compatible v1 (8-byte) / v2 (9-byte) `settings.agc` codec, and `localization_core` (`ui_text`, `localized_dtm_string`) covering all `UiText`, 50 `mapW-L` names, 80 `tu_*` strings, and `final0..6`.
- **Overworld, Shop & `PortableSave` v3 (`scene.cpp`, `level_catalog.hpp/.cpp`, `shop.hpp/.cpp`, `portable_save.hpp/.cpp`):** Registered `1125` (`cMapHero`) in `scene.cpp`; extended `LevelEntry` with `name_key`, `russian_name`, `(map_x, map_y)`, `levels_in_world`, and `is_final_level`; added `shop_core` (4 categories × 5 tiers at verified `_iCost` prices `3000/9000/15000/21000/27000`) and `PortableSave` v3 (`shop_coins`, `shop_tiers`).
- **UI Flow, HUD & Host (`player_flow.hpp/.cpp`, `flow_menu.cpp`, `gameplay_hud.hpp/.cpp`, `hero_main.cpp`):** Added live Language toggle in Settings, `FlowScreen::Overworld`, `Shop`, `Controls`, `Credits`, `Ending`, and `LevelSummary` tally on `Completed`; wired `SelectLevel`, `BuyUpgrade`, and RU/EN `GameplayHud` + host notices.
- **Verification:** Added `port/tests/b8f_ui.cpp` (`b8f_ui_unit` `243` checks + `b8f_ui_corpus` `0` missing glyphs on all EN strings and all 13 `FlowScreen`s in RU & EN). `python3 tools/dev.py build` PASS with `0` warnings (`recon/b8f_build.log`); focused `12/12` PASS; `python3 tools/dev.py test` **76/76 CTest PASS** in `1003.34s` (`recon/b8f_tests.log`), including `hero_trace_rates` and `session_corpus`.
- **Next:** **B8g** (cross-platform regression, offline Android APK rebuild, and deferred B7e checks) pending user go-ahead.

### 11.60 B8g automated regression & Android APK handoff — 2026-12-10

Implemented **B8g** automated verification on `work` profile (`path-b8`):

- **51-Map Corpus & Multi-Rate Regression (`port/tests/b8g_corpus_regression.cpp`, `port/CMakeLists.txt`):** Added `b8g_regression_unit` (`Settings` v1/v2 and `PortableSave` v1/v2/v3 round-trips) and `b8g_regression_corpus` (`map.map` + all 50 playable levels decoded with `0` unsupported `typeId`s, 10-tick smoke + spatial audio/ambient loops + RU/EN HUD with `0` missing glyphs, `30/60/120 Hz` deterministic simulation across 9 representative Worlds 1–5/bonus/wave maps, and `map5-10` `PortableSave` v3 round-trip).
- **Android Packaging (`port/platform/android/app/build.gradle`, `tools/android_build.sh`, `port/src/hero_main.cpp`):** Bumped `versionCode 7 / 0.1-b8g3`; added `-DCMAKE_CXX_FLAGS_DEBUG=-O2 -g`, `#ifndef __ANDROID__` around desktop `SDL_SetWindowFullscreen`, and Ubuntu `/usr/lib/jvm/java-21-openjdk-amd64` fallback to `tools/android_build.sh`.
- **B8g2/B8g3 Runtime Fixes (`quad_renderer.hpp/.cpp`, `effects.cpp`, `hero_animation.cpp`, `hero.cpp`, `hero_level.cpp`, `level_session.hpp/.cpp`, `hero_main.cpp`):**
  - `cWaterCaustic` (`1127`, `0x435c70` + `0x4b2fa0` in `recon/b8g3_caustic_insns.json`, `recon/b8g3_setup_draw_mode.json`): switched from additive to `modulate2x` (`drawMode 3`: `GL_DST_COLOR, GL_SRC_COLOR` = `2 * src * dst`).
  - Rope/stair cling crash (`hero.cpp`, `hero_level.cpp`): kept `animation_speed = 1.0f` and paused `player_.tick()` while stationary on a rope/stair instead of passing `0.0f` to `HeroAnimationPlayer::set_speed`.
  - `cStair` (`1109`) ribbon UVs & joints (`0x474f80` + `0x4019d0` in `recon/b8g3_quad_helper.json`, `level_session.cpp`): fixed 90-degree rotated vertices so `u=0..1` runs along `prev->cur` and `v=0..1` runs across the `±5` px width with mitered joints, and detected ropes via `(tag100 & 1) == 0`.
  - `hero_animation.cpp` (`"stair"`/`"v_rope"`/`"h_rope"`/`"d_rope"`), `QuadRenderer` draw batching + cached uniforms, `LevelSession::quads` viewport culling, and `Space`-only jump while climbing.
- **B8g4 Runtime Fixes (`platforms.hpp/.cpp`, `enemies.cpp`, `hero.hpp/.cpp`, `hero_level.hpp/.cpp`, `level_session.hpp/.cpp`, `b8g_corpus_regression.cpp`, `build.gradle`):**
  - `level_session.cpp` / `enemies.cpp`: Removed the bogus `ready_enemies` (`EntrancePhase::Open`) gate that froze all B8c2 enemies (`warriors_`, `fish_warriors_`, `bomb_birds_`, `bullets_`), B8c3 hazards, and B8d effects during `SessionPhase::Playing` (fixing `map1-3` fishes never moving and never falling offscreen after defeat); also enabled vertical sine bobbing for `distance == 0 && bob_amp != 0` `cFishWarrior` instances.
  - `platforms.hpp/.cpp` / `level_session.cpp`: Sorted `cStair` (`1109`) folder children by parent `cFolder` `tag 48` (`1=X`, `2=Y`, eliminating 480–640 px criss-cross rope texture stretching on `map1-2` and across World 1–5) and switched `cStair::Draw` (`0x474f80`) to node `GetCenter()` (`+0x70`).
  - `hero.hpp/.cpp` / `hero_level.hpp/.cpp` / `level_session.hpp/.cpp` / `platforms.cpp`: Binary-verified `cHero::UpdateOnStair` (`0x41e010`, `recon/b8g4_0x41e010.json`, `ev_8b24f0cd85fd8c3990dc1649c103f833ef5f38f52a1ff0adb7d3b82bd735cefe`) and `0x41dc70` (`recon/b8g4_0x41dc70.json`, `ev_a6446eac2e781bad694fd8a58435c98c3d9c7f7582f38cc52778b098024f0a44`): implemented vertical hanging rope pendulum swinging (Left/Right swing drive + gravity restore + tangential jump-off momentum + dynamic rope node bending/relaxation per `0x475520`) and horizontal/diagonal rope traversal (`h_rope`/`d_rope` + 30 px midpoint sag).
  - Bumped Android APK to `versionCode 8 / 0.1-b8g4` (SHA-256 `49c49ab8a4ab24d5c3d199785067d9eb7d842153d774ebe274cbfb55e945f6c8`).
- **B8g5 Rope Pendulum Inertia & Wall Blocking (`port/src/level_session.cpp`, `port/tests/b8g_corpus_regression.cpp`):**
  - Removed the non-binary continuous-hold acceleration (`0.0012f`) in `level_session.cpp` so vertical rope pumping is strictly edge-triggered (`input.direction != prev_dir`, matching `0x41e010` `cVar4 == *(char *)(hero + 0x229)` in `recon/b8g4_0x41e010.json`): holding Left/Right swings once and damps back under gravity/inertia, while rhythmic tapping builds pendulum momentum.
  - Recomputed rope `angle` (`+0xf08`) and horizontal/diagonal `dist` (`+0xf14`) from the hero's actual post-collision position per `0x41e010` and moved `update_stair_chain_held(...)` after `hero_.tick(...)` (`collide_and_integrate`, matching `0x412fd0` calling `FUN_0041ebb0`/`FUN_0041ed40` in `recon/b4_evidence_01.json`), zeroing angular velocity/acceleration into a blocking wall so neither hero nor rope swings through walls.
  - Verified desktop build (`0` warnings) + focused CTests (`b8g_regression_unit`, `platforms_unit`, `platforms_corpus`, `session_corpus`, `hero_unit`, `hero_animation_unit`, and `b8g_regression_corpus` including new `map1-2` hold-vs-pump inertia assertions: `7/7` PASS). Android APK rebuild deferred until user desktop sign-off.
- **B8g6 Horizontal Rope Animation, Underwater Fish Dash Kill & Unlock-All Testing Override (`port/src/hero.cpp`, `port/src/enemies.cpp`, `port/src/level_session.cpp`, `port/include/alexgordon/player_flow.hpp`, `port/src/player_flow.cpp`, `port/src/hero_main.cpp`, `port/tests/b8g_corpus_regression.cpp`, `port/tests/enemies.cpp`, `port/tests/b8f_ui.cpp`):**
  - `hero.cpp`: Preserved `"stair"`/`"v_rope"`/`"h_rope"`/`"d_rope"` in `HeroSimulation::movement` instead of unconditionally overwriting `s.animation` to `"v_rope"` every tick (which was ping-ponging `h_rope -> v_rope -> h_rope` and resetting `HeroAnimationPlayer::position_` to frame 0 on every tick).
  - `enemies.cpp` / `level_session.cpp`: Implemented binary-verified `cEnemyUnit::Contact` (`0x440bf0` in `recon/b5e2_evidence_10.json` + `0x447b00` in `recon/b8c2_evidence.md`) underwater swim-dash defeat for `cFishWarrior` variants `0, 1, 3` (`fish`, `shark`, `jump_fish`) and `cBombBird` variants `2, 3` (`ride_fish`, `ride_shark`) when `hero.swimming`, `(100u - hero.swim_boost) < 50u`, and dashing toward the enemy; guarded `hero_.bounce(...)` with `if (bms > 0)` so underwater dash kills do not force `jump_up`.
  - `player_flow.hpp/.cpp` / `hero_main.cpp`: Added `PlayerFlow::set_unlock_all_levels(bool)` (default `false` to preserve campaign progression tests) and enabled `flow.set_unlock_all_levels(true)` in `hero_main.cpp` as a temporary testing override so all Worlds 1–5 levels (including bonus/star-gated levels) are directly playable from Overworld.
  - Verified desktop build (`0` warnings) + `10/10` focused CTests PASS (`b8f_ui_unit`, `b8g_regression_unit`, `level_catalog_unit`, `platforms_unit`, `enemies_unit`, `hero_animation_unit`, `hero_unit`, `b8g_regression_corpus`, `enemies_corpus`, `session_corpus`). Android APK rebuild remains deferred until user desktop sign-off.
- **M1 Visible Hazards & Binary `cTrap::ReadTag` Parity (`port/include/alexgordon/hazards.hpp`, `port/src/hazards.cpp`, `port/src/level_session.cpp`, `port/tests/hazards.cpp`, `recon/m1_trap_readtag.json`):**
  - Verified `cSpike` (`206`, `0x5fe07c`) inherits `cInstance::Draw` (`0x406380`): added `layer`, prototype `image`, and `proto_flags` decoding in `decode_spikes(assets, objects)` and rendered `spikes_` in `append_hazard_quads(...)` (fixing all `9` invisible `DATA\DESIGN3\SPIKES.JPG` spikes in `map3-5.map` and `505` spikes across 19 maps).
  - Disassembled `cTrap::ReadTag` (`0x449f40`, `recon/m1_trap_readtag.json`) and decoded its 34-entry jump table (`0x44a208`), correcting scrambled tag mappings (`watch_dx`/`watch_dy` = `tags 128/129`, `shake_dx`/`shake_dy` = `tags 126/127`, `period_ms` = `119`, `respawn_ms` = `120`, `charge_ms` = `121`, `bullet_lifetime_ms` = `122`, `shake_ms` = `123`, `proj_gx`/`proj_gy` = `112/113`, `wait_for_bullet` = `130`, `ammo_count` = `131`, `start_delay_ms` = `132`).
  - Per `cTrap::PostLoad`/`SpawnBullet`/`Update` (`0x449220`/`0x449310`/`0x449680`), rendered `cTrap` during `Charge` (scaled `0→1`), `Ready` (hanging at center), and `Shake` (with deterministic `±shake_dx`/`±shake_dy` jitter) as well as `Fired` (fixing all `7` invisible waiting `CONE.JPG` traps in `map3-5.map` and `276` traps across 12 maps).
  - Verified `cPressUnit` (`0x448450`/`0x448720`) moves itself via `cInstance::Draw` (`tag 51` is layer name, not a child folder) and added `mirror_x`/`mirror_y`/`additive` support to `emit_quad`.
  - Verified desktop build (`0` warnings) and `4/4` focused CTests PASS (`b8g_regression_unit`, `hazards_unit`, `hazards_corpus` including `map3-5.map` 16-quad visibility & 5-rate determinism, `session_corpus`).
- **M2 Full Binary Enemy AI & Projectiles (`port/include/alexgordon/enemies.hpp`, `port/src/enemies.cpp`, `port/src/level_session.cpp`, `port/tests/enemies.cpp`, `recon/m2_decompile_warrior/`, `recon/m2_decompile_fish_bird/`):**
  - Batch-decompiled all `51` `cWarrior` functions (`0x44a500`–`0x450180`) and `77` `cFishWarrior`/`cBombBird`/`cBullet`/`cEnemyUnit` functions (`0x43b900`–`0x444500`) via `rea decompile-all`.
  - Replaced provisional `.ini` approximations in `enemies.cpp` with the binary-verified 17-state `cWarrior::Update` (`0x44f080` + `0x44aab0`–`0x450140`): all `18` clips from `0x44f920` (`idle0..3`, `move`, `run`, `attack_intro`, `hit_prefix`, `hit_start`, `hit_process`, `hit_postfix`, `hit_delay`, `attack_outro`, `throw_in`, `throw_out`, `throw_delay`, `sleep`, `sleep_out`), exact `0x4410c0` edge-to-edge sight check, `0x44b360` `Run` chase, `0x44b170` lunge/rolling attack (`hedgehog` `2.7`, `bars` leap impulse `attack_imp_y=-1.4`), `0x44ad30` direct melee hit damage (`dog`, `hiena`, `panda`, `hippo`, `beaver` knockback-only `damage_power=0`), `throw_rapid` bursts (`hippo` 3-stone burst, `archer` 1-arrow), and `0x440bf0` `spiky_contact` + sleep immunity.
  - Replaced `cFishWarrior` (`0x4438d0` + `0x443670`–`0x4438a0` + `0x444210`) with exact `boost_x`/`max_boost_x` (`tag 142`), `JumpStart`/`JumpFinish` trajectory (`tag 67` `jump_scale`, `tag 146` `jump_amp`), `damage_on_jump` (`jump_fish`), `terrain_expl` (`kamikaze`), and `turn` clip; aligned `cBombBird` (`0x43bab0`/`0x43bd00`/`0x43bd50`/`0x43d950`/`0x43da30`) with `start_velocity`/`start_accel` and exact X-overlap-below-bird bomb drop.
  - Verified desktop build (`0` warnings) and `4/4` focused CTests PASS (`b8g_regression_unit`, `enemies_unit`, `enemies_corpus` including `dog` sleep→wake→run→melee and `hippo` 3-stone burst checks, `session_corpus`).
- **M3 Hero Ropes & Interactive Platforms (`port/include/alexgordon/platforms.hpp`, `port/src/platforms.cpp`, `port/include/alexgordon/level_session.hpp`, `port/src/level_session.cpp`, `port/CMakeLists.txt`, `port/tests/platforms.cpp`, `port/tests/b8g_corpus_regression.cpp`, `recon/m3_evidence.md`):**
  - Disassembled all 5 platform `ReadProperty` switch tables (`0x474ed0`, `0x472fb0`, `0x45e330`, `0x456530`, `0x4562c0`) and `cBox::Contact` (`0x456420`) into `recon/m3_readtags/`, and decompiled `0x41da50`, `0x41ebb0`, `0x41ed40`, `0x45d210`, `0x453260`, `0x471060` into `recon/m3_decompile/`.
  - `cStair` (`1109`) & `cHero` ropes: decoded `tag 99`, added per-node `held` (`+0x1f2`) skipping in `tick_stair_chain` (`0x475520`/`0x4757c0`) so unheld vertical tail nodes swing freely while hero holds upper segments, replaced `update_stair_chain_held` with exact `0x41ebb0` (anchor→hand straight pin stopping at `acc - dist > -2.0f`) and `0x41ed40` (exact V-shape piecewise linear pin), and added `0x41da50` Up-edge jump-off on horizontal/diagonal ropes.
  - `cJumpad` (`1102`) & `cJumpadBack` (`209`): implemented `0x470c30` sphere launch (`atan2` center-to-center angle, top-hemisphere launch vs bottom-hemisphere squish-only), `0x4710b0` `[offset]`/`[deform]` per-corner vertex deltas, `destroy` post-animation disable lifecycle, sibling `cJumpadBack` angle+deform propagation, and rotated/deformed quad rendering (`0x471640`/`0x473450`).
  - `cElevator` (`1101`): fixed swapped `tag 65` (`spline_mode` `+0x23e`) vs `tag 66` (`flip_x_on_dir` `+0x23d`) per jump table `0x45e4b8`, and moved mutable `waiting_for_hero` to `ElevatorState` so `reset_elevator` preserves `wait_for_hero` on death-retry.
  - `cBox` (`1116`): implemented `spawn_box_drops` (`0x456420`/`0x45d350`/`0x45d210`: `5..9` drops, `vx in [1,3]`, `vy in [3,8]`), fixed hero bounce duration to `200 ms` (`0xc8`), and wired non-hero projectile/rolling-hazard contact breaking (`+0x6c == 0x80`/`0x10`).
  - Verified desktop build (`0` warnings) and `7/7` focused CTests PASS (`b8g_regression_unit`, `platforms_unit`, `hero_animation_unit`, `hero_unit`, `b8g_regression_corpus`, `platforms_corpus`, `session_corpus` in `801.92s`).
- **M4 Remaining Hazards, Environments, Water & Particles (`port/include/alexgordon/hazards.hpp`, `port/src/hazards.cpp`, `port/include/alexgordon/quad_renderer.hpp`, `port/src/quad_renderer.cpp`, `port/include/alexgordon/effects.hpp`, `port/src/effects.cpp`, `port/src/level_session.cpp`, `port/tests/hazards.cpp`, `port/tests/effects.cpp`, `recon/m4_evidence.md`, `recon/m4_readtags/`, `recon/m4_decompile_rolling/`):**
  - Disassembled `ReadTag` jump tables and key helpers for `cPressUnit` (`0x4487f0`/`0x448720`), `cMine` (`0x447e80`/`0x448070`), `cRollingStone`/`cRollingBarell` (`0x475900`–`0x478150`), `cSpike` (`0x448980`), `cSkewTile` (`0x434bb0`), `cWaterfall` (`0x437cc0`/`0x4377b0`/`0x402ac0`), `cBlinkLight` (`0x4298a0`/`0x429540`), `cWaterCaustic` (`0x435d80`), `cBubbleSource` (`0x456570`), `cEffectSource` (`0x42aac0`), and `cParticleSystem` (`0x42ca60`/`0x431710`/`0x432cc0`, confirming no `data/fx/*.ini` files exist in shipped assets).
  - **Hazards:** Fixed `cPressUnit` easing to exact `1.0 - cos(t * pi * 0.5)` (`0x448720`); fixed `cMine` oscillation to separate `tag 158`/`159` `cos`/`sin` with `pi` factor (`0x448070`) + enemy triggers & 150 px blast (`0x447cb0`/`0x447d20`); fixed `cRollingStone` timer launch (`0x477e80`/`0x477f10` `tags 53/112/113/114`) and `cRollingBarell` 300 ms kick ramp (`0x475f10`) + enemy-only active damage (`0x477c80`).
  - **Environments & Particles:** Added optional GLES2 `mask_image` support in `QuadRenderer` (`GL_TEXTURE1`) for `cWaterfall` static base + masked scrolling `proto tag 13` overlay (`0x4377b0`/`0x402ac0`); fixed `cBlinkLight` to `2*pi / period_ms` + `proto tags 14..17` corner alphas (`0x429540`); replaced hardcoded `ParticlePreset` approximations with binary 3-stop `ParticleTemplate` curves (`0x42ca60`), emitter shapes (`0x432890`), sinusoidal X drift (`0x431f50`), `cSpike` variants `1`/`2` continuous fire/lava emitters (`0x448980`), `cBubbleSource` `mirror_y` flip (`0x456570`), `cEffectSource` (`0x42aac0`), and `0x429b00` bursts.
  - Verified desktop build (`0` warnings) and `11/11` M4 CTests PASS (`hazards_unit`, `hazards_corpus`, `effects_unit`, `effects_corpus`, `water_unit`, `water_corpus`, `graphics_recovery`, `b8g_regression_unit`, `b8g_regression_corpus`, `session_corpus`, `hero_trace_rates`; logs `recon/m4_tests.log` & `recon/m4_effects_retest.log`).
- **M5 Audio & Campaign/Level Rules Parity (`port/include/alexgordon/enemies.hpp`, `port/src/enemies.cpp`, `port/include/alexgordon/turtles.hpp`, `port/src/turtles.cpp`, `port/include/alexgordon/effects.hpp`, `port/src/effects.cpp`, `port/include/alexgordon/gameplay_audio.hpp`, `port/src/gameplay_audio.cpp`, `port/include/alexgordon/hero_level.hpp`, `port/src/hero_level.cpp`, `port/src/hero.cpp`, `port/include/alexgordon/guidance.hpp`, `port/src/guidance.cpp`, `port/include/alexgordon/level_session.hpp`, `port/src/level_session.cpp`, `port/include/alexgordon/gameplay_hud.hpp`, `port/src/gameplay_hud.cpp`, `port/src/hero_main.cpp`, `port/tests/audio.cpp`, `port/tests/enemies.cpp`, `port/tests/hero.cpp`, `port/tests/level_session.cpp`, `port/tests/level_catalog.cpp`, `recon/m5_evidence.md`):**
  - Batch-decompiled `cHero`, `cCheckpoint`, `cStaticCoin`, `cDynamicCoin`, `cEntrance`, `cEntranceFlag`, `cTutorial`, `cGame`, `cSecretTrigger`, `CMapMenu`, and `CShopMenu` (`recon/m5_decompile_*/`, summarized in `recon/m5_evidence.md`).
  - **Audio & Music:** Implemented enemy `[snd_step]`/`[snd_run]` periodic spatial footsteps (`0x44f920`, `0x44b170`, `0x44b360`, `0x44b460`, plus `turtle.ini` `[snd_step]`); wired `HERO_CLIME` (`0x4141c0`), vertical rope wall-impact `HERO_LAND` (`0x414540`), `cBubbleSource` air recharge (`+100/tick`) + `HERO_AIR_CHARGE` loop (`0x41d3c0`/`0x413900`), and `2000 ms` music fades (`0x47ee30`–`0x47f2b0`).
  - **Campaign, Map Modes & Powerups:** Fixed 10× wave-coin lifetime bug to binary-exact `header[4] * 100` ticks (`0x410590`/`0x45cf90`) plus 25-tick zoom-in and final-100-tick blink (`0x45b8b0`); decoded 16-bit bonus duration (`header[2..3]`, `0x4126b0`); implemented `dlgBonusComplete` (`0x47b9b0`) 30-star formula with `-10` penalty on timeout or death (without losing a life); wired all 4 timed powerups (`0x47dc60`/`0x47e610`–`0x47e660`/`0x441410`/`0x440bf0`: `freeze` 10s shatter + icy tint `0x4414d0`, `sleep` 10s immunity, airborne `cBombBird` downing `0x43dd30`/`0x43dd80`, `lava_boots`/`ice_boots` 15s ice traction `0x4131d0` + fire-spike `0x41d250` + lava floor `0x4126b0` immunity + respawn clear `0x47d9a0`); added `[condition]` bonus HUD & `[bonus]` powerup countdowns (`0x478a90`/`0x47ddc0`), `cSecretTrigger` sibling folder disabling (`0x428d50`), and explicit `--unlock-all` CLI flag (default `false` in `hero_main.cpp`).
  - Verified desktop build (`0` warnings, `recon/m5_build_final.log`), CLI `--unlock-all` help check, and `26/26` M5 CTests PASS (`recon/m5_tests.log`, `recon/m5_tests_part2.log`, `recon/m5_tests_retest.log`).
- **Live PC Playtest Bug Fixes (`2026-12-15`, `port/src/enemies.cpp`, `port/include/alexgordon/platforms.hpp`, `port/src/platforms.cpp`, `port/include/alexgordon/collision.hpp`, `port/src/collision.cpp`, `port/include/alexgordon/hero_level.hpp`, `port/src/level_session.cpp`, `port/tests/enemies.cpp`, `port/tests/platforms.cpp`, `recon/b8g_bugfix_0x41bed0.json`, `recon/b8g_bugfix_0x40ba50.json`):**
  1. **Enemies (`cWarrior` / `cBullet`):** Fixed `warrior_enter_run` (`0x44e8b0` -> `0x40e840`) passing `force = true` on every tick while `WarriorPhase::Run` re-checked aggro (which froze Panda/Dog/Hiena on frame 0 while sliding); fixed `cWarrior`/`cBullet` `world.solve(...)` passing bogus `friction = 0.5f` instead of `0.0f` (and `0x72` mask per `0x44a7a0`, restoring Panda chase speed from `0.42` to `2.5` px/tick and Archer patrol speed from `0.42` to `2.0` px/tick); aligned arrow/stone `cBullet` bounds with `0x43e3b0` image-centered dimensions (`64×11` for `arrow.tga`). Verified all 9 Archers on `map3-5.map` spawn and fly live `BulletKind::Arrow` projectiles (`arrow_ticks=299`, `max_live_arrows=3` over 500 ticks).
  2. **Launch platforms (`cJumpad` `1102`):** Decompiled `0x41bed0` (`ev_a648b1bb06c5a799...`) and reviewed `0x470a20` (`+0x6c = 0x800`), `0x470fc0`, `0x470c30`. Added `jumpad_hero_can_trigger(...)` so non-sphere jumpads only trigger when Alex is descending/grounded (`vy >= 0`) with feet landing on the upper surface (`hy1 in [jy0 - 2, jy0 + min(jh * 0.45, 24)]`) and not climbing/dying/winning, while preserving full-overlap hemisphere logic for sphere jumpads.
  3. **Fragile ground (`cDestroySurface` `208`):** Decompiled `0x40ba50` (`ev_7ca3e2b31f27f045...`) and reviewed `0x450250` (`+0x2c = 9` vertical frames, `64×432`), `0x450360` (`proto_flags & 0x40`), `0x4502b0`, and `0x41ef80` (`dot(vel, normal) < -4.0`). Fixed `crack.tga` UV slicing from horizontal to vertical (`v0 = frame/9`, `v1 = (frame+1)/9`), gated cracks on `(proto_flags & 0x40)`, added `CollisionWorld::disable_segments_in_bounds(...)` / `reset_segment_flags()` to disable broken surface `.wrf` segments (flag `0x10`) so Alex falls through instead of walking on an invisible floor, and gated cracking on `impact_vy > 4.0f`.
  - **Verification:** `python3 tools/dev.py build` PASS with `0` warnings (`recon/b8g_playtest_build.log`, `97/97` targets); `13/13` focused CTests PASS in `412.70s` (`recon/b8g_playtest_tests.log`: `enemies_unit`/`corpus`, `platforms_unit`/`corpus`, `collision_unit`/`corpus`, `session_unit`/`corpus`, `hazards_unit`/`corpus`, `b8g_regression_unit`/`corpus`, `hero_trace_rates`).
- **Verification:**
  - `python3 tools/dev.py build` PASS with `0` warnings (`recon/b8g_build.log`).
  - `python3 tools/dev.py smoke` PASS (`304` `QuadRenderer` checks, `recon/b8g4_smoke.log`).
  - Focused B8g4 CTest PASS: `b8g_regression_unit`, `b8g_regression_corpus` (`353.56s`, `recon/b8g4_tests.log`), `platforms_unit`, `platforms_corpus`, `enemies_unit`, `enemies_corpus`, `hazards_unit`, `hazards_corpus`, `effects_unit`, `effects_corpus`, `session_corpus`, `water_corpus`, `hero_trace_rates`, `hero_unit`, `hero_animation_unit`, `audio_unit`; prior full `78/78` CTest PASS (`recon/b8g_tests.log`).
  - `python3 tools/test_b7c_import.py` **15/15 PASS** (`2.213s`).
  - `bash tools/android_build.sh --offline` PASS (`recon/b8g_apk_build.log`); `b7b_verify_apk.py` (`recon/b8g_apk_verification.json`, `recon/b8g_apk_check.log`) and `apksigner verify` (`recon/b8g_apk_signature.log`) PASS. APK SHA-256: `49c49ab8a4ab24d5c3d199785067d9eb7d842153d774ebe274cbfb55e945f6c8`.
- **Next:** User runs desktop visual/audible sign-off and Android phone acceptance (`recon/b8g_device_acceptance.md`) before closing **B8g** and **B8**.
