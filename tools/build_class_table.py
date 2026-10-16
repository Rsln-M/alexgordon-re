#!/usr/bin/env python3
"""
build_class_table.py -- Phase 1: reconstruct the C++ class hierarchy of
AlexGordon.exe from MSVC RTTI data (Ghidra-labeled vftables/COL/CHD/BCD/TD).

Inputs (evidence-produced, not hand-edited):
  /tmp/opencode/phase1_evidence.json    read_bytes records for the vtable and
                                        RTTI structure regions (REA session)
  /tmp/opencode/alexgordon-bundle.json  recon list_names bundle: full symbol
                                        inventory (Ghidra labels)

Model (MSVC x86, VC8 /GR layout):
  vtable V:      [COL ptr @ V-4][method slots @ V ...]
  COL  (20 B):   {sig, offset, cdOffset, pTypeDescriptor, pClassHierarchyDescriptor}
  CHD  (16 B):   {sig, attributes, numBaseClasses, pBaseClassArray}
  BCA  (4*N B):  N pointers to BaseClassDescriptor
  BCD  (24 B):   {pTypeDescriptor, numContainedBases, mdisp, pdisp, vdisp, attributes}
  TD:            {vftable(of type_info), spare, char name[]}  (name inline)

Output: tools/class_table.json  (machine-readable)
        tools/class_table.md    (phase report table, human-readable)
"""
import json, re, struct, sys
from collections import OrderedDict, defaultdict

EVID = "/tmp/opencode/phase1_evidence.json"
BUNDLE = "/tmp/opencode/alexgordon-bundle.json"
OUT_JSON = "tools/class_table.json"
OUT_MD = "tools/class_table.md"

TEXT_LO, TEXT_HI = 0x401000, 0x5ED000   # .text per recon bundle (binary_overview)

# ---------------------------------------------------------------- memory image
def load_memory():
    d = json.load(open(EVID))
    mem = {}          # va -> bytes
    ev_by_va = {}     # va -> evidence id
    for rec in d["records"]:
        if rec.get("operation") != "read_bytes":
            continue
        nr = rec["normalized_result"]
        va = int(nr["address"], 16)
        raw = bytes.fromhex(nr["bytes_hex"])
        assert nr["returned_bytes"] == len(raw)
        assert nr["complete"] is True, "incomplete read"
        mem[va] = raw
        ev_by_va[va] = rec["evidence_id"]
    return mem, ev_by_va

def read_u32(mem, va):
    for base, blob in mem.items():
        if base <= va and va + 4 <= base + len(blob):
            return struct.unpack_from("<I", blob, va - base)[0]
    return None

def read_u32_many(mem, va, n):
    out = []
    for i in range(n):
        v = read_u32(mem, va + 4 * i)
        if v is None:
            break
        out.append(v)
    return out

# ---------------------------------------------------------------- label tables
def load_labels():
    d = json.load(open(BUNDLE))
    names = d["records"][0]["normalized_result"]
    ind = {"vftable": [], "meta_ptr": [], "col": [], "chd": [], "bca": [], "td": [], "bcd": []}
    for n in names:
        if not isinstance(n, dict) or not isinstance(n.get("value"), str):
            continue
        v, a = n["value"], n["address"]
        if not a.startswith("0x"):
            continue
        a = int(a, 16)
        if v.endswith("::vftable"):
            ind["vftable"].append((v[:-len("::vftable")], a))
        elif v.endswith("::vftable_meta_ptr"):
            ind["meta_ptr"].append((v[:-len("::vftable_meta_ptr")], a))
        elif v.endswith("::RTTI_Complete_Object_Locator"):
            ind["col"].append((v[:-len("::RTTI_Complete_Object_Locator")], a))
        elif v.endswith("::RTTI_Class_Hierarchy_Descriptor"):
            ind["chd"].append((v[:-len("::RTTI_Class_Hierarchy_Descriptor")], a))
        elif v.endswith("::RTTI_Base_Class_Array"):
            ind["bca"].append((v[:-len("::RTTI_Base_Class_Array")], a))
        elif v.endswith("::RTTI_Type_Descriptor"):
            ind["td"].append((v[:-len("::RTTI_Type_Descriptor")], a))
        elif "::RTTI_Base_Class_Descriptor_at_(" in v:
            cls = v.split("::RTTI_Base_Class_Descriptor_at_(")[0]
            ind["bcd"].append((cls + " | " + v.split("_at_(", 1)[1], a))
    return ind, d["records"][0]["evidence_id"]

