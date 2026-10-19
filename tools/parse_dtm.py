#!/usr/bin/env python3
"""Validate the Resources.dtm container (loader FUN_0048a5d0 @0x48a5d0).

Header: 9 little-endian dwords
  0: magic "DATA" (0x41544144)
  1: 0
  2: 0x24 (header size)
  3,4: block A offset, block A count (records of 32 bytes)
  5,6: block B offset, block B size
  7,8: block C offset, block C size

Block A record: char name[24]; u32 offset; u32 size
  -> entries tile the blob region [0x24, blockB) exactly (verified).

Block A blob = recursive module tree (same module names/types as Resources.xml):
    char name[24]
    u32  type         (0 MAIN, 1 MENU, 2 DLG, 3 SPRITE, 4 TEXT, 5 BTN, 6 UNKN;
                       FUN_004945f0 switches on this dword)
    u32  subTypeId    (per-type enum, FUN_004945f0 switches on this dword for
                       types 3/5/6; matches the XML `_subType` string)
    u16  propCount
    u16  childCount
    propCount  x { u16 lenKey, u16 lenVal, char key[lenKey], char val[lenVal] }
    childCount x <same module record, recursively>
  Verified: 28/29 top-level modules consume their (offset,size) exactly. The root
  "Arcade" entry's size (175 B) covers only its own header+props; its 28 child
  modules are serialized inline (so a recursive parse runs to the end of the blob
  region) and each child also has its own block-A entry. The loader can therefore
  address any menu/dialog directly. The per-node u32 field is an object subtype id
  that matches the XML `_subType` attribute (0 = none).

Block B/C: 0x20-byte preamble, then
  u16 @+0x20 = number of properties per object (5 for B, 2 for C)
  u16 @+0x22 = number of objects
  then object_count * prop_count entries of
      { u16 len1, u16 len2, char key[len1], char value[len2] }
  (reader FUN_0048d3e0 @0x48d3e0). Verified to consume each block exactly.

Usage: python3 tools/parse_dtm.py            (writes recon/dtm_parse.json)
"""
import json
import struct

PATH = "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS/data/Resources.dtm"
OUT = "/home/user/re/alexgordon/recon/dtm_parse.json"

MODULE_TYPES = {0: "MAIN", 1: "MENU", 2: "DLG", 3: "SPRITE", 4: "TEXT",
                5: "BTN", 6: "UNKN"}

# FUN_004945f0 @0x4945f0: type/subtype -> class (vtable installed by the ctor).
# Type 0 (root) is special-cased in FUN_0048d6d0 and built by FUN_0048fb40 (sMain).
CLASS_MAP = {
    1: "sMenu",
    2: "sDialog",
    4: "sText",
    5: {1: "sObjCheckbox"},              # default: sObjButton
    6: {1: "sListBox", 2: "sEditBox"},   # default: sUnkn
    3: {1: "sObjectBar", 2: "sSpriteLeaf", 3: "sSpriteOblako",
        4: "sSpriteWater", 5: "cEmitterInterface", 6: "cParticleInterface",
        7: "sSpriteHorde", 8: "sSpriteCaustic", 9: "sSpriteWave",
        10: "sSpriteSkew", 11: "sSpriteEyes", 12: "cFishArea",
        13: "cMapArrow", 14: "cButtonGlow", 15: "cAnimSprite"},
}
DEFAULT_CLASS = {1: "sMenu", 2: "sDialog", 3: "sSprite", 4: "sText",
                 5: "sObjButton", 6: "sUnkn"}


def class_for(mtype, subtype):
    if mtype == 0:
        return "sMain"
    m = CLASS_MAP.get(mtype)
    if isinstance(m, dict):
        return m.get(subtype, DEFAULT_CLASS.get(mtype))
    # factory default branch (unknown type) allocates sSprite
    return m or "sSprite"


def parse_module(buf, pos):
    start = pos
    name = buf[pos:pos + 24].split(b"\0")[0].decode("cp1251", "replace")
    pos += 24
    mtype = struct.unpack_from("<I", buf, pos)[0]
    pos += 4
    subtype = struct.unpack_from("<I", buf, pos)[0]
    pos += 4
    nprop, nchild = struct.unpack_from("<HH", buf, pos)
    pos += 4
    props = []
    for _ in range(nprop):
        l1, l2 = struct.unpack_from("<HH", buf, pos)
        pos += 4
        k = buf[pos:pos + l1].decode("cp1251", "replace")
        pos += l1
        v = buf[pos:pos + l2].decode("cp1251", "replace")
        pos += l2
        props.append((k, v))
    own_end = pos
    kids = []
    for _ in range(nchild):
        kid, pos = parse_module(buf, pos)
        kids.append(kid)
    return {
        "name": name,
        "type": MODULE_TYPES.get(mtype, mtype),
        "type_id": mtype,
        "class": class_for(mtype, subtype),
        "subTypeId": subtype,
        "props": props,
        "children": kids,
        "start": hex(start),
        "own_end": hex(own_end),
        "end": hex(pos),
        "own_size": own_end - start,
        "size": pos - start,
    }, pos


