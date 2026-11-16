# B7e deferred phone acceptance

Status: automated work-PC checks and APK inspection are separate from this
pending device checklist. No phone is needed until it is available again.

1. Transfer the versionCode4 / 0.1-b7e APK from
   `port/platform/android/app/build/outputs/apk/debug/app-debug.apk` and install
   it as an **update**, retaining app data. If Android rejects the update due
   to a signing-key mismatch between home/work debug builds, stop and report
   the rejection; do not uninstall or clear data. Debug signing keys are
   workspace-local and matching across hosts has not been established.
2. Start the game using existing imported assets. Verify menu rendering and
   touch move/jump. Make an explicit save before interruption tests. Keep the
   existing installation and imported assets; no reimport is intended.
3. Hold movement/jump, press Home, wait at least 20 seconds, then return.
   Gameplay must remain paused at the same state with no elapsed-time advance
   or stale effects. Release old fingers, tap Resume, then press controls again;
   old contacts must not move the hero. Repeat several times rapidly.
4. Repeat with screen lock/unlock, the app switcher, and both landscape
   orientations. Check letterboxing/control alignment and no stuck movement.
   No black/corrupt scene should remain after return. Ordinary successful
   return alone does not prove an actual GLES context loss occurred.
5. While playing, trigger a real audio-focus interruption (for example a call
   or another app requesting audio focus). Playback must silence and gameplay
   pause, including interruptions that request ducking. After focus returns,
   gameplay stays paused until Resume; stale effects must not replay. Repeat
   with backgrounding and audio interruption overlapping. Merely receiving a
   notification may not request audio focus and is not sufficient evidence.
6. Repeat background/return from the main menu and settings, including a volume
   preview. Preserve the current screen/draft. Audio resumes only when focus
   permits and that screen's existing audio policy permits it. If focus is
   denied, input remains held until focus is granted; report persistent denial.
7. Check Back navigation and Save/Continue/settings persistence. If the OS
   terminates the process, relaunch uses the existing explicit save; live
   unsaved progress is not automatically saved by B7e.

Report passed step numbers and failures with visible/audible behavior. Include
phone model/Android version if available. Agent ADB operations are not required.
Actual context-loss recovery, event delivery, performance, Android deterministic
trace execution and 16KiB-page runtime behavior remain unverified until supported
by device evidence. Optional diagnostic log tags: `AlexGordon` (focus changes),
`SDL` (host interruption/resource rebuild). No original runtime equivalence claim.
