# B7d implementation results — 2026-11-10

Status: **implemented and automated checks passed; OPEN for manual phone acceptance**.
B7b/c retain their user-accepted scopes. B7e and B8 are unstarted.

## Implemented

Portable touch controller maps device/finger identities to unchanged HeroInput.
Seven translucent controls use the existing 800×600 viewport: four-way D-pad,
J Jump, W Walk and C Crouch. Controls appear only in Android gameplay; direct
finger taps operate existing menus, with touch-generated mouse suppression.
Opposing horizontal directions use the latest press, including keyboard presses.
Each finger releases independently; sliding updates its action. Window dimensions,
focus, background notification and flow transitions clear actions and block old
fingers until release. Android Back follows existing escape/menu navigation.
Pinned SDL2 source handles ACTION_CANCEL by sending pointer-up events.

This is portable UI policy, not recovered original-game touch behavior.
Gameplay simulation, save/settings formats and asset import contracts are retained.
Fixed controls and cardinal D-pad are initial defaults; diagonals use two fingers.

## Verification

- Desktop Debug builds PASS without warnings: b7d1_build.log, b7d2_build.log,
  b7d_build_final.log.
- Final full CTest **62/62 PASS**,37.42s: b7d_desktop_tests_final.log.
- Focused touch/flow/rate tests **3/3 PASS**: b7d_focused_tests.log.
- **5062 touch checks PASS**: b7d_touch_tests.log. Covers independent/reordered
  fingers, repeated jump, walk/crouch/swimming, sliding, opposing directions,
  reset/release, menu-transition gating and logical/wide/high-DPI/portrait mapping.
  Synthetic tick-timestamped touch input produces identical hero physics states
  to equivalent keyboard inputs and across30/60/100/120/144Hz render schedules.
  This does not measure phone event delivery, render performance or ergonomics.
- Importer regression **15/15 PASS**,3.362s: b7d_import_tests.log.
- All **30/30 accepted gameplay traces and231/231 present immutable hashes
  agree**: b7d_trace_comparison.json. Overall baseline status remains INCOMPLETE
  solely for absent AlexGordon.exe and frozen src/framework/SexyAppFramework/bass.dll,
  as in the home handoff. Neither was restored or needed for portable work.
- Offline final APK build PASS,11s: b7d_apk_build_final.log. First sandbox attempt
  failed on Gradle's local daemon socket (b7d_apk_build.log); explicitly approved
  offline retries succeeded. No dependencies installed/downloaded.
- APK checker PASS: six arm64 libraries, SDL_main export, dependency closure,
  asset-free packaging,16KiB ELF/ZIP alignment, API26/35, no runtime permissions,
  ImportActivity launcher (b7d_apk_verification.json and b7d_apk_check.log).
  apksigner PASS (b7d_apk_signature.log). Artifact checks do not establish device
  page-size behavior or original-game runtime equivalence.

## Artifact and next step

APK: `port/platform/android/app/build/outputs/apk/debug/app-debug.apk`,
versionCode3 / versionName0.1-b7d. Install as an update to retain existing data.
Follow [manual phone acceptance](b7d_device_acceptance.md), then report results.
No original-game execution, Ghidra session, asset/frozen-source changes, asset
copying, device/ADB operation, dependency installation or Git mutation/push.
Git remains user-managed on path-b7 at753f462. Stop for user-run phone acceptance;
fix focused failures if reported, close B7d only after acceptance, then STOP.
B7e lifecycle/audio/GLES recovery and broader cross-platform checks remain separate.
