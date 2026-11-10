# B7b device acceptance — 2026-11-09

Closeout: user subsequently chose manual APK transfer/install and reported
“checked, it works” after notice/Back/relaunch instructions. B7b is complete
at that user-accepted scope; see [completion](b7b_completion.md). Device
properties/logs below were not supplied and remain unverified. The pending
status and command workflow below record the earlier handoff.

Status: **PENDING user-run device checks**. User selected “I run commands”
and then authorized implementation of that plan. The agent has not started
ADB, initialized host Android storage, installed an APK or operated the phone.
B7b stays OPEN; B7c-e stay unstarted.

## Artifact recheck

Existing APK: `port/platform/android/app/build/outputs/apk/debug/app-debug.apk`.
Fresh inspection PASS: asset-free, exactly six arm64 libraries, SDL_main export,
dependency closure, 16KiB ELF/ZIP alignment, API26/35 and no runtime permissions.
Evidence: `recon/b7b_acceptance_apk_verification.json` (includes APK SHA256).
Fresh `apksigner verify` exited 0. No app code changed for this acceptance unit;
desktop regression results remain those in `recon/b7b_results.md`, not a new run.

## 1. Device baseline — run in your terminal

From the repository root, connect the intended Xiaomi 12 Lite, enable USB
debugging, and accept its USB authorization prompt. These commands may create
host `~/.android`; device installation and launches below are user-run.

```sh
bash tools/android_run.sh adb devices -l | tee recon/b7b_device_list.log
```

Choose its serial from the list. It must show `device`, not `unauthorized` or
`offline`. Set the variable below to that serial in the same terminal. All
subsequent commands explicitly select that device.

```sh
ag_phone_serial='REPLACE_WITH_PHONE_SERIAL'
bash tools/android_run.sh adb -s "$ag_phone_serial" shell getprop ro.product.model | tee recon/b7b_device_model.log
bash tools/android_run.sh adb -s "$ag_phone_serial" shell getprop ro.product.cpu.abilist | tee recon/b7b_device_abi.log
bash tools/android_run.sh adb -s "$ag_phone_serial" shell getprop ro.build.version.release | tee recon/b7b_device_android.log
bash tools/android_run.sh adb -s "$ag_phone_serial" shell getconf PAGE_SIZE | tee recon/b7b_device_page_size.log
```

Require the intended phone and `arm64-v8a` in the ABI list; record actual
Android version and page size. A 4096-byte device cannot establish execution
on a 16384-byte device; the APK alignment check is separate. If connection,
authorization or ABI checks fail, stop and send the output before installing.

## 2. Install and first launch

```sh
bash tools/android_run.sh adb -s "$ag_phone_serial" install -r port/platform/android/app/build/outputs/apk/debug/app-debug.apk | tee recon/b7b_device_install.log
```

Require `Success` before continuing. If installation fails, send its error;
do not uninstall an existing app or clear its data to work around the failure.

```sh
bash tools/android_run.sh adb -s "$ag_phone_serial" shell am start -W -n org.alexgordon.study/.GameActivity | tee recon/b7b_device_launch_1.log
bash tools/android_run.sh adb -s "$ag_phone_serial" logcat -d -v threadtime -s AlexGordon SDL AndroidRuntime | tee recon/b7b_device_logcat_1.log
```

Require a visible “Game assets are not installed” notice, no crash or hang,
and both `Android asset-free native startup ready` and
`Missing-assets screen displayed` in logs for this launch. Check timestamps:
old log entries alone do not prove this launch succeeded. No assets are staged.

## 3. Back and relaunch

Press Back on the phone. Confirm the activity closes and returns to the
previous screen. Then run:

```sh
bash tools/android_run.sh adb -s "$ag_phone_serial" shell am start -W -n org.alexgordon.study/.GameActivity | tee recon/b7b_device_launch_2.log
bash tools/android_run.sh adb -s "$ag_phone_serial" logcat -d -v threadtime -s AlexGordon SDL AndroidRuntime | tee recon/b7b_device_logcat_2.log
```

Require the same notice and startup messages for the second launch, without
native-library/version errors, Java/native crashes or hangs. Send the command
outputs or saved log paths, plus these observations:

- First launch notice: pending.
- Back closes activity: pending.
- Second launch notice: pending.
- Crash, hang or library error: unknown.

## Closeout after results

Agent reviews logs and user observations, records actual device properties
and user-observed acceptance, then updates NOTES tracker/session log, RESUME
and a new completion report. Any failed unit keeps B7b OPEN; correct only its
cause, run relevant tests and APK checks, then repeat the affected phone checks.
Run the full desktop suite before closing B7b. Provide user-managed checkpoint
commands from `recon/b7b_results.md`, including this report and new acceptance
evidence; review staged paths and do not push. Stop at B7b completion.

Gameplay, assets/persistence on device, touch controls and lifecycle/audio/GLES
recovery are subsequent B7c-e work. Device shell acceptance does not establish
gameplay conformance or original runtime equivalence.
