#!/usr/bin/env python3
"""Read-only map1-1 inventory; outputs evidence metadata, never asset copies.

Framing reuses parse_map.recs. Saved evidence: recon/b3_map_evidence.md,
0x40e6a0/0x40e6f0 (tags), 0x40cc00 (prototype strings), 0x408360
(base prefix), 0x408410 (geometry), 0x408880 (layers). Applying the base
30-byte prefix to nonhero derived classes is explicitly an inference until
their Read dispatch is checked; successful byte coverage is not semantics.
"""
import argparse
import collections
import csv
import hashlib
import json
import os
from pathlib import Path
import struct

from parse_map import recs


def u16(data, pos):
    if pos + 2 > len(data):
        raise ValueError(f"truncated u16 at {pos}")
    return struct.unpack_from("<H", data, pos)[0]


def cstring(data, pos, end):
    stop = data.find(b"\0", pos, end)
    if stop < 0:
        raise ValueError(f"unterminated string at {pos}")
    return data[pos:stop].decode("cp1251"), stop + 1


def tags(data, start, end):
    result = []
    pos = start
    sizes = {1: 4, 4: 4, 7: 4, 8: 4, 2: 2, 5: 2, 3: 1, 6: 1}
    while pos < end:
        if end - pos < 3:
            raise ValueError(f"truncated tag at {pos}")
        at = pos
        ident, encoding = struct.unpack_from("<HB", data, pos)
        pos += 3
        if encoding == 9:
            value, pos = cstring(data, pos, end)
        else:
            if encoding not in sizes:
                raise ValueError(f"unknown encoding {encoding} at {at}")
            size = sizes[encoding]
            if pos + size > end:
                raise ValueError(f"truncated payload at {pos}")
            raw = data[pos:pos + size]
            value = int.from_bytes(raw, "little")
            pos += size
        entry = {"id": ident, "encoding": encoding, "offset": at, "value": value}
        if encoding in (7, 8):
            numeric = struct.unpack("<f", raw)[0]
            # JSON remains standard even for malformed NaN/Infinity inputs.
            entry["float"] = numeric if abs(numeric) <= 3.4028234663852886e38 else None
        result.append(entry)
    return result


def container(data):
    if len(data) < 211 or data[:8] != b"MAP_V3.0" or data[8] <= 3:
        raise ValueError("bad/truncated MAP header")
    prototypes, pos = recs(data, 211, u16(data, 209))
    count_a, count_b = u16(data, pos), u16(data, pos + 2)
    instances, pos = recs(data, pos + 4, count_a + count_b)
    if any(record[2] >= len(prototypes) for record in instances):
        raise ValueError("prototype index outside table")
    actual_b = sum(prototypes[record[2]][2] == 200 for record in instances)
    if actual_b != count_b or len(instances) - actual_b != count_a:
        raise ValueError("instance count split mismatch")
    layers, pos = recs(data, pos + 2, 2 * u16(data, pos))
    if pos != len(data):
        raise ValueError("trailing bytes after MAP")
    return prototypes, instances, layers


def malformed_checks():
    """Targeted framing checks; no proprietary fixture files are written."""
    checked = []
    for label, data, start, end, reader in [
        ("record short header", b"\0" * 5, 0, 1, recs),
        ("record size below header", struct.pack("<IH", 5, 0), 0, 1, recs),
        ("record payload truncated", struct.pack("<IH", 7, 0), 0, 1, recs),
        ("tag header truncated", b"\x01\0", 0, 2, tags),
        ("tag payload truncated", b"\x01\0\x01\0", 0, 4, tags),
        ("tag unknown encoding", b"\x01\0\x0a", 0, 3, tags),
        ("tag string unterminated", b"\x0c\0\x09x", 0, 4, tags),
    ]:
        try:
            reader(data, start, end)
        except ValueError:
            checked.append(label)
        else:
            raise AssertionError(f"accepted malformed {label}")
    synthetic = b"MAP_V3.0\x04" + bytes(200) + bytes(8)
    # Empty synthetic map: fixed prefix through dimensions, then N1/N2a/N2b/N3.
    container(synthetic)
    for label, data in [("MAP header truncated", synthetic[:210]),
                        ("MAP tail truncated", synthetic[:-1]),
                        ("MAP trailing byte", synthetic + b"\0"),
                        ("MAP bad magic", b"x" + synthetic[1:])]:
        try:
            container(data)
        except ValueError:
            checked.append(label)
        else:
            raise AssertionError(f"accepted malformed {label}")
    return checked


