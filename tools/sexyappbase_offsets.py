#!/usr/bin/env python3
"""
Compute the MSVC 2005 (x86, static CRT) member offsets of Sexy::SexyAppBase
from the 1.33 baseline header (sexy133/source/SexyAppFramework/SexyAppBase.h,
commit b2daf5a) and compare them against the offsets observed in
AlexGordon.exe.

Usage:  python3 tools/sexyappbase_offsets.py
"""
import re
import sys

HDR = "/home/user/re/alexgordon/sexy133/source/SexyAppFramework/SexyAppBase.h"

# --- type sizes (MSVC 2005, i386, static CRT) --------------------------------
SIZES = {
    "bool": 1,
    "char": 1, "uchar": 1, "BYTE": 1, "unsigned char": 1, "signed char": 1,
    "short": 2, "ushort": 2, "unsigned short": 2, "WORD": 2,
    "int": 4, "uint": 4, "unsigned int": 4, "unsigned": 4,
    "long": 4, "ulong": 4, "unsigned long": 4,
    "DWORD": 4, "HRESULT": 4, "HANDLE": 4, "HCURSOR": 4, "HWND": 4,
    "HMODULE": 4, "HINSTANCE": 4, "LPARAM": 4, "WPARAM": 4, "UINT": 4,
    "BOOL": 4, "COLORREF": 4, "BOOL": 4,
    "float": 4, "size_t": 4, "intptr_t": 4,
    "double": 8, "int64": 8, "LONG64": 8,
    # std containers / strings (Phase 4 evidence F-051, F-052; Phase 4d)
    "std::string": 0x1C, "SexyString": 0x1C, "std::wstring": 0x1C,
    "MSG": 0x1C,          # Win32 MSG = 7 dwords
    "Buffer": 0x1C,       # ByteVector (0x10) + 3 ints
    "Rect": 0x10,         # 4 ints
    "Ratio": 0x08,        # 2 ints
    "CritSect": 0x18,     # CRITICAL_SECTION (24 B)
    # std containers / strings (Phase 4 evidence F-051, F-052; Phase 4d)
    "std::list": 0x0C, "std::map": 0x0C, "std::set": 0x0C, "std::vector": 0x10,
    "int-array": 4,
}

# typedefs from SexyAppBase.h that are containers
CONTAINER_TYPEDEFS = {
    "WidgetSafeDeleteList": 0x0C, "MemoryImageSet": 0x0C, "DialogMap": 0x0C,
    "DialogList": 0x0C, "WindowsMessageList": 0x0C, "StringVector": 0x10,
    "HandleToIntMap": 0x0C, "SharedImageMap": 0x0C, "StringSexyStringMap": 0x0C,
    "StringStringMap": 0x0C, "StringWStringMap": 0x0C, "StringBoolMap": 0x0C,
    "StringIntMap": 0x0C, "StringDoubleMap": 0x0C, "StringStringVectorMap": 0x0C,
    "StringList": 0x0C, "StringVectorList": 0x0C, "DemoMarkerList": 0x0C,
}

# string-like typedefs
STRING_TYPEDEFS = {"SexyString": 0x1C}


def parse_members(path):
    """Yield (typename, declarator) for each non-static data member."""
    text = open(path, "r", encoding="latin-1").read()
    # cut everything before the SexyAppBase class body
    start = text.index("class SexyAppBase : public ButtonListener")
    body_start = text.index("{", start)
    # find the matching close brace
    depth = 0
    i = body_start
    while i < len(text):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                break
        i += 1
    body = text[body_start + 1:i]

    # strip comments
    body = re.sub(r"/\*.*?\*/", " ", body, flags=re.S)
    body = re.sub(r"//[^\n]*", " ", body)

    out = []
    # one declaration per line in this header (verified by inspection)
    for raw in body.split("\n"):
        line = raw.strip()
        if not line:
            continue
        if line.startswith(("public:", "private:", "protected:", "friend",
                            "virtual", "static", "typedef", "//")):
            continue
        if "(" in line or ")" in line:      # member functions / macros
            continue
        if line.endswith("{"):              # inline function body
            continue
        m = re.match(r"^([A-Za-z_][A-Za-z0-9_:<>\s\*&]*?)\s+([A-Za-z_][A-Za-z0-9_]*)\s*(\[[^\]]*\])?\s*(=[^;]*)?;\s*$", line)
        if not m:
            continue
        typename = m.group(1).strip()
        name = m.group(2)
        array = m.group(3)
        out.append((typename, name, array))
    return out


