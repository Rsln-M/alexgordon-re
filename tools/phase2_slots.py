#!/usr/bin/env python3
"""
phase2_slots.py -- Phase 2 helper: for every class categorised Sexy in
tools/class_table_final.json, emit the full vtable slot address lists from
tools/class_table.json (Phase 1 RTTI walk; method_addrs).

Output: tools/phase2_slots.json
"""
import json

FINAL = json.load(open("tools/class_table_final.json"))
RAW = json.load(open("tools/class_table.json"))

# instance key: (vftable addr) -> method_addrs
inst = {}
for v in RAW["vtable_instances"]:
    if v.get("class"):
        inst.setdefault(v["vftable"], []).append(v)

out = {}
for cls, c in sorted(FINAL["classes"].items()):
    if c["category"] != "Sexy":
        continue
    entry = {"primary": None, "secondary": [], "direct_bases": c["direct_bases"]}
    for vi in c["all_vtable_instances"]:
        vft = vi["vftable"]
        recs = inst.get(vft, [])
        addrs = []
        for r in recs:
            addrs += r.get("method_addrs", [])
        slots = ["0x%x" % a for a in addrs]
        primary = vi["col_offset"] == 0 and vi["col_cdOffset"] == 0
        d = {"vftable": "0x%x" % vft, "methods": vi["methods"],
             "col_offset": vi["col_offset"], "col_cdOffset": vi["col_cdOffset"],
             "slots": slots, "slots_len_mismatch": len(slots) != vi["methods"]}
        if primary or entry["primary"] is None:
            entry["primary"] = d
        else:
            entry["secondary"].append(d)
    out[cls] = entry

json.dump(out, open("tools/phase2_slots.json", "w"), indent=1)

n_sex = len(out)
mism = [k for k, v in out.items() if v["primary"] and v["primary"]["slots_len_mismatch"]]
print("Sexy classes:", n_sex)
print("slot-count mismatches:", mism if mism else "none")
for k, v in out.items():
    p = v["primary"]
    nsec = " +%d sec" % len(v["secondary"]) if v["secondary"] else ""
    print("%-42s %s  %2d slots%s  bases=%s" % (
        k, p["vftable"] if p else "none", p["methods"] if p else 0, nsec,
        ",".join(v["direct_bases"]) or "-"))
