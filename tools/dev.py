#!/usr/bin/env python3
"""Workspace-local desktop profiles; never installs dependencies or runs the EXE."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
SELECTION = ROOT / '.environment.local'
PROFILES = {
    'home': ('CachyOS / native Linux', '/home/ruslan/Alex Gordon v1.0.3 RUS'),
    'work': ('Ubuntu / WSL on Windows', '/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS'),
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action', choices=['select', 'status', 'build', 'test', 'run', 'smoke', 'inspect'])
    parser.add_argument('profile', nargs='?', choices=PROFILES)
    args = parser.parse_args()
    profile = args.profile or (SELECTION.read_text().strip() if SELECTION.exists() else None)
    if profile not in PROFILES:
        parser.error('Select a host first: python3 tools/dev.py select home (or work)')
    if args.action == 'select':
        SELECTION.write_text(profile + '\n')
    label, default_assets = PROFILES[profile]
    env_assets = os.environ.get('ALEXGORDON_ASSET_ROOT')
    if env_assets:
        assets = Path(env_assets).expanduser().resolve()
    else:
        assets = Path(default_assets).expanduser().resolve()
        local_assets = ROOT / 'local_assets'
        if not (assets / 'data').is_dir() and (local_assets / 'data').is_dir():
            assets = local_assets
    build = ROOT / 'port' / ('build-' + profile)
    print(f'Environment: {profile} ({label})\nAssets: {assets}\nBuild: {build}', flush=True)
    if args.action in ('select', 'status'):
        print(f'Asset data directory: {"present" if (assets / "data").is_dir() else "MISSING"}')
        for tool in ('c++', 'cmake', 'ninja', 'pkg-config', 'python3'):
            print(f'{tool}: {shutil.which(tool) or "MISSING"}')
        if shutil.which('pkg-config'):
            for package in ('sdl2', 'SDL2_image', 'SDL2_mixer', 'tinyxml2', 'egl', 'glesv2'):
                result = subprocess.run(['pkg-config', '--modversion', package], capture_output=True, text=True)
                print(f'{package}: {result.stdout.strip() if result.returncode == 0 else "MISSING"}')
        return
    if not (assets / 'data').is_dir():
        parser.error('Asset root must contain data/; set ALEXGORDON_ASSET_ROOT to override')

    def run(command):
        subprocess.run(command, cwd=ROOT, check=True)

    if args.action == 'build':
        run(['cmake', '-S', str(ROOT / 'port'), '-B', str(build), '-G', 'Ninja',
             '-DCMAKE_BUILD_TYPE=Debug', f'-DALEXGORDON_TEST_ASSET_ROOT={assets}'])
        run(['cmake', '--build', str(build), '--parallel', '2'])
    elif args.action == 'test':
        run(['ctest', '--test-dir', str(build), '--output-on-failure'])
    else:
        command = [str(build / 'alexgordon_hero'), '--asset-root', str(assets)]
        if args.action != 'run':
            command.append('--smoke-test' if args.action == 'smoke' else '--inspect')
        run(command)


if __name__ == '__main__':
    try:
        main()
    except (OSError, subprocess.CalledProcessError) as error:
        print(f'Error: {error}', file=sys.stderr)
        sys.exit(1)