ENUM_CONSTANTS = {"NUM_CURSORS": 13}

def align_of(typename):
    t = typename.strip()
    if t.endswith("*"):
        return 4
    if t in ("char", "uchar", "BYTE", "unsigned char", "signed char", "bool"):
        return 1
    if t == "double":
        return 8
    return 4


def size_of(typename, array):
    t = typename.strip()
    t = re.sub(r"\bconst\b", "", t).strip()
    t = re.sub(r"\bvolatile\b", "", t).strip()
    if array:
        n = array.strip("[]").strip()
        if n in ENUM_CONSTANTS:
            n = ENUM_CONSTANTS[n]
        else:
            try:
                n = int(n)
            except ValueError:
                n = 1
        return size_of(t, None) * n
    if t.endswith("*"):
        return 4
    if t in CONTAINER_TYPEDEFS:
        return CONTAINER_TYPEDEFS[t]
    if t in STRING_TYPEDEFS:
        return STRING_TYPEDEFS[t]
    if t in SIZES:
        return SIZES[t]
    if t.startswith("std::") and ("<" in t):
        # any other instantiation of a standard container
        return 0x10
    if t.startswith("Sexy::") or t[0].isupper():
        # unknown framework class: pointer-sized class objects (alt. guess)
        return 4 if t not in ("Buffer", "CritSect") else SIZES[t]
    return 4


def main():
    members = parse_members(HDR)
    # class SexyAppBase : public ButtonListener, public DialogListener
    # (SexyAppBase.h:122) -> two vptrs before the first member.
    off = 8
    rows = []
    for typename, name, array in members:
        n = size_of(typename, array)
        a = align_of(typename)
        if a > 1 and off % a:
            off += a - (off % a)
        # The binary carries ONE more 12-byte std::map member than the header,
        # between mWindowAspect and mResourceManager (Phase 4d, F-058: six
        # container interiors at +0x5E8/+0x5F4/+0x600/+0x60C/+0x618/+0x624).
        if name == "mResourceManager":
            rows.append((off, 0x0C, "std::map [SYNTHETIC]",
                         "mUnk_Map (extra in the binary, name unknown)"))
            off += 0x0C
        rows.append((off, n, typename, name))
        off += n
    size = off

    # observed in AlexGordon.exe
    anchors = {
        0x08: "mRandSeed", 0x0C: "mCompanyName", 0x28: "mFullCompanyName",
        0x44: "mProdName", 0x60: "mTitle", 0x7C: "mRegKey",
        0xC0: "mWidth", 0xC4: "mHeight", 0xF0: "mNoSoundNeeded",
        0xF1: "mWantFMod", 0x320: "mWidgetManager",
        # SexyAppBase::SexyAppBase (0x508f10) observed stores
        0x338: "<store 0x338>", 0x360: "<store 0x360>", 0x364: "<store 0x364>",
        0x37C: "<string +0x37c>", 0x398: "<string +0x398>",
        0x3F0: "<string +0x3f0>", 0x600: "<store 0x600>",
        0x604: "<store 0x604>", 0x60C: "<store 0x60c>",
    }
    by_off = {r[0]: r for r in rows}

    print("parsed %d members, computed sizeof = 0x%X (%d)" % (len(rows), size, size))
    print()
    print("anchor check (computed vs binary):")
    for o, name in sorted(anchors.items()):
        r = by_off.get(o)
        if r is None:
            prev = [x for x in rows if x[0] <= o]
            near = prev[-1] if prev else None
            print("  0x%03X %-18s MISS  (inside/near %s)" %
                  (o, name, "%s+%d 0x%03X" % (near[3], o - near[0], near[0]) if near else "?"))
        else:
            print("  0x%03X %-18s HIT   %s %s" % (o, name, r[2], r[3]))

    if "-v" in sys.argv:
        print()
        for o, n, t, nm in rows:
            print("0x%03X  %3d   %-28s %s" % (o, n, t, nm))


if __name__ == "__main__":
    main()