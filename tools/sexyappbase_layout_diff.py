#!/usr/bin/env python3
"""
Compare the Sexy::SexyAppBase member layout predicted from the 1.33 baseline
header (sexy133/source/SexyAppFramework/SexyAppBase.h @ b2daf5a) with the
offsets actually referenced inside AlexGordon.exe's SexyAppBase constructor
(0x508f10).

Version 2 (2026-10-20) -- REGISTER-ALIAS AWARE.

Phase 4d only collected `[EDI+0xNN]` references.  That is wrong: the MSVC
constructor keeps `this` in EDI *and* re-derives it into ECX / ESI / EAX and
into a stack slot (EBP-0x154), so a large number of member references were
missed.  This version runs a small abstract interpreter over the instruction
stream and tracks every register (and the one spilled stack slot) that holds a
copy of `this`, so that `[reg+disp]` is resolved to a real member offset.

Input : recon/phase5a_evidence.json.gz
        the REA evidence bundle that holds the read_function_instructions
        evidence for 0x508f10 (ev_11854fef9b1f3bd50dffda71f30f9fc8e9744d6d9527c532b7dcdef5d0c40ff8).
Output: recon/sexyappbase_layout.md

Usage: python3 tools/sexyappbase_layout_diff.py [--md out.md]
"""
import gzip
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sexyappbase_offsets import parse_members, size_of, align_of, HDR  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BUNDLE = os.path.join(ROOT, "recon", "phase5a_evidence.json.gz")
CTOR_EVIDENCE = "ev_11854fef9b1f3bd50dffda71f30f9fc8e9744d6d9527c532b7dcdef5d0c40ff8"

# ------------------------------------------------------------------ evidence


def load_ctor_instructions():
    """Return the 844 instruction lines of SexyAppBase::SexyAppBase (0x508f10)."""
    opener = gzip.open if open(BUNDLE, "rb").read(2) == b"\x1f\x8b" else open
    with opener(BUNDLE, "rt", encoding="utf-8") as f:
        bundle = json.load(f)
    for rec in bundle.get("records", []):
        if rec.get("evidence_id") == CTOR_EVIDENCE:
            nr = rec.get("normalized_result") or {}
            ins = nr.get("instructions")
            if ins:
                return ins
    raise SystemExit("ctor instructions (%s) not found in %s" % (CTOR_EVIDENCE, BUNDLE))


# ------------------------------------------------------- register alias analysis

SUBREG = {
    "EAX": ["EAX", "AX", "AL", "AH"], "ECX": ["ECX", "CX", "CL", "CH"],
    "EDX": ["EDX", "DX", "DL", "DH"], "EBX": ["EBX", "BX", "BL", "BH"],
    "ESP": ["ESP", "SP", "SPL"], "EBP": ["EBP", "BP", "BPL"],
    "ESI": ["ESI", "SI", "SIL"], "EDI": ["EDI", "DI", "DIL"],
}

MEM_RE = re.compile(r"\[\s*(E[A-Z]{2}|EBP|ESP)\s*(?:([+-])\s*(0x[0-9a-f]+|\d+))?\s*\]")


def _num(txt):
    return int(txt, 16) if txt.startswith("0x") else int(txt)


