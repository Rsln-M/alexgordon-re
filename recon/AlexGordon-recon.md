# AlexGordon.exe — Static Recon (Ghidra 12.1.4 via REA)

**Target**: `/home/user/re/alexgordon/AlexGordon.exe` · PE32, i386, GUI · 2,297,856 bytes
**SHA-256**: `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b`
**Image base**: `0x400000` · 4 file sections (`.text`, `.rdata`, `.data`, `.rsrc`; Ghidra also models `Headers` + a synthesized `tdb` block)
**Date of analysis**: 2026-10-16 · Provider: Ghidra 12.1.4 (headless, ephemeral session)

---

## 1. Compiler/runtime fingerprint: MSVC C++ (VS2005), statically linked — **not Delphi**

| Signal | Value |
|---|---|
| PE linker version | **8.0** (Visual Studio 2005 / VC8) |
| Rich header | Present at file offset `0xe0`; decoded pairs carry build **50727** (VS2005) plus two VS2003-era (**4035**) stamps → prebuilt libs linked by a VS2005 linker |
| CRT strings | `Microsoft Visual C++ Runtime Library`, `runtime error `, `R6002/R6008/R6009/R6016-R6019/R6028/R6033` (R6033 is VC8-era) at `0x5ee14c–0x5ee6e8` |
| STL | Dinkumware copyright (`Copyright (c) 1992-2004 by P.J. Plauger, licensed by Dinkumware, Ltd.` at `0x624088`); 207 C++ RTTI names (`.?AV…std@@`, `.?AV…@Sexy@@`) |
| Build timestamp | 2008-06-16 14:40:44 UTC |
| OS/subsystem version | 4.0 / GUI (subsystem 2) |
| Dynamic runtime deps (strings, not imports) | `bass.dll`, `fmod.dll`, `dsound.dll`, `ddraw.dll`, `d3d8.dll`, `version.dll`, `j2k-codec.dll`, `IMAGEHPL.DLL`* |
| Framework | **PopCap SexyAppFramework** (C++): `SexyAppBase@Sexy`, `Widget@Sexy`, `ResourceManager@Sexy`, `PakInterface`, `BassMusicInterface`/`FModMusicInterface`, `D3DInterface`/`DDInterface`/`DSoundManager` |

\* `IMAGEHLP.DLL` used for `StackWalk` in the crash reporter.

- No Borland/Delphi/VCL/CodeGear/Lazarus markers anywhere; **native C++ RTTI present**.
- No .NET/CLI metadata; the lone `mscoree.dll` string is a VC8 CRT mixed-mode artifact, not evidence of .NET.
- Statically linked CRT + STL (no `msvcrt*.dll` / `msvcp*.dll` imports).

## 2. Packed? No — plain MSVC build

- Standard section names and normal entropies: `.text` 6.54, `.rdata` 6.24, `.data` 4.19, `.rsrc` 5.92.
- File size (2,297,856 B) ends exactly at `.rsrc` end → **no overlay / appended data**.
- Ghidra auto-analysis recovered **6,863 functions** and **2,716 strings**; full C++ RTTI, libpng/JPEG/zlib error tables, and library copyrights are readable in place.
- Entry point `0x5c4f92` is ordinary MSVC C++ startup (SEH frame setup: `push 0xC; push imm; call`, unhandled-exception boilerplate) — not a packer stub.
- No packer signature strings found (no UPX/ASPack/Themida/VMProtect/PEC variants).

## 3. Imports — 9 DLLs, 235 functions (complete, from retained symbol table)

