#!/usr/bin/env python3
"""
classify_classes.py -- Phase 1, step 2: classify the 207 RTTI classes and
finalize the class table.

Inputs: tools/class_table.json (build_class_table.py output), sexy/ source tree.
Outputs: tools/class_table_final.json, tools/class_table_final.md
"""
import json, re, subprocess, sys, struct
from collections import OrderedDict, Counter

T = json.load(open("tools/class_table.json"))
classes = T["classes"]

# ---- framework name set from the provided sexy/ tree (framework dir only)
def grep_names(root):
    names = set()
    rx = re.compile(r"^\s*(?:class|struct)\s+(?:SEXY_EXPORT\s+|SexyExport\s+)?([A-Za-z_][A-Za-z0-9_]*)")
    out = subprocess.run(["grep", "-rhE", r"^[ \t]*(class|struct)[ \t]+", root],
                         capture_output=True, text=True).stdout
    for line in out.splitlines():
        m = rx.match(line)
        if m:
            names.add(m.group(1))
    return names

fk = grep_names("sexy/source/SexyAppFramework")
demo = grep_names("sexy/source/demos")
print("framework class names:", len(fk), " demo class names:", len(demo))

LIBS = set()

def classify(name):
    base = name.split("::")[-1]
    if name.startswith("std::") or base in ("type_info", "_com_error"):
        return "Lib"
    if name.startswith("ImageLib::"):
        return "Lib"
    if base in fk:
        return "Sexy"
    if name.startswith("Sexy::"):
        return "Game?"   # in Sexy namespace but not in the 1.34 tree -> likely game
    return "Game?"

# ---- resolve name duplication: gather per-name instances
for k, c in classes.items():
    if c["category_hint"]: pass
    c["category"] = classify(k)

# ---- coverage scan: find all code-pointer runs in the vtable region
mem = json.load(open("/tmp/opencode/phase1_evidence.json"))
blob = b""
base = 0x5ed000
for rec in mem["records"]:
    if rec.get("operation") == "read_bytes":
        nr = rec["normalized_result"]
        if int(nr["address"], 16) == 0x5ed000:
            blob = bytes.fromhex(nr["bytes_hex"]); base = 0x5ed000
blob2 = b""
for rec in mem["records"]:
    if rec.get("operation") == "read_bytes":
        nr = rec["normalized_result"]
        if int(nr["address"], 16) == 0x5fd000:
            blob2 = bytes.fromhex(nr["bytes_hex"])
blob3 = b""
for rec in mem["records"]:
    if rec.get("operation") == "read_bytes":
        nr = rec["normalized_result"]
        if int(nr["address"], 16) == 0x60d000:
            blob3 = bytes.fromhex(nr["bytes_hex"])
full = blob + blob2 + blob3
FULLBASE = 0x5ed000
known = set()
for v in T["vtable_instances"]:
    for i in range(v["method_count"]):
        known.add(v["vftable"] + 4 * i)
    known.add(v["vftable"] - 4)

runs = []
i = 0
FULLLO, FULLHI = 0x401000, 0x5ED000
while i + 4 <= len(full):
    va = FULLBASE + i
    d = struct.unpack_from("<I", full, i)[0]
    if FULLLO <= d < FULLHI:
        # run boundary: start where previous dword was not a code ptr
        if va - 4 < FULLBASE or not (FULLLO <= struct.unpack_from("<I", full, i - 4)[0] < FULLHI):
            j = i
            while j + 4 <= len(full):
                dd = struct.unpack_from("<I", full, j)[0]
                if not (FULLLO <= dd < FULLHI): break
                j += 4
            runs.append((FULLBASE + i, (j - i) // 4))
            i = j
            continue
    i += 4
unknown_runs = [(hex(a), n) for a, n in runs if a not in known and not any(a - 4 <= k < a + 4 * n for k in known)]
print("total code-ptr runs in vtable region:", len(runs))
print("runs not accounted for by known vtables:", len(unknown_runs), unknown_runs[:10])

cats = Counter(c["category"] for c in classes.values())
print("category counts:", cats)
json.dump({"classes": classes, "framework_names": sorted(fk), "demo_names": sorted(demo),
           "unknown_runs": unknown_runs},
          open("tools/class_table_final.json", "w"), indent=1)
print("wrote tools/class_table_final.json")
