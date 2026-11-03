#!/usr/bin/env python3
"""Read-only full MAP/WRF canonical comparison; does not regenerate old reports."""
import importlib.util
from pathlib import Path
import struct
import subprocess
import sys

sys.dont_write_bytecode = True
spec = importlib.util.spec_from_file_location("map_reference", Path(__file__).with_name("parse_map.py"))
reference = importlib.util.module_from_spec(spec)
spec.loader.exec_module(reference)


def map_dump(path):
    b = path.read_bytes()
    summary = reference.walk(path)
    assert summary["trailing"] == 0 and summary["n2_split_ok"] and summary["n2_index_ok"]
    n1, = struct.unpack_from("<H", b, 0xd1)
    p, pos = reference.recs(b, 0xd3, n1)
    n2a, n2b = struct.unpack_from("<HH", b, pos)
    instances, pos = reference.recs(b, pos + 4, n2a + n2b)
    n3, = struct.unpack_from("<H", b, pos)
    layers, end = reference.recs(b, pos + 2, n3 * 2)
    assert end == len(b)
    width, height = struct.unpack_from("<II", b, 0xc9)
    out = [f"MAP\t{b[8]}\t{width}\t{height}\t{n1}\t{n2a}\t{n2b}\t{n3}\t{len(b)}",
           f"HEADER\t{b[9:0x49].hex()}", f"NAME\t{b[0x49:0xc9].hex()}"]
    for kind, records in [("P", p), ("I", instances), ("L", layers)]:
        for i, (offset, size, field) in enumerate(records):
            out.append(f"{kind}\t{i}\t{offset}\t{size}\t{field}\t{b[offset+6:offset+size].hex()}")
    return out


def wrf_dump(path):
    b = path.read_bytes()
    count, = struct.unpack_from("<i", b, 1)
    assert count >= 0 and len(b) == 5 + 21 * count
    out = [f"WRF\t{b[0]}\t{count}\t{len(b)}"]
    for i in range(count):
        offset = 5 + 21 * i
        fields = struct.unpack_from("<5IB", b, offset)
        out.append("\t".join(map(str, ("S", i, offset, *fields))))
    return out


def main():
    executable, root = sys.argv[1:]
    root = Path(root)
    totals = {".map": 0, ".wrf": 0}
    rows = 0
    # One index construction for the whole external corpus; output stays in memory,
    # never in the repository or alongside source assets.
    command = [executable, "--asset-root", str(root), "--dump-corpus"]
    stream = iter(subprocess.run(command, check=True, stdout=subprocess.PIPE, text=True).stdout.splitlines())
    for path in sorted((root / "data/maps").iterdir()):
        if path.suffix.lower() not in totals:
            continue
        kind = path.suffix.lower()
        expected = map_dump(path) if kind == ".map" else wrf_dump(path)
        assert next(stream) == "FILE\t" + path.relative_to(root).as_posix()
        actual = [next(stream) for _ in expected]
        if actual != expected:
            for i, (left, right) in enumerate(zip(expected, actual)):
                if left != right:
                    raise AssertionError(f"{path.name}: canonical record {i} differs")
            raise AssertionError(f"{path.name}: expected {len(expected)} canonical rows, got {len(actual)}")
        totals[kind] += 1
        rows += len(expected)
    assert next(stream, None) is None, "Unexpected extra native records"
    assert totals == {".map": 51, ".wrf": 51}, totals
    print(f"MAP/WRF full canonical oracle PASS: 51 maps, 51 WRFs, {rows} records; all raw bodies and float bits agree")


if __name__ == "__main__":
    main()
