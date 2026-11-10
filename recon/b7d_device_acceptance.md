# B7d manual phone acceptance

Status: implemented; user-run phone acceptance pending. No ADB required.

1. Transfer `port/platform/android/app/build/outputs/apk/debug/app-debug.apk`
   to the phone and install it as an **update** (versionCode3, 0.1-b7d).
   Keep the existing installation to preserve imported assets/settings/saves.
2. Open Alex Gordon Study and tap Start game. Reimport should not be needed.
   Verify menu taps activate once. Open Continue or New Game.
3. During gameplay, verify the left four-way D-pad and right J (Jump),
   W (Walk), C (Crouch) buttons are readable, with visible pressed highlights.
   Menus should hide the controls. The top-right Меню button stays available.
4. Hold left/right and tap J with another finger. Release/repress J in the air
   to double jump. Release either finger first; the other action must remain.
   Hold W while moving to walk; hold C to crouch. Slide between controls and
   off a control: the old action must release. Release all fingers: no sticking.
5. At water, check D-pad up/down swimming, plus horizontal movement.
   The pad is four-way; simultaneous axes require separate fingers.
6. While holding movement, tap Меню with another finger. Resume, release all
   fingers, then press movement again. The hero must not move from the old
   held contact. Check Android Back pauses gameplay and goes back in menus.
7. Turn the phone to the opposite landscape orientation. Check control
   alignment and release/repress movement. If there are black side margins,
   taps there must not activate menus or controls.
8. Save through the pause menu, quit/relaunch, and verify Continue and settings
   remain available. Report failures with the step number and visible behavior.

Device-only acceptance is not yet observed. Report readability/comfort and
which checks passed; phone model/Android version are useful if available.
Full background/audio-focus/graphics recovery remains B7e. This checklist
makes no original-game runtime-equivalence or device16KiB-runtime claim.