def inventory(asset_root, ledger_path):
    path = asset_root / "data/maps/map1-1.map"
    data = path.read_bytes()
    prototypes, instances, layer_records = container(data)
    with ledger_path.open(newline="") as source:
        ledger = list(csv.DictReader(source, delimiter="\t"))
    skipped = {int(row["index"]): row for row in ledger
               if row["section"] == "instance" and row["status"] == "skipped"}
    if len(skipped) != 471:
        raise ValueError("expected original B3 ledger with 471 skipped instances")
    layer_members = collections.defaultdict(list)
    layers = []
    for index in range(len(layer_records) // 2):
        metadata, record = layer_records[2 * index:2 * index + 2]
        off, size, kind = record
        if metadata[2] != 1 or kind != 65535 or size < 38:
            raise ValueError(f"unsupported layer {index}")
        name, pos = cstring(data, off + 36, off + size)
        count = u16(data, pos)
        pos += 2
        if pos + count * 2 > off + size:
            raise ValueError("truncated layer membership")
        for slot in range(count):
            member = u16(data, pos + slot * 2)
            if member == 0 or member > len(instances):
                raise ValueError("invalid layer membership")
            layer_members[member - 1].append(index)
        layer_tags = tags(data, pos + count * 2, off + size)
        parallax = {str(t["id"]): t.get("float") for t in layer_tags if t["id"] in (49, 50)}
        layers.append({"index": index, "name": name, "count": count, "parallax_tags": parallax})
    proto_counts = collections.Counter(record[2] for record in instances)
    proto_rows = []
    for index, (off, size, typ) in enumerate(prototypes):
        prop = tags(data, off + 6, off + size)
        proto_rows.append({"index": index, "type": typ, "offset": off, "size": size,
                           "instance_count": proto_counts[index], "tags": prop,
                           "string_references": [{"tag": t["id"], "value": t["value"]}
                                                 for t in prop if t["encoding"] == 9]})
    selected = []
    for index, (off, size, proto) in enumerate(instances):
        if index not in skipped:
            continue
        old = skipped[index]
        if int(old["offset"]) != off:
            raise ValueError("B3 ledger offset mismatch")
        typ = prototypes[proto][2]
        category = "hero" if typ == 1001 else "secondary_image" if typ == 200 else "nonhero_opaque"
        supported = typ in (200, 1001)
        row = {"index": index, "offset": off, "size": size, "prototype": proto, "type": typ,
               "category": category, "b3_reason": old["reason"], "layers": layer_members[index],
               "body_sha256": hashlib.sha256(data[off + 6:off + size]).hexdigest(),
               "prefix_status": "saved-evidence-supported" if supported else "inference: assumes base 30-byte prefix",
               "geometry_status": "saved-evidence-supported" if supported else "inference: base geometry tags after assumed prefix",
               "string_references": proto_rows[proto]["string_references"]}
        try:
            if size < 36:
                raise ValueError("body shorter than base prefix")
            prop = tags(data, off + 36, off + size)
            row["base_parent_ref_candidate"] = u16(data, off + 6)
            row["tags"] = prop
            row["geometry_candidate"] = {str(t["id"]): t["float"] for t in prop
                                          if 39 <= t["id"] <= 45 and t["encoding"] == 8}
            row["tag_framing"] = "exact EOF under stated prefix hypothesis"
        except ValueError as error:
            row["tag_framing"] = str(error)
            row["geometry_candidate"] = {}
        selected.append(row)
    categories = collections.Counter(row["category"] for row in selected)
    if categories != {"hero": 1, "nonhero_opaque": 461, "secondary_image": 9}:
        raise ValueError(f"unexpected coverage partition {categories}")
    return {"schema": 1, "map": "data/maps/map1-1.map", "map_sha256": hashlib.sha256(data).hexdigest(),
            "ledger": ledger_path.as_posix(), "ledger_sha256": hashlib.sha256(ledger_path.read_bytes()).hexdigest(),
            "authority": "local file observation and saved evidence; no fresh binary verification",
            "evidence": "recon/b3_map_evidence.md: 0x40e6a0, 0x40e6f0, 0x40cc00, 0x408360, 0x408410, 0x408880; recon/b4_movement_evidence.md: hero Read dispatch",
            "limits": ["Derived prefix and geometry are inference until class Read dispatch is verified.",
                       "String references and tag framing do not establish gameplay semantics.",
                       "Empty string references are retained; image resolution is not tested here.",
                       "Tags are sequential observations; numeric property meanings remain unknown unless cited."],
            "counts": {"prototypes": len(prototypes), "instances": len(instances), "layers": len(layers),
                       "selected": len(selected), "categories": dict(sorted(categories.items())),
                       "selected_without_layers": [row["index"] for row in selected if not row["layers"]],
                       "selected_without_xy_candidates": [row["index"] for row in selected
                                                          if not {"39", "40"}.issubset(row["geometry_candidate"])],
                       "selected_types": dict(sorted(collections.Counter(row["type"] for row in selected).items())),
                       "all_types": dict(sorted(collections.Counter(prototypes[r[2]][2] for r in instances).items()))},
            "malformed_checks_pass": malformed_checks(), "layers": layers,
            "prototypes": proto_rows, "selected_instances": selected}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--asset-root", default=os.environ.get("ALEXGORDON_ASSET_ROOT"))
    parser.add_argument("--ledger", type=Path, default=Path("recon/b3_map1-1_coverage.tsv"))
    parser.add_argument("--json", type=Path, default=Path("recon/b5a_inventory.json"))
    parser.add_argument("--tsv", type=Path, default=Path("recon/b5a_instances.tsv"))
    args = parser.parse_args()
    if not args.asset_root:
        parser.error("--asset-root or ALEXGORDON_ASSET_ROOT is required")
    result = inventory(Path(args.asset_root), args.ledger)
    # Guard against accidentally overwriting any historical evidence.
    if args.json.exists() or args.tsv.exists():
        parser.error("output exists; choose new output paths")
    args.json.write_text(json.dumps(result, indent=2, ensure_ascii=False, allow_nan=False) + "\n")
    fields = ["index", "offset", "size", "prototype", "type", "category", "layers", "x_candidate", "y_candidate",
              "prefix_status", "tag_framing", "string_references", "body_sha256", "b3_reason"]
    with args.tsv.open("w", newline="") as output:
        writer = csv.DictWriter(output, fieldnames=fields, delimiter="\t", lineterminator="\n")
        writer.writeheader()
        for row in result["selected_instances"]:
            record = {key: row.get(key, "") for key in fields}
            for key in ("layers", "string_references"):
                record[key] = json.dumps(row[key], ensure_ascii=False)
            record["x_candidate"] = row["geometry_candidate"].get("39", "")
            record["y_candidate"] = row["geometry_candidate"].get("40", "")
            writer.writerow(record)
    print(json.dumps(result["counts"], sort_keys=True))
    failed = [row["index"] for row in result["selected_instances"] if not row["tag_framing"].startswith("exact EOF")]
    print(json.dumps({"candidate_prefix_failures": failed, "malformed_checks_pass": len(result["malformed_checks_pass"])}))


if __name__ == "__main__":
    main()
