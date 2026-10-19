#!/usr/bin/env python3
"""Validate the .wrf structure inferred from FUN_004045e0 / FUN_00404200.

Header: byte0 (unused by reader), int32 LE count at offset 1,
then count * 21-byte records (5 float32 + 1 byte).
"""
import json
import os
import struct
import sys
from collections import Counter

DATA = "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS/data"
MAPS = os.path.join(DATA, "maps")

rows = []
bad = []
first_bytes = Counter()
flags = Counter()
for fn in sorted(os.listdir(MAPS)):
    if not fn.lower().endswith(".wrf"):
        continue
    p = os.path.join(MAPS, fn)
    b = open(p, "rb").read()
    n = struct.unpack_from("<i", b, 1)[0]
    expected = 5 + 21 * n
    ok = expected == len(b)
    first_bytes[b[0]] += 1
    if not ok:
        bad.append((fn, len(b), n, expected))
    # collect the single-byte field of each record (offset 20 within record)
    fc = Counter()
    for i in range(n):
        off = 5 + 21 * i + 20
        if off < len(b):
            fc[b[off]] += 1
    rows.append({"file": fn, "size": len(b), "count": n,
                 "first_byte": b[0], "record_byte_counts": dict(fc)})

print(json.dumps({"files": len(rows), "bad": bad,
                  "first_byte": dict(first_bytes),
                  "sample": rows[:5]}, indent=1))
