# B7a Android baseline and setup proposal — 2026-11-06

Status: inventory/proposal prepared; device baseline and dependency approval
pending. User's “go” authorizes B7a work, not dependency installation. No APK
or Android compilation has been attempted. B7 remains open.

## Observed inventory

- User-managed branch path-b6, HEAD 9191ebd. Only the preceding planning
  NOTES.md change was pending at entry. No Git mutations performed.
- Linux CMake4.2.3, Ninja1.13.2, Java/javac21.0.12.1; curl, unzip, Python3
  available. JAVA_HOME=/usr/lib/jvm/java-21-openjdk-amd64.
- pkg-config: SDL2 2.32.10, SDL2_image2.8.8, SDL2_mixer2.8.1, TinyXML2 11.0.0.
  These are host libraries, not Android libraries.
- gradle, adb, sdkmanager, avdmanager not on PATH; Android SDK/NDK environment
  variables unset. No SDK found in checked standard paths: ~/Android,
  ~/android-sdk, ~/.android, ~/.gradle, /opt (empty), /usr/lib/android*,
  Windows User/AppData/Local/Android or Program Files/Android. This is a
  targeted inventory, not proof no SDK exists elsewhere.
- Workspace filesystem reports947GiB available. No device discovery command
  was run; adb is unavailable. Device model, Android release, supported ABIs,
  page size and connection method remain unknown. User asked asynchronously.

## Proposed baseline (subject to device answer)

Build on existing WSL Linux; use workspace-local tools/cache directories so
setup need not change host PATH, shell configuration or system packages.
First ABI arm64-v8a; minSdk26 (Android8), compileSdk/targetSdk35 for this private
prototype. Revisit if the actual device needs a different baseline. Landscape,
GLES2 and the existing800x600 logical viewport remain requirements.

| Component | Proposed pin |
|---|---|
| Java | existing21; no new JDK proposed |
| Android command-line bootstrap | Linux archive build15859902 |
| Android Gradle plugin | 8.9.2 |
| Gradle | 8.11.1 |
| SDK platform / build tools | android-35 / 35.0.0 |
| NDK | r28c, 28.2.13676358 |
| SDK CMake | 3.22.1 |
| Native libraries | SDL2 2.32.10, SDL2_image2.8.8, SDL2_mixer2.8.1, TinyXML2 11.0.0 |

These are deliberate reproducible baseline candidates, not a claim of latest
releases or tested Android compatibility. r28c is in the official archived
downloads. AGP8.9 documents Gradle8.11.1, build-tools35.0.0 and JDK17 minimum;
Gradle8.11.1 supports running on Java21. NDKr28+ defaults to16KiB ELF alignment;
APK/native dependency alignment still needs artifact inspection and device
verification. Installed host CMake4 is retained for desktop; SDK CMake is
isolated for the first Android build.

Native sources should be explicitly downloaded only after approval, checked
and locked by SHA256, then used locally without configure-time downloads.
Keep upstream licenses. Proposed minimal codecs: SDL_image's bundled stb
JPEG backend plus built-in TGA/GIF; SDL_mixer's bundled stb Vorbis option if
confirmed by the pinned source. Disable unrelated external codecs. Different
decoder output must be tested against corpus/masks; do not claim byte-identical
JPEG decoding across Linux/Android. Full Vorbis-file streaming/effect corpus
and audible device tests remain acceptance requirements. Any extra dependency
needed by the build requires an amended explicit proposal.

## Reviewable SDK setup commands (NOT executed)

Run from the project root only after setup approval. SDK licenses are reviewed
interactively by the user; no automatic blanket acceptance. These commands
download/install SDK packages into ignored port/build-android-tools. The
platform-tools package is a rolling SDK package: record its actual revision
after installation rather than claiming it is pinned by this package name.
Gradle/AGP/native-source retrieval is a separate explicit step after approval;
its checksums must be recorded before the Android build.

