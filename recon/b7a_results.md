# B7a Android toolchain completion — 2026-11-06

User approves dependency installation and subsequently replies “accept” to the
saved Android SDK agreement. B7a DONE at installation/build-toolchain scope;
B7 overall remains OPEN. B7b Android wrapper is unstarted. First test target:
user-reported Xiaomi12Lite / Android14; build ABI arm64-v8a, minSdk26,
compile/target35. Actual device ABI/page size and connection are unverified.

## Installed and verified

All tools, native sources, caches and build outputs are workspace-local under
ignored port/build-android-tools. Host shell configuration/system packages
unchanged. Existing Java21 reused.

| Component | Actual version / verification |
|---|---|
| SDK command-line bootstrap | build15859902, sdkmanager22.0; publisher SHA256 PASS |
| Gradle / AGP | 8.11.1 / 8.9.2; publisher Gradle hash PASS, AGP load PASS63s (prior turn) |
| SDK platform | API35, revision2 |
| SDK build-tools | 35.0.0 |
| NDK | 28.2.13676358, Clang19.0.1 |
| SDK CMake | 3.22.1 |
| Platform tools | 37.0.1 installed; ADB startup limitation below |
| Native source releases | SDL2 2.32.10, SDL2_image2.8.8, SDL2_mixer2.8.1, TinyXML2 11.0.0 |

Native source SHA256 hashes record downloaded bytes; no independent publisher
checksum claim. Original dependency licenses retained. Approved SDK agreement
accepted with one interactive `y`; no blanket acceptance of unrelated licenses.

SDK install initially failed at build-tools with a TLS handshake error after
NDK installation. Retry succeeded without reinstalling completed packages;
b7a_sdk_install_retry.log and b7a_sdk_installed.log record final success.

## Build verification

tools/android_toolchain_check is an asset-free build/link probe, separate from
game source. Cross-configure/build PASS with SDK CMake and NDK, arm64-v8a,
android-26, C++17, shared libc++. All316 Ninja steps completed. One upstream
SDL sensor API deprecation warning; no probe warning/error. Upstream sources
were not modified.

SDL_image enables bundled stb JPEG plus GIF/TGA; SDL_mixer enables bundled
stb Vorbis. Initial configure exposed default WavPack support; disabled that
unused codec in our probe, preserving the failed configure log. No extra
dependency download or install needed. Final configure/build required no
network and ran in sandbox.

tools/b7a_verify_android.py PASS: all5 package pins checked; SDL2, SDL2_image,
SDL2_mixer, TinyXML2, probe and libc++_shared are AArch64; every inspected LOAD
segment has16384-byte alignment and compatible offset/address congruence.
Dependency tables contain the built libraries and Android system libraries.
Source-preparation rerun, environment-wrapper bash syntax and git diff --check
PASS. All prior61 desktop tests remain untouched; not rerun for setup/probe-only
work. No asset decode, Android runtime or original-game equivalence claim.

Evidence: b7a_native_configure.log (initial WavPack failure),
b7a_native_configure_final.log, b7a_native_build.log, b7a_toolchain_check.log,
b7a_native_elf.log and b7a_toolchain_verification.json (package inventory,
artifact SHA256 hashes, architectures, alignment and dependencies).

## Remaining dependencies for B7b/device work

- ADB37.0.1 attempts to create /home/user/.android even for `adb version`.
  Sandbox blocked it; no directory created. ANDROID_USER_HOME and a temporary
  ANDROID_SDK_HOME trial did not redirect that observed behavior; latter removed.
  No HOME override, outside-project write, ADB server or device action attempted.
  Retained b7a_adb_version.log. Choose an authorized host/ADB configuration before
  phone connection; this does not invalidate the completed native build.
- Android wrapper/SDLActivity, APK build/ZIP alignment, Java compilation,
  staged user assets, app-private storage, touch and lifecycle/audio/context
  recovery remain B7b-e. First APK should contain no original game assets.
- No device ABI/page-size, audible decoder, performance or playthrough checks
  have run. Desktop/Android trace comparison remains later B7 verification.
- English and deferred B6 audio fidelity remain B8.

No original executable run, Ghidra session, frozen-src change, game asset copy/
modification, outside-project installation, system package installation or Git
mutation/push. Network/socket tool approvals from preceding installation work
were reused as necessary; original sandbox failures remain in prior reports.

## User-managed checkpoint

Current branch remains path-b6 at9191ebd. These commands include earlier B7a
planning/install/probe work; downloaded binaries/sources/cache remain ignored.

```bash
git switch -c path-b7
git add NOTES.md RESUME.md recon/b7a_* tools/android_run.sh tools/android_toolchain_check tools/b7a_prepare_sources.py tools/b7a_verify_android.py
git diff --cached --stat
git commit -m "build: install and verify workspace-local Android toolchain"
```

STOP at the authorized B7a boundary; next unit B7b requires go-ahead.
