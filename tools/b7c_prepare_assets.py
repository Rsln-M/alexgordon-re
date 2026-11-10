#!/usr/bin/env python3
"""User-run data-only ZIP preparation. Never execute the game or overwrite input."""
import argparse
import hashlib
import os
from pathlib import Path
import sys
import zipfile

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = 'alexgordon-assets.tsv'
REQUIRED = {'data/maps/map1-1.map', 'data/data.xml', 'data/Resources.dtm',
            'data/game_menu.ini', 'data/images/menu/loading_back.jpg'}
MAX_TOTAL = 512 * 1024 * 1024
MAX_FILE = 128 * 1024 * 1024
MAX_FILES = 10000


def inventory(game_root):
    data = game_root / 'data'
    if data.is_symlink() or not data.is_dir():
        raise ValueError('Asset root must contain a real data/ directory')
    records = []
    folded = set()
    total = 0
    for path in sorted(data.rglob('*')):
        if path.is_symlink():
            raise ValueError(f'Symlink is not supported: {path}')
        if path.is_dir():
            continue
        if not path.is_file():
            raise ValueError(f'Not a regular file: {path}')
        name = path.relative_to(game_root).as_posix()
        if len(name.encode('utf-16-le')) // 2 > 1024 or any(ord(c) < 32 or ord(c) == 127 for c in name) or '\\' in name or ':' in name:
            raise ValueError(f'Unsupported filename: {name!r}')
        if path.suffix.lower() in ('.exe', '.dll'):
            raise ValueError(f'Original binary is not game data: {name}')
        if name.lower() in folded:
            raise ValueError(f'Case-insensitive duplicate: {name}')
        folded.add(name.lower())
        size = path.stat().st_size
        total += size
        if size > MAX_FILE or total > MAX_TOTAL or len(records) >= MAX_FILES:
            raise ValueError('Asset corpus exceeds import limits')
        with path.open('rb') as source:
            digest = hashlib.file_digest(source, 'sha256').hexdigest()
        records.append((name, size, digest))
    if not REQUIRED.issubset({r[0] for r in records}):
        raise ValueError('Missing required startup data files')
    return records


def prepare(game_root, output):
    game_root, output = game_root.resolve(), output.resolve()
    if output.is_relative_to(ROOT) or output.is_relative_to(game_root):
        raise ValueError('ZIP output must be outside both repository and original game root')
    if output.exists():
        raise ValueError('Output already exists; choose a new filename')
    records = inventory(game_root)
    manifest = 'AG-ASSETS-1\n' + ''.join(f'{digest}\t{size}\t{name}\n' for name, size, digest in records)
    if len(manifest.encode('utf-8')) > 2 * 1024 * 1024:
        raise ValueError('Manifest exceeds import limit')
    # Exclusive creation; an interrupted attempt never leaves a completed ZIP.
    partial = output.with_name(output.name + '.partial')
    with partial.open('xb') as destination:
        try:
            with zipfile.ZipFile(destination, 'w', compression=zipfile.ZIP_DEFLATED) as archive:
                archive.writestr(MANIFEST, manifest.encode('utf-8'))
                for name, size, digest in records:
                    actual = hashlib.sha256()
                    count = 0
                    with (game_root / name).open('rb') as source, archive.open(name, 'w') as target:
                        while chunk := source.read(65536):
                            count += len(chunk)
                            if count > size:
                                raise ValueError(f'Source changed during packaging: {name}')
                            actual.update(chunk)
                            target.write(chunk)
                    if count != size or actual.hexdigest() != digest:
                        raise ValueError(f'Source changed during packaging: {name}')
            destination.flush()
            # Link rather than replace: never overwrite another user's output.
            os.link(partial, output)
        finally:
            partial.unlink(missing_ok=True)
    return records


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--asset-root', type=Path, required=True)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--check-only', action='store_true', help='Read/hash the corpus without writing a ZIP')
    args = parser.parse_args()
    if args.check_only:
        records = inventory(args.asset_root.resolve())
    elif args.output:
        records = prepare(args.asset_root, args.output)
    else:
        parser.error('--output is required unless --check-only')
    print(f'PASS: {len(records)} data files, {sum(r[1] for r in records)} bytes; SHA-256 manifest verified')


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, zipfile.BadZipFile) as error:
        print(f'Error: {error}', file=sys.stderr)
        sys.exit(1)
