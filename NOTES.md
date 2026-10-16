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
| 1 | Class map from RTTI/vtables | NOT STARTED | | |
| 2 | Framework diff against `sexy/` | NOT STARTED | | |
| 3 | main.pak extractor + file formats | NOT STARTED | | |
| 4 | WinMain + app class | NOT STARTED | | |
| 5 | Simple game classes (coins, checkpoints, jumpads) | NOT STARTED | | |
| 6 | Hazards and enemies | NOT STARTED | | |
| 7 | cHero and controls | NOT STARTED | | |
| 8 | Menus and dialogs | NOT STARTED | | |
| 9 | Maps, world, water, particles | NOT STARTED | | |
| 10 | Build in Windows VM + verification | NOT STARTED | | |

Status values: `NOT STARTED` / `IN PROGRESS` / `DONE` / `BLOCKED`

## 2. Class table

Category: `Sexy` (framework), `Lib` (CRT/STL/zlib/libpng/jpeg, do not reverse), `Game` (reconstruct).
Status: `unseen` / `identified` / `reconstructed` / `verified`.
Confidence: high / medium / low.

| Class | Category | Vtable addr | Base class | Methods | Status | Confidence | Source file | Evidence |
|---|---|---|---|---|---|---|---|---|
| SexyAppBase | Sexy | | | | unseen | | | |
| cHero | Game | | | | unseen | | | |
| cHeroControls | Game | | | | unseen | | | |
| cMapHero | Game | | | | unseen | | | |
| cCannon | Game | | | | unseen | | | |
| cBombBird | Game | | | | unseen | | | |
| cBullet | Game | | | | unseen | | | |
| cFishWarrior | Game | | | | unseen | | | |
| cWarrior | Game | | | | unseen | | | |
| cEnemyUnit | Game | | | | unseen | | | |
| cMine | Game | | | | unseen | | | |
| cSpike | Game | | | | unseen | | | |
| cTrap | Game | | | | unseen | | | |
| cRollingStone | Game | | | | unseen | | | |
| cLaunchStone | Game | | | | unseen | | | |
| cElevator | Game | | | | unseen | | | |
| cCheckpoint | Game | | | | unseen | | | |
| cStaticCoin | Game | | | | unseen | | | |
| cDynamicCoin | Game | | | | unseen | | | |
| cJumpad | Game | | | | unseen | | | |
| cWaterfall | Game | | | | unseen | | | |
| cWaterPlane / cWaterMirror / cWaterCaustic / cWaterBorder | Game | | | | unseen | | | |
| cSkewTile | Game | | | | unseen | | | |
| cCloud | Game | | | | unseen | | | |
| cBubble* | Game | | | | unseen | | | |
| cParticleSystem | Game | | | | unseen | | | |
| cTGAImage | Game | | | | unseen | | | |
| cIntroSplash | Game | | | | unseen | | | |
| CMainMenu | Game | | | | unseen | | | |
| CMapMenu | Game | | | | unseen | | | |
| CShopMenu | Game | | | | unseen | | | |
| CLoadLevel | Game | | | | unseen | | | |
| CWinMenu / CFinalMenu / CLevelUp / CGameOver | Game | | | | unseen | | | |
| CDialogBuyLevel / Highscore / Options / Controls / KeyChange / Player / Exit | Game | | | | unseen | | | |

Add rows as Phase 1 discovers more classes. Do not delete rows.

## 3. Framework diff (Phase 2)

Likely framework version: **unknown**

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

## 6. Inferences (not yet verified)

- Win32 imports suggest HTTP crash reporting and an update check, no multiplayer hosting (recon report sec. 3).

## 7. Open questions / unknowns

1. Which SexyAppFramework version (or fork) does the game use?
2. Where is `main.pak` and what is its exact format?
3. Why do both BASS and FMOD backends exist? Which is used by default?
4. Is `data.txt` produced by the game, by a tool, or by the user?
5. Exact original game title and publisher (not present in strings).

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
| | | | | |

## 10. Session log

| Date | What was done | What is next |
|---|---|---|
| 2026-10-16 | Recon completed; notes file created | Phase 1: class map from RTTI |
