# AlexGordon.exe Reconstruction: Project Notes

> Persistent memory for the agent. Read this first every session. Update it before finishing.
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
| Framework | PopCap SexyAppFramework, **1.33-generation build** of this tree (pre-1.34 on 8 verified discriminators), with **one** game-side structural delta: `Image` +4 virtuals — see §3 and F-016. (F-045's `SexyAppBase` delta was **retracted** in Phase 4b: the two dialog callbacks exist, in the secondary `DialogListener` sub-vtable) |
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
| 5 | sXxx toolkit (sObject, sSprite, sMenu, sDialog, sButton, sObj*, sEditBox, sListBox, sText, sObjectBar, sMain) | NOT STARTED | | |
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
| `src/ResourceLoader.h/.cpp` | `ResVector<T>`, `ResDtmHeader`, `ResIndexRecord`, `ResModuleRecord`, `ResProperty`, `sObject`, `sMain`, and the whole loader chain + factory | **reconstructed** (blocks B/C stubbed) |
| `src/GameApp.h/.cpp` | `Sexy::GameApp`: ctor, dtor, and the 6 overrides | **reconstructed** (helpers stubbed) |
| `src/Main.cpp` | `WinMain` | **reconstructed** |
| `src/GameStubs.cpp` | the globals no other unit owns (0x62F223, 0x62F8BC, 0x62F8C0) | definitions only |
| `src/framework/` | **verbatim copy of `sexy133/source/SexyAppFramework` + `PakLib` (b2daf5a, the 1.33 baseline)** + the four fork virtuals in `Image.h` (slots 17..20) + a TODO block in `DDImage.h`; `README.md` lists every edit | framework, not reconstruction |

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
| sObject | Game | 0x601494 | 17 | none | **reconstructed** (Phase 4: layout + dispatcher MAIN branch) | LVR + F-052, F-053 |
| sObjectBar | Game | 0x60161c | 24 | sSprite | identified | LVR |
| sSprite | Game | 0x601834 | 19 | sObject | identified | LVR |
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

**Verdict: framework = 1.33-generation build of this tree (pre-1.34 on every tested point),
with one game-specific structural change: `Sexy::Image` has 4 extra virtuals.**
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
- [F-014] Framework version = **1.33-generation build, pre-1.34 on 8 binary-verified discriminators** (PAK password/XOR D1/D2/D3, DDImage LockSurface guard D4, XMLParser '=' D5, PreDraw NULL guard D6, BassMusicInterface PAK loading D7, Dialog ID_YES/ID_OK D8) — plus D9 (ButtonWidget MouseUp) **unverified** and D10 (ShowFinger) a **≥1.30 lower bound, not a 1.34 discriminator**. Table in §3.1 [high for the 8; D9 unsupported, D10 out of scope as discriminator]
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
- [F-058] **`SexyAppBase`'s member layout in the binary vs the 1.33 header — full table.**
  Method: `tools/sexyappbase_offsets.py` lays out the member list of
  `sexy133/source/SexyAppFramework/SexyAppBase.h` (b2daf5a) with MSVC 2005 x86 rules;
  `tools/sexyappbase_layout_diff.py` compares it with the 199 `[EDI+0xNN]` offsets the
  constructor touches (`SexyAppBase::SexyAppBase` 0x508f10, ev_11854fef; the offsets are
  saved in `recon/sexyappbase_ctor_offsets.txt` and the generated 182-row table in
  `recon/sexyappbase_layout.md`).
  *Type sizes that make the model work* (all measured in the binary, not assumed):
  `std::string` 0x1C, `std::vector` 0x10 (`_Myfirst`+4, `_Mylast`+8, `_Myend`+0xC),
  **`std::map`/`std::list`/`std::set` 0x0C** (sentinel-node pointer at +4, null at +8),
  `Rect` 0x10, `Ratio` 0x08, `Buffer` 0x1C.
  *Result*: the header's member list, order and count reproduce the binary **member for
  member from +0x08 to +0x5A8** — 155 members at exactly the predicted offsets — and every
  value the constructor writes matches the header's semantics (`mWidth`=640 @+0xC0,
  `mHeight`=480 @+0xC4, `mFullscreenBits`=32 @+0xC8, `mIsWindowed`=1 @+0x343,
  `mIsPhysWindowed`=1 @+0x344, `mIsScreenSaver`=0 @+0x358, `mAllowMonitorPowersave`=1
  @+0x359, `mTabletPC`=1 @+0x36A, `mAlphaDisabled`=0 @+0x370, `mReadFromRegistry`=0 @+0x378,
  13 cursor slots @+0x3B4, `mLoadingFailed` @+0x4FD, `mNumLoadingThreadTasks` @+0x504,
  `mCompletedLoadingThreadTasks` @+0x508, `mDemoPrefix` @+0x510, `mDemoFileName` @+0x52C,
  `mDemoBuffer` @+0x548, `mRecommendedVidMemory3D`=100 @+0x5AC, `mWidgetManager` new'd
  @+0x320, `mResourceManager` new'd @+0x62C, `mZylomGameId` @+0x630, `mOldWndProc` @+0x634).
  *FIRST DIVERGENCE: +0x5A8* — the binary has four byte-sized members there (0x5A8/0x5A9/
  0x5AA/0x5AB, four separate `MOV byte` stores) where the header has three
  (`mAutoEnable3D`, `mTest3D`, `mMinVidMemory3D` = DWORD); the total size coincides, so the
  downstream offsets stay in step. A second difference follows at +0x5B4 (the binary writes
  three dwords there and then five individual bytes, i.e. a 12-byte rectangle-like member
  where the header has a 16-byte `Rect`).
  *Third difference*: the binary has **four bytes between `mWindowAspect` (+0x5E4) and the
  first property map (+0x5F0)** that the header does not have. The shape (two bools + two
  padding bytes) is exactly what the personal fork added on 2009-08-21
  (`mAspectCorrect`, `mAspectNoStretch`, commit 58aa461) — but the binary was linked in
  **June 2008**, ten months earlier, so this is *not* that commit: it is an earlier PopCap
  revision of the same shape, or an unrelated pair of members. Name: **unknown**.
  *Net*: `sizeof(SexyAppBase) == 0x638` in the binary — and 0x638 is exactly the offset of
  `GameApp`'s first own member (`mCFade`), which the binary confirms independently
  (`operator new(0x98)` stored at this+0x638). The Phase 4c
  `unk_SexyAppBaseTail[0x638 - sizeof(SexyAppBase)]` is therefore a **zero-length** pad.
  *Verdict*: this is a **framework-revision difference** (the binary's framework predates
  the 2009-08-10 1.33 snapshot), not a game-side fork change and not a compiler-flag
  difference. The flags the data pins: 32-bit x86, `/Zp8` default packing (155 exact
  offsets), MSVC 2005 with the **release** `_ITERATOR_DEBUG_LEVEL` (containers 12 bytes,
  not the checked-iterator layout), the VC8 Dinkumware STL, static CRT. The one build
  switch demonstrably different is **`ZYLOM`**: `mZylomGameId` sits inside `#ifdef ZYLOM`
  (`SexyAppBase.h:323`) and the binary *has* that member at +0x630, so `ZYLOM` was defined
  in the build. The only game-side fork change remains the `Image` +4 virtuals (F-016)
  [high for the layout, medium for the cause]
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

## 6. Inferences (not yet verified)

- Win32 imports suggest HTTP crash reporting and an update check, no multiplayer hosting (recon report sec. 3).
- The non-vtable pointer tables at 0x5ed3d4/0x5ed490 etc. are CRT-internal dispatch/thunk tables (targets sit in the static-CRT tail of .text; base facts in F-010). [medium]
- The sXxx toolkit is likely an in-house UI layer built on Widget (categorised Game; see F-008 footnote in §2). [medium]
- The 4 extra `Sexy::Image` virtuals (F-016/F-017) are fork additions implementing extra D3D-only blit primitives for this title; base stubs return 0 so all 2D paths ignore them. [medium]
- "1.33" as the label for `b2daf5a`: supported by the 1.34 changelog and by the 1.33 code-reference doc added in the merge commit; the repo has no 1.30–1.32 history, so the hard bound is "pre-1.34" and 1.33 is the best-supported label. [medium-high]
- `cUnit`/`cTransfer`/`cBaseStone`/`sButton` are plain non-polymorphic structs (from `.?AU` TDs + no secondary vtables anywhere). [medium]

## 7. Open questions / unknowns

1. ~~Which SexyAppFramework version (or fork)?~~ **Answered 2026-10-19**: 1.33-generation build.
   Of the 10 items in `Framework 1.34 Changes.txt` that were used as discriminators (§3.1):
   **8 verified in the binary (D1-D8), 1 unverified (D9 — no evidence ID, rests on a prior
   handoff note only), 1 is a lower bound rather than a 1.34 discriminator (D10, framework ≥1.30)**.
   So the version claim rests on 8 binary-verified discriminators, not 10. One game-specific
   structural delta (Image +4 virtuals, §3.2). Residual: 1.31/1.32 cannot be formally excluded
   (repo has no 1.3x history) — every tested point matches b2daf5a; sXxx toolkit is game code
   compiled inside `namespace Sexy`.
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
15. **Partly answered (Phase 4c)**: `sObject+0x20` is a `std::vector<sObject*>` (the ctor
    zeroes +0x24/+0x28/+0x2C), but the loader **never writes it** -- the created
    objects go into the CALLER's list and the parent link is +0x48. What fills
    `mChildren` is still unknown. **inference** for its purpose.
16. **Phase 4**: the SPRITE / TEXT / BTN / UNKN branches of the property dispatcher
    0x48b4a0 were characterised only at key-length level; they are Phase 5 work. Blocks B
    and C of `Resources.dtm` (0x48a790 / 0x48d210) were not decompiled -- only their file
    layout is known (Phase 3).
17. **Phase 4d**: the name of the **four extra bytes** in the binary's `SexyAppBase`
    between `mWindowAspect` (+0x5E4) and the first property map (+0x5F0) — the shape
    matches the personal fork's `mAspectCorrect`/`mAspectNoStretch`, but the binary
    predates that commit by ten months (F-058).
18. **Phase 4d**: the identity of the base members at +0x398 (a `std::string`), +0x4FD,
    +0x508, +0x5A8, +0x5C3, and of the tail members the header has but the binary
    spells differently (+0x5A8..+0x5C4) (F-058/F-060).
19. **Still open**: `0x47F530` (`~GameApp`'s body), the seven unknown `sObject` vtable
    slots (1, 3, 7, 8, 9, 14, 15), `ResourceManager` slot 15's name, `CFade` slot 40's
    name, the literal at 0x60004C in `LoadingThreadProc`, and the base classes of the
    Phase 5 module classes.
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
| 2026-10-19 | Phase 4b (cleanup, no reconstruction): **F-045 RETRACTED** — `DialogButtonPress`/`DialogButtonDepress` exist and live in the secondary `DialogListener` sub-vtable (`0x50b9d0`/`0x50ba20`, both `RET 0x8`, matching `sexy133/SexyAppBase.cpp:1016-1030` line for line); `sexy133` declares 92 `virtual`s = 90 own + 2 secondary ⇒ `7 + 90 = 97` primary slots; slots 79/80 = `ModalOpen`/`ModalClose` (5/5 hit on the `{}` prediction) ⇒ **one** framework fork delta remains (`Image` +4 virtuals). **Q11 answered**: WinMain's slot-17 call reads the `PUSH 0x1` flag and is the scalar deleting dtor ⇒ `delete gGameApp`. **F-049 high → medium-high** + `bass.dll`-only census. §0 headline, Phase 4 tracker row, F-045 (→RETRACTED), F-045b, F-045c, F-049, Q11, Q12, §9 and §10 updated; export `recon/phase4b_corrections.md`; clarifying comment added to `src/SexyPrelude.h` | Phase 4b DONE; **await go-ahead for Phase 5 (sXxx toolkit). Do not start it** |
