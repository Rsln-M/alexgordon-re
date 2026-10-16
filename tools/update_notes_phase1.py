#!/usr/bin/env python3
"""update_notes_phase1.py -- splice Phase 1 results into NOTES.md."""
import io, re, sys

notes = io.open("NOTES.md", encoding="utf-8").read()
rows = io.open("tools/class_table_rows.md", encoding="utf-8").read().rstrip("\n")

# --- 1. phase table row
notes = notes.replace(
    "| 1 | Class map from RTTI/vtables | NOT STARTED | | |",
    "| 1 | Class map from RTTI/vtables | DONE | 2026-10-16 | 207 classes, 243 vtables; table in §2 |",
)
notes = notes.replace(
    "| 2 | Framework diff against `sexy/` | NOT STARTED | | |",
    "| 2 | Framework diff against `sexy/` | NOT STARTED | | next; Phase 1 hints in §3 |",
)

# --- 2. class table body
sec2_new = """## 2. Class table (Phase 1 — recovered from RTTI/vtables)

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
%s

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

## 3. Framework diff (Phase 2)""" % rows
start = notes.index("## 2. Class table")
end = notes.index("## 3. Framework diff (Phase 2)")
notes = notes[:start] + sec2_new + notes[end + len("## 3. Framework diff (Phase 2)"):]

# --- phase-2 hint in section 3
notes = notes.replace(
    "| Sexy class / function | In `sexy/`? | Result (match / modified / absent) | Differences | Evidence |",
    "> Phase 2 hints from Phase 1: 1.34 `PakLib/PakInterface.h` is global-namespace and\n"
    "> matches the binary; binary `Sexy::Dialog` derives from `ButtonListener` (check\n"
    "> 1.34 `Dialog.h`); BASS + FMod + DSound backends all present.\n\n"
    "| Sexy class / function | In `sexy/`? | Result (match / modified / absent) | Differences | Evidence |",
)

# --- findings
f_new = """- [F-002] 207 polymorphic classes with MSVC RTTI recovered; 243 vtable instances / 243 COLs; 6,058 vtable slots (L,V,R) [high]
- [F-003] All 243 vtables resolve COL→TypeDescriptor to a labeled class; zero unresolved (L,R) [high]
- [F-004] 30 classes have secondary vtables (multiple inheritance), e.g. CBaseDialog family: primary(78 slots) + ButtonListener@136(7) + sListener@336(5); cGame/CMapMenu: +sListener@136(5) + cContext@160(23); Sexy::Dialog: +ButtonListener@136(7); SexyAppBase/GameApp: +DialogListener@4(2); sListBox: +sListener@96(5) (L,V,R) [high]
- [F-005] 10 classes have RTTI but no standalone vtable: PakInterfaceBase, Sexy::GraphicsState, cBaseStone, cHeroControls, cTransfer, cUnit, sButton, std::_Iosb<int>, std::codecvt_base, std::ctype_base (L,R) [high]
- [F-006] Composition: Game 127, Sexy 49, Lib 31 (L + `sexy/` tree) [high]
- [F-007] Game classes live inside namespace Sexy — same convention as the 1.34 demos (source: `sexy/source/demos/Demo3/Board.h`); framework vs game decided against the tree, not the namespace (source ref) [high]
- [F-008] sXxx UI toolkit (sListener/sObject/sUnkn/sMain/sDialog/sMenu/sButton/sObj*/sEditBox/sListBox/sText/sSprite/sObjectBar) absent from 1.34 tree → game code (category confidence medium) [medium]
- [F-009] `PakInterface`/`PakInterfaceBase` are global-namespace in the binary and in 1.34 `sexy/source/PakLib/PakInterface.h` (no namespace there) — layout matches (source ref) [high]
- [F-010] Tables before the first labeled vtable (0x5ed3d4 45 addrs, 0x5ed490 7 addrs) are NOT class vtables: no COL pointer at table-4 (reads 0), targets are mid-function labels / 0x10-stride thunk ray; no hidden RTTI classes remain (V, ev_ec5bc3a3dfb5450fc9e255af04af037e4c924df50444747507d247e3c3dcfebf, ev_f58669b71bc38d87edceb3bf4b6b675d0395bac834a2f622864883a840a2b5ad, ev_063aa0e73c62e2f174b423355d4adb84b8ff8583c10a90200b6336d8ce5fd59d, L) [medium-high]
- [F-011] Method counts: largest vtables are Sexy::GameApp and Sexy::SexyAppBase (97 slots), dialog family 78 slots; no empty vtables (V,R) [high]
- [F-012] cHero spot check: fresh Ghidra reads of COL/CHD/vtable match the offline walk byte-for-byte; 42 primary slots (ev_70442f03, ev_ee58ed2b, ev_8bddcb0b) [high]"""
notes = notes.replace(
    "- [F-001] Binary is MSVC 2005 C++, not packed, SexyAppFramework-based (recon report, evidence `ev_73781eb8...`) [high]",
    "- [F-001] Binary is MSVC 2005 C++, not packed, SexyAppFramework-based (recon report, evidence `ev_73781eb8...`) [high]\n" + f_new,
)

# --- inferences
notes = notes.replace(
    "- Win32 imports suggest HTTP crash reporting and an update check, no multiplayer hosting (recon report sec. 3).",
    "- Win32 imports suggest HTTP crash reporting and an update check, no multiplayer hosting (recon report sec. 3).\n"
    "- The non-vtable pointer tables at 0x5ed3d4/0x5ed490 etc. are CRT-internal dispatch/thunk tables (targets sit in the static-CRT tail of .text; base facts in F-010). [medium]\n"
    "- The sXxx toolkit classes predate or parallel the 1.34 Widget hierarchy (categorised Game; see F-008 footnote in §2). [medium]",
)

# --- open questions
notes = notes.replace(
    """1. Which SexyAppFramework version (or fork) does the game use?
2. Where is `main.pak` and what is its exact format?
3. Why do both BASS and FMOD backends exist? Which is used by default?
4. Is `data.txt` produced by the game, by a tool, or by the user?
5. Exact original game title and publisher (not present in strings).""",
    """1. Which SexyAppFramework version (or fork) does the game use? (Phase 1 data points:
   PakInterface global-scope matches 1.34; Widget/Dialog exist with extra bases;
   sXxx toolkit not in 1.34 — an older generation?)
2. Where is `main.pak` and what is its exact format?
3. Why do both BASS and FMOD backends exist? Which is used by default?
4. Is `data.txt` produced by the game, by a tool, or by the user?
5. Exact original game title and publisher (not present in strings).
6. What are the CRT-side tables at 0x5ed3d4 / 0x5ed490 exactly? (low priority; not classes)
7. Multi-vtable layout details for the dialog classes (adjustor thunks for
   ButtonListener@136 / sListener@336) — confirm in Phase 8.""",
)

# --- session log
notes = notes.rstrip("\n") + "\n| 2026-10-16 | Phase 1: RTTI/vtable class map. 207 classes (Game 127 / Sexy 49 / Lib 31), 243 vtable instances, 6,058 slots; per-class table in §2; tools/build_class_table.py, classify_classes.py, finalize_table.py; evidence bundle recon/phase1_evidence.json | Phase 2: framework diff vs `sexy/` (pin the framework version first) |\n"

io.open("NOTES.md", "w", encoding="utf-8").write(notes)
print("NOTES.md updated")