# ---------------------------------------------------------------- RTTI walk
def walk(mem, labels):
    td_addr2name = {a: n for n, a in labels["td"]}
    vf_sorted = sorted(set(a for _, a in labels["vftable"]))
    col_label_addrs = {a for _, a in labels["col"]}

    vtables = []      # one per vtable instance
    for name, v in labels["vftable"]:
        colp = read_u32(mem, v - 4)
        rec = {"label_name": name, "vftable": v, "col_ptr_at_minus4": colp}
        if colp is None:
            rec["error"] = "no COL pointer data"
            vtables.append(rec); continue
        rec["col_label_match"] = colp in col_label_addrs
        sig, off, cdoff, ptd, pchd = (read_u32_many(mem, colp, 5) + [None]*5)[:5]
        rec["col"] = {"address": colp, "signature": sig, "offset": off,
                      "cdOffset": cdoff, "pTD": ptd, "pCHD": pchd}
        rec["class"] = td_addr2name.get(ptd, None)
        chd = read_u32_many(mem, pchd, 4) if pchd else []
        rec["chd"] = {"address": pchd, "signature": chd[0] if len(chd)>0 else None,
                      "attributes": chd[1] if len(chd)>1 else None,
                      "numBaseClasses": chd[2] if len(chd)>2 else None,
                      "pBCA": chd[3] if len(chd)>3 else None}
        num = rec["chd"]["numBaseClasses"] or 0
        p = rec["chd"]["pBCA"]
        rec["bases"] = []
        if p:
            for bcdp in read_u32_many(mem, p, num):
                btd, ncb, mdisp, pdisp, vdisp, attrs = (read_u32_many(mem, bcdp, 6) + [None]*6)[:6]
                rec["bases"].append({
                    "bcd": bcdp, "pTD": btd, "name": td_addr2name.get(btd, "UNRESOLVED"),
                    "numContainedBases": ncb, "mdisp": struct.unpack("<i", struct.pack("<I", mdisp or 0))[0] if mdisp is not None else None,
                    "pdisp": struct.unpack("<i", struct.pack("<I", pdisp or 0))[0] if pdisp is not None else None,
                    "vdisp": struct.unpack("<i", struct.pack("<I", vdisp or 0))[0] if vdisp is not None else None,
                    "attributes": attrs})
        # method slots: scan until next vtable/meta start or non-text pointer
        nxt = None
        for a in vf_sorted:
            if a > v:
                nxt = a; break
        limit = min(nxt - 4 if nxt else v + 4*128, v + 4*128)
        methods = 0
        addrs = []
        while v + 4*(methods+1) <= limit:
            ptr = read_u32(mem, v + 4*methods)
            if ptr is None or not (TEXT_LO <= ptr < TEXT_HI):
                break
            addrs.append(ptr); methods += 1
        rec["method_count"] = methods
        rec["method_addrs"] = addrs
        vtables.append(rec)
    return vtables

def resolve_anchors(mem, labels):
    """Per class: own CHD + base list -> base class names (walk own hierarchy)."""
    td_addr2name = {a: n for n, a in labels["td"]}
    chd_by_cls = {}
    for n, a in labels["chd"]:
        chd_by_cls.setdefault(n, []).append(a)
    out = {}
    for cls, addrs in chd_by_cls.items():
        for chdaddr in addrs:
            sig, attr, num, pbca = (read_u32_many(mem, chdaddr, 4) + [None]*4)[:4]
            bases = []
            if pbca:
                for bcdp in read_u32_many(mem, pbca, num or 0):
                    btd, ncb, mdisp, pdisp, vdisp, attrs = (read_u32_many(mem, bcdp, 6) + [None]*6)[:6]
                    bases.append({"bcd": bcdp, "name": td_addr2name.get(btd, "UNRESOLVED"),
                                  "numContainedBases": ncb,
                                  "mdisp": struct.unpack("<i", struct.pack("<I", mdisp or 0))[0],
                                  "pdisp": struct.unpack("<i", struct.pack("<I", pdisp or 0))[0],
                                  "vdisp": struct.unpack("<i", struct.pack("<I", vdisp or 0))[0]})
            out.setdefault(cls, []).append({"chd": chdaddr, "attributes": attr,
                                            "numBaseClasses": num, "bases": bases})
    return out

def direct_bases(anchors):
    """Compute direct base classes: b is direct iff no other ancestor c has b among its ancestors."""
    anc = {}
    for cls, hs in anchors.items():
        h = hs[0]
        anc[cls] = [b["name"] for b in h["bases"][1:]] if h["bases"] else []
    out = {}
    for cls, a in anc.items():
        direct = []
        for b in a:
            if b == cls:
                continue
            contained_in_other = False
            for c in a:
                if c == b or c == cls:
                    continue
                if b in anc.get(c, []):
                    contained_in_other = True
                    break
            if not contained_in_other:
                direct.append(b)
        out[cls] = direct
    return out

