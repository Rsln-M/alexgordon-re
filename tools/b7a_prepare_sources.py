#!/usr/bin/env python3
"""Verify approved local downloads and unpack tools/sources; never downloads."""
import argparse
import hashlib
import json
from pathlib import Path
import tarfile
import zipfile

ROOT = Path(__file__).resolve().parents[1]
BASE = ROOT / "port/build-android-tools"
DOWNLOADS = BASE / "downloads"
SOURCES = BASE / "sources"
ARCHIVES = {
    "SDL2-2.32.10.tar.gz": "https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-2.32.10.tar.gz",
    "SDL2_image-2.8.8.tar.gz": "https://github.com/libsdl-org/SDL_image/releases/download/release-2.8.8/SDL2_image-2.8.8.tar.gz",
    "SDL2_mixer-2.8.1.tar.gz": "https://github.com/libsdl-org/SDL_mixer/releases/download/release-2.8.1/SDL2_mixer-2.8.1.tar.gz",
    "tinyxml2-11.0.0.tar.gz": "https://github.com/leethomason/tinyxml2/archive/refs/tags/11.0.0.tar.gz",
}


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--output', type=Path, default=ROOT / 'recon/b7a_download_manifest.json')
    args = parser.parse_args()
    manifest = {"schema": 1, "artifacts": []}
    old_path = ROOT / "recon/b7a_download_manifest.json"
    old = json.loads(old_path.read_text()) if old_path.exists() else {"artifacts": []}
    locked = {a["file"]: a["sha256"] for a in old["artifacts"]}
    for filename, url in ARCHIVES.items():
        path = DOWNLOADS / filename
        sha = digest(path)
        if filename in locked and sha != locked[filename]:
            raise RuntimeError(f"Changed locked download: {filename}")
        # Official release sources; hashes record fetched bytes, not publisher signatures.
        manifest["artifacts"].append({"file": filename, "url": url,
                                      "sha256": sha, "publisher_checksum_verified": False})
        with tarfile.open(path) as archive:
            top = {Path(m.name).parts[0] for m in archive.getmembers() if Path(m.name).parts}
            if len(top) != 1:
                raise RuntimeError(f"Unexpected archive roots: {filename}")
            if not (SOURCES / next(iter(top))).exists():
                SOURCES.mkdir(parents=True, exist_ok=True)
                archive.extractall(SOURCES, filter="data")
    filename = "commandlinetools-linux-15859902_latest.zip"
    sha = digest(DOWNLOADS / filename)
    if sha != "4e4c464f145a7512b57d088ac6c278c03c9eea610886b35a5e0804e74eedf583":
        raise RuntimeError("Android bootstrap checksum mismatch")
    manifest["artifacts"].append({"file": filename, "sha256": sha,
                                  "publisher_checksum_verified": True})
    filename = "gradle-8.11.1-bin.zip"
    expected = (DOWNLOADS / (filename + ".sha256")).read_text().strip()
    sha = digest(DOWNLOADS / filename)
    if sha != expected or len(expected) != 64:
        raise RuntimeError("Gradle checksum mismatch")
    manifest["artifacts"].append({"file": filename, "sha256": sha,
                                  "publisher_checksum_verified": True})
    if not (BASE / "gradle-8.11.1").exists():
        with zipfile.ZipFile(DOWNLOADS / filename) as archive:
            for entry in archive.infolist():
                dest = (BASE / entry.filename).resolve()
                if not dest.is_relative_to(BASE.resolve()):
                    raise RuntimeError("Unsafe Gradle ZIP member")
            archive.extractall(BASE)
        for path in (BASE / "gradle-8.11.1/bin").iterdir():
            path.chmod(0o755)
    args.output.write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"Verified/unpacked {len(manifest['artifacts'])} archives; {args.output}")


if __name__ == "__main__":
    main()
