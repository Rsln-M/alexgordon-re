#!/usr/bin/env python3
"""Inspect the asset-free private APK; never invokes ADB or installs anything."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import zipfile

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / 'port/build-android-tools'


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('apk', type=Path)
    parser.add_argument('--output', type=Path, default=ROOT / 'recon/b7b_apk_verification.json')
    parser.add_argument('--expected-launcher', help='Optional full activity name for later asset-free shells')
    parser.add_argument('--expected-main-export', action='append', default=[],
                        help='Additional required libmain.so JNI export (repeatable)')
    args = parser.parse_args()
    reader = TOOLS / 'sdk/ndk/28.2.13676358/toolchains/llvm/prebuilt/linux-x86_64/bin/llvm-readelf'
    build_tools = TOOLS / 'sdk/build-tools/35.0.0'
    expected = {'libSDL2.so', 'libSDL2_image.so', 'libSDL2_mixer.so',
                'libtinyxml2.so', 'libmain.so', 'libc++_shared.so'}
    system = {'libc.so', 'libm.so', 'libdl.so', 'liblog.so', 'libandroid.so',
              'libEGL.so', 'libGLESv1_CM.so', 'libGLESv2.so', 'libOpenSLES.so'}
    artifacts = []
    scratch = TOOLS / 'apk-check'
    scratch.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(args.apk) as archive:
        names = archive.namelist()
        if len(set(names)) != len(names):
            raise RuntimeError('Duplicate APK entries')
        if any(n.startswith(('assets/', 'data/')) or n.lower().endswith(('.exe', '.dll', '.map', '.dtm', '.wrf')) for n in names):
            raise RuntimeError('Unexpected asset or original binary in APK')
        libraries = [n for n in names if n.startswith('lib/') and not n.endswith('/')]
        if set(libraries) != {'lib/arm64-v8a/' + n for n in expected}:
            raise RuntimeError(f'Unexpected native library set: {libraries}')
        for name in sorted(libraries):
            if archive.getinfo(name).compress_type != zipfile.ZIP_STORED:
                raise RuntimeError(f'Compressed native library: {name}')
            content = archive.read(name)
            local = scratch / Path(name).name
            local.write_bytes(content)
            output = subprocess.check_output([reader, '-h', '-lW', '-d', '--dyn-syms', local], text=True)
            if not re.search(r'Machine:\s+AArch64', output):
                raise RuntimeError(f'Wrong architecture: {name}')
            segments = []
            for line in output.splitlines():
                fields = line.split()
                if fields and fields[0] == 'LOAD':
                    offset, address, align = int(fields[1], 0), int(fields[2], 0), int(fields[-1], 0)
                    if align < 16384 or (address - offset) % 16384:
                        raise RuntimeError(f'Non-16KiB ELF alignment: {name}')
                    segments.append(align)
            if not segments:
                raise RuntimeError(f'No LOAD segments: {name}')
            needed = re.findall(r'\(NEEDED\).*?\[(.*?)\]', output)
            if set(needed) - expected - system:
                raise RuntimeError(f'Unpackaged dependency for {name}: {needed}')
            if name.endswith('/libmain.so') and not re.search(r'\bGLOBAL\s+DEFAULT\s+(?!UND\b)\S+\s+SDL_main\b', output):
                raise RuntimeError('Missing exported SDL_main entry point')
            if name.endswith('/libmain.so'):
                for symbol in args.expected_main_export:
                    if not re.search(r'\bGLOBAL\s+DEFAULT\s+(?!UND\b)\S+\s+' + re.escape(symbol) + r'\b', output):
                        raise RuntimeError('Missing required libmain export: ' + symbol)
            artifacts.append(dict(name=name, sha256=hashlib.sha256(content).hexdigest(),
                                  load_alignments=segments, needed=needed))
    alignment = subprocess.check_output([build_tools / 'zipalign', '-c', '-P', '16', '-v', '4', args.apk], text=True)
    badging = subprocess.check_output([build_tools / 'aapt2', 'dump', 'badging', args.apk], text=True)
    for marker in ["package: name='org.alexgordon.study'", "minSdkVersion:'26'", "targetSdkVersion:'35'", "native-code: 'arm64-v8a'"]:
        if marker not in badging:
            raise RuntimeError(f'Unexpected APK metadata; missing {marker}')
    if 'uses-permission:' in badging:
        raise RuntimeError('Unexpected runtime permissions in asset-free APK')
    if args.expected_launcher and f"launchable-activity: name='{args.expected_launcher}'" not in badging:
        raise RuntimeError('Unexpected launcher activity')
    report = dict(status='PASS', apk=str(args.apk), sha256=hashlib.sha256(args.apk.read_bytes()).hexdigest(),
                  artifacts=artifacts, zip_alignment=alignment, badging=badging,
                  checks=['asset-free', 'arm64-v8a', 'SDL_main export', 'dependency closure',
                          '16KiB ELF/ZIP alignment', 'API26/35 metadata', 'no runtime permissions'],
                  limits=['Artifact inspection only; no device execution, decoding or gameplay comparison'])
    if args.expected_launcher:
        report['checks'].append('launcher: ' + args.expected_launcher)
    report['checks'].extend('libmain export: ' + symbol for symbol in args.expected_main_export)
    args.output.write_text(json.dumps(report, indent=2) + '\n')
    print(f'PASS: asset-free APK, {len(artifacts)} arm64 libraries, ELF/ZIP 16KiB alignment')


if __name__ == '__main__':
    main()
