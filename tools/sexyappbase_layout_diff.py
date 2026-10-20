#!/usr/bin/env python3
"""
Compare the Sexy::SexyAppBase member layout predicted from the 1.33 baseline
header (sexy133/source/SexyAppFramework/SexyAppBase.h @ b2daf5a) with the
offsets actually referenced inside AlexGordon.exe's SexyAppBase constructor
(0x508f10).

Input : recon/sexyappbase_ctor_offsets.txt  (offsets seen in the binary)
Output: a per-member table (predicted offset vs seen) and the FIRST
        divergence, i.e. the first predicted member whose start offset is not
        referenced by the binary while the members before it are.

Usage: python3 tools/sexyappbase_layout_diff.py [--md out.md]
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sexyappbase_offsets import parse_members, size_of, align_of, HDR  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN_OFFSETS = os.path.join(ROOT, "recon", "sexyappbase_ctor_offsets.txt")

# Members whose size the model cannot know from the header alone (they are
# framework classes whose definition lives in another header).
UNKNOWN_SIZE = {"Buffer", "CritSect"}


def predicted():
    off = 8          # ButtonListener + DialogListener vptrs
    rows = []
    for typename, name, array in parse_members(HDR):
        n = size_of(typename, array)
        a = align_of(typename)
        if a > 1 and off % a:
            off += a - (off % a)
        # The binary has FOUR bytes the header does not have, between
        # mWindowAspect (+0x5E4) and the first property map (+0x5F0).  The
        # shape (2 bools + 2 padding) is the same as the two
        # mAspectCorrect/mAspectNoStretch bools the personal fork added in
        # 2009-08-21 -- but the binary was linked in June 2008, so this is a
        # framework-revision difference, not that commit (F-058).
        if name == "mStringProperties":
            rows.append({"off": off, "size": 4, "type": "bool x2 [SYNTHETIC]",
                         "name": "mUnk_BoolPair (extra in the binary, names unknown)"})
            off += 4
        rows.append({"off": off, "size": n, "type": typename.strip(), "name": name})
        off += n
    return rows, off


def binary_offsets():
    seen = set()
    for line in open(BIN_OFFSETS):
        line = line.strip()
        if line.startswith("#") or not line:
            continue
        seen.add(int(line, 16))
    return seen


def main():
    rows, size = predicted()
    seen = binary_offsets()

    md = []
    md.append("| # | member (1.33 header) | type | predicted offset | size | referenced in the binary? |")
    md.append("|---|---|---|---|---|---|")
    first_div = None
    prev_ok = 0
    for i, r in enumerate(rows):
        hit = r["off"] in seen
        if not hit and first_div is None and prev_ok >= 10:
            first_div = (i, r)
        if hit:
            prev_ok += 1
        md.append("| %d | `%s` | %s | 0x%03X | %d | %s |" %
                  (i, r["name"], r["type"], r["off"], r["size"],
                   "yes" if hit else "**no**"))

    # binary offsets that are not a predicted member boundary
    boundaries = {r["off"] for r in rows}

    # offsets that a member may legitimately reference from the inside:
    #   containers  : the head word +0, the node pointer +4, the end pointer +8
    #   std::string : the inline buffer +0x04, _Size +0x14, _Res +0x18
    #   arrays      : every element
    interior = set()
    for r in rows:
        t = r["type"]
        n = r["size"]
        if n == 0x0C:                       # a std::map / std::list / std::set
            interior |= {r["off"] + 4, r["off"] + 8}
        elif n == 0x10 and "vector" in t:  # a std::vector
            interior |= {r["off"] + 4, r["off"] + 8, r["off"] + 0xC}
        if "string" in t.lower():
            interior |= {r["off"] + 4, r["off"] + 0x14, r["off"] + 0x18}
        if t == "Image*":                      # mCursorImages[13]
            interior |= {r["off"] + 4 * i for i in range(n // 4)}
        if n == 0x10:                          # Rect: 4 ints
            interior |= {r["off"] + 4 * i for i in range(4)}
        if n == 0x08:                          # Ratio: 2 ints
            interior |= {r["off"] + 4}
    extra = sorted(o for o in seen if o not in boundaries and o not in interior)
    unmatched = sorted(boundaries - seen - {r["off"] for r in rows if "SYNTHETIC" in r["type"]})

    out = []
    out.append("predicted sizeof(SexyAppBase) = 0x%X (%d members)" % (size, len(rows)))
    out.append("binary offsets referenced by the constructor: %d" % len(seen))
    out.append("")
    out.append("FIRST DIVERGENCE: the first binary offset that is neither a predicted")
    out.append("member start nor a legal interior offset of a predicted member:")
    out.append("  " + (" ".join("0x%x" % o for o in extra) if extra else "(none)"))
    out.append("")
    out.append("predicted member starts that the constructor does not touch: %d"
               % len(unmatched))
    out.append("  " + " ".join("0x%x" % o for o in unmatched))
    out.append("")
    out.append("binary offsets that are not a predicted member start: " +
               " ".join("0x%x" % o for o in sorted(seen - boundaries)))
    out.append("")
    out.extend(md)
    text = "\n".join(out)

    print(text)
    if "--md" in sys.argv:
        path = sys.argv[sys.argv.index("--md") + 1]
        with open(path, "w") as f:
            f.write(text + "\n")
        print("\nwritten: " + path)


if __name__ == "__main__":
    main()
