#!/usr/bin/env python3
"""
phase2_vtable_compare.py -- Phase 2: structural vtable comparison.

Loads tools/class_table.json (Phase 1 RTTI walk, method_addrs) and:
  1. writes tools/phase2_worklist.txt : every Sexy class with full slot list
  2. prints, for each (derived, base) pair, the override map: which base
     slots the derived class replaces (different pointer) and which slots
     are new in the derived vtable (index >= base slot count).
Pointer equality is reliable here: MSVC reuses the exact function address
for non-overridden inherited virtuals.
"""
import json

RAW = json.load(open("tools/class_table.json"))
FINAL = json.load(open("tools/class_table_final.json"))

# vftable addr -> method_addrs (primary instances only where duplicated)
inst = {}
for v in RAW["vtable_instances"]:
    if not v.get("class"):
        continue
    key = (v["class"], v["vftable"])
    inst[key] = v

def slots(cls):
    c = FINAL["classes"].get(cls)
    if not c or not c["all_vtable_instances"]:
        return None
    v = c["all_vtable_instances"][0]           # primary (offset 0)
    return inst[(cls, v["vftable"])]["method_addrs"]

PAIRS = [
    ("Sexy::Widget", "Sexy::WidgetContainer"),
    ("Sexy::WidgetManager", "Sexy::WidgetContainer"),
    ("Sexy::ButtonWidget", "Sexy::Widget"),
    ("Sexy::Dialog", "Sexy::Widget"),
    ("Sexy::DialogButton", "Sexy::ButtonWidget"),
    ("Sexy::SysFont", "Sexy::Font"),
    ("Sexy::ImageFont", "Sexy::Font"),
    ("Sexy::MemoryImage", "Sexy::Image"),
    ("Sexy::DDImage", "Sexy::MemoryImage"),
    ("Sexy::DSoundManager", "Sexy::SoundManager"),
    ("Sexy::DSoundInstance", "Sexy::SoundInstance"),
    ("Sexy::BassMusicInterface", "Sexy::MusicInterface"),
    ("Sexy::FModMusicInterface", "Sexy::MusicInterface"),
    ("Sexy::FontData", "Sexy::DescParser"),
    ("Sexy::SingleDataElement", "Sexy::DataElement"),
    ("Sexy::ListDataElement", "Sexy::DataElement"),
    ("Sexy::ResourceManager::FontRes", "Sexy::ResourceManager::BaseRes"),
    ("Sexy::ResourceManager::ImageRes", "Sexy::ResourceManager::BaseRes"),
    ("Sexy::ResourceManager::SoundRes", "Sexy::ResourceManager::BaseRes"),
    ("PakInterface", "PakInterfaceBase"),
]

print("Slots are method pointers at vtable[N + 4*i]; index 0 = first slot.")
print()
for d, b in PAIRS:
    ds, bs = slots(d), slots(b)
    if ds is None or bs is None:
        print("%-42s vs %-34s : MISSING SLOTS" % (d, b))
        continue
    n = min(len(ds), len(bs))
    over = [i for i in range(n) if ds[i] != bs[i]]
    identical = [i for i in range(n) if ds[i] == bs[i]]
    print("%-42s vs %-34s" % (d, b))
    print("   derived slots=%d base slots=%d" % (len(ds), len(bs)))
    print("   overridden base slots: %s" % (over if over else "none"))
    print("   inherited(unchanged)  : %s" % (identical if identical else "none"))
    if len(ds) > len(bs):
        print("   NEW slots %d..%d" % (len(bs), len(ds) - 1))
    elif len(ds) < len(bs):
        print("   ** fewer slots than base: -%d" % (len(bs) - len(ds)))

with open("tools/phase2_worklist.txt", "w") as f:
    f.write("Sexy-class vtable slot lists (primary where multiple), Phase 2\n")
    f.write("source: tools/class_table.json method_addrs (Phase 1 evidence)\n\n")
    for cls in sorted(FINAL["classes"]):
        c = FINAL["classes"][cls]
        if c["category"] != "Sexy":
            continue
        f.write("== %s  (vtables: %s)\n" % (cls, ", ".join(
            "0x%x[%d]" % (v["vftable"], v["methods"]) for v in c["all_vtable_instances"]) or "none"))
        for vi in c["all_vtable_instances"]:
            addrs = inst.get((cls, vi["vftable"]), {}).get("method_addrs", [])
            for i, a in enumerate(addrs):
                f.write("   [%2d] 0x%x\n" % (i, a))
print("\nwrote tools/phase2_worklist.txt")
