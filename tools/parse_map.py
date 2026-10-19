#!/usr/bin/env python3
"""Walk the top-level structure of a .map file (MAP_V3.0).

Structure as recovered from the loader FUN_0040ab30 (0x40ab30) and
FUN_0040b1d0 (0x40b1d0):

  0x00  8      magic "MAP_V3.0"
  0x08  1      version byte, loader requires > 3 (all shipped files: 0x04)
  0x09  0x40   64-byte header block copied verbatim to map object+0x178
  0x49  0x80   map name (NUL padded, 128 bytes)
  0xC9  4      uint32 W  (loader -> object+0x80)
  0xCD  4      uint32 H  (loader -> object+0x84)
  0xD1  2      uint16 N1  prototype count
  ...          N1 prototype records: uint32 size, uint16 typeId, (size-6) byte body
               (array of 0x14C-byte cProto items; typeId is stored at proto+4)
  ...  2       uint16 N2a  number of non-type-200 objects
  ...  2       uint16 N2b  number of type-200 (cInstance) objects
  ...          N2a+N2b object records, interleaved:
                 uint32 size, uint16 protoIndex, (size-6) byte body
               protoIndex selects the N1 prototype (0 <= index < N1); the
               prototype's typeId selects the class. Verified on all 51 files:
               N2a == #(type != 200), N2b == #(type == 200).
  ...  2       uint16 N3
  ...          N3 PAIRS of records (metadata record + data record handed to
               cLayer::Read); 2*N3 records total, to EOF

Every record is length-prefixed: uint32 size (includes the 6-byte header),
uint16 field, then size-6 bytes of body.

Usage: python3 tools/parse_map.py [file.map ...]   (default: all of data/maps)
"""
import glob
import json
import os
import struct
import sys

MAPS = "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS/data/maps"


def recs(buf, pos, count):
    out = []
    for _ in range(count):
        if pos + 6 > len(buf):
            raise ValueError("eof in record header")
        size, typ = struct.unpack_from("<IH", buf, pos)
        if size < 6 or pos + size > len(buf):
            raise ValueError("bad record size %d at 0x%x" % (size, pos))
        out.append((pos, size, typ))
        pos += size
    return out, pos


def walk(path):
    buf = open(path, "rb").read()
    out = {"file": os.path.basename(path), "size": len(buf)}
    if buf[:8] != b"MAP_V3.0":
        out["error"] = "bad magic"
        return out
    out["version_byte"] = buf[8]
    out["name"] = buf[0x49:0xC9].split(b"\0")[0].decode("latin1")
    out["W"], out["H"] = struct.unpack_from("<II", buf, 0xC9)
    pos = 0xD1
    n1 = struct.unpack_from("<H", buf, pos)[0]
    pos += 2
    r1, pos = recs(buf, pos, n1)
    proto_types = [t for _, _, t in r1]
    n2a, n2b = struct.unpack_from("<HH", buf, pos)
    pos += 4
    r2, pos = recs(buf, pos, n2a + n2b)
    n2_types = [proto_types[t] for _, _, t in r2]
    n3 = struct.unpack_from("<H", buf, pos)[0]
    pos += 2
    r3, pos = recs(buf, pos, 2 * n3)
    out.update({
        "N1": n1, "N2a": n2a, "N2b": n2b, "N3": n3,
        "bytes_sec1": sum(s for _, s, _ in r1),
        "bytes_sec2": sum(s for _, s, _ in r2),
        "bytes_sec3": sum(s for _, s, _ in r3),
        "n1_types": sorted(set(proto_types)),
        "n2_proto_indices": sorted(set(t for _, _, t in r2)),
        "n2_types": sorted(set(n2_types)),
        "n3_types": sorted(set(t for _, _, t in r3)),
        "n2_index_ok": max((t for _, _, t in r2), default=-1) < n1,
        "n2a_non200": sum(1 for t in n2_types if t != 200),
        "n2b_instance200": sum(1 for t in n2_types if t == 200),
        "n2_split_ok": (sum(1 for t in n2_types if t != 200) == n2a
                        and sum(1 for t in n2_types if t == 200) == n2b),
        "end": hex(pos), "trailing": len(buf) - pos,
        "sec1_size_range": [min(s for _, s, _ in r1), max(s for _, s, _ in r1)] if r1 else None,
        "sec3_size_range": [min(s for _, s, _ in r3), max(s for _, s, _ in r3)] if r3 else None,
    })
    return out


def main():
    args = sys.argv[1:]
    if not args:
        args = sorted(glob.glob(os.path.join(MAPS, "*.map")))
    bad = 0
    for a in args:
        try:
            w = walk(a)
        except Exception as e:
            print(json.dumps({"file": os.path.basename(a), "error": str(e)}))
            bad += 1
            continue
        if w.get("trailing") or "error" in w or not w.get("n2_index_ok") or not w.get("n2_split_ok"):
            bad += 1
        print(json.dumps(w))
    print("files=%d bad=%d" % (len(args), bad), file=sys.stderr)


if __name__ == "__main__":
    main()
