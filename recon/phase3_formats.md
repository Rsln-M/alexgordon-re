# Phase 3 — loose files and game formats

Target: `AlexGordon.exe` (SHA-256 `425f60b1…d767b`, image base 0x400000), shipped folder
`Alex Gordon v1.0.3 RUS/` (read-only). Framework baseline: `sexy133/` @ `b2daf5a` (1.33).

All claims below are from the binary unless marked **inference** or **unknown**. Function
addresses are Ghidra addresses. Evidence IDs are from this session.

**Key result: there is no `.pak` in the distribution.** All 2,364 assets under `data/` are loose
files; the PAK path is compiled in but always falls through to plain `fopen` (see §1).

---

## 0. Evidence index

| Topic | Key addresses | Evidence |
|---|---|---|
| PAK registration | `main.pak` @0x6091d8, `AddPakFile` 0x589c20, call site 0x518040 | `ev_d252f352…`, and AddPakFile xref read |
| `PakInterface::FOpen` | 0x58a410, `FixFileName` 0x58a300 | `ev_7efd5a57…`, `ev_a69a669b…`, `ev_c9a19c85…` |
| `GameApp::Init` → `data/data.xml` | 0x47f7d0 (call 0x47fa04 @0x5fffe4), `SexyAppBase::Init` 0x517d10 (call 0x47f7ff), `LoadResourceManifest` 0x516bf0, `ParseResourcesFile` 0x4f8710 | `ev_3ffc2837…`, `ev_714453e8…` |
| Image load + alpha mask | `ImageLib::GetImage` 0x5892b0, ext table 0x609b34, `"_"` 0x609b5c | `ev_2cd51d19…` |
| INI reader | 0x48a3b0 (whole file), 0x48ffd0 (get value), 0x48fe80 (find section), 0x48ff20 (find key), 0x4901a0 (get int), whitespace set 0x5fca18 | `ev_ca382ec4…`, `ev_190017c2…`, `ev_10f2fb01…`, `ev_2b865624…`, `ev_662ebb57…` |
| `Resources.dtm` | loader 0x48a5d0; block readers 0x48d670, 0x48a790, 0x48d210; entry parser 0x48d3e0 | `ev_e366c625…` |
| `.map` | loader 0x40ab30, section parser 0x40b1d0, whole-file reader 0x401850 | `ev_14f26417…`, `ev_a4438e26…`, `ev_bc4498f4…`, `ev_b8153071…` |
| `.wrf` | path builder 0x4040f0, load-or-create 0x404130, writer 0x404200, reader 0x4045e0 | `ev_66e4605d…`, `ev_49e72dad…`, `ev_85c77126…`, `ev_3880c397…` |
| `profile.dat` | reader 0x494e10, record ctor 0x495860, writer 0x495240 | `ev_1cd42668…`, `ev_533ed902…` |
| `highscore.dat` | reader 0x495d70, writer 0x495e10 | `ev_ad29de41…`, `ev_3bc30a46…` |
| `record.dat` | reader 0x495440 | `ev_79b58b61…` |
| `vhw.dat` / `vhwb.dat` | 0x4b66f0 | `ev_8cb29041…` |
| data.txt / profile.dat provenance | filesystem metadata | see §3.12 |

Note: `FontData::HandleCommand` 0x4d5f80 was verified in Phase 2; it is not re-queried here
(different Ghidra session), so no current evidence ID is attached.

---

## 1. How the game reads files (PAK vs loose files)

### 1.1 The PAK attempt

`SexyAppBase::Init` 0x517d10 calls `gPakInterface->AddPakFile("main.pak")` exactly once
(call site 0x518040; string `main.pak` @0x6091d8). `PakInterface::AddPakFile` 0x589c20 opens the
file; in this distribution **no `main.pak` exists anywhere** (verified by `find`), so the call
fails and the pak stays empty. No other `AddPakFile` call sites exist in the binary.

### 1.2 `PakInterface::FOpen` 0x58a410 — fallback to plain fopen

For read access modes (`"r"`, `"rb"`, `"rt"`):

