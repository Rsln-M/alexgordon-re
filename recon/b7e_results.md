# B7e implementation and automated handoff — 2026-11-16

**Implemented; automated checks passed; OPEN for phone acceptance and Android
trace execution.** Work profile selected. B7d core touch is user-accepted; see
[b7d_completion.md](b7d_completion.md). B7 remains OPEN; B8 unstarted.

## Implemented

- Portable HostLifecycle independently gates background, window focus and audio
  focus. Loss is sticky across same-batch gain. Interruption pauses PlayerFlow,
  resets held controls, clears transient effects and discards elapsed simulation
  time. Focus recovery requires explicit Resume during gameplay. Menus/settings
  retain their screen and existing audio policy. No automatic process-death save.
- GameActivity requests AudioManager game focus (API26+), pauses for every loss,
  including duck requests, and abandons focus on pause. JNI atomics carry current
  focus and pending loss to the SDL thread. Startup music waits for audio focus.
  Audio-focus denial holds input/audio until focus is granted. Actual callbacks,
  event latency and denial/reacquisition behavior still need phone verification.
- SDL_RENDER_DEVICE_RESET abandons invalid GL names without deleting them in
  the replacement context, refreshes the shutdown context reference, pauses
  gameplay and rebuilds shaders/buffers. Scene-backed CPU images upload lazily
  on the next frame. Drawing is withheld while backgrounded or drawable is zero.
  Initialization failures terminate with the existing native error report.
- Public interfaces: HostLifecycle event/state API; QuadRenderer::abandon_context()
  (no current context required, followed by init() in replacement context);
  GameActivity.nativeAudioFocus(boolean); APK checker --expected-main-export.
  Gameplay/save/settings/import formats are unchanged. Portable host policy,
  not newly recovered original binary behavior.

## Verification

- Work Debug build PASS without warnings (145 steps), then final incremental
  build PASS: b7e_work_build.log and b7e_work_build_final.log.
- Full CTest **64/64 PASS**, 232.99s: b7e_work_tests.log. After the final startup
  audio adjustment, focused lifecycle/graphics/touch/flow/audio **6/6 PASS**,
  5.83s: b7e_focused_tests_final.log. No broader repeat was needed for that change.
- Lifecycle **677 checks**: all 36 loss/recovery orderings, overlapping reasons,
  repeated and same-batch events, held contacts, explicit resume, preserved menu
  screens, no catch-up and equal hero-state traces at30/60/100/120/144Hz.
- Surfaceless EGL regression PASS on Mesa26.0.8 llvmpipe/GLES3.2: three actual
  context destructions/recreations, replacement resource names survive abandon,
  and complete RGBA frames match before/after (including cached textures,
  alpha/tint and repeating/additive quads). This is Linux software-renderer
  verification, not Android driver/context-loss acceptance or visible smoke.
- Synthetic importer **15/15 PASS**, 3.019s: b7e_import_tests.log.
- Final **30/30 accepted traces and233/233 immutable hashes agree**, no missing
  files on this work clone: b7e_trace_comparison_final.json/log. These are Linux
  executions; Android runtime trace comparison remains deferred.
- Existing toolchain pins **5 SDK packages/6 native libraries PASS**:
  b7e_work_toolchain_verification.json and b7e_work_native_elf.log. Java21.0.13.
- Offline APK build PASS41s, final incremental PASS10s:
  b7e_apk_build_local_aapt.log and b7e_apk_build_final.log. Final artifact checker
  and apksigner PASS: b7e_apk_check_final.log, b7e_apk_verification.json and
  b7e_apk_signature_final.log. Six arm64 libraries, SDL_main and audio-focus JNI
  exports, dependency closure, asset-free packaging,16KiB ELF/ZIP alignment,
  API26/35, no runtime permissions, ImportActivity launcher, versionCode4/0.1-b7e.

Initial sandbox Gradle socket failure is retained in b7e_apk_build.log;
approved expanded-permission offline retries were used for the daemon socket.
The work cache lacked the application plugin marker and Maven aapt2: retained
failure logs b7e_apk_build_retry.log and b7e_apk_build_module.log. Fixed resolution
uses the already-cached AGP8.9.2 module and installed SDK35.0.0 aapt2; no downloads
or installations. The aapt2 override is an experimental AGP option; successful
packaging/checks establish this build only. Existing SDK XML-version warning,
Java deprecation note and SDL sensor deprecation warning are retained in logs.

## Artifact and deferred checks

APK: `port/platform/android/app/build/outputs/apk/debug/app-debug.apk`.
SHA256: `605c4fa4fb626dcb173b58519ca1c8f339be8970022d2da90b25f8464308da69`.
Install as an update when the phone returns; do not clear existing data.
Home/work debug-key compatibility is unknown. If an update is rejected for a
signature mismatch, retain the installation and report it; do not uninstall.
Follow [deferred phone checklist](b7e_device_acceptance.md).

No agent phone/ADB operation, emulator, visible desktop launch, original game
execution, Ghidra session, dependency install/download, original asset copy/change,
frozen-source change or Git mutation/push. Git remains user-managed on path-b7
at bd504fc. Android focus delivery, suspend/resume, graphics recovery, ergonomics,
performance, device page size and actual cross-platform traces remain unresolved.
Stop at this automated handoff; do not mark B7e/B7 complete or start B8.
