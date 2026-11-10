#!/usr/bin/env python3
"""Synthetic archive/import failure tests. All fixtures stay in ignored build space."""
import hashlib
import importlib.util
from pathlib import Path
import subprocess
import struct
import tempfile
import unittest
import warnings
import zipfile

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / 'port/build-b7c-tests'
JAVA = ROOT / 'port/platform/android/app/src/main/java/org/alexgordon/study'
spec = importlib.util.spec_from_file_location('prepare_assets', ROOT / 'tools/b7c_prepare_assets.py')
prepare = importlib.util.module_from_spec(spec)
spec.loader.exec_module(prepare)


class ImportTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        BUILD.mkdir(parents=True, exist_ok=True)
        subprocess.run(['javac', '-Xlint:all', '-d', str(BUILD), str(JAVA / 'AssetInstaller.java'),
                        str(ROOT / 'port/platform/android/tests/AssetInstallerHarness.java')], check=True)

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(dir=BUILD)
        self.addCleanup(self.tmp.cleanup)
        self.base = Path(self.tmp.name)
        self.private = self.base / 'private'
        self.private.mkdir()
        (self.private / 'saves').mkdir()
        for name in ('settings.agc', 'progress.ags'):
            (self.private / 'saves' / name).write_bytes(b'preserve me')
        self.files = {p: ('fixture: ' + p).encode() for p in prepare.REQUIRED}
        self.files['data/images/Русский текст.bin'] = b'utf8 filename'
        self.files['data/empty'] = b''
        self.archive = self.base / 'valid.zip'
        self.make_zip(self.archive)

    def run_import(self, archive=None, mode='install', success=True):
        result = subprocess.run(['java', '-cp', str(BUILD), 'org.alexgordon.study.AssetInstallerHarness',
                                 mode, str(self.private), str(archive or self.archive)], capture_output=True, text=True)
        if success:
            self.assertEqual(result.returncode, 0, result.stderr)
        else:
            self.assertNotEqual(result.returncode, 0, 'Invalid archive unexpectedly accepted')
        for name in ('settings.agc', 'progress.ags'):
            self.assertEqual((self.private / 'saves' / name).read_bytes(), b'preserve me')
        self.assertFalse((self.private / 'game-import').exists())
        return result

    def make_zip(self, output, manifest_files=None, zip_files=None, extra=None):
        files = self.files if manifest_files is None else manifest_files
        manifest = 'AG-ASSETS-1\n' + ''.join(
            f'{hashlib.sha256(data).hexdigest()}\t{len(data)}\t{name}\n' for name, data in files.items())
        with warnings.catch_warnings():
            warnings.simplefilter('ignore', UserWarning)
            with zipfile.ZipFile(output, 'w', zipfile.ZIP_DEFLATED) as archive:
                archive.writestr(prepare.MANIFEST, manifest.encode())
                for name, data in (files if zip_files is None else zip_files).items():
                    archive.writestr(name, data)
                if extra:
                    archive.writestr(*extra)

    def test_valid_and_reimport_preserve_saves(self):
        self.run_import()
        for name, data in self.files.items():
            self.assertEqual((self.private / 'game' / name).read_bytes(), data)
        self.assertTrue((self.private / 'game/.assets-ready').is_file())
        self.assertFalse((self.private / 'game/import.zip').exists())
        self.run_import()

    def test_missing_manifest(self):
        with zipfile.ZipFile(self.archive, 'w') as archive:
            archive.writestr('data/file', b'x')
        self.run_import(success=False)

    def test_missing_required_file(self):
        files = dict(self.files)
        del files['data/maps/map1-1.map']
        self.make_zip(self.archive, files)
        self.run_import(success=False)

    def test_checksum_and_missing_entries_preserve_installation(self):
        self.run_import()
        before = (self.private / 'game/.assets-ready').read_bytes()
        for kind in ('hash', 'missing', 'size'):
            files = dict(self.files)
            name = next(iter(files))
            if kind == 'hash':
                files[name] = b'x' * len(files[name])
            elif kind == 'size':
                files[name] += b'overflow'
            else:
                del files[name]
            self.make_zip(self.archive, zip_files=files)
            self.run_import(success=False)
            self.assertEqual((self.private / 'game/.assets-ready').read_bytes(), before)

    def test_truncated_zip(self):
        original = self.archive.read_bytes()
        for cut in (1, 22, len(original) // 2):
            self.archive.write_bytes(original[:-cut])
            self.run_import(success=False)

    def test_paths_and_duplicates(self):
        for name in ('data/../../saves/settings.agc', '/escape', 'data/../escape',
                     'data\\escape', 'data//escape', 'data/./escape', 'data/x.dll', 'data/a\tb'):
            with self.subTest(name=name):
                files = dict(self.files, **{name: b'x'})
                self.make_zip(self.archive, files)
                self.run_import(success=False)
        self.make_zip(self.archive, extra=('data/empty', b''))
        self.run_import(success=False)
        self.make_zip(self.archive, extra=('data/unexpected', b''))
        self.run_import(success=False)
        files = dict(self.files, **{'data/EMPTY': b''})
        self.make_zip(self.archive, files)
        self.run_import(success=False)

    def test_manifest_size_limits(self):
        manifest = 'AG-ASSETS-1\n' + 'a' * (2 * 1024 * 1024)
        with zipfile.ZipFile(self.archive, 'w', zipfile.ZIP_DEFLATED) as archive:
            archive.writestr(prepare.MANIFEST, manifest)
        self.run_import(success=False)
        self.make_zip(self.archive)
        with zipfile.ZipFile(self.archive) as source:
            manifest = source.read(prepare.MANIFEST).decode()
        first = next(iter(self.files))
        manifest = manifest.replace(f'\t{len(self.files[first])}\t{first}', f'\t{129 * 1024 * 1024}\t{first}')
        with zipfile.ZipFile(self.archive, 'w') as archive:
            archive.writestr(prepare.MANIFEST, manifest)
        self.run_import(success=False)

    def test_total_and_entry_count_limits(self):
        for kind in ('count', 'total'):
            records = list(self.files.items())
            if kind == 'count':
                records += [(f'data/extra{i}', b'') for i in range(10001)]
            lines = ['AG-ASSETS-1']
            for i, (name, data) in enumerate(records):
                size = 128 * 1024 * 1024 if kind == 'total' and i < 5 else len(data)
                lines.append(f'{hashlib.sha256(data).hexdigest()}\t{size}\t{name}')
            with zipfile.ZipFile(self.archive, 'w', zipfile.ZIP_DEFLATED) as archive:
                archive.writestr(prepare.MANIFEST, '\n'.join(lines) + '\n')
            self.run_import(success=False)

    def test_crc_failure(self):
        with zipfile.ZipFile(self.archive) as original:
            manifest = original.read(prepare.MANIFEST)
        with zipfile.ZipFile(self.archive, 'w', zipfile.ZIP_STORED) as archive:
            archive.writestr(prepare.MANIFEST, manifest)
            for name, data in self.files.items():
                archive.writestr(name, data)
        with zipfile.ZipFile(self.archive) as archive:
            info = archive.getinfo(next(iter(self.files)))
        content = bytearray(self.archive.read_bytes())
        filename_size, extra_size = struct.unpack_from('<HH', content, info.header_offset + 26)
        offset = info.header_offset + 30 + filename_size + extra_size
        content[offset] ^= 1
        self.archive.write_bytes(content)
        self.run_import(success=False)

    def test_incomplete_stage_is_not_launchable(self):
        path = self.private / 'game-import/data/maps/map1-1.map'
        path.parent.mkdir(parents=True)
        path.write_bytes(b'partial')
        result = subprocess.run(['java', '-cp', str(BUILD), 'org.alexgordon.study.AssetInstallerHarness',
                                 'ready', str(self.private)], capture_output=True, text=True, check=True)
        self.assertEqual(result.stdout.strip(), 'false')
        self.run_import()

    def test_interrupt_lowspace_and_lock_then_retry(self):
        for mode in ('interrupt', 'lowspace', 'busy'):
            self.run_import(mode=mode, success=False)
            self.assertFalse((self.private / 'game').exists())
        self.run_import()

    def test_recover_after_rename_and_remove_stale_stage(self):
        self.run_import()
        (self.private / 'game').rename(self.private / 'game-backup')
        (self.private / 'game-import/data').mkdir(parents=True)
        (self.private / 'game-import/data/partial').write_bytes(b'incomplete')
        result = subprocess.run(['java', '-cp', str(BUILD), 'org.alexgordon.study.AssetInstallerHarness',
                                 'ready', str(self.private)], capture_output=True, text=True, check=True)
        self.assertEqual(result.stdout.strip(), 'true')
        self.run_import()

    def test_stale_symlink_does_not_delete_target(self):
        outside = self.base / 'outside'
        outside.mkdir()
        sentinel = outside / 'keep'
        sentinel.write_bytes(b'sentinel')
        (self.private / 'game-import').symlink_to(outside, target_is_directory=True)
        self.run_import()
        self.assertEqual(sentinel.read_bytes(), b'sentinel')

    def test_prepare_data_only_and_round_trip(self):
        source = self.base / 'source'
        for name, data in self.files.items():
            path = source / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)
        (source / 'profile.dat').write_bytes(b'exclude')
        (source / 'AlexGordon.exe').write_bytes(b'exclude')
        # Fixture-only fake repo permits testing production's external-output rule
        # while all test writes remain inside the real ignored build directory.
        original_root = prepare.ROOT
        prepare.ROOT = self.base / 'fake-repo'
        try:
            output = self.base / 'prepared.zip'
            records = prepare.prepare(source, output)
            self.assertEqual(len(records), len(self.files))
            self.run_import(archive=output)
            with self.assertRaises(ValueError):
                prepare.prepare(source, output)
            with self.assertRaises(ValueError):
                prepare.prepare(source, source / 'bad.zip')
            with self.assertRaises(ValueError):
                prepare.prepare(source, prepare.ROOT / 'bad.zip')
            (source / 'data/link').symlink_to(source / 'profile.dat')
            with self.assertRaises(ValueError):
                prepare.inventory(source)
        finally:
            prepare.ROOT = original_root

    def test_prepare_source_change_leaves_no_archive(self):
        source = self.base / 'source'
        for name, data in self.files.items():
            path = source / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)
        original_root, original_inventory = prepare.ROOT, prepare.inventory
        prepare.ROOT = self.base / 'fake-repo'
        def changed_inventory(root):
            records = original_inventory(root)
            (root / records[0][0]).write_bytes(b'changed')
            return records
        prepare.inventory = changed_inventory
        try:
            output = self.base / 'changed.zip'
            with self.assertRaises(ValueError):
                prepare.prepare(source, output)
            self.assertFalse(output.exists())
            self.assertFalse(output.with_suffix('.zip.partial').exists())
        finally:
            prepare.ROOT, prepare.inventory = original_root, original_inventory


if __name__ == '__main__':
    unittest.main(verbosity=2)
