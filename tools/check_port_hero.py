#!/usr/bin/env python3
"""Compare every B4 map1-1 tick under simulated render schedules, read-only assets."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("executable")
    parser.add_argument("asset_root")
    parser.add_argument("--output-dir", type=Path)
    args = parser.parse_args()
    reference = None
    results = []
    for hz in (30, 60, 100, 120, 144):
        command = [args.executable, "--asset-root", args.asset_root, "--trace",
                   "--ticks", "1000", "--render-hz", str(hz)]
        run = subprocess.run(command, capture_output=True, check=True, timeout=90)
        lines = run.stdout.splitlines()
        if len(lines) != 1001 or lines[-1].split(b"\t", 1)[0] != b"1000":
            raise RuntimeError(f"Incomplete trace at {hz} Hz")
        if reference is None:
            reference = run.stdout
        elif reference != run.stdout:
            raise RuntimeError(f"Per-tick state/animation differs at {hz} Hz")
        row = {"hz": hz, "ticks": 1000, "sha256": hashlib.sha256(run.stdout).hexdigest()}
        results.append(row)
        if args.output_dir:
            args.output_dir.mkdir(parents=True, exist_ok=True)
            (args.output_dir / f"b4_trace_{hz}.tsv").write_bytes(run.stdout)
    report = {"status": "PASS", "scope": "simulated render schedules; no GPU/original execution",
              "results": results}
    text = json.dumps(report, indent=2) + "\n"
    if args.output_dir:
        (args.output_dir / "b4_trace_results.json").write_text(text)
    print(text, end="")


if __name__ == "__main__":
    main()
