#!/usr/bin/env python3
"""Verify presentation changes preserve prior CLI simulation and frozen inputs."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("asset_root")
    parser.add_argument("baseline", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    if args.output.exists():
        raise RuntimeError(f"Refusing to replace {args.output}")
    baseline = json.loads(args.baseline.read_text())
    for name, expected in baseline["immutable"].items():
        if hashlib.sha256(Path(name).read_bytes()).hexdigest() != expected:
            raise RuntimeError(f"Frozen input changed: {name}")
    results = []
    for flag, expected in baseline["traces"].items():
        for hz in (30, 60, 100, 120, 144):
            run = subprocess.run(
                [str(args.executable.resolve()), "--asset-root", args.asset_root,
                 flag, "--ticks", "1000", "--render-hz", str(hz)],
                capture_output=True, check=True, timeout=90)
            digest = hashlib.sha256(run.stdout).hexdigest()
            rows = len(run.stdout.splitlines())
            if digest != expected["sha256"] or rows != expected["rows"]:
                raise RuntimeError(f"Simulation trace changed: {flag} at {hz}Hz")
            results.append({"schema": flag, "hz": hz, "rows": rows, "sha256": digest})
    report = {"status": "PASS", "immutable_files": len(baseline["immutable"]),
              "executable_sha256": hashlib.sha256(args.executable.read_bytes()).hexdigest(),
              "scope": "byte comparison at simulated render schedules; no original or GPU execution",
              "results": results}
    args.output.write_text(json.dumps(report, indent=2) + "\n")
    print(f"PASS: {len(results)} trace comparisons; {report['immutable_files']} frozen files unchanged")


if __name__ == "__main__":
    main()
