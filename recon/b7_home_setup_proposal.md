# B7 home toolchain restoration — 2026-11-09

Status: proposed, not installed. User selected home CachyOS and reports both
desktop visual/audio checks passed. B7a work-PC evidence remains historical;
B7b implementation is authorized, dependency installation needs home approval.

## Observed inventory

Home profile and external data directory resolve. Desktop C++/CMake/Ninja,
SDL2/image/mixer/XML/EGL/GLES are present; Java, javac, Gradle, sdkmanager and
ADB do not resolve on PATH. `port/build-android-tools`, `/opt/android-sdk`,
`~/Android/Sdk` and `~/.android` are absent. No device queried.

## Concrete setup proposal

User installs the JDK in a normal terminal (agent does not use sudo or write
outside the project):

```sh
sudo pacman -S --needed jdk21-openjdk
```

Package reference: https://archlinux.org/packages/extra/x86_64/jdk21-openjdk/
Use `/usr/lib/jvm/java-21-openjdk` for process-local JAVA_HOME, verify Java and
javac versions; do not change system Java selection or shell configuration.

After explicit approval, agent restores these existing B7a pins under ignored
`port/build-android-tools` only:

- commandlinetools-linux-15859902_latest.zip from Google's repository, locked
  SHA256 `4e4c464f145a7512b57d088ac6c278c03c9eea610886b35a5e0804e74eedf583`;
- Gradle8.11.1 binary archive and official SHA256 from services.gradle.org;
- four native archives from URLs and hashes in recon/b7a_download_manifest.json
  (SDL2 2.32.10, image2.8.8, mixer2.8.1, TinyXML2 11.0.0);
- SDK android-35, build-tools35.0.0, NDK28.2.13676358, CMake3.22.1,
  platform-tools (record actual rolling version);
- AGP8.9.2 and transitive build artifacts in the workspace Gradle cache.

Commands after verified download/extraction:

```sh
JAVA_HOME=/usr/lib/jvm/java-21-openjdk bash tools/android_run.sh sdkmanager --sdk_root="$PWD/port/build-android-tools/sdk" 'platforms;android-35' 'build-tools;35.0.0' 'ndk;28.2.13676358' 'cmake;3.22.1' 'platform-tools'
JAVA_HOME=/usr/lib/jvm/java-21-openjdk bash tools/android_run.sh cmake -S tools/android_toolchain_check -B port/build-android-tools/native-check -G Ninja -DCMAKE_TOOLCHAIN_FILE="$PWD/port/build-android-tools/sdk/ndk/28.2.13676358/build/cmake/android.toolchain.cmake" -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-26 -DANDROID_STL=c++_shared -DAG_ANDROID_SOURCES="$PWD/port/build-android-tools/sources"
JAVA_HOME=/usr/lib/jvm/java-21-openjdk bash tools/android_run.sh cmake --build port/build-android-tools/native-check --parallel 4
```

Retain original licenses. Earlier acceptance applies to the same saved SDK
agreement; compare any prompted agreement and ask if it changes. No blanket
acceptance. Save new inventory/probe/alignment logs with home-specific names;
do not overwrite old B7a evidence. Do not run historical helper defaults that
overwrite those reports.

## Gates

Home dependency approval and JDK installation precede Android compilation.
Network restrictions may independently block downloads/build tools; report
them without bypassing the project sandbox restriction. Device/ADB host setup,
APK install and original-asset staging are separate external-write approvals.
No device setup, asset copy, original execution, frozen-source or Git mutation
is included in this toolchain proposal.