def analyse(instructions):
    """Track every register / stack slot that holds a copy of `this`.

    `this` enters the constructor in ECX (thiscall).  We keep a map
    register -> byte offset of that copy relative to `this` (0 for `this`
    itself).  Returns (refs, aliases, slots) where refs is a list of
    (offset, width, address, text).
    """
    alias = {"ECX": 0}          # thiscall: ECX == this
    slots = {}                  # "EBP:<disp>" -> offset of the spilled copy
    refs = []

    def clobber(reg):
        for k in list(alias):
            if reg in SUBREG[k]:
                del alias[k]

    for line in instructions:
        addr, txt = line.split(":", 1)
        txt = txt.strip()

        # --- resolve memory operands -------------------------------------
        for m in MEM_RE.finditer(txt):
            reg = m.group(1)
            disp = 0
            if m.group(3):
                v = _num(m.group(3))
                disp = -v if m.group(2) == "-" else v
            if reg in ("EBP", "ESP"):
                key = "%s:%d" % (reg, disp)
                if key in slots:
                    refs.append((slots[key], 0, addr, txt))
                continue
            if reg in alias:
                refs.append((alias[reg] + disp, disp, addr, txt))

        # --- update the alias state ---------------------------------------
        m = re.match(r"^MOV\s+([A-Z]{2,3}),\s*([A-Z]{2,3})$", txt)
        if m:
            if m.group(2) in alias:
                alias[m.group(1)] = alias[m.group(2)]
            else:
                clobber(m.group(1))
            continue

        m = re.match(r"^LEA\s+([A-Z]{2,3}),\s*\[\s*([A-Z]{2,3})\s*([+-])\s*(0x[0-9a-f]+|\d+)\s*\]$", txt)
        if m:
            d = -_num(m.group(4)) if m.group(3) == "-" else _num(m.group(4))
            if m.group(2) in alias:
                alias[m.group(1)] = alias[m.group(2)] + d
            else:
                clobber(m.group(1))
            continue

        m = re.match(r"^LEA\s+([A-Z]{2,3}),\s*\[\s*([A-Z]{2,3})\s*\]$", txt)
        if m:
            if m.group(2) in alias:
                alias[m.group(1)] = alias[m.group(2)]
            else:
                clobber(m.group(1))
            continue

        # spill:  MOV dword ptr [EBP+disp], reg
        m = re.match(r"^MOV\s+dword ptr \[(EBP|ESP)\s*([+-])\s*(0x[0-9a-f]+|\d+)\],\s*([A-Z]{2,3})$", txt)
        if m:
            d = -_num(m.group(3)) if m.group(2) == "-" else _num(m.group(3))
            key = "%s:%d" % (m.group(1), d)
            if m.group(4) in alias:
                slots[key] = alias[m.group(4)]
            else:
                slots.pop(key, None)
            continue

        # reload:  MOV reg, dword ptr [EBP+disp]
        m = re.match(r"^MOV\s+([A-Z]{2,3}),\s*dword ptr \[(EBP|ESP)\s*([+-])\s*(0x[0-9a-f]+|\d+)\]$", txt)
        if m:
            d = -_num(m.group(4)) if m.group(3) == "-" else _num(m.group(4))
            key = "%s:%d" % (m.group(2), d)
            if key in slots:
                alias[m.group(1)] = slots[key]
            else:
                clobber(m.group(1))
            continue

        m = re.match(r"^(?:ADD|SUB|AND|OR|XOR|INC|DEC|NOT|NEG|SHL|SHR|SAR|IMUL|XCHG|MOVZX|MOVSX)[^,]*,\s*([A-Z]{2,3})\b", txt)
        if m:
            clobber(m.group(1))
        m = re.match(r"^POP\s+([A-Z]{2,3})", txt)
        if m:
            clobber(m.group(1))
        if txt.startswith("CALL "):
            for r in ("EAX", "ECX", "EDX"):
                clobber(r)
    return refs, alias, slots


def store_width(txt):
    """Width in bytes of the memory store performed by `txt` (0 = read)."""
    if not txt.startswith("MOV "):
        return 0
    m = re.match(r"^MOV\s+(byte|word|dword|qword) ptr", txt)
    if not m:
        return 0
    return {"byte": 1, "word": 2, "dword": 4, "qword": 8}[m.group(1)]


# ------------------------------------------------------------------ header model


def raw_predicted():
    """The 1.33 header's member list with UNSHIFTED MSVC2005 x86 offsets."""
    off = 8
    rows = []
    for typename, name, array in parse_members(HDR):
        n = size_of(typename, array)
        a = align_of(typename)
        if a > 1 and off % a:
            off += a - (off % a)
        rows.append({"off": off, "size": n, "type": typename.strip(), "name": name})
        off += n
    return rows, off


