# B7a approved installation progress — 2026-11-06

User: Xiaomi12Lite, Android14; no existing SDK. Explicit approval: “Approved.
You install them”. Proposed WSL build and arm64-v8a baseline accepted; actual
device ABI/page-size inspection remains unperformed. No device access/setup
requested in this unit. B7a is OPEN until SDK installation and native probe pass.

## Completed

- Six approved archives downloaded inside ignored port/build-android-tools.
  Android bootstrap build15859902 and Gradle8.11.1 pass publisher SHA256 checks.
  Four pinned native sources unpacked with original licenses retained; locally
  calculated hashes (not independently publisher-verified) recorded separately
  in b7a_download_manifest.json. No original assets downloaded/copied.
- tools/b7a_prepare_sources.py verifies tool hashes, locks previously recorded
  archive hashes and unpacks approved local archives; no networking. Repeated
  invocation succeeds. Native archive paths use tarfile's data extraction filter;
  Gradle ZIP paths are checked before extraction.
- Bootstrap sdkmanager22.0 runs with Java21; prints deprecation notice favoring
  Android CLI. No tool migration needed to complete requested SDK installation.
- Gradle8.11.1 runs on existing Java21. AGP8.9.2 and required Maven artifacts
  downloaded into workspace-local Gradle cache. AGP-load probe PASS in63s;
  recon/b7a_gradle_check.log. No Android application/plugin target built.
- tools/android_run.sh supplies process-local SDK/NDK/Gradle paths and caches;
  leaves caller shell and host configuration unchanged. bash -n PASS.
- Build-only C++17 SDL2/image/mixer/XML/GLES/EGL/filesystem linkage probe and
  CMake configuration prepared under tools/android_toolchain_check. Pinned
  mixer source confirms SDL2MIXER_VORBIS=STB, avoiding additional downloads.
  Probe NOT configured/compiled yet because NDK/CMake packages await license.
- git diff --check PASS; desktop code unchanged, no61-test rerun warranted.

## SDK license gate and exact continuation

SDK installer requested only these approved packages:
platforms;android-35, build-tools;35.0.0, ndk;28.2.13676358, cmake;3.22.1,
platform-tools. It reached android-sdk-license, dated January16,2019, and is
waiting at `Accept? (y/N):`. Exact license from cached repository XML saved as
recon/b7a_android_sdk_license.txt. As the setup proposal explicitly reserved
license review for the user, asked asynchronously for acceptance. No answer
received at this handoff; no license accepted. Do not infer refusal or approval.
Package directories are not installed yet. Bootstrap/Gradle/native sources are
present and should be reused without reinstalling or redownloading.

PTY session37107 is waiting; if still alive and user approves, send `y\n` and
inspect any further prompts individually. If it is gone, run the installer
again using the command below (still within existing dependency approval):

```bash
bash tools/android_run.sh sdkmanager --sdk_root="$PWD/port/build-android-tools/sdk" 'platforms;android-35' 'build-tools;35.0.0' 'ndk;28.2.13676358' 'cmake;3.22.1' 'platform-tools'
```

After installation, save --list_installed output and package source.properties
versions under recon/. Verify SDK CMake/NDK/ADB versions without starting an ADB
server or writing to a device. Configure the probe using SDK CMake3.22.1:

```bash
bash tools/android_run.sh cmake -S tools/android_toolchain_check -B port/build-android-tools/native-check -G Ninja -DCMAKE_TOOLCHAIN_FILE="$PWD/port/build-android-tools/sdk/ndk/28.2.13676358/build/cmake/android.toolchain.cmake" -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-26 -DANDROID_STL=c++_shared -DAG_ANDROID_SOURCES="$PWD/port/build-android-tools/sources"
bash tools/android_run.sh cmake --build port/build-android-tools/native-check --parallel 4
```

Keep logs under new recon/b7a_* names. Inspect final shared libraries with NDK
llvm-readelf for AArch64, dependencies and16KiB alignment; include libc++_shared
when inspecting future APK packaging. Compilation/linking is not runtime decode,
device usability or gameplay conformance. B7b implementation remains unstarted.

## Tool restrictions encountered

Initial sandbox curl could not resolve dl.google.com; network tool approval
granted for approved workspace downloads. Gradle daemon local socket blocked
in sandbox (b7a_gradle_sandbox_check.log); approved network execution succeeded
(b7a_gradle_check.log). No rejection occurred. No installation outside project,
system package operation, host configuration change, Git mutation/push, original
game execution, game asset operation or Ghidra session. No dependency approval
needs to be asked again; only the reserved SDK license response is pending.

## User-managed Git

```bash
git switch -c path-b7
git add NOTES.md RESUME.md recon/b7a_* tools/android_run.sh tools/android_toolchain_check tools/b7a_prepare_sources.py
git diff --cached --stat
git commit -m "build: stage approved Android tools and verify Gradle AGP baseline"
```

All downloaded tools, native source trees, caches and future build outputs are
under ignored port/build-android-tools. No SDK/NDK binaries belong in the commit.