def parse_objects(buf, off, size):
    prop_count = struct.unpack_from("<H", buf, off + 0x20)[0]
    obj_count = struct.unpack_from("<H", buf, off + 0x22)[0]
    pos = off + 0x24
    end = off + size
    objs = []
    for _ in range(obj_count):
        props = []
        for _ in range(prop_count):
            l1, l2 = struct.unpack_from("<HH", buf, pos)
            pos += 4
            k = buf[pos:pos + l1].decode("cp1251", "replace")
            pos += l1
            v = buf[pos:pos + l2].decode("cp1251", "replace")
            pos += l2
            props.append((k, v))
        objs.append(props)
    return {
        "prop_count": prop_count,
        "object_count": obj_count,
        "parsed_bytes": pos - off,
        "block_size": size,
        "exact": pos == end,
        "first3": objs[:3],
        "last1": objs[-1:],
    }


def main():
    buf = open(PATH, "rb").read()
    hdr = struct.unpack_from("<9I", buf, 0)
    out = {
        "path": PATH,
        "size": len(buf),
        "magic": buf[:4].decode(),
        "hdr_dwords": [hex(x) for x in hdr],
        "blockA_off": hdr[3],
        "blockA_count": hdr[4],
        "blockA_end": hdr[3] + hdr[4] * 32,
        "blockB_off": hdr[5],
        "blockB_size": hdr[6],
        "blockC_off": hdr[7],
        "blockC_size": hdr[8],
    }
    a = []
    for i in range(hdr[4]):
        r = buf[hdr[3] + 32 * i: hdr[3] + 32 * i + 32]
        name = r[:24].split(b"\0")[0].decode("cp1251", "replace")
        o, s = struct.unpack_from("<II", r, 24)
        a.append({"name": name, "offset": o, "size": s})
    out["blockA_records"] = [{"name": x["name"], "offset": hex(x["offset"]),
                              "size": x["size"]} for x in a]
    out["blockA_names"] = [x["name"] for x in a]
    covered, gaps, prev = 0, [], 0x24
    for x in a:
        if x["offset"] != prev:
            gaps.append((hex(prev), hex(x["offset"])))
        covered += x["size"]
        prev = x["offset"] + x["size"]
    out["blockA_tiling"] = {"covered": covered, "region": hdr[5] - 0x24,
                            "gaps": gaps, "end": hex(prev),
                            "blockB_off": hex(hdr[5])}

    modules = []
    for x in a:
        m, end = parse_module(buf, x["offset"])
        m["exact"] = (end == x["offset"] + x["size"])
        m["own_exact"] = (int(m["own_end"], 16) == x["offset"] + x["size"])
        modules.append(m)
    out["blockA_modules"] = modules
    out["blockA_exact"] = sum(1 for m in modules if m["exact"])
    out["blockA_root_own_exact"] = modules[0]["own_exact"]
    out["blockA_module_types"] = {}
    for m in modules:
        out["blockA_module_types"][m["type"]] = \
            out["blockA_module_types"].get(m["type"], 0) + 1
    # subtype id -> XML _subType, collected over the full root tree
    sub = {}
    def walk(m):
        st = dict(m["props"]).get("_subType")
        if m["subTypeId"] or st:
            sub.setdefault(m["subTypeId"], set()).add(st)
        for k in m["children"]:
            walk(k)
    walk(modules[0])
    out["blockA_subtype_ids"] = {k: sorted(v, key=lambda z: (z is None, z))
                                 for k, v in sorted(sub.items())}
    out["blockA_tree_types"] = {}
    def walk2(m):
        out["blockA_tree_types"][m["type"]] = \
            out["blockA_tree_types"].get(m["type"], 0) + 1
        for k in m["children"]:
            walk2(k)
    walk2(modules[0])

    out["blockB"] = parse_objects(buf, hdr[5], hdr[6])
    out["blockC"] = parse_objects(buf, hdr[7], hdr[8])
    with open(OUT, "w", encoding="utf-8") as f:
        json.dump(out, f, ensure_ascii=False, indent=1)
    print(json.dumps({k: out[k] for k in
                      ("size", "magic", "blockA_count", "blockB_off",
                       "blockC_off", "blockA_tiling")}, ensure_ascii=False))
    print("blockA modules exact:", out["blockA_exact"], "of", len(modules),
          "root own-record exact:", out["blockA_root_own_exact"],
          "index types:", out["blockA_module_types"])
    print("blockA tree types:", out["blockA_tree_types"])
    print("blockA subtype ids:", out["blockA_subtype_ids"])
    print("  Arcade children:", len(modules[0]["children"]),
          "props:", [k for k, _ in modules[0]["props"]])
    print("  mnLoading children:", [k["name"] for k in modules[1]["children"]])
    print("blockB:", out["blockB"]["object_count"], "objects x",
          out["blockB"]["prop_count"], "props; exact =", out["blockB"]["exact"])
    print("blockC:", out["blockC"]["object_count"], "objects x",
          out["blockC"]["prop_count"], "props; exact =", out["blockC"]["exact"])


if __name__ == "__main__":
    main()
