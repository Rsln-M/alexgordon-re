#!/usr/bin/env python3
"""
finalize_table.py -- Phase 1, step 3: apply final category overrides (with the
sexy/ tree as reference) and emit the phase table.

Overrides vs. the name-set heuristic (each justified by the reference tree):
  PakInterface, PakInterfaceBase           -> Sexy  (sexy/source/PakLib/PakInterface.h,
                                             global namespace in 1.34, matches binary)
  Sexy::ResourceManager::*Res              -> Sexy  (nested in ResourceManager.h)
  Sexy::D3DTester::TestException           -> Sexy  (nested in D3DTester.h)
Game-code judgement calls (recorded in NOTES.md):
  cFileImage, cTGAImage                    -> Game  (global-namespace TGA/file images,
                                             cited as game classes in recon)
"""
import json
from collections import OrderedDict, Counter

T = json.load(open("tools/class_table_final.json"))
cls = T["classes"]

OVERRIDE = {
    "PakInterface": "Sexy",
    "PakInterfaceBase": "Sexy",
    "Sexy::ResourceManager::BaseRes": "Sexy",
    "Sexy::ResourceManager::FontRes": "Sexy",
    "Sexy::ResourceManager::ImageRes": "Sexy",
    "Sexy::ResourceManager::SoundRes": "Sexy",
    "Sexy::D3DTester::TestException": "Sexy",
    "cFileImage": "Game",
    "cTGAImage": "Game",
}
for k, c in cls.items():
    if c["category"] in ("Game?",):
        c["category"] = "Game"
    if k in OVERRIDE:
        c["category"] = OVERRIDE[k]

print("final counts:", Counter(c["category"] for c in cls.values()))

multi = []
for k, c in cls.items():
    if len(c["all_vtable_instances"]) > 1:
        multi.append((k, [(hex(i["vftable"]), i["methods"], i["col_offset"], i["col_cdOffset"]) for i in c["all_vtable_instances"]]))
print("classes with multiple vtable instances (%d):" % len(multi))
for k, v in sorted(multi):
    print("  %-22s %s" % (k, v))

json.dump(T, open("tools/class_table_final.json", "w"), indent=1)

# ---- emit markdown rows
EV_LBL = "L"   # label inventory: ev_373202eec5977bd2b04683778a67f89298c279569ecd0c095c448e89e65c8fbb
EV_V   = "V"   # vtable bytes: ev_0f593dd1, ev_880b2282, ev_89bbcb40
EV_R   = "R"   # RTTI struct bytes: ev_221f6c9a
rows = []
for k in sorted(cls):
    c = cls[k]
    vts = c["all_vtable_instances"]
    if vts:
        v = vts[0]
        vt_s = "0x%x" % v["vftable"]
        if len(vts) > 1:
            vt_s += " (+%d)" % (len(vts) - 1)
        m_s = str(v["methods"])
    else:
        vt_s, m_s = "none", "-"
    bases = ", ".join(c["direct_bases"]) if c["direct_bases"] else ("none" if c["base_chain"] else "none")
    rows.append("| %s | %s | %s | %s | %s | identified | %s%s%s |" % (
        k, c["category"], vt_s, m_s, bases, EV_LBL, EV_V, EV_R))
open("tools/class_table_rows.md", "w").write("\n".join(rows) + "\n")
print("wrote tools/class_table_rows.md (%d rows)" % len(rows))