def classify(names, sexy_root="sexy"):
    """Heuristic: Sexy framework vs game vs library, cross-checked against sexy/ tree."""
    import subprocess, os
    found = {}
    # build a set of class names declared in the sexy tree
    cmd = ["grep", "-rhoE",
           r"class[ \t]+([A-Za-z_][A-Za-z0-9_]*)[ \t]*[:{]", sexy_root]
    try:
        txt = subprocess.run(cmd, capture_output=True, text=True).stdout
        for line in txt.splitlines():
            m = re.match(r"class\s+([A-Za-z_][A-Za-z0-9_]*)", line)
            if m:
                found[m.group(1)] = True
    except Exception:
        pass
    out = {}
    for n in names:
        base = n.split("::")[-1]
        if n.startswith("std::") or base in ("type_info", "_com_error"):
            out[n] = "Lib"
        elif n.startswith("ImageLib::"):
            out[n] = "Lib"
        elif base in found:
            out[n] = "Sexy?"
        else:
            out[n] = "Game?"
    return out, found

def main():
    mem, ev_by_va = load_memory()
    labels, inv_ev = load_labels()
    print("mem chunks:", {hex(k): len(v) for k, v in mem.items()})
    print("label counts:", {k: len(v) for k, v in labels.items()})

    vtables = walk(mem, labels)
    anchors = resolve_anchors(mem, labels)
    dmap = direct_bases(anchors)

    ok = [v for v in vtables if v.get("class")]
    print("vtables:", len(vtables), "resolved:", len(ok))
    bad = [v for v in vtables if not v.get("class")]
    for v in bad[:5]:
        print("  unresolved:", v["label_name"], hex(v["vftable"]), v.get("error"), v.get("col"))

    all_cls = sorted(set([v.get("class") for v in vtables if v.get("class")]) | set(anchors.keys()))
    cat, found = classify(all_cls)
    from collections import Counter
    print("categories:", Counter(cat.values()))

    # group
    classes = OrderedDict()
    for cls in all_cls:
        vt = [v for v in vtables if v.get("class") == cls]
        prim = None
        secon = []
        for v in vt:
            c = v.get("col", {})
            if c.get("offset") == 0 and c.get("cdOffset") == 0:
                prim = v
            else:
                secon.append(v)
        if prim is None and vt:
            prim = vt[0]; secon = vt[1:]
        classes[cls] = {
            "category_hint": cat.get(cls, "?"),
            "vtable_primary": prim["vftable"] if prim else None,
            "primary_methods": prim["method_count"] if prim else None,
            "primary_col": prim.get("col", {}).get("address") if prim else None,
            "all_vtable_instances": [{"vftable": v["vftable"], "methods": v["method_count"],
                                      "col_offset": v.get("col", {}).get("offset"),
                                      "col_cdOffset": v.get("col", {}).get("cdOffset")} for v in vt],
            "own_chd": anchors.get(cls, [{}])[0].get("chd"),
            "base_chain": [b["name"] for b in anchors.get(cls, [{}])[0].get("bases", [])][1:],
            "direct_bases": dmap.get(cls, []),
            "bases_detail": anchors.get(cls, [{}])[0].get("bases", []),
        }

    json.dump({"vtable_instances": vtables, "classes": classes,
               "evidence": {"inventory": inv_ev, "mem_chunks": ev_by_va}},
              open(OUT_JSON, "w"), indent=1)
    print("wrote", OUT_JSON)
    # quick md table (category refined later by hand)
    lines = ["| Class | Category | Vtable | Methods | Direct base(s) | Base chain (RTTI order) |",
             "|---|---|---|---|---|---|"]
    for cls, c in classes.items():
        vts = ", ".join("0x%x(%d)" % (i["vftable"], i["methods"]) for i in c["all_vtable_instances"]) or ""
        lines.append("| %s | %s | %s | %s | %s | %s |" % (
            cls, c["category_hint"], vts if len(c["all_vtable_instances"]) > 1 else ("0x%x" % c["vtable_primary"] if c["vtable_primary"] else ""),
            c["primary_methods"], ", ".join(c["direct_bases"]), " < ".join(c["base_chain"])))
    open(OUT_MD, "w").write("\n".join(lines) + "\n")
    print("wrote", OUT_MD)

if __name__ == "__main__":
    main()