```bash
mkdir -p port/build-android-tools/downloads
curl --fail --location --output port/build-android-tools/downloads/commandlinetools-linux-15859902_latest.zip https://dl.google.com/android/repository/commandlinetools-linux-15859902_latest.zip
printf '%s  %s\n' '4e4c464f145a7512b57d088ac6c278c03c9eea610886b35a5e0804e74eedf583' 'port/build-android-tools/downloads/commandlinetools-linux-15859902_latest.zip' | sha256sum --check
mkdir -p port/build-android-tools/bootstrap
unzip -q port/build-android-tools/downloads/commandlinetools-linux-15859902_latest.zip -d port/build-android-tools/bootstrap
port/build-android-tools/bootstrap/cmdline-tools/bin/sdkmanager --sdk_root="$PWD/port/build-android-tools/sdk" --licenses
port/build-android-tools/bootstrap/cmdline-tools/bin/sdkmanager --sdk_root="$PWD/port/build-android-tools/sdk" 'platforms;android-35' 'build-tools;35.0.0' 'ndk;28.2.13676358' 'cmake;3.22.1' 'platform-tools'
port/build-android-tools/bootstrap/cmdline-tools/bin/sdkmanager --sdk_root="$PWD/port/build-android-tools/sdk" --list_installed
```

This is not authorization to execute downloads. Bootstrap SHA256 comes from
the official Android Studio download page read this session. SDK package
availability has not been queried with sdkmanager. Device install/staging and
Windows ADB/USB setup are outside this proposal; choose them after the device
answer. No original assets enter the workspace or APK. App-private staging
will need explicit external/device-write authorization.

## B7b implementation findings and acceptance gates

Source observations, not binary claims:

- port/CMakeLists.txt unconditionally finds host pkg-config EGL/GLES, SDL and
  XML and builds executable targets; Android needs imported/source targets,
  system GLESv2/EGL and an SDL main shared library. Preserve desktop tools and
  all61 tests. SDLActivity Java and SDL native library must use the same tag.
- hero_main.cpp requires a command-line/environment asset root and compiles
  AG_SAVE_ROOT to workspace port/saves. Android must supply runtime paths for
  assets and allowed save/settings roots. Both stores already accept a root
  parameter; retain their path/symlink validation and atomic-write behavior.
- Current event loop has keyboard/mouse/window focus handling; multi-touch,
  app lifecycle/audio focus and lost-context resource rebuilding need explicit
  Android work and tests.

B7a exits when host/SDK choice, actual device/API/ABI and exact dependency
proposal are accepted; setup is separately authorized. B7b then requires a
clean asset-free APK build, native/ZIP alignment and ABI checks, and device
launch reaching a clear missing-assets screen. Later B7c-e gates cover assets,
persistence, multi-touch, lifecycle/audio/GLES recovery, deterministic Android
traces and user playthrough. Desktop regressions remain mandatory after code
changes; no regression rerun for this documentation-only unit. No runtime
equivalence claim, binary session or original executable execution.

## Primary documentation checked

- [AGP8.9 compatibility and8.9.2 fixes](https://developer.android.com/build/releases/agp-8-9-0-release-notes)
- [Gradle8.11.1 Java compatibility](https://docs.gradle.org/8.11.1/userguide/compatibility.html)
- [SDL2 Android CMake/SDLActivity integration](https://wiki.libsdl.org/SDL2/README-android)
- [NDK CMake integration](https://developer.android.com/ndk/guides/cmake)
- [Official archived NDK pins](https://github.com/android/ndk/wiki/Unsupported-Downloads)
- [16KiB native-library alignment](https://developer.android.com/guide/practices/page-sizes)
- [SDK bootstrap download/checksum](https://developer.android.com/studio)
- [sdkmanager package and license commands](https://developer.android.com/tools/sdkmanager)
- [SDL2 release2.32.10](https://github.com/libsdl-org/SDL/releases/tag/release-2.32.10)
- [SDL_image2.8.8 build options](https://raw.githubusercontent.com/libsdl-org/SDL_image/release-2.8.8/CMakeLists.txt)
- [SDL_mixer2.8.1 build options](https://raw.githubusercontent.com/libsdl-org/SDL_mixer/release-2.8.1/CMakeLists.txt)
- [TinyXML2 11.0.0](https://github.com/leethomason/tinyxml2/releases/tag/11.0.0)

## User-managed Git checkpoint

Preserve B6 branch history; planning notes from the preceding turn are included.
No Codex Git mutations authorized.

```bash
git switch -c path-b7
git add NOTES.md RESUME.md recon/b7a_setup_proposal.md
git diff --cached --stat
git commit -m "docs: inventory Android prerequisites and propose B7 setup"
```
