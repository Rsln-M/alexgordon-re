# B6e–B6f settings/audio progress handoff — 2026-11-06

User authorized with “continue”. B6d saves accepted by user report. Settings
implemented; audio dispatch/catalog tested with silent backend. **B6 remains
OPEN. SDL2_mixer is absent, so its backend branch is not compiled or decoded
and audible output is not available in the current build.** B6c visual review
and settings/audio graphical/audible acceptance remain pending.

## Implemented

- Russian settings screen from main/pause: fullscreen, independent music and
  effects levels0..100, keyboard/mouse, Apply/Cancel and preview hooks. Volume
  rows use left/right keys or left/right half clicks; Enter increases volume.
  Fullscreen applies only on Apply. Main/pause row spacing reduced to fit the
  added entry. Input/time barriers preserve pause and prevent held-key leakage.
- Separate portable settings interface/8-byte versioned storage in ignored
  `port/saves/settings.agc`, using `--save-dir` when supplied. Missing settings
  default to windowed/100/100; invalid settings produce notice and defaults.
  Exclusive temporary file/fsync/checked-close/rename with root/symlink checks;
  failed writes preserve old settings. Stale temporary files are retained.
  Apply failure keeps the panel open and attempts fullscreen rollback.
- Sound catalog reads135 manifest entries and sound.ini variant groups/levels.
  Shipped lucky_star maps to BONUS_SLEEP, and the code follows that asset key.
  Read-only GameplayAudio projection dispatches jump/double/land/damage/death,
  pickup/checkpoint/secret/turtle, swim boost and exit transitions. Fixed-tick
  feedback covers footsteps/swim/tutorial. Headless inspection/traces and smoke
  bypass device/settings initialization. No gameplay/RNG state is changed.
- Silent backend and optional SDL2_mixer backend; music/effects mute/levels,
  Ogg support, bounded32-channel playback, focus/pause, settings preview and
  restart/retry/load clearing. No audio asset copies or writes. Backend/config
  errors are nonfatal; detailed stderr and Russian settings status are provided.

## Evidence and limitations

Fresh66-record Ghidra export: b6f_evidence_03.json; audio report/index:
b6f_audio_evidence.md / b6f_evidence_index.md. Two historical exact selectors
reproduce identical evidence IDs. Session closed without annotations/snapshot.
No original execution. Several navigation selectors resolve to different
canonical function entries and support no claim about the requested address.

Independent audio RNG, centered mixing (no original distance attenuation),
menu/theme1 music choice without original playlist/fades, fixed feedback clocks
and once-per-prompt tutorial speech are explicit portable approximations. Secret
string mapping remains provisional. Continuous water sounds, exact global
feedback phase and remaining animation/object sounds are incomplete. Settings
are portable policy, not legacy-profile compatibility. Directory power-loss
and concurrent-writer guarantees remain outside this unit. Android remains B7;
English remains B8. Runtime equivalence is not established.

## Verification

- Build without warnings: b6ef_build_final.log. This is the **no-mixer branch**;
  SDL2_mixer branch remains uncompiled pending installation.
- Final focused8/8 PASS45.75s: b6ef_focused_final.log. Includes settings storage/
  flow, audio unit/corpus, menu geometry, existing flow and portable saves.
- Audio projection tests cover edge/order/cadence/reset, duplicate rendering,
  four pickup cues on the real1000-tick route and identical event traces at
  simulated30/60/100/120/144Hz.135 manifest paths have valid Ogg framing;
  actual Ogg decoding is not verified in this build.
- All30 six-schema gameplay traces match accepted baseline; all233 frozen
  exe/src/prompts hashes unchanged: b6ef_trace_comparison.json. Reusable checker:
  tools/verify_b6ef.py. No original/GUI run, installs, original asset changes/
  copies, host/Git mutations or pushes. git diff --check PASS.
- Full59/59 regression PASS690.84s, retaining all56 prior tests:
  b6ef_tests_full.log. Aggregate source/executable hashes and verification
  boundaries: b6ef_verification.json.

## Dependency and review gate

Ubuntu26.04 candidate: libsdl2-mixer-dev2.8.1+dfsg-5 (SDL2_mixer2.8.1). No package
was installed by Codex. AGENTS.md rule10 says “Do not install dependencies
without approval” and forbids sandbox-bypass modes. User-managed setup:

```bash
sudo apt install libsdl2-mixer-dev=2.8.1+dfsg-5
```

Then within the workspace:

```bash
cmake -S port -B port/build
cmake --build port/build -j 4
ctest --test-dir port/build -R '^audio_' --output-on-failure
```

With the dependency present, CMake registers audio_decode_corpus under SDL's
dummy audio driver. It must compile the mixer branch and decode135 effects/
7 music tracks. Next verify unavailable-device/missing-clip behavior, then the
normal app through the user's visible desktop/audio environment:

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Check fullscreen at multiple window sizes, Apply/Cancel and persisted settings
after relaunch; independent mute/volume; menu/game music; pickup/jump/checkpoint/
damage/turtle/exit cues; focus/pause/preview/retry/load. Recheck B6c pickup/exit/
water visuals. Do not mark B6 complete before the dependency/verification and
user acceptance gates are resolved. Remaining audio fidelity limits need an
explicit disposition before B6 closeout.

## User-managed checkpoint

Existing branch path-b6, base192be6a. No Git mutations or pushes by Codex.
After reviewing this incomplete audio checkpoint, optional commit commands:

```bash
git add NOTES.md RESUME.md port recon tools/verify_b6ef.py
git diff --cached --stat
git commit -m "feat: add persistent settings and audio dispatch foundation"
```
