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
| Framework | PopCap SexyAppFramework (version: **unknown**, see Phase 2) |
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
| 2 | Framework diff against `sexy/` | DONE | 2026-10-19 | 49/49 Sexy classes checked: 47 match 1.33-generation framework, Image modified (+4 virtuals, fork), DDImage uses them; 10/10 1.34 discriminators show pre-1.34 behaviour → §3; evidence export `recon/phase2_evidence.md` |
| 3 | main.pak extractor + file formats | NOT STARTED | | |
| 4 | WinMain + app class | NOT STARTED | | |
| 5 | Simple game classes (coins, checkpoints, jumpads) | NOT STARTED | | |
| 6 | Hazards and enemies | NOT STARTED | | |
| 7 | cHero and controls | NOT STARTED | | |
| 8 | Menus and dialogs | NOT STARTED | | |
| 9 | Maps, world, water, particles | NOT STARTED | | |
| 10 | Build in Windows VM + verification | NOT STARTED | | |

Status values: `NOT STARTED` / `IN PROGRESS` / `DONE` / `BLOCKED`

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
Status: all rows `identified`; no reconstruction started yet (Phase 4+).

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
| Sexy::GameApp | Game | 0x600144 (+1) | 97 | Sexy::SexyAppBase | identified | LVR |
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
| sMain | Game | 0x6014dc | 17 | sObject | identified | LVR |
| sMenu | Game | 0x6018cc | 17 | sObject | identified | LVR |
| sObjButton | Game | 0x601684 | 20 | sButton | identified | LVR |
| sObjCheckbox | Game | 0x6016dc | 22 | sObjButton | identified | LVR |
| sObject | Game | 0x601494 | 17 | none | identified | LVR |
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

### 3.1 Version discriminators (all = pre-1.34)

Every item is a change listed in `Framework 1.34 Changes.txt` (added by the 1.34 merge).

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

Summary: 47 match, 2 modified (Image +4 virtuals; DDImage overrides all four). Game classes are out of
scope for Phase 2 and are not in this table. (Reported as "49/49 checked".)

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