1. `FixFileName` 0x58a300 builds a 256-byte lookup key: if the path starts `X:`, the current
   directory (with trailing `\`) is stripped case-insensitively; `/` and `\` collapse to one
   `\`; a `..` component removes the previous component; the rest is uppercased.
2. The key is looked up in the pak's record map. If present, a memory-backed `FILE*` wrapper for
   the pak entry is returned.
3. If not present: `_fopen(original_filename, mode)` is called — **the original path string, not
   the normalized key** (confirmed in the decompilation tail of 0x58a410).

Non-read modes go straight to `fopen`. Because the pak is empty, every game file open takes the
plain-`fopen` path.

### 1.3 Path convention

- Paths passed by game code are relative DOS paths with backslashes, e.g.
  - `DATA\MAPS\map%d-%d.map` @0x603fc0 (used by the level loader, xref 0x4a5ccf)
  - `DATA\STORY\story%d-%d.ini` @0x5ff9d8
  - `DATA\STORY\char.ini` @0x600064, `DATA\STORY\epilog0.ini` @0x604694
  - `DATA\SPLASH\param.ini` @0x600470
  - `data\objects\hero\cat.ini` @0x5fcd34, `data\sound\sound.ini` @0x600004
- `data/data.xml` @0x5fffe4 is the one mixed-slash path (forward slash).
- `fopen` resolves these against the process working directory, i.e. the folder containing
  `AlexGordon.exe` in a normal launch. The framework can `chdir(mChangeDirTo)` in
  `SexyAppBase::Init` (sexy133 `SexyAppBase.cpp:6097-6098`); whether this build sets
  `mChangeDirTo` was **not** traced (unknown, low impact: all shipped paths are exe-relative).
- On Windows the fallback `fopen` is case-insensitive, so the mix of `data\` and `DATA\` works.
  A reconstruction must preserve the exact strings only for byte fidelity, not for correctness.

### 1.4 Image loading and the `_name` alpha-mask convention

- `ImageLib::GetImage` 0x5892b0 (identified by behavior; matches `sexy133/source/ImageLib/ImageLib.cpp:1554`):

- splits directory / basename / extension (`rfind('.')`, `rfind('\\')`, `rfind('/')`);
- tries TGA 0x587bd0 (for `.tga` or no extension), JPEG 0x588c20 (for `.jpg` or none), PNG 0x587a40
  (`.png`/none), GIF 0x587d50 (`.gif`/none), J2K/JP2 0x588f20 (`.j2k`/`.jp2`/none). Note: the
  extension table at 0x609b34 is `".tga" 0x609b34, ".png" 0x609b3c, ".gif" 0x609b44, ".j2k"
  0x609b4c, ".jp2" 0x609b54`; the `.jpg` literal is separate at 0x6012fc (a pooled string next to
  `\TUTORIAL\`), and the JPEG branch compares against it (call sites 0x589464 TGA / 0x5894dc JPEG /
  0x589588 PNG / 0x589629 GIF / 0x5896d5+0x589772 J2K+JP2);
- when `lookForAlphaImage` is true, recursively loads `"<dir>_<base><ext>"` (prefix `_`, literal
  `"_"` @0x609b5c; recursion call site 0x58983f, second arg 0). **This build has no
  `<name>_` suffix fallback** — the 1.33 source has one (`ImageLib.cpp:1601-1603`) but the binary
  contains only the single recursive call, so the fork dropped it (framework deviation). Consistent
  with the data: 0 suffix-form files;
- if an alpha image is found and dimensions match, its low byte replaces the image's alpha channel
  (`gAlphaComposeColor` 0xFFFFFF path).

Data statistics (all of `data/`, case-insensitive sibling match):

| Mask extension | Base `.jpg` | Base `.tga` | Base `.gif` | Total |
|---|---:|---:|---:|---:|
| `.tga` | 762 | 19 | — | 781 |
| `.gif` | 47 | — | 78 | 125 |
| `.jpg` | 1 | — | — | 1 |

915 `_`-prefixed files total; 907 have a sibling base image; 8 have none
(`design1/decor/_tower_{mid,side}_{back,front}.tga`, `design6/_jumppad1.tga`,
`design6/decor/_jumppad2.tga`, `fx/_glow.gif`, `images/gamemenu/_oxygen_full.gif` — possibly
loaded with a base path built elsewhere, or unused). The suffix form (`<name>_.ext`) does **not**
occur in the data (0 files).

So the convention is generic (`_<name>.<ext>` next to `<name>.<any supported ext>`), not
"gif next to jpg"; the actual mix is mostly `name.jpg` + `_name.tga`, plus `name.gif` + `_name.gif`
for credits and fonts.

---

## 2. Inventory (see `recon/data_inventory.md`)

- 2,364 files under `data/`, 100,234,932 bytes (95.6 MiB).
- Extensions: jpg 950, tga 858, gif 215, ogg 146, ini 82, map 51, wrf 51, txt 8, xml 2, dtm 1.
- Root: `AlexGordon.exe` 2,297,856; `bass.dll` 92,216; `data.txt` 257,898;
  `profile.dat` 1,788.
- No `.pak`, no `.dmo`, no `highscore.dat`/`record.dat`/`vhw*.dat`.

---

## 3. Formats (simplest first)

### 3.1 `.ini` — 82 files (94.8 KiB)

**Reader** (custom, game code; not the framework's registry-based INI):

- `FUN_0048a3b0` 0x48a3b0 — reads the whole file (`rb`) into a heap buffer; caches the last file by
  name in `DAT_0062dc08` (64 chars), buffer `DAT_0062dc50`, size `DAT_0062dc4c`.
- `FUN_0048ffd0` 0x48ffd0 — `GetValue(section, key, out, outSize)` (filename passed in EAX in
  the decompilation): reloads if the filename changed,
  finds the section with `FUN_0048fe80`, finds the key with `FUN_0048ff20`, copies the value
  (whitespace-trimmed).
- `FUN_0048fe80` 0x48fe80 — scans for `[` … `]` at line level and compares the section name with
  `FUN_0048fe10` (case-sensitive, whitespace-tolerant compare; `FUN_0048fe10` compares the
  non-whitespace characters of the file text against the query string).
- `FUN_0048ff20` 0x48ff20 — scans the section body, stops at the next `[`, finds `=` before the
  next newline, compares the key with `FUN_0048fe10`, returns the pointer after `=`.
- `FUN_004901a0` 0x4901a0 — integer getter (`atol`).
- Whitespace class `DAT_005fca18` = `"\n\t\r "`; values end at CR/LF and are trimmed.

**Format**: plain INI. `[section]` lines, `key=value` lines, no quotes, no escapes, values may be
ints, floats, paths, font ids or text keys. Comment lines use `;` and occur only in
`data/objects/hippo/hippo.ini` (6 lines, e.g. `;[throw_delay]`); the parser does not special-case
`;` — a `;`-prefixed key simply never matches a lookup (harmless).

Representative usage (all cited strings are in the binary):

| File | Referenced at | Sections / keys |
|---|---|---|
| `data/game_menu.ini` (949 B) | 0x5ff9f4 | `[condition]`, `[scores]`, `[life]`, `[hit]`, `[level]`, `[oxygen]`, `[bonus]`, `[star]`: pixel layout (`x`, `y`, `*_x`, `*_y`), image names (`score`, `heart`, `bonus_board`), font ids (`FONT_GENERAL`) |
| `data/tutorial.ini` (385 B) | 0x5ffb84 | `[main]`, `[tips]`, `[tu_*]`: plate/text rects + `font=FONT_TUTORIAL` |
| `data/splash/param.ini` | 0x600470 | `[main] show_time=500 fade_time=1000`; `[back_color] red/green/blue` |
| `data/sound/sound.ini` | 0x600004 | one section per sound id (`[HERO_RUN0]`, `[HERO_RUN]`): `vol`, `pan`, `link0..N` chain |
| `data/objects/hero/cat.ini` | 0x5fcd34 | animation sections (`[run]`, `[walk]`, `[stand]`, …): `name` (tga path), `frames`, `time`, `sprx`, `spry` |
| `data/objects/ride_bomb/ride_bomb.ini` | 0x5fd7d4 | animation sections + `[default] bbx/bby/bbxs/bbys` + `[param]` resource paths |
| other `objects/*/*.ini` (39 total in `objects/`) | 0x5fcebc…0x5ff2f4 | per-object animations/params (fish, shark, dog, panda, archer, jumpad variants, …) |
| `data/story/char.ini` | 0x600064 | `[charN] name/image/ballon_x/ballon_y/text_*/align/intro_*/show_*/outro_*` |
| `data/story/story%d-%d.ini` | 0x5ff9d8 | `[n] char=… time=… text=…` (dialogue script) |
| `data/story/epilog0/1/2.ini` | 0x604694/0x6046ac/0x6046c4 | `[n] char/time/text` |
| `data/story/scene_*.ini` | `"%s_%d.ini"` @0x601158 | timeline syntax: `[cameraN] start_time/finish_time`, numbered sub-keys `(0)type=…`, `(0)x=…` |
| `data/objects/tutorial/tutorial.ini` | 0x5ff870 | animation sections for the tutorial character |

`.ini` files are found in: `story/` 38, `objects/` 39, `data/` 2, `tutorial/` 1, `splash/` 1,
`sound/` 1 (total 82).

### 3.2 `.txt` — font descriptors (8 files, 61.8 KiB, all `data/images/font/`)

Framework `Sexy::ImageFont` descriptor files (not game code; identified only). Files are
**ISO-8859-1/Windows-1251 single-byte, CRLF** (verified with `file` + raw bytes: the Cyrillic
CharList entries are `\xA7 \xC1 \xD1 …`, e.g. `'\xa7'`). Every file is a sequence of `Define`
commands parsed by `Sexy::FontData::HandleCommand` 0x4d5f80 (Phase 2; `DescParser` vtable
0x6082dc):

```
Define CharList   ( '0', '1', … );          // 8/8 files
Define WidthList  ( 35, 35, … );            // 8/8
Define RectList   ( (x,y,w,h), … );         // 8/8
Define OffsetList ( … );                    // 8/8
Define KerningPairs / Define KerningValues // 6/8 and 3/8
```

The matching `<name>.gif` is the glyph atlas and `_<name>.gif` its alpha mask, e.g.
`font/stage.txt` + `font/stage.gif` + `font/_stage.gif`.

The 8 names match the 8 `<Font>` entries in `data.xml` exactly (see 3.3).

### 3.3 `data/data.xml` — 7,270 B, UTF-8 BOM

Resource manifest for the framework's `ResourceManager`:

```xml
<ResourceManifest>
  <Resources id="Loading">
    <SetDefaults path="data/images" idprefix="FONT_"/>
    <Font id="GENERAL" path="font/PosterBodoniBT.txt"/>   (8 Font entries)
  </Resources>
  <Resources id="Game">
    <SetDefaults path="data/sound" idprefix="SOUND_"/>
    <Sound id="BUTTON" path="click_butt"/>                (135 Sound entries)
  </Resources>
</ResourceManifest>
```

- 8 `<Font>` (GENERAL, STAGE, STAGE_NAME, STAT_DARK, STAT_LIGHT, MESSAGE, TUTORIAL, STORY) →
  `data/images/font/*.txt`.
- 135 `<Sound>` → `data/sound/<path>.ogg` (path without extension).
- **No `<Image>` entries**: sprites are not registered here; they come from the `Resources.dtm`
  tables and hard-coded paths.

**Loader chain**: `GameApp::Init` 0x47f7d0 (override at vtable 0x600144 slot 49, verified by reading
the vtable) calls `SexyAppBase::Init` 0x517d10 at 0x47f7ff, then loads the save files in order:
`record.dat` 0x495440 → `profile.dat` 0x494e10 → `highscore.dat` 0x495d70, then creates the fade
object, then at 0x47fa04 calls `FUN_00516bf0` (SexyAppBase::LoadResourceManifest with a filename)
on `"data/data.xml"` @0x5fffe4, which calls `ResourceManager::ParseResourcesFile` 0x4f8710 (the
same function used by 1.33's no-argument `LoadResourceManifest`, but here with an explicit file —
framework deviation; see F-030). `ParseResourcesFile` allocates an `XMLParser` (0x4e94b0), opens
the file (0x4e9b70), requires the `ResourceManifest` root tag (error string @0x607d70/0x607d84),
then walks `<Resources>` groups, `<SetDefaults>` and the resource entries.

### 3.4 `Resources.xml` (120,331 B) and `Resources.dtm` (92,650 B)

**`Resources.xml`** is an editor source file (UTF-8): root `<MAIN_MODULE _strNameGame="Алекс
Гордон" _strCompany="DayTerium" _strVersion="v.1.0.3" _intXResolution="800"
_intYResolution="600" _strPathData="\data">` with module elements:
`MENU_MODULE` 11, `DLG_MODULE` 17, `SPRITE_MODULE` 129, `TEXT_MODULE` 66, `BTN_MODULE` 67,
`UNKN_MODULE` 2, `IMAGE_MODULE` 170, `STRING_MODULE` 290, `TEXTS_MODULE` 1, `PICTURES_MODULE` 1.
No string in the binary references `Resources.xml`, so it is **not** read at runtime
(**inference**: it is the source from which `Resources.dtm` was compiled — the counts match, see
below).

**`Resources.dtm`** is the runtime resource database, opened as `data\resources.dtm`
(string @0x60130c) by `FUN_0048a5d0` 0x48a5d0 (`fopen rb`). Structure (all validated by
`tools/parse_dtm.py`, exact byte coverage):

```
+0x00  u32 magic "DATA" (0x41544144)
+0x04  u32 0
+0x08  u32 0x24                      header size
+0x0C  u32 offsetA  +0x10 u32 countA (29 records × 32 B)
+0x14  u32 offsetB  +0x18 u32 sizeB
+0x1C  u32 offsetC  +0x20 u32 sizeC
```

- **Block A** (offset 91,722, 29×32 B): index records `{char name[24]; u32 offset; u32 size}`.
  The 29 entries tile the blob region `[0x24, 58,495)` **exactly** (58,459 B, no gaps).
  Names: `Arcade` (main module) + 11 `mn*` menus + 17 `dlg*` dialogs — exactly the
  `MAIN_MODULE` + `MENU_MODULE` (11) + `DLG_MODULE` (17) counts of `Resources.xml`.
  Lookup is by name (byte `strcmp` loop in `FUN_0048d6d0` 0x48d6d0): it reads the entry's
  blob, then dispatches on the `type` dword at blob `+0x18` and `subTypeId` at `+0x1c`
  through the factory `FUN_004945f0`. Type 0 is built directly as `sMain` (0xBC B,
  `FUN_0048fb40`) from its own record only; its 28 children are separate index entries
  loaded by name. For every other type the loader calls `FUN_0048d5a0` 0x48d5a0, which
  asks the factory for the class and then recursively builds `childCount` nodes starting
  after the property block (`blob + 0x24 + propBytes`).

  The blob region is a **recursive module tree** (fully parsed by `tools/parse_dtm.py`,
  validated on every entry):

  ```
  module record:
    char name[24]
    u32  type        0=MAIN 1=MENU 2=DLG 3=SPRITE 4=TEXT 5=BTN 6=UNKN
    u32  subTypeId   per-type class selector (see table below)
    u16  propCount
    u16  childCount
    propCount  × {u16 keyLen; u16 valLen; key; value}     (same framing as blocks B/C)
    childCount × <nested module record>
  ```

  - Node counts over the whole tree: MAIN 1, MENU 11, DLG 17, SPRITE 129, TEXT 66, BTN 67,
    UNKN 2 = **293 nodes**, exactly the `Resources.xml` module counts (no `IMAGE`/`STRING`
    nodes — those live in blocks B/C).
  - **Type → class** (`FUN_004945f0` 0x4945f0, the object factory the loader calls; the
    `subTypeId` dword at blob `+0x1c` is the second switch key):

    | type | class (alloc size) | subtype → class (alloc size) |
    |---|---|---|
    | 0 MAIN | `sMain` 0xBC (built by 0x48fb40, not by the factory) | — |
    | 1 MENU | `sMenu` 0x60 | — |
    | 2 DLG | `sDialog` 0x60 | — |
    | 3 SPRITE | `sSprite` 0xDC (default) | 1 `sObjectBar` 0x118, 2 `sSpriteLeaf` 0x108, 3 `sSpriteOblako` 0xF4, 4 `sSpriteWater` 0x10C, 5 `cEmitterInterface` 0x27C, 6 `cParticleInterface` 0x100, 7 `sSpriteHorde` 0x100, 8 `sSpriteCaustic` 0x15C, 9 `sSpriteWave` 0x120, 10 `sSpriteSkew` 0x198, 11 `sSpriteEyes` 0xF4, 12 `cFishArea` 0xE8, 13 `cMapArrow` 0xE4, 14 `cButtonGlow` 0x104, 15 `cAnimSprite` 0xE4 |
    | 4 TEXT | `sText` 0xB4 | — |
    | 5 BTN | `sObjButton` 0x10C (default) | 1 `sObjCheckbox` 0x110 |
    | 6 UNKN | `sUnkn` 0x60 (default) | 1 `sListBox` 0xB8, 2 `sEditBox` 0xAC |

    Note subtype 2 (`sSpriteLeaf`) is allocated 0x108 B by the factory but no shipped
    node uses it; subtypes 5 (`cEmitterInterface`, 0x27C B) and 15 (`cAnimSprite`,
    0xE4 B) are likewise unused. `subTypeId` maps to the XML `_subType` string:
    0 `NONE`; 1 `CHECKBOX`/`LISTBOX`/`PROGRESS BAR`; 2 `EDITBOX`; 3 `OBLAKA`;
    4 `WATER`; 6 `PARTICLE_PLANE`; 7 `FISH`; 8 `CAUSTIC`; 9 `WAVE`; 10 `SKEW`;
    11 `EYES`; 12 `ALTERNATIVE_FISH`; 13 `ARROW`; 14 `GLOW`.
  - Instance counts in the shipped tree: `sMain` 1, `sMenu` 11, `sDialog` 17,
    `sSprite` 88, `sObjectBar` 4, `sSpriteOblako` 6, `sSpriteWater` 3,
    `cParticleInterface` 1, `sSpriteHorde` 1, `sSpriteCaustic` 1, `sSpriteWave` 2,
    `sSpriteSkew` 13, `sSpriteEyes` 1, `cFishArea` 1, `cMapArrow` 2, `cButtonGlow` 6,
    `sText` 66, `sObjButton` 65, `sObjCheckbox` 2, `sListBox` 1, `sEditBox` 1.
  - Children are built by `FUN_0048d5a0` 0x48d5a0, which calls the factory
    `FUN_004945f0` per node and then recurses over `childCount` nodes starting at
    `+0x24 + propBytes`.
  - 28 of 29 index entries parse **exactly** to `offset+size`. The root `Arcade` entry's
    size (175 B) covers only its own header+6 properties; its 28 children are serialized
    inline and also have their own index entries (each of those parses exactly).
  - Example properties (`Arcade`): `_strNameGame=Алекс Гордон`, `_strCompany=DayTerium`,
    `_strVersion=v.1.0.3`, `_intXResolution=800`, `_intYResolution=600`, `_strPathData=\data`.
    The property dispatcher `FUN_0048b4a0` 0x48b4a0 maps `_strNameGame` @0x601358 → object
    `+0x68`, `_strCompany` @0x601368 → `+0xA0`, `_strVersion` @0x601374 → `+0x84`,
    `_intXResolution` @0x601380 → `+0x60`, `_intYResolution` @0x601390 → `+0x64`;
    `GameApp`'s ctor 0x47f2f0 copies `sMain+0x60/+0x64` into its own +0xC0/+0xC4
    (the 800×600 screen size).
  - Example child (`mnLoading` → `sprBack`): 9 properties `_intX`…`_subType`, values `0`,
    `800`, `loading_back`, `16777215`, `255`, `NORMAL`, `NONE`.
- **Block B** (offset 58,495, 13,941 B; loader `FUN_0048a790`): preamble 0x20 B, then
  `u16 @+0x20 = 5` properties per object and `u16 @+0x22 = 170` objects, then 850
  `{u16 len1; u16 len2; key[len1]; value[len2]}` entries (parser `FUN_0048d3e0`).
  170 = `IMAGE_MODULE` count. Example object:
  `key=loading_back, path=data\images\menu\loading_back.jpg, preload=1, column=1, row=1`.
- **Block C** (offset 72,436, 19,286 B; loader `FUN_0048d210`): same framing with
  `2` properties and `290` objects = `STRING_MODULE` count. Example:
  `key=lost_life, text=ВЫ ПОТЕРЯЛИ ЖИЗНЬ!`. Text is **cp1251**, not UTF-8.
- Block readers `FUN_0048d670` (32-byte index into `DAT_0062f23c`), `FUN_0048a790` (block B),
  `FUN_0048d210` (block C); entry parser `FUN_0048d3e0`; module lookup/loader `FUN_0048d6d0`.

So `.dtm` is a compiled resource database (module tree + image defs + localized strings), not a
compressed/encrypted format: there is no decompression or XOR anywhere in 0x48a5d0. The
`Resources.xml` tree is serialized structurally (same node types and property names); only
blocks B/C are flat per-object property lists.

### 3.5 `.map` — 51 files, 32.2 MiB (`data/maps/`)

Loader `FUN_0040ab30` 0x40ab30 (called from 0x4103d0); whole-file read by `FUN_00401850`
0x401850 (plain `fopen`), no PAK involvement. Section parser `FUN_0040b1d0` 0x40b1d0.
Validated on **all 51 files** by `tools/parse_map.py` (all parse to exact EOF):

```
+0x00  8   magic "MAP_V3.0"  (string @0x5efd88)
+0x08  1   version byte; loader requires > 3, all files = 0x04
+0x09  64  fixed header block, copied verbatim to the map object at +0x178
           (mostly zero; first dword varies: 1 (22 maps), 2 (2), 0x0B (5), 0x0D (8),
            and packed values such as 0x003C0101, 0x002D010B, 0x005A0102 (14 maps);
            semantics unknown — Phase 9)
+0x49  128 map name, NUL-padded ("untitled" in 49 files; "map3-2", "map3-5" in 2)
+0xC9  4   u32 W (e.g. 12800; range 890…20000)
+0xCD  4   u32 H (e.g. 3000; range 600…8000)
+0xD1  2   u16 N1
        ...  N1 records
       2   u16 N2a
       2   u16 N2b
        ...  N2a+N2b records
       2   u16 N3
        ...  N3 PAIRS of records  (= 2·N3 records, to EOF)
```

Record framing everywhere: `u32 size` (includes the 6-byte header), `u16 field`,
`size-6` bytes of body. The `field` is a **type id** in list N1, a **prototype index** in
list N2, and a record kind (`1` / `0xFFFF`) in the N3 pairs. Record sizes: list 1
212…279, list 2 44…215, layer records 60…26,588.

Loader semantics (from the decompilation of 0x40b1d0):

- **N1 list** — prototypes (`cProto`, vtable `cProto::vftable`; array at +0x88 with
  **0x14C-byte entries**): the record's u16 is the object **type id**, stored at `proto+4`.
  Type ids observed across all 51 maps: 10, 100, 200–214, 1001, and 1101–1127 (not every
  value is used: 1108, 1114, 1115, 1118, 1121, 1123, 1125 do not occur in the shipped maps,
  though the factory handles them). Bodies contain
  resource path strings, e.g. record 0 of `map1-1.map` is `size=244 type=201` with
  `DATA\DESIGN1\WATER\WATERBACK.JPG`, plus int16 arrays.
- **N2 list** — placed object instances, `N2a+N2b` records in **one interleaved stream**
  (object pointer array at +0xa0/+0xa4, count at +0xac). Each record's u16 is an **index
  into the N1 prototype array** (0 ≤ index < N1; checked on all 51 files). The referenced
  prototype's type id selects the class:
  - type **200** → `cInstance` (vtable 0x5efbac, 0x74 B), taken from a preallocated vector
    at map+0x94/+0x98 that is allocated with **N2b** entries;
  - any other type → constructed by factory `FUN_0040d460` 0x40d460 (table below), then
    initialized from the prototype.
  Both paths finish by calling the object's vtable slot 0x10 (`Read`) on the record body.
  **N2a = number of records whose prototype type ≠ 200; N2b = number whose type = 200** —
  exact on all 51 maps (totals 41,867 / 269,182). The counts are tallies, not contiguous
  sections: the record stream is interleaved.
- **N3 pairs** — layers (cLayer objects, 0x260 B, vtable `cDynamic` → `cLayer`): per iteration the
  loader reads record A (metadata, consumed by `FUN_0040e6a0`), then record B and passes the
  reader to `cLayer::Read` (vtable slot 0x10), then skips both. In the file the pairs are
  adjacent: `[type 1, 212 B][type 0xFFFF, name record]`, … The `0xFFFF` records carry a 32-byte
  layer name at body offset 30 (`sky`, `water`, `mirror`, `back`, `cloud1`, `cloud2`,
  `half_back1`, …). All 51 maps end exactly after the last pair.

Prototype type → class, from factory `FUN_0040d460` 0x40d460 (names come from the RTTI vtable
installed by each constructor; size in bytes; types not listed → `cDynamic`, 0x1C0):

```
  1    cLayer(0x260)        10   cOmni(0x1C0)        100  cFolder(0x1D4)
  200  cInstance(0x74) — special loader path, not via the factory
  201  cWaterPlane(0x224)   202  cWaterMirror       203  cWaterBorder
  204  cSkewTile(0x200)     205  cWaterfall(0x1D4)   206  cSpike(0x4EC)
  207  cTutorial(0x2C4)     208  cDestroySurface     209  cJumpadBack
  210  cBlinkLight          211  cMapPoint           212  cSecretTrigger
  213  cCloud               214  cEffectSource
  1001 cHero(0x10A4)
  1101 cElevator           1102 cJumpad            1103 cStaticCoin
  1104 cCheckpoint         1105 cEntrance          1106 cEntranceFlag
  1107 cWarrior            1108 cWayPoint          1109 cStair
  1110 cPressUnit          1111 cRollingStone      1112 cRollingBarell
  1113 cTrap               1114 cBullet            1115 cCannon
  1116 cBox                1117 cFallSurface       1118 cDynamicCoin
  1119 cFishWarrior        1120 cBubbleSource      1121 cBubble
  1122 cBombBird           1123 cLaunchStone       1124 cMine
  1125 cMapHero            1126 cLoseTrigger       1127 cWaterCaustic
```

The per-class record bodies are class-specific (Phase 9); the class split above is
container-level and code-confirmed.

Example (`map1-1.map`, 395,391 B): N1=128, N2a=462, N2b=3062, N3=39 (78 layer records).
Example layer names: sky, water, mirror, back, cloud1, cloud2, half_back1, …

The `.map` header does **not** contain a `.wrf` path; the sibling `.wrf` name is derived by
replacing the extension (`FUN_004040f0` 0x4040f0, immediate `0x6672772e` = `".wrf"`).

### 3.6 `.wrf` — 51 files, 175 KiB (`data/maps/`, one per `.map` + `map.wrf`)

Generated cache of per-map segments (loader `FUN_00404130` 0x404130, writer `FUN_00404200`
0x404200, reader `FUN_004045e0` 0x4045e0; whole-file reader 0x401850):

```
+0x00  u8  version/first byte (all shipped files: 3)
+0x01  i32 count
+0x05  count × 21 B records:
         float32 x1, y1, x2, y2, width(?)   (5 floats)
         u8      type/flag
```

- If the `.wrf` exists → read + parse; if missing → written from the in-memory segment vector
  (the writer emits the same 21-byte records). So `.wrf` is a **derived cache**, not authored
  content (**inference** supported by the create-if-missing branch).
- Validated on all 51 files (`tools/parse_wrf.py`): `size == 5 + 21*count`; total 8,534 records;
  counts 4…445. Flag histogram: 3×6391, 2×1455, 8×276, 1×204, 0×134, 7×36, 9×23, 6×15.
  Flag semantics **unknown**; values are not booleans.
- Example `map1-1.wrf`: first byte 3, count 124; record 0 = `(-6400, -1500, -6400, 1500, 3000)`
  flag 1 — coordinates on a map of 12800×3000, i.e. horizontal/vertical segment endpoints plus a
  third coordinate.

Do **not** infer the format from the extension (`wrf` could suggest "Warcraft"); the binary
defines it and it is specific to this game.

### 3.7 `.dmo` — framework demo recordings (none shipped)

Framework `SexyAppBase` demo record/replay, compiled in (strings `*.dmo` @0x609074, `%d.dmo`
@0x60907c, `Demo file not found: ` @0x60884c, `Invalid demo file.` @0x608864, version-mismatch
message @0x608878). Format per `sexy133/source/SexyAppFramework/SexyAppBase.cpp:544` (`ReadDemoBuffer`):

```
u32 fileID = 0x42BEEF78
u32 demoFormatVersion
u32 randSeed
u16 productVersionLen + char[...]
(v>=2) u32 markerListSize + markers
bit-packed input-command stream (demo commands, one bit stream per frame)
```

No `.dmo` file ships and nothing in the game folder triggers demo playback; treated as unused
framework functionality (no game-specific work needed).

### 3.8 `profile.dat` — 1,788 B, game root

- **Reader** `FUN_00494e10` 0x494e10: `strcpy("profile.dat")` → read whole file via 0x48a3b0 →
  copy 7 dwords (28 B) of header into `DAT_0062dbec` → require header dword 6 (`+0x18`) == 0x6E0 →
  iterate `count = header[0]` records at `buf + 0x1C + i*0x6E0`, each passed to `FUN_00495860`
  (allocates an entry, stores two dwords, then copies 1,760 B).
- **Writer** `FUN_00495240` 0x495240: `fopen(DAT_0062dce0="profile.dat","wb")`,
  `fwrite(&DAT_0062dbec, 1, 0x1C)` then each record's 0x6E0-byte payload.
- Structure:

```
+0x00  u32 count
+0x04  char name[20]        (current/last profile name, NUL padded; "ruslan" in the shipped file)
+0x18  u32 recordSize = 0x6E0
+0x1C  count × 1760-byte opaque profile records; record starts with the profile name
```

- Shipped file: count=1, name `ruslan`, recordSize 1760, 28+1760 = 1,788 ✓. The record begins with
  the NUL-padded name `ruslan`, followed by game state (floats 0.7/0.8, ints 3/-1, …); field-level
  layout **unknown** (Phase 5/6 when `cProfile` is reconstructed). mtime 2026-10-07 → a local save,
  not a shipped 2008 asset.

### 3.9 `highscore.dat` — not shipped (runtime save)

- **Reader** `FUN_00495d70` 0x495d70: `strcpy_s(name, "highscore.dat")`, zeroes the 0xF0-byte
  global `DAT_0062dfe0`, loads the whole file via 0x48a3b0 and `memcpy`s `fileSize` bytes into
  the global — the size is **not validated** (a larger file overflows the global).
- **Writer** `FUN_00495e10` 0x495e10: takes the current profile's score (`profile+0x34`) and name
  (`profile+8`), finds the first of the 10 slots whose score is 0 or ≤ the new score, shifts the
  tail down one slot, and rewrites the whole 0xF0-byte table (`fwrite(&DAT_0062dfe0,1,0xF0)`) only
  if an insertion happened.
- Structure: **10 entries × 24 B**, each `{char name[20]; u32 score}`; the table is kept sorted
  descending by `score`, empty slots are all zero.

### 3.10 `record.dat` — not shipped

- **Reader** `FUN_00495440` 0x495440: reads whole file via 0x48a3b0, `count = size >> 5`,
  `FUN_004955b0(count)` resizes the vector at `DAT_0062f8c8`, then `memcpy` of the whole file.
- Structure: flat array of **32-byte records** (`size` must be a multiple of 32); record fields
  **unknown**.
- **No writer exists in this binary**: the only reference to the global filename `DAT_0062dde0`
  is the loader itself (xref 0x49546d), and the only `"record.dat"` string references
  (0x49544f, 0x495463) are the loader's two `strcpy_s` calls. The file is read but never
  written — **inference**: dead/legacy path (or written by an external tool). Confirmed absent
  from the distribution.

### 3.11 `vhw.dat` / `vhwb.dat` — framework D3D card lists (not shipped)

`FUN_004b66f0` 0x4b66f0 (framework `D3DTester::IsSupportedCard`; matches
`sexy133/source/SexyAppFramework/D3DTester.cpp:578-611`):

- `fopen("vhwb.dat","r")` — blacklist: if the display-driver description contains any line
  (case-insensitive substring), D3D is rejected.
- `fopen("vhw.dat","r")` — whitelist; if absent, the default heuristic applies: driver year ≥ 2002,
  or description contains `nvidia`, `radeon`, or `ati `.
- Both files are plain text, one substring/pattern per line. Not shipped → default heuristic.

### 3.12 `data.txt` — 257,898 B, game root (external artifact)

- CRLF text: blank line, `FullName` … `Length`, `--------` … `------`, then one line per file
  with absolute Windows paths and byte sizes, e.g.
  `C:\Users\User\Desktop\Ruslan\Alex Gordon v1.0.3 RUS\data\data.xml   7270`.
- 2,368 lines = 1 blank + 2 header + 2,364 file lines + 1 trailing blank: exactly the `data/`
  inventory (root files are not listed).
- No string reference in the binary (`data.txt` does not occur), mtime 2026-10-08 → produced
  outside the game (by a tool or by hand). Not game content; **ignore for reconstruction**.

### 3.13 Leftover/unreferenced assets at `data/` top level

- `undefined.tga` (3,116 B, 2006), `water_tex.jpg` (10,894 B, 2006): no string reference in the
  binary → role **unknown** (possible D3D/test leftovers); leave as data.
- `Resources.xml` is likewise unreferenced by the binary (source/tool file, see 3.4).

---

## 4. Formats with no special encoding

The following are standard formats and were **not** reverse engineered (project rule 3):
`.tga`, `.jpg`, `.gif`, `.ogg` (146 streams + 7 music tracks), plus `bass.dll` (BASS audio
library, third-party).

No file in the distribution is XOR-ed, compressed or custom-packed; the only containers are
`.dtm`, `.map`, `.wrf`, `profile.dat`, `highscore.dat`, `record.dat` (the last three raw C
structs / arrays), all documented above.

---

## 5. Tools written this phase

| Tool | Purpose | Result |
|---|---|---|
| `tools/phase3_inventory.py` | folder/extension counts + largest files | `recon/data_inventory.md`, `tools/data_inventory.json` |
| `tools/parse_map.py` | MAP_V3.0 section walk + N2 prototype-index/N2a-N2b checks | all 51 maps exact EOF, index/split invariant holds → `recon/map_parse.jsonl` |
| `tools/parse_wrf.py` | `.wrf` size/record/flag validation | all 51 valid → `recon/wrf_parse.json` |
| `tools/parse_dtm.py` | `Resources.dtm` header/blocks/property + recursive module-tree parsing | exact block coverage, 28/29 module entries exact (+ root own-record) → `recon/dtm_parse.json` |

---

## 6. Open questions (formats)

1. `.map` 64-byte header block (offset 9): field meanings; semantics of the leading packed dwords.
2. `.map` per-class object body fields (each class's `Read`, vtable slot 0x10); the N1/N2
   class split itself is resolved (prototype index + type→class table above).
3. `.wrf` flag byte semantics (values 0,1,2,3,6,7,8,9) and the float-5 meaning.
4. `Resources.dtm` block A: the module tree, property encoding and type→class factory are
   decoded (types 0–6, subtype ids 0–15). Remaining: what the unused factory branches
   (sprite subtypes 2/5/15) were for, and the exact per-class `Read` property semantics
   (Phase 5/6).
5. `record.dat` 32-byte record fields (no writer, so no field names recoverable from save code).
6. `profile.dat` record fields beyond the leading name.
7. Meaning of `undefined.tga` / `water_tex.jpg` (no references).
