# Private Android build (B7e)

Current build adds stay-paused lifecycle/audio-focus handling and GLES resource
recovery. B7d core touch behavior is user-accepted; unreported checklist details
remain unverified. See [B7d completion](../../../recon/b7d_completion.md),
[B7e results](../../../recon/b7e_results.md) and the
[deferred phone checklist](../../../recon/b7e_device_acceptance.md).
B7e and B7 remain OPEN for device acceptance. Existing imported assets and
explicit saves/settings retain their formats; process death does not autosave.
The [B7c transfer checklist](../../../recon/b7c_device_acceptance.md) remains
available if import is needed. B7b/c retain their accepted scopes.

Build from the repository root after approved B7a toolchain provisioning:

```sh
bash tools/android_build.sh --offline
JAVA_HOME=/usr/lib/jvm/java-21-openjdk bash tools/android_run.sh python3 tools/b7b_verify_apk.py port/platform/android/app/build/outputs/apk/debug/app-debug.apk --output recon/b7e_apk_verification.json --expected-launcher org.alexgordon.study.ImportActivity --expected-main-export Java_org_alexgordon_study_GameActivity_nativeAudioFocus
```

The helper uses Gradle8.11.1, AGP8.9.2, NDK28.2.13676358 and SDK CMake3.22.1.
SDK35, minimum26, arm64-v8a. Native codecs and SDL Java sources use the same
local pinned sources as the B7a probe. No configure-time source downloads.
The helper uses installed SDK35.0.0 aapt2 and resolves AGP directly from its
pinned module, allowing offline builds with the B7a cache. Missing dependencies
require separate provisioning approval; no automatic installation is authorized.
Builds/caches/debug signing material are ignored. No system setup is performed.

The APK has no original assets or runtime permissions. ImportActivity is the
launcher; its document picker grants access only to the ZIP you select. Verified
staging promotes to app-private `files/game`. Start launches private GameActivity
in the `:game` process; SDLActivity loads six native libraries and SDL_main.
An app-private file lock prevents replacement while the game reads assets.
This is portable platform policy, not original-game startup behavior.

Native code derives `files/saves` from SDL's internal storage path, resolves Android storage aliases
and retains existing containment/no-symlink/atomic-write checks. Desktop
asset-root arguments, environment fallback and workspace save policy remain.

Host importer/helper tests (JDK and Python only; synthetic data stays ignored):

```sh
python3 tools/test_b7c_import.py
```

## Historical B7b device acceptance

Current status: B7b is complete at user-accepted asset-free shell scope. The
user manually transferred/installed the APK and reported the notice/Back/relaunch
checklist works. See [B7b completion](../../../recon/b7b_completion.md).
Device properties and diagnostic logs remain unverified. The earlier stepwise
[device checklist](../../../recon/b7b_device_acceptance.md) is retained for
historical diagnostics; its commands were not run by the agent. B7c uses the
manual checklist above. GameActivity is now private; the current launcher is
`.ImportActivity`. B7b's direct GameActivity launch and missing-data notice
checks do not apply to the B7c setup screen. Gameplay touch is accepted at B7d core scope; B7e lifecycle/audio focus and
lost-context recovery are implemented with device acceptance pending.
