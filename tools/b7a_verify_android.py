#!/usr/bin/env python3
"""Inventory installed B7a SDK and verify native probe artifacts; no device I/O."""
import hashlib
import json
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[1]
BASE = ROOT / "port/build-android-tools"
SDK = BASE / "sdk"
NDK = SDK / "ndk/28.2.13676358"


def sha(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def main():
    packages = {}
    for name in ["platforms/android-35", "build-tools/35.0.0", "ndk/28.2.13676358",
                 "cmake/3.22.1", "platform-tools"]:
        path = SDK / name / "source.properties"
        props = {}
        for line in path.read_text().splitlines():
            if "=" in line and not line.lstrip().startswith("#"):
                key, value = line.split("=", 1)
                props[key.strip()] = value.strip()
        packages[name] = props
    for name, expected in [("build-tools/35.0.0", "35.0.0"),
                           ("ndk/28.2.13676358", "28.2.13676358"),
                           ("cmake/3.22.1", "3.22.1")]:
        if packages[name]["Pkg.Revision"] != expected:
            raise RuntimeError(f"Unexpected package revision: {name}")
    if packages["platforms/android-35"]["AndroidVersion.ApiLevel"] != "35":
        raise RuntimeError("Unexpected SDK API")
    prebuilt = NDK / "toolchains/llvm/prebuilt/linux-x86_64"
    reader = prebuilt / "bin/llvm-readelf"
    files = sorted((BASE / "native-check").rglob("*.so"))
    files.append(prebuilt / "sysroot/usr/lib/aarch64-linux-android/libc++_shared.so")
    expected = {"libSDL2.so", "libSDL2_image.so", "libSDL2_mixer.so",
                "libtinyxml2.so", "libb7a_probe.so", "libc++_shared.so"}
    if {path.name for path in files} != expected or len(files) != len(expected):
        raise RuntimeError(f"Unexpected probe artifacts: {[str(p) for p in files]}")
    artifacts, logs = [], []
    for path in files:
        output = subprocess.check_output([reader, "-h", "-lW", "-d", path], text=True)
        logs.append(f"FILE {path.relative_to(ROOT)}\n{output}")
        if not re.search(r"Machine:\s+AArch64", output):
            raise RuntimeError(f"Wrong architecture: {path}")
        segments = []
        for line in output.splitlines():
            fields = line.split()
            if fields and fields[0] == "LOAD":
                offset, address, alignment = int(fields[1], 0), int(fields[2], 0), int(fields[-1], 0)
                if alignment < 16384 or (address - offset) % 16384:
                    raise RuntimeError(f"Non-16KiB-aligned LOAD segment: {path}")
                segments.append(alignment)
        if not segments:
            raise RuntimeError(f"No LOAD segments: {path}")
        artifacts.append({"path": str(path.relative_to(ROOT)), "sha256": sha(path),
                          "machine": "AArch64", "load_alignments": segments,
                          "needed": re.findall(r"\(NEEDED\).*?\[(.*?)\]", output)})
    report = {"schema": 1, "packages": packages, "artifacts": artifacts,
              "checks": {"package_pins": "PASS", "aarch64": "PASS", "elf_16k_load_alignment": "PASS"},
              "limits": ["Build/link inspection only; probe not executed on Android",
                         "No APK ZIP alignment or device ABI/page-size verification",
                         "ADB version initialization blocked by host ~/.android creation"]}
    (ROOT / "recon/b7a_native_elf.log").write_text("\n".join(logs))
    (ROOT / "recon/b7a_toolchain_verification.json").write_text(json.dumps(report, indent=2) + "\n")
    print(f"PASS: {len(packages)} SDK packages, {len(artifacts)} AArch64 libraries, 16KiB LOAD alignment")


if __name__ == "__main__":
    main()
