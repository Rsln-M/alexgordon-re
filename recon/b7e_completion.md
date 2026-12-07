# B7e and B7 partial phone acceptance — 2026-12-07

B7e and B7 are **DONE at user-reported partial phone-acceptance scope**.
Following the [B7e deferred phone checklist](b7e_device_acceptance.md) on the
`versionCode 4 / 0.1-b7e` APK, the user reported checking steps 1–4, 6, and 7
and confirmed they passed (while noting that not all checks could be performed
reliably, and step 5 was not tested).

## User-reported device checks

- **Checked/passed (user-reported):**
  - Step 1: APK update install retaining existing app data.
  - Step 2: Existing imported assets, menu/touch controls, and explicit save.
  - Step 3: Home backgrounding (≥20s) and return staying paused with no stuck
    contacts and working Resume.
  - Step 4: Screen lock/unlock, app switcher, and both landscape orientations
    without a black/corrupt scene.
  - Step 6: Background/return from main menu and settings (including volume
    preview).
  - Step 7: Back navigation and Save/Continue/settings persistence.
- **Confirmed settings/save separation:** The user observed that saving at
  volume 50, changing volume to 80, and loading the save keeps volume at 80.
  This is the intended behavior: `settings.agc` is stored independently of
  checkpoint saves (`continue.ags`).

## Preserved historical automated verification

Not rerun in this documentation-only closeout; see
[b7e_results.md](b7e_results.md) for the underlying automated evidence:

- Work Debug build without warnings and full desktop CTest 64/64 PASS
  (232.99s), plus focused 6/6 PASS (5.83s).
- Lifecycle 677 checks; surfaceless EGL 3-context destruction/recreation
  regression (Mesa 26.0.8 llvmpipe/GLES 3.2); importer 15/15 PASS.
- 30/30 accepted Linux traces and 233/233 immutable hashes agree.
- Offline APK (`versionCode 4 / 0.1-b7e`) build, checker, and `apksigner` PASS.

## Unverified / deferred items

- **Step 5 (audio-focus interruption):** Real Android audio-focus interruptions
  (call/other app, ducking, overlapping background/focus, denial/reacquisition)
  were not tested on device.
- **Actual Android GLES context-loss occurrence:** Successful return in step 4
  does not prove a real driver context loss occurred on device.
- **Android-side deterministic traces** and device metadata (phone model,
  Android version, ABI, 16 KiB runtime page size, logcat output).
- Earlier unreported B7d checklist details remain unverified ([b7d_completion.md](b7d_completion.md)).
- No original runtime equivalence claim.

## Scope

Documentation-only closeout: no code, `src/`, `port/`, asset, build, test,
APK, ADB, original-executable, Ghidra, or Git changes were made. **B8** remains
`NOT STARTED` pending separate approval.