| DLL | # funcs | Notable |
|---|---|---|
| KERNEL32.DLL | 120 | `LoadLibraryA`, `GetProcAddress`, `FreeLibrary` (dynamic loader machinery), file mapping (`CreateFileMappingA`/`MapViewOfFile`), TLS, threads, `SetUnhandledExceptionFilter`, `IsDebuggerPresent`, `QueryPerformanceCounter` |
| USER32.DLL | 64 | `EnumDisplaySettingsA`/`ChangeDisplaySettingsA` (resolution/fullscreen), clipboard, timers, message boxes |
| GDI32.DLL | 16 | `CreateDIBSection`, `CreateFontIndirectA`, `TextOutA` (software blitting path) |
| WSOCK32.DLL | 14 | Winsock 1.1 **by ordinal**, client-only set (`connect`/`send`/`recv`/`select`/`WSAStartup`) → HTTP error-report & update check, not multiplayer hosting |
| WINMM.DLL | 11 | `PlaySoundA`, `mixer*` (volume control), `timeGetTime`/`timeBeginPeriod` |
| ADVAPI32.DLL | 7 | Registry read/write (settings) |
| SHELL32.DLL | 1 | `ShellExecuteA` |
| OLE32.DLL | 1 | `CoInitialize` |
| OLEAUT32.DLL | 1 | Ordinal 9 |

### bass.dll — NOT a static import
Loaded dynamically via `LoadLibraryA` + `GetProcAddress`:
- `.\bass.dll`, `Can't find bass.dll.`
- `%s function not found in bass.dll`
- `Neither BASS_SetGlobalVolumes or BASS_SetVolume found in bass.dll` (BASS 1.x/2.x compatibility branch)
- ~40 `BASS_*` names resolved at runtime: `BASS_Init`, `BASS_Free`, `BASS_ChannelPlay`, `BASS_MusicLoad`, `BASS_StreamCreateFile`, `BASS_ChannelSetSync`, `BASS_FXSetParameters`, etc.
- Fallback audio backend: `fmod.dll` (`%s function not found in fmod.dll`, `Can't find fmod.dll.`); alternate `dsound.dll`.

### Graphics/DirectX — zero static DX imports; all resolved dynamically
- `ddraw.dll` — DirectDraw 7 (`IID_IDirect3D7`, full `DDERR_*` table, `Failed to initialize DirectDraw: `)
- `d3d8.dll` — `Direct3DCreate8`, `IID_IDirect3DHALDevice`, `D3DTSS_*`, `D3DRENDERSTATE_*`, full `D3DERR_*` table, classes `D3DTester` / `D3DInterface`
- Guard strings: `This application requires DirectX to run.  You can get DirectX at http://www.microsoft.com/directx` / `YOU_NEED_DIRECTX` / `APP_REQUIRES_DIRECTX`
- Static GDI32 covers the 2D/software path (`CreateDIBSection`, `TextOutA`).

## 4. Interesting strings overview (2,716 defined: 2,693 ASCII, 23 UTF-16)

