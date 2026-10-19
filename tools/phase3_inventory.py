#!/usr/bin/env python3
"""Phase 3: inventory the loose game files under data/ (read-only source).

Writes recon/data_inventory.md and tools/data_inventory.json.
"""
import json
import os
from collections import Counter, defaultdict

ROOT = "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
DATA = os.path.join(ROOT, "data")
OUT_MD = "/home/user/re/alexgordon/recon/data_inventory.md"
OUT_JSON = "/home/user/re/alexgordon/tools/data_inventory.json"


def ext_of(name):
    base = os.path.basename(name)
    if "." not in base:
        return "(none)"
    return base.rsplit(".", 1)[1].lower()


def main():
    files = []
    for dirpath, dirnames, filenames in os.walk(DATA):
        dirnames.sort()
        for fn in sorted(filenames):
            p = os.path.join(dirpath, fn)
            try:
                st = os.stat(p)
            except OSError:
                continue
            rel = os.path.relpath(p, ROOT).replace(os.sep, "/")
            files.append({"path": rel, "size": st.st_size,
                          "ext": ext_of(fn), "mtime": int(st.st_mtime)})

    # top-level files outside data/
    root_files = []
    for fn in sorted(os.listdir(ROOT)):
        p = os.path.join(ROOT, fn)
        if os.path.isfile(p):
            st = os.stat(p)
            root_files.append({"path": fn, "size": st.st_size,
                               "ext": ext_of(fn), "mtime": int(st.st_mtime)})

    by_dir = defaultdict(lambda: {"count": 0, "bytes": 0, "exts": Counter()})
    for f in files:
        d = f["path"].split("/")
        key = "/".join(d[:2]) if len(d) > 2 else "data"
        by_dir[key]["count"] += 1
        by_dir[key]["bytes"] += f["size"]
        by_dir[key]["exts"][f["ext"]] += 1

    by_ext = defaultdict(lambda: {"count": 0, "bytes": 0})
    for f in files:
        by_ext[f["ext"]]["count"] += 1
        by_ext[f["ext"]]["bytes"] += f["size"]

    largest = sorted(files, key=lambda x: -x["size"])[:10]
    total = sum(f["size"] for f in files)

    data = {
        "root": ROOT,
        "data_file_count": len(files),
        "data_total_bytes": total,
        "root_files": root_files,
        "by_dir": {k: {"count": v["count"], "bytes": v["bytes"],
                       "exts": dict(v["exts"].most_common())}
                   for k, v in sorted(by_dir.items())},
        "by_ext": {k: v for k, v in sorted(by_ext.items(),
                                           key=lambda kv: -kv[1]["count"])},
        "largest": largest,
        "files": files,
    }
    os.makedirs(os.path.dirname(OUT_JSON), exist_ok=True)
    with open(OUT_JSON, "w", encoding="utf-8") as fh:
        json.dump(data, fh, indent=1)

    def human(n):
        for unit in ("B", "KiB", "MiB", "GiB"):
            if n < 1024 or unit == "GiB":
                return f"{n:.1f} {unit}" if unit != "B" else f"{n} B"
            n /= 1024.0
        return str(n)

    lines = []
    lines.append("# Phase 3 data inventory\n")
    lines.append(f"Source (read-only): `{ROOT}`\n")
    lines.append(f"- Files under `data/`: **{len(files)}**")
    lines.append(f"- Total size under `data/`: **{total} bytes** ({human(total)})")
    lines.append("- Standard image/audio formats (tga, jpg, gif, ogg) were counted only; "
                 "their contents were not reverse engineered.\n")
    lines.append("## Files in the game root\n")
    lines.append("| File | Size (bytes) | Extension |")
    lines.append("|---|---:|---|")
    for f in root_files:
        lines.append(f"| `{f['path']}` | {f['size']} | {f['ext']} |")
    lines.append("")
    lines.append("## Directory layout (recursive, relative to game root)\n")
    lines.append("| Folder | Files | Bytes | Human | Extensions (count) |")
    lines.append("|---|---:|---:|---:|---|")
    for k, v in sorted(by_dir.items()):
        exts = ", ".join(f"{e} {c}" for e, c in sorted(v["exts"].items(),
                                                       key=lambda kv: -kv[1]))
        lines.append(f"| `{k}` | {v['count']} | {v['bytes']} | {human(v['bytes'])} | {exts} |")
    lines.append("")
    lines.append("## Counts by extension (all of data/)\n")
    lines.append("| Extension | Files | Bytes | Human |")
    lines.append("|---|---:|---:|---:|")
    for e, v in sorted(by_ext.items(), key=lambda kv: -kv[1]["count"]):
        lines.append(f"| `.{e}` | {v['count']} | {v['bytes']} | {human(v['bytes'])} |")
    lines.append("")
    lines.append("## 10 largest files\n")
    lines.append("| # | File | Bytes | Human |")
    lines.append("|---:|---|---:|---:|")
    for i, f in enumerate(largest, 1):
        lines.append(f"| {i} | `{f['path']}` | {f['size']} | {human(f['size'])} |")
    lines.append("")
    with open(OUT_MD, "w", encoding="utf-8") as fh:
        fh.write("\n".join(lines))
    print(f"wrote {OUT_MD}")
    print(f"wrote {OUT_JSON}")
    print(f"files={len(files)} bytes={total}")


if __name__ == "__main__":
    main()
