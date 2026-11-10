#!/usr/bin/env python3
"""Read-only gameplay/frozen-source regression; writes only new B6ef evidence."""
import argparse
import hashlib
import json
import subprocess
from pathlib import Path


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--asset-root', required=True)
    parser.add_argument('--executable', type=Path, default=Path('port/build/alexgordon_hero'))
    parser.add_argument('--output', default='recon/b6ef_trace_comparison.json',
                        help='Report path relative to the project; use a new name for later verification')
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    baseline = json.loads((root / 'recon/b6c_baseline.json').read_text())
    results = []
    for schema, expected in baseline['traces'].items():
        for hz in [30, 60, 100, 120, 144]:
            run = subprocess.run([str(root / args.executable),
                                  '--asset-root', args.asset_root, schema,
                                  '--ticks', '1000', '--render-hz', str(hz)],
                                 capture_output=True, check=True)
            digest = hashlib.sha256(run.stdout).hexdigest()
            results.append(dict(schema=schema, hz=hz, sha256=digest,
                                rows=len(run.stdout.splitlines()),
                                match=digest == expected['sha256']))
    missing = [path for path in baseline['immutable'] if not (root / path).is_file()]
    immutable = {path: hashlib.sha256((root / path).read_bytes()).hexdigest() == digest
                 for path, digest in baseline['immutable'].items() if path not in missing}
    compared = all(item['match'] for item in results) and all(immutable.values())
    passed = compared and not missing
    report = dict(status='PASS' if passed else 'INCOMPLETE' if compared else 'FAIL',
                  baseline='recon/b6c_baseline.json', results=results,
                  immutable=immutable, missing_immutable=missing)
    (root / args.output).write_text(json.dumps(report, indent=2) + '\n')
    print(report['status'], len(results), 'traces;', len(immutable), 'frozen hashes;', len(missing), 'missing')
    return 0 if passed else 1


if __name__ == '__main__':
    raise SystemExit(main())