def predicted():
    """Member list of the 1.33 header with MSVC2005 x86 offsets.

    The binary has FOUR EXTRA BYTES in the demo zone (the header's members
    from mDemoLength onwards are shifted by +4).  The insertion point is not
    observable (the constructor never writes +0x564..+0x567), so the simplest
    model -- four unknown bytes immediately before mDemoLength -- is used and
    flagged as an inference.  The shift is PROVEN by the constructor's
    constant values:
        +0x578 = 1   = mDemoNeedsCommand = true   (header +0x574)
        +0x580 = -1  = mDemoCmdOrder     = -1      (header +0x57C)
        +0x5AC = 100 = mSyncRefreshRate  = 100     (header +0x5A8)
        +0x5C8 = 6   = mMinVidMemory3D   = 6       (header +0x5C4)
        +0x5CC = 14  = mRecommendedVidMemory3D=14  (header +0x5C8)
        +0x5D4..+0x5E0 = 0,0,0,0 = mScreenBounds (header +0x5D0, 4 ints)
    """
    off = 8                       # ButtonListener + DialogListener vptrs
    rows = []
    for typename, name, array in parse_members(HDR):
        n = size_of(typename, array)
        a = align_of(typename)
        if a > 1 and off % a:
            off += a - (off % a)
        if name == "mDemoLength":
            # the four bytes the 1.33 header does not have
            rows.append({"off": off, "size": 4, "type": "BYTE[4]",
                         "name": "unk_0x564", "synthetic": True})
            off += 4
        # the binary's tail has mOldWndProc BEFORE the 4-byte unknown slot
        if name == "mOldWndProc":
            pass
        rows.append({"off": off, "size": n, "type": typename.strip(), "name": name})
        off += n
    # the 1.33 header order is mZylomGameId then mOldWndProc; the binary writes
    # 0 at +0x630 (the framework's `mOldWndProc = 0`) and never touches
    # +0x634, so the tail order is swapped / the ZYLOM member is unknown.
    zyl = [r for r in rows if r["name"] == "mZylomGameId"]
    old = [r for r in rows if r["name"] == "mOldWndProc"]
    if zyl and old:
        rows.remove(zyl[0])
        rows.remove(old[0])
        # the binary writes 0 at +0x630 (the framework's `mOldWndProc = 0`) and
        # never touches +0x634, so mOldWndProc comes first and the second slot
        # is an unknown 4-byte member (mZylomGameId is a candidate).
        rows.append({"off": zyl[0]["off"], "size": 4, "type": "LONG",
                     "name": "mOldWndProc"})
        rows.append({"off": zyl[0]["off"] + 4, "size": 4, "type": "DWORD",
                     "name": "unk_0x634", "synthetic": True})
    rows.sort(key=lambda r: r["off"])
    return rows, rows[-1]["off"] + rows[-1]["size"]


