# Phase 3 handoff — loose files & game formats (DONE 2026-10-19)

Read this after `NOTES.md` §4/§5 and `recon/phase3_formats.md`. Everything below is from the
shipped binary (Ghidra) unless marked **inference**.

## Bottom line

- **No `.pak` exists.** `SexyAppBase::Init` 0x517d10 calls `AddPakFile("main.pak")` once
  (0x518040, string 0x6091d8); the file is absent, so `PakInterface::FOpen` 0x58a410 always
  falls back to `_fopen(originalName, mode)` for `"r"/"rb"/"rt"`. All 2,364 assets are loose
  files under `data/`.
- **No encryption / compression / custom packing.** Every container parses directly; no
  inflate/decrypt routine is called by any loader.
- Paths in game code are relative, backslash-separated (`DATA\MAPS\map%d-%d.map` @0x603fc0,
  `data\resources.dtm` @0x60130c, `data/data.xml` @0x5fffe4). Windows `fopen` resolves them
  against the process CWD.

## Formats (details + evidence in recon/phase3_formats.md)

| File | Entry point | Format |
|---|---|---|
| `data/data.xml` | `GameApp::Init` 0x47f7d0 → 0x516bf0 → `ParseResourcesFile` 0x4f8710 | framework ResourceManifest: 8 fonts, 135 sounds, 2 `SetDefaults`, **no images** |
| `*.ini` (82) | 0x48a3b0 / 0x48ffd0 / 0x48fe80 / 0x48ff20 / 0x4901a0 | `[section] key=value`, case-sensitive, `;` not special-cased |
| font `*.txt` (8) | `FontData::HandleCommand` 0x4d5f80 | `Define CharList/WidthList/RectList/OffsetList/Kerning*` |
| `Resources.dtm` | 0x48a5d0; blocks 0x48d670/0x48a790/0x48d210; entries 0x48d3e0 | 36-B header + A: 29-entry index over a **recursive module tree** (293 nodes, types MAIN/MENU/DLG/SPRITE/TEXT/BTN/UNKN), B: 170 image defs × 5 props, C: 290 CP1251 strings × 2 props |
| `Resources.xml` | not loaded | editor source of `Resources.dtm` (counts match) |
| `*.map` (51) | 0x40ab30 / 0x40b1d0 | `MAP_V3.0`, ver 4, 64-B header, name[128], W/H, N1 protos (`u16 typeId`), `N2a+N2b` objects (`u16 protoIndex`; N2a=non-200, N2b=type-200), N3 layer **pairs**; factory 0x40d460 maps type→class |
| `*.wrf` (51) | 0x404130 create/load, 0x404200 write, 0x4045e0 read | `u8 3` + i32 count + count × 21 B `{5 float, u8 flag}`; derived cache |
| `profile.dat` | 0x494e10 read, 0x495240 write | 28-B header `{count, name[20], recSize=0x6E0}` + count × 1760 B |
| `highscore.dat` | 0x495d70 read, 0x495e10 write | 0xF0 B = 10 × `{name[20], u32 score}`, sorted desc |
| `record.dat` | 0x495440 read only | flat 32-B records; **no writer in the binary** |
| `*.dmo` | framework demo code | SexyAppBase demo format; none shipped |
| `vhw.dat`/`vhwb.dat` | 0x4b66f0 | text driver-substring whitelist/blacklist; none shipped |
| `data.txt` | none | external `FullName/Length` listing; not game content |

- `.map` N2 objects reference an N1 prototype **by index**, not by type; the prototype's type id
  (10, 100, 200–214, 1001, 1101–1127) selects the class via factory 0x40d460 (all shipped classes
  named in `recon/phase3_formats.md` §3.5). Type 200 → `cInstance` (0x74 B) special path.
  N2a/N2b are exact tallies: N2a = #non-200, N2b = #type-200 (verified 51/51, 41,867/269,182).

## Block A of Resources.dtm — the useful new result

```
index record: { char name[24]; u32 offset; u32 size }        (29 records at hdr+3)
module:       { char name[24]; u32 type; u32 subTypeId;
                u16 propCount; u16 childCount;
                propCount × {u16 keyLen; u16 valLen; key; value};
                childCount × <module> }
```

- type: 0 MAIN, 1 MENU, 2 DLG, 3 SPRITE, 4 TEXT, 5 BTN, 6 UNKN.
- Factory `FUN_004945f0` 0x4945f0 selects the class; `FUN_0048d5a0` 0x48d5a0 recurses.
  MENU→`sMenu`, DLG→`sDialog`, TEXT→`sText`; SPRITE default `sSprite`, subtype 1 `sObjectBar`,
  3 `sSpriteOblako`, 4 `sSpriteWater`, 6 `cParticleInterface`, 7 `sSpriteHorde`,
  8 `sSpriteCaustic`, 9 `sSpriteWave`, 10 `sSpriteSkew`, 11 `sSpriteEyes`, 12 `cFishArea`,
  13 `cMapArrow`, 14 `cButtonGlow` (unused: 2 `sSpriteLeaf`, 5 `cEmitterInterface`,
  15 `cAnimSprite`); BTN default `sObjButton`, subtype 1 `sObjCheckbox`; UNKN default `sUnkn`,
  1 `sListBox`, 2 `sEditBox`; MAIN → `sMain` via 0x48fb40.
- `GameApp` ctor 0x47f2f0 loads `"Arcade"` **by name** through 0x48d6d0 and copies
  `sMain+0x60/+0x64` (800×600, from `_intXResolution`/`_intYResolution`) into its own
  +0xC0/+0xC4. `CBaseMenu`/`CBaseDialog` ctors 0x49f320/0x49e890 likewise load their named
  module (which builds the `sMenu`/`sDialog` tree via the factory).
- 28/29 index entries parse exactly; `Arcade`'s own record is 175 B (header+props only) and its
  28 children are the other index entries.

## Phase 4 pointers

- `GameApp` ctor 0x47f2f0 (loads `"Arcade"`, probes `test.map` at 0x47f499); `GameApp::Init`
  0x47f7d0 (manifest + save files).
- `sMain` 0x48fb40 (0xBC B), `CBaseMenu` 0x49f320, `CBaseDialog` 0x49e890 — first classes to
  reconstruct from the resource system (concrete `CMainMenu` etc. derive from `CBaseMenu`).
- Property dispatcher `FUN_0048b4a0` 0x48b4a0: `_strNameGame` @0x601358, `_intXResolution`
  @0x601380, `_intYResolution` @0x601390, … (field offsets in the decompilation).

## Still unknown (deferred, not blockers)

- `.map` 64-B header fields and per-class object body fields (Phase 9).
- `.wrf` flag byte meaning.
- `record.dat` record fields (no writer).
- `profile.dat` record fields beyond the leading name.
- Which code path consumes `undefined.tga` / `water_tex.jpg`.