### main.pak
- Location: **unknown**
- Header / magic: **unknown**
- Obfuscation (e.g. XOR): **unknown** (verify in `PakInterface`, don't assume)
- Extractor: `tools/extract_pak.py` (not yet written)
- Evidence:

### Other formats

| File | Parser function addr | Structure | Status | Evidence |
|---|---|---|---|---|
| `.map` (`DATA\MAPS\map%d-%d.map`) | | | unknown | |
| `.ini` (hero, rideables, story, char, epilog) | | | unknown | |
| `data/data.xml` | | | unknown | |
| `profile.dat` | | | unknown | |
| `highscore.dat` | | | unknown | |
| `record.dat` / `.dmo` demo files | | | unknown | |
| `vhw.dat` / `vhwb.dat` | | | unknown | |
| `data.txt` | | | unknown | |

## 5. Confirmed findings

Format: `[F-nnn] claim (address / evidence ID) [confidence]`

- [F-001] Binary is MSVC 2005 C++, not packed, SexyAppFramework-based (recon report, evidence `ev_73781eb8...`) [high]
- [F-002] 207 polymorphic classes with MSVC RTTI recovered; 243 vtable instances / 243 COLs; 6,058 vtable slots (L,V,R) [high]
- [F-003] All 243 vtables resolve COL→TypeDescriptor to a labeled class; zero unresolved (L,R) [high]
- [F-004] 30 classes have secondary vtables (multiple inheritance), e.g. CBaseDialog family: primary(78 slots) + ButtonListener@136(7) + sListener@336(5); cGame/CMapMenu: +sListener@136(5) + cContext@160(23); Sexy::Dialog: +ButtonListener@136(7); SexyAppBase/GameApp: +DialogListener@4(2); sListBox: +sListener@96(5) (L,V,R) [high]
- [F-005] 10 classes have RTTI but no standalone vtable: PakInterfaceBase, Sexy::GraphicsState, cBaseStone, cHeroControls, cTransfer, cUnit, sButton, std::_Iosb<int>, std::codecvt_base, std::ctype_base (L,R) [high]
- [F-006] Composition: Game 127, Sexy 49, Lib 31 (L + `sexy/` tree) [high]
- [F-007] Game classes live inside namespace Sexy — same convention as the 1.34 demos (source: `sexy/source/demos/Demo3/Board.h`); framework vs game decided against the tree, not the namespace (source ref) [high]
- [F-008] sXxx UI toolkit (sListener/sObject/sUnkn/sMain/sDialog/sMenu/sButton/sObj*/sEditBox/sListBox/sText/sSprite/sObjectBar) absent from 1.34 tree → game code (category confidence medium) [medium]
- [F-009] `PakInterface`/`PakInterfaceBase` are global-namespace in the binary and in 1.34 `sexy/source/PakLib/PakInterface.h` (no namespace there) — layout matches (source ref) [high]
- [F-010] Tables before the first labeled vtable (0x5ed3d4 45 addrs, 0x5ed490 7 addrs) are NOT class vtables: no COL pointer at table-4 (reads 0), targets are mid-function labels / 0x10-stride thunk ray; no hidden RTTI classes remain (V, ev_ec5bc3a3dfb5450fc9e255af04af037e4c924df50444747507d247e3c3dcfebf, ev_f58669b71bc38d87edceb3bf4b6b675d0395bac834a2f622864883a840a2b5ad, ev_063aa0e73c62e2f174b423355d4adb84b8ff8583c10a90200b6336d8ce5fd59d, L) [medium-high]
- [F-011] Method counts: largest vtables are Sexy::GameApp and Sexy::SexyAppBase (97 slots), dialog family 78 slots; no empty vtables (V,R) [high]
- [F-012] cHero spot check: fresh Ghidra reads of COL/CHD/vtable match the offline walk byte-for-byte; 42 primary slots (ev_70442f03, ev_ee58ed2b, ev_8bddcb0b) [high]
- [F-013] Vtable layout verified across the 0x605a1c–0x605b00 cluster: every vtable's -4 slot is its COL pointer and each vtable's slots end exactly at the next vtable's meta slot (ev_d9c7fe07fc9cc90a28676623db9411a9711d0907839a563c637ccc6a7175c3a9, V, R) [high]
- [F-014] Framework version = **1.33-generation build, pre-1.34 on all 10 tested 1.34 changelog items** (PAK password/XOR, DDImage LockSurface guard, XMLParser '=', PreDraw NULL guard, BassMusicInterface PAK loading, Dialog ID_YES/ID_OK, ButtonWidget MouseUp, plus ≥1.30 lower bound via ShowFinger). Table in §3.1 [high]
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

## 6. Inferences (not yet verified)

- Win32 imports suggest HTTP crash reporting and an update check, no multiplayer hosting (recon report sec. 3).
- The non-vtable pointer tables at 0x5ed3d4/0x5ed490 etc. are CRT-internal dispatch/thunk tables (targets sit in the static-CRT tail of .text; base facts in F-010). [medium]
- The sXxx toolkit classes predate or parallel the 1.34 Widget hierarchy (categorised Game; see F-008 footnote in §2). [medium]
- The 4 extra `Sexy::Image` virtuals (F-016/F-017) are fork additions implementing extra D3D-only blit primitives for this title; base stubs return 0 so all 2D paths ignore them. [medium]
- "1.33" as the label for `b2daf5a`: supported by the 1.34 changelog and by the 1.33 code-reference doc added in the merge commit; the repo has no 1.30–1.32 history, so the hard bound is "pre-1.34" and 1.33 is the best-supported label. [medium-high]
- `cUnit`/`cTransfer`/`cBaseStone`/`sButton` are plain non-polymorphic structs (from `.?AU` TDs + no secondary vtables anywhere). [medium]

## 7. Open questions / unknowns

1. ~~Which SexyAppFramework version (or fork)?~~ **Answered 2026-10-19**: 1.33-generation build,
   pre-1.34 on all 10 tested 1.34 changelog items (§3.1); one game-specific delta (Image +4 virtuals,
   §3.2). Residual: 1.31/1.32 cannot be formally excluded (repo has no 1.3x history) — every tested
   point matches b2daf5a; sXxx toolkit is game code compiled inside `namespace Sexy`.
2. Names/roles of the 4 extra `Sexy::Image` virtuals (F-016/F-017): no symbols; only DDImage
   implements them (D3D-only). Which game feature calls them? (probably the 3D sprite/rideable path)
3. Where is `main.pak` and what is its exact format?
4. Why do both BASS and FMOD (+DSound) backends exist? Which is used by default? (all are compiled
   in; default selection happens in `SexyAppBase::CreateMusicInterface`)
5. Is `data.txt` produced by the game, by a tool, or by the user?
6. Exact original game title and publisher (not present in strings).
7. What are the CRT-side tables at 0x5ed3d4 / 0x5ed490 exactly? (low priority; not classes)
8. Multi-vtable layout details for the dialog classes (adjustor thunks for
   ButtonListener@136 / sListener@336) — confirm in Phase 8.
9. Coverage limit from Phase 2: are there further framework-file deltas vs `b2daf5a` outside the
   ~15 files that were actually diffed? (check opportunistically in later phases, per function
   when reconstructing)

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
