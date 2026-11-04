#!/usr/bin/env python3
"""Check full session determinism and preserved hero projection; read-only assets."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("executable")
    parser.add_argument("asset_root")
    parser.add_argument("--hero-baseline", type=Path, required=True)
    parser.add_argument("--output-prefix", type=Path, required=True)
    args = parser.parse_args()
    report_path = Path(str(args.output_prefix) + "_comparison.json")
    trace_path = Path(str(args.output_prefix) + "_100.tsv")
    for path in (report_path, trace_path):
        if path.exists():
            raise RuntimeError(f"Refusing to replace existing artifact: {path}")
    baseline = args.hero_baseline.read_bytes()
    width = len(baseline.splitlines()[0].split(b"\t"))
    reference = None
    results = []
    for hz in (100, 30, 60, 120, 144):
        run = subprocess.run(
            [args.executable, "--asset-root", args.asset_root, "--session-trace",
             "--ticks", "1000", "--render-hz", str(hz)],
            capture_output=True, check=True, timeout=90)
        lines = run.stdout.splitlines()
        if len(lines) != 1001 or lines[-1].split(b"\t", 1)[0] != b"1000":
            raise RuntimeError(f"Incomplete trace at {hz} Hz")
        if reference is None:
            reference = run.stdout
        elif reference != run.stdout:
            raise RuntimeError(f"Full session differs at {hz} Hz")
        projection = b"\n".join(b"\t".join(row.split(b"\t")[:width]) for row in lines) + b"\n"
        if projection != baseline:
            raise RuntimeError(f"Hero projection differs from baseline at {hz} Hz")
        results.append({"hz": hz, "ticks": 1000,
                        "sha256": hashlib.sha256(run.stdout).hexdigest(),
                        "hero_projection_identical": True})
    fields = dict(zip(lines[0].decode().split("\t"), lines[-1].decode().split("\t")))
    report = {"status": "PASS", "scope": "simulated render schedules, no original/GPU execution",
              "hero_baseline": str(args.hero_baseline), "results": results,
              "final": {k: fields[k] for k in ("score", "collected", "checkpoint", "checkpoints", "checkpoint_rng")}}
    trace_path.write_bytes(reference)
    report_path.write_text(json.dumps(report, indent=2) + "\n")
    print(json.dumps(report, indent=2))


if __name__ == "__main__":
    main()