- **Telemetry/crash reporting (PopCap-style)**: `POST /deluxe_error.php`, `filename="popcap.dmo"`, `User-Agent: Mozilla/4.0 (compatible; popcap)`, `crash.txt`, `mem_leaks.txt`, `ScrError.txt`, `SEHWindow`, `An unexpected error has occured!`, `Fatal Error!`; update checker (`version.dll`-driven): `Update Check`, `Checking if there are any updates available for this product ...`, `There is an update available for this product.  Would you like to visit the web site to download it?`
- **Game content**: cat hero (`data\objects\hero\cat.ini`, `shadow.tga`, `wave.tga`), rideables (`ride_fish.ini`, `ride_shark.ini`, `ride_bird.ini`, `ride_bomb.ini`), creatures (dog, panda, hiena, archer, hippo, beaver, hedgehog, turtle, bars, fish/shark, fly_bird/kamikaze, mine, trap), jumpads per biome (island/lava/forest/ice/desert), `DATA\MAPS\map%d-%d.map`, story `story%d-%d.ini` + `char.ini` + `epilog0-2.ini`, `DATA\SPLASH\%s.jpg` + `param.ini`, music `data/music/{menu,theme1..5,bonus}.ogg`, saves `record.dat` / `profile.dat` / `highscore.dat`, `main.pak`, `data/data.xml`, demo system (`*.dmo`, `record.dat`, `Invalid demo file.`, `test.map`), `vhw.dat` / `vhwb.dat` (hardware profile cache).
- **Gameplay class names (C++ RTTI)**: `cHero`, `cHeroControls`, `cMapHero`, `cCannon`, `cBombBird`, `cBullet`, `cFishWarrior`, `cWarrior`, `cEnemyUnit`, `cMine`, `cSpike`, `cTrap`, `cRollingStone`, `cLaunchStone`, `cElevator`, `cCheckpoint`, `cDynamicCoin`/`cStaticCoin`, `cJumpad`, `cWaterfall`, `cWaterPlane`/`cWaterMirror`/`cWaterCaustic`/`cWaterBorder`, `cSkewTile`, `cCloud`, `cBubble*`, `cParticleSystem`; menus/dialogs `CDialogBuyLevel`, `CDialogHighscore`, `CDialogOptions`, `CDialogControls`, `CDialogKeyChange`, `CDialogPlayer`, `CDialogExit`, `CMainMenu`, `CMapMenu`, `CShopMenu`, `CLoadLevel`, `CWinMenu`, `CFinalMenu`, `CLevelUp`, `CGameOver`, `cIntroSplash`; framework/gfx `ImageFont`, `SysFont`, `XMLParser`, `HTTPTransfer`, `DialogButton`, `ButtonWidget`, `ResourceManager` (`FontRes`/`SoundRes`/`ImageRes`).
- **Codecs/bundled libs**: zlib 1.1.3 (Mark Adler copyright), libpng (long error table incl. IHDR/PLTE zone errors), IJG JPEG (Thomas G. Lane 1998; `CCIR601 sampling not implemented yet`), TGA support (`cTGAImage`), `j2k-codec.dll` (JPEG2000, via `_J2K_*` imports), legacy DOS-era XMS/EMS error strings (origin not confirmed).
- **Localization/oddities**: icon resources language **1049 (Russian, ru-RU)**; manifest en-US (1033); UTF-16 update-check UI text; `PASSWORD.CPL`; fallback click sound `c:\windows\media\Windows XP Menu Command.wav`.

## 5. Interpretation & unknowns

- **Inference**: a story-driven Russian casual/arcade title built on the PopCap SexyAppFramework; rendering via dynamically-loaded DirectDraw/D3D8; audio via dynamically-loaded BASS (FMOD fallback); PopCap-style crash reporting and update checks; ~2 MB `.text` is mostly static CRT/STL/framework + game code.
- **Unknowns**: publisher/localizer not present in the binary (searched for Alawar/Reflexive/Big Fish/GameHouse/Steam/Pogo markers — none); exact game title not embedded in defined strings (resources are Russian, filename "Alex Gordon");
- **Caveats**: string inventory covers only Ghidra-defined string data; dynamic APIs are identified by loader-name strings, not import-table entries.

## Evidence (REA session)

| Observation | Evidence ID / reference |
|---|---|
| Session binding (Ghidra 12.1.4, PE, x86) | `binary_session` (target `425f60b1…`) |
| Overview: image base, segments, 6,863 procs, 2,716 strings | `ev_73781eb8a5727cc3c2709c7ce71f019a11bae6aa0e78514bf06a6056770f2468` |
| Full symbol table (53,002 entries, 235 external imports) | `ev_373202eec5977bd2b04683778a67f89298c279569ecd0c095c448e89e65c8fbb` (exported bundle: `/tmp/opencode/alexgordon-bundle.json`) |
| String inventory (2,716 strings) | `ev_a4961ae79ec0344692a5b568049892998e5450fda152e767d9df5d0130332a9e` |
| PE header + Rich header decode (read complete) | `ev_376132cad3c79da9495e877f9384bd6c066f8edb57370a856f75fad6644cc474` |
| Resource tree (6 RT_ICON sizes, RT_GROUP_ICON `IDI_MAIN_ICON`, RT_MANIFEST; lang 1049/1033) | `inspect_pe_resources` (portable) |
| BASS / DirectX / loader strings | `search_strings` / `list_strings` buckets |

*Nothing decompiled in this phase. Ghidra session remains open for follow-up (disassembly/pseudocode, dynamic loader analysis, game loop).*