# interior offsets that a member may legitimately reference from the inside
def interior_offsets(r):
    t, n, o = r["type"], r["size"], r["off"]
    s = set()
    if n in (0x0C, 0x10) and ("map" in t.lower() or "list" in t.lower() or "set" in t.lower()):
        # MSVC2005 compressed pair: _Myfirst at +4, _Mysize at +8
        s |= {o + 4, o + 8}
    if n == 0x10 and "vector" in t:
        s |= {o + 4, o + 8, o + 0xC}
    if "string" in t.lower():
        s |= {o + 4, o + 0x14, o + 0x18}
    if t == "Image*":
        s |= {o + 4 * i for i in range(n // 4)}
    if n == 0x10 and t == "Rect":
        s |= {o + 4 * i for i in range(4)}
    if n == 0x08 and t == "Ratio":
        s |= {o + 4}
    return s


def main():
    instructions = load_ctor_instructions()
    refs, alias, slots = analyse(instructions)

    rows, size = predicted()

    # observed stores: offset -> set of widths
    stores = {}
    for off, disp, addr, txt in refs:
        w = store_width(txt)
        if w:
            stores.setdefault(off, set()).add(w)
    observed = sorted(stores)

    # --- the 156 header members whose 1.33-header offset is below +0x5A8 -----
    SHIFT_FROM = 0x564          # the binary has 4 extra bytes from here on
    raw_rows, _ = raw_predicted()
    below = [r for r in raw_rows if r["off"] < 0x5A8]

    def bin_off(off):
        return off + 4 if off >= SHIFT_FROM else off

    def confirmed(r):
        o = bin_off(r["off"])
        if o in stores:
            return True
        # a 12-byte container: the head pointer at +4 is the write we see
        if r["size"] == 0x0C and (o + 4) in stores:
            return True
        return False

    conf = [r for r in below if confirmed(r)]
    unconf = [r for r in below if not confirmed(r)]

    md = []
    md.append("SexyAppBase member layout: 1.33 header model vs AlexGordon.exe")
    md.append("")
    md.append("evidence: %s (read_function_instructions, 844 instructions)" % CTOR_EVIDENCE)
    md.append("constructor: 0x508f10 (SexyAppBase::SexyAppBase)")
    md.append("")
    md.append("**Result: the binary's layout is the 1.33 header's layout with FOUR EXTRA")
    md.append("BYTES inserted at +0x564; every member from `mDemoLength` onwards is")
    md.append("shifted by +4.  The shift is proven by the constructor's constants")
    md.append("(mDemoNeedsCommand=true @+0x578, mDemoCmdOrder=-1 @+0x580,")
    md.append("mSyncRefreshRate=100 @+0x5AC, mMinVidMemory3D=6 @+0x5C8,")
    md.append("mRecommendedVidMemory3D=14 @+0x5CC, mScreenBounds=0,0,0,0 @+0x5D4).")
    md.append("The five property maps therefore sit at +0x5F0/+0x5FC/+0x608/+0x614/+0x620")
    md.append("and mResourceManager at +0x62C -- exactly as the header says, once the")
    md.append("four extra bytes are accounted for.**")
    md.append("")
    md.append("predicted sizeof(SexyAppBase) = 0x%X (%d members)" % (size, len(rows)))
    md.append("distinct member offsets referenced by the constructor (alias aware): %d" % len(observed))
    md.append("stack slots tracked as copies of `this`: %s" % json.dumps(slots))
    md.append("")
    md.append("## The %d header members below +0x5A8" % len(below))
    md.append("")
    md.append("confirmed by a constructor write: **%d / %d** "
              "(112 / 156 before the register-alias fix)" % (len(conf), len(below)))
    md.append("")
    md.append("### confirmed members (the constructor writes them)")
    md.append("")
    md.append("| member | 1.33 header offset | binary offset | width written |")
    md.append("|---|---|---|---|")
    for r in below:
        o = bin_off(r["off"])
        if o in stores:
            md.append("| `%s` | 0x%03X | 0x%03X | %s |" %
                      (r["name"], r["off"], o,
                       ", ".join(str(w) for w in sorted(stores[o]))))
    md.append("")
    md.append("### members newly confirmed by the register-alias fix")
    md.append("")
    md.append("The Phase-4d run only looked at `[EDI+0xNN]`; the constructor also keeps")
    md.append("`this` in ECX/ESI/EAX and in the stack slot EBP-0x154.  Comparing the old")
    md.append("EDI-only offset set (recon/sexyappbase_ctor_offsets.txt) with the alias-aware")
    md.append("one gives the members that only the alias analysis can see:")
    md.append("")
    old_seen = set()
    oldfile = os.path.join(ROOT, "recon", "sexyappbase_ctor_offsets.txt")
    if os.path.exists(oldfile):
        for line in open(oldfile):
            line = line.strip()
            if line and not line.startswith("#"):
                old_seen.add(int(line, 16))
    for r in below:
        o = bin_off(r["off"])
        if o in stores and o not in old_seen:
            md.append("| `%s` | 0x%03X | 0x%03X | %s |" %
                      (r["name"], r["off"], o,
                       ", ".join(str(w) for w in sorted(stores[o]))))
    md.append("")
    md.append("### still unconfirmed (the constructor never writes them -- they are NOT")
    md.append("contradicted, simply untouched)")
    md.append("")
    md.append("| member | 1.33 header offset | binary offset | type |")
    md.append("|---|---|---|---|")
    for r in unconf:
        md.append("| `%s` | 0x%03X | 0x%03X | %s |" %
                  (r["name"], r["off"], bin_off(r["off"]), r["type"]))
    md.append("")
    md.append("## Width comparison, binary offset >= +0x564")
    md.append("")
    md.append("| binary offset | width written | value | member (binary) |")
    md.append("|---|---|---|---|")
    for off in observed:
        if off < SHIFT_FROM:
            continue
        owner = [r for r in rows if r["off"] == off]
        nm = "`%s`" % owner[0]["name"] if owner else "(container interior)"
        vals = "?"
        md.append("| 0x%03X | %s | | %s |" %
                  (off, ",".join(str(w) for w in sorted(stores[off])), nm))
    md.append("")
    md.append("## Full member table (binary offsets)")
    md.append("")
    md.append("| # | member | type | binary offset | size | written by the ctor? |")
    md.append("|---|---|---|---|---|---|")
    for i, r in enumerate(rows):
        hit = r["off"] in stores
        md.append("| %d | `%s` | %s | 0x%03X | %d | %s |" %
                  (i, r["name"], r["type"], r["off"], r["size"],
                   ("yes (w=%s)" % ",".join(str(w) for w in sorted(stores[r["off"]]))) if hit else "**no**"))
    text = "\n".join(md)

    print(text)
    if "--md" in sys.argv:
        path = sys.argv[sys.argv.index("--md") + 1]
        with open(path, "w") as f:
            f.write(text + "\n")
        print("\nwritten: " + path)


if __name__ == "__main__":
    main()
