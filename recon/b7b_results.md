# B7b home Android wrapper — 2026-11-09

Status: implementation and artifact verification PASS; **B7b remains OPEN for
device acceptance**. B7c-e unstarted. User selected home, accepted home desktop
visual/audio checks, authorized implementation, approved workspace toolchain
restoration and installed Java21.0.12.1. No device operation authorized/executed.

## Implemented

- Restored pinned SDK/Gradle/native sources locally; home probe PASS316 steps,
  all5 SDK packages and6 AArch64 shared libraries with16KiB ELF alignment.
  Home reports use b7_home_*; work-PC B7a reports are preserved.
- Gradle8.11.1/AGP8.9.2 wrapper, compile/target35, min26, arm64-v8a, Java17
  bytecode on Java21. SDL2 Java/native2.32.10 share the same source archive.
  SDLActivity loads libc++, SDL2/image/mixer/XML and libmain; exported SDL_main
  uses the existing portable game code. Shared dependency CMake is reused by
  probe and APK; desktop tools/tests retain host pkg-config dependencies.
- Android defaults assets to app-private files/game; saves/settings derive
  files/saves from canonicalized SDL internal storage. Existing store path,
  symlink and atomic-write checks remain. Desktop CLI/env/save behavior stays.
- Missing map1-1 produces a Java text overlay and native SDL event wait, with
  no game-resource decode. Back/quit returns from the native entry point.
  This platform policy is provisional until device acceptance. Partial/corrupt
  staged data is not B7b's supported case; asset validation/staging is B7c.
- Pinned NDK's libc++ lacks floating from_chars. Replaced only two existing
  turtle configuration conversions with shared finite_decimal(string_view),
  a strict classic-locale decimal/scientific parser. Tests cover fractions,
  signed exponents, negative zero, invalid/trailing/NUL input, nonfinite,
  overflow/underflow-to-zero and a process locale using decimal commas.

## Verification

- Final desktop Debug build PASS; full61/61 CTest PASS56.85s, focused5/5
  resource/turtle tests PASS5.46s. Logs b7b_portability_build_final.log,
  b7b_portability_full_tests.log and b7b_portability_tests.log.
- All30 baseline gameplay comparisons PASS; all231 available immutable hashes
  PASS. Aggregate intentionally INCOMPLETE: original exe and frozen reference
  bass.dll are absent in this clone. They were not created, changed or needed
  for the portable build. Report b7b_portability_trace_comparison.json.
- Online APK build PASS33s; final offline build PASS17s after Java target
  cleanup. APK about5.8MiB, ignored path:
  port/platform/android/app/build/outputs/apk/debug/app-debug.apk.
- b7b_verify_apk.py PASS: no asset tree/original binary, exactly6 uncompressed
  arm64 libraries, SDL_main export, dependency closure,16KiB ELF LOAD/ZIP
  alignment, correct package/API metadata and no runtime permissions.
  apksigner verification PASS. Report/hash b7b_apk_verification.json;
  b7b_apk_signature.log records signature schemes.
- Four malformed packaging fixtures reject as expected: asset tree, missing
  native library, compressed native library and unexpected ABI. Report
  b7b_apk_negative_checks.json; synthetic fixtures stay ignored in apk-check.
- bash syntax, Python compilation and git diff --check PASS. No frozen-source
  diff. Existing host helper/docs/logs preserved. Git is user-managed.

Initial native build failed on unavailable floating from_chars; initial offline
retry lacked AGP's aapt2 artifact. Both corrected; failed logs retained. The APK
checker was corrected for SDL's system GLES1 dependency and aapt2's actual
minSdkVersion label. Final checks above use the final artifact. One upstream
SDL sensor deprecation warning; Java compilation reports deprecated APIs,
including upstream SDL and the compatible Back handler. No compiler error
remains; obsolete Java8 source/target warnings removed by explicit Java17.

## Remaining gate

Device connection, actual ABI/page size, launch, native/Java startup messages,
visible notice, Back exit and second launch remain unverified. Exact commands
are in port/platform/android/README.md. Host ADB may initialize ~/.android;
that outside-project setup and phone APK installation need explicit user
authorization or user execution. No ADB server, install, launch, original asset
staging or device runtime claim yet. No original executable/Ghidra use, asset
copy/modification, frozen-source change or Git mutation/push.

Later B7c-e cover staged assets, persistence on device, touch, lifecycle/audio
focus, graphics recovery and Linux/Android gameplay comparison. B8 retains
English and accepted audio fidelity deferrals. Compilation and synthetic
desktop traces do not establish original runtime equivalence.

## User-managed checkpoint

The existing branch is path-b7; no new branch is necessary. These explicit
paths also include pending home setup work already present at session start:

```sh
git add .gitignore AGENTS.md ENVIRONMENTS.md NOTES.md RESUME.md tools/dev.py recon/home_cachyos_*.log
git add port/CMakeLists.txt port/src/hero_main.cpp port/src/text.cpp port/src/turtles.cpp port/src/turtle_combat.cpp port/include/alexgordon/resources.hpp port/tests/resources.cpp port/cmake port/platform/android
git add tools/android_run.sh tools/android_build.sh tools/android_toolchain_check tools/b7a_prepare_sources.py tools/b7a_verify_android.py tools/b7b_verify_apk.py tools/verify_b6ef.py recon/b7_home_* recon/b7b_*
git diff --cached --stat
git commit -m "build: add verified private Android shell and home toolchain support"
```

Review staged paths; SDK/native downloads, APKs, caches, saves and signing
material stay ignored. No push. B7b is not complete until device acceptance.
