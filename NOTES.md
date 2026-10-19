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
Framework reference: `sexy/` (public SexyAppFramework 1.34; check its `PopCap Framework License.txt` before reusing code)

## 1. Phase status

| Phase | Description | Status | Date | Notes |
|---|---|---|---|---|
| 0 | Recon (compiler, packing, imports, strings) | DONE | 2026-10-16 | See recon report |
| 1 | Class map from RTTI/vtables | DONE | 2026-10-16 | 207 classes, 243 vtables; table in §2 |
| 2 | Framework diff against `sexy/` | NOT STARTED | | next; Phase 1 hints in §3 |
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

## 3. Framework diff (Phase 2)

Likely framework version: **unknown**

> Phase 2 hints from Phase 1: 1.34 `PakLib/PakInterface.h` is global-namespace and
> matches the binary; binary `Sexy::Dialog` derives from `ButtonListener` (check
> 1.34 `Dialog.h`); BASS + FMod + DSound backends all present.

| Sexy class / function | In `sexy/`? | Result (match / modified / absent) | Differences | Evidence |
|---|---|---|---|---|
| | | | | |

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

## 6. Inferences (not yet verified)

- Win32 imports suggest HTTP crash reporting and an update check, no multiplayer hosting (recon report sec. 3).
- The non-vtable pointer tables at 0x5ed3d4/0x5ed490 etc. are CRT-internal dispatch/thunk tables (targets sit in the static-CRT tail of .text; base facts in F-010). [medium]
- The sXxx toolkit classes predate or parallel the 1.34 Widget hierarchy (categorised Game; see F-008 footnote in §2). [medium]

## 7. Open questions / unknowns

1. Which SexyAppFramework version (or fork) does the game use? (Phase 1 data points:
   PakInterface global-scope matches 1.34; Widget/Dialog exist with extra bases;
   sXxx toolkit not in 1.34 — an older generation?)
2. Where is `main.pak` and what is its exact format?
3. Why do both BASS and FMOD backends exist? Which is used by default?
4. Is `data.txt` produced by the game, by a tool, or by the user?
5. Exact original game title and publisher (not present in strings).
6. What are the CRT-side tables at 0x5ed3d4 / 0x5ed490 exactly? (low priority; not classes)
7. Multi-vtable layout details for the dialog classes (adjustor thunks for
   ButtonListener@136 / sListener@336) — confirm in Phase 8.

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

## 10. Session log

| Date | What was done | What is next |
|---|---|---|
| 2026-10-16 | Recon completed; notes file created | Phase 1: class map from RTTI |
| 2026-10-16 | Session start: NOTES.md read, status reported, no analysis done yet; awaiting go-ahead for Phase 1 | Phase 1: class map from RTTI |
| 2026-10-16 | Phase 1: RTTI/vtable class map. 207 classes (Game 127 / Sexy 49 / Lib 31), 243 vtable instances, 6,058 slots; per-class table in §2; tools/build_class_table.py, classify_classes.py, finalize_table.py; evidence bundle recon/phase1_evidence.json | Phase 2: framework diff vs `sexy/` (pin the framework version first) |
| 2026-10-16 | Phase 1 verification: cHero byte-compare, vtable adjacency check, parse consistency (see §9) | Phase 2 |
| 2026-10-16 | Session start: NOTES.md read, status reported, no analysis done; awaiting go-ahead for Phase 2 | Phase 2: framework diff vs `sexy/` (pin the framework version first) |
