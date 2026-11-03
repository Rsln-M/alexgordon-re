#!/usr/bin/env python3
"""Read-only B2 oracle: compare every C++ DTM field against saved Python reader.

Does not call parse_dtm.main, write reports, or copy assets. Run from any cwd:
  python3 tools/check_port_resources.py port/build/alexgordon_resources GAME_ROOT
"""
import difflib
import importlib.util
from pathlib import Path
import struct
import subprocess
import sys

sys.dont_write_bytecode = True
spec = importlib.util.spec_from_file_location("dtm_oracle", Path(__file__).with_name("parse_dtm.py"))
oracle = importlib.util.module_from_spec(spec)
spec.loader.exec_module(oracle)


def expected(buf):
    lines = []
    hdr = struct.unpack_from("<9I", buf)
    hx = lambda s: s.encode("utf-8").hex()
    def emit(*fields):
        lines.append("\t".join(str(x) for x in fields))
    def props(ps):
        for k, v in ps:
            emit("P", hx(k), hx(v))
    for h in hdr:
        emit("H", h)
    for i in range(hdr[4]):
        off = hdr[3] + i*32
        name = buf[off:off+24].split(b"\0")[0].decode("cp1251", "replace")
        start, size = struct.unpack_from("<II", buf, off+24)
        emit("I", hx(name), start, size)
    root, end = oracle.parse_module(buf, 36)
    assert end == hdr[5]
    nodes = 0
    def walk(n):
        nonlocal nodes
        nodes += 1
        emit("N", hx(n["name"]), n["type_id"], n["subTypeId"],
             int(n["start"], 16), int(n["own_end"], 16), int(n["end"], 16), len(n["children"]))
        props(n["props"])
        for child in n["children"]:
            walk(child)
    walk(root)
    objects = []
    for which in range(2):
        off, size = hdr[5+which*2:7+which*2]
        info = oracle.parse_objects(buf, off, size)
        assert info["exact"]
        emit("T", buf[off:off+32].hex())
        pos = off+36
        # Saved parse_objects exposes only samples. Walk its documented framing
        # to compare all properties rather than accepting counts/sample equality.
        for _ in range(info["object_count"]):
            emit("B" if which == 0 else "C")
            ps = []
            for _ in range(info["prop_count"]):
                nk, nv = struct.unpack_from("<HH", buf, pos)
                pos += 4
                k = buf[pos:pos+nk].decode("cp1251", "replace")
                pos += nk
                v = buf[pos:pos+nv].decode("cp1251", "replace")
                pos += nv
                ps.append((k, v))
            props(ps)
        assert pos == off+size
        objects.append(info["object_count"])
    return "\n".join(lines)+"\n", (hdr[4], nodes, *objects)


def main():
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    exe = Path(sys.argv[1]).resolve()
    root = Path(sys.argv[2]).resolve()
    reference, counts = expected((root/"data/Resources.dtm").read_bytes())
    got = subprocess.run([str(exe), "--asset-root", str(root), "--dump"], check=True,
                         stdout=subprocess.PIPE, stderr=subprocess.PIPE).stdout.decode("utf-8")
    if got != reference:
        print("".join(list(difflib.unified_diff(reference.splitlines(True), got.splitlines(True),
                                              fromfile="Python", tofile="C++"))[:80]))
        raise SystemExit(1)
    print(f"DTM oracle PASS: index={counts[0]} nodes={counts[1]} images={counts[2]} strings={counts[3]}")
    print(f"Compared {len(reference.splitlines())} canonical records: header, index, every node extent/type/subtype/property, table preambles and every image/string property.")


if __name__ == "__main__":
    main()
