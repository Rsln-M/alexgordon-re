# RESUME.md

## Where things stand

Path B was selected on 2026-11-02: behavior-equivalent portable C++17 with
Android as the primary target and desktop Linux for development. Historical
Phases 0–5a remain complete; B0 (documentation transition) is complete.
Read AGENTS.md, NOTES.md, this file, then recon/path_b_transition.md.
Next: B1 Linux asset viewer. The user approved the B1a implementation plan,
dependency installation and path-b1 branch on 2026-11-02. Setup is BLOCKED:
.git remains mounted read-only and sudo requires interactive authentication.
B0 is already checkpointed at 7eceea9 on android-port-planning. No port/
implementation exists yet. Read recon/b1b_setup.md for the exact installation
command and resume prerequisites; do not request the same authorization again.

Key conclusions so far (details and evidence in NOTES.md):
- The exe is a plain MSVC 2005 C++ build, not packed. Built June 2008.
- The framework is pre-1.34, labeled between 1.30 and 1.33, with documented deviations.
  SexyAppBase is the 1.33 layout plus four extra bytes at about +0x564.
  Sexy::Image has 4 extra virtuals (slots 17 to 20, names unknown).
- The game ships 2,364 loose files. There is no .pak.
- Formats are documented in recon/phase3_formats.md (Resources.dtm, .map, .wrf,
  .ini, save files).
- Nothing in src/ has ever been compiled. The entire src/ tree, including its
  framework copy and README.md, is frozen reference material.

## Selected architecture and verification

- New code goes in port/, using C++17, SDL2, direct GLES 2.0 rendering and CMake.
  Proposed support libraries: SDL2_image, SDL2_mixer with Ogg, and TinyXML2.
- Preserve 800×600 logical coordinates and aspect ratio; decouple simulation
  from rendering. 100 Hz is a provisional shell default, not proven gameplay
  timing. Recover timing before validating movement.
- Use new versioned portable saves; defer legacy-save import. First Android
  build uses locally staged user-supplied assets in app-private device storage.
- Configure desktop assets with --asset-root pointing to the game root below,
  or ALEXGORDON_ASSET_ROOT as fallback. Never write to that directory.
- Use existing parsers as development oracles, not Android dependencies. Some
  scripts overwrite historical reports: inspect side effects before running.
- Distinguish structure checks, compilation, tests, and behavior comparison.
  No original execution is authorized; runtime equivalence is not established.

## Correction precedence

Read phase4b/4c/4d/4e corrections and phase5a_evidence before using older claims.
Phase 5a corrects sObject geometry and completes DTM B/C readers; Phase 4e
supersedes Phase 4d's layout/ZYLOM claims; Phase 4b retracts the missing dialog
callbacks. Historical NOTES summaries and old handoffs may retain stale claims.
See NOTES.md §11 and the transition report for the current interpretation.

## What is NOT in the repo (recreate locally)

- AlexGordon.exe: copy from your own game copy into the project root.
  SHA-256 must be 425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b
- sexy/: git clone https://github.com/LolHacksRule/sexy
- sexy133/: git -C sexy worktree add ../sexy133 b2daf5a
  (after restoring from a bundle, run git worktree prune first)
- Game data folder (read-only):
  /mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS
- extracted/: unused (no .pak)

## Tools and setup

- Recheck installed tools first. At transition review Python was available;
  usual C++ compiler, CMake, Ninja, pkg-config and Android tools were absent
  from PATH. DISPLAY/WAYLAND_DISPLAY existed; GLES capability was not tested.
- B1 needs a modern C++17 compiler, CMake, SDL2/SDL2_image and GLES development
  libraries. Audio/XML dependencies can be introduced at their milestones.
- Present exact dependency versions and install commands for approval before
  installation. Do not download dependencies implicitly at configure time.
- Android SDK/NDK, Gradle and device setup belong to B7, not this transition.
- REA/Ghidra 12.1.4 and its JDK are needed only for focused binary questions.
  Use existing reports first; do not reinstall or reconfigure working tools.
  Database/project changes require approval. No broad RE or startup reanalysis.
- VS2005/2008 is relevant only to the frozen matching reconstruction, not B1.

## How to restart

1. Read the context and correction precedence above; inspect git status/diff.
2. Preserve a local checkpoint and use branch path-b1 for authorized B1 work.
   During B0, .git was read-only: branch/checkpoint creation failed. The clean
   pre-edit HEAD was 011c1d8 on android-port-planning. Review and commit the
   four B0 documentation files when normal Git writes are available; no push.
3. Confirm B1 is authorized. Documentation approval alone does not start B1.
4. Inspect host compiler/build dependencies and GLES availability. Request only
   the dependency installations actually needed; do not bypass the sandbox.
5. Implement B1 in port/: display data/images/menu/loading_back.jpg from the
   external directory, preserve the logical viewport, map input, and test the
   image codecs and alpha masks. No gameplay or Android project in B1.
6. Record units and verification under recon/ and NOTES.md, update the B1
   tracker, report unresolved questions, then STOP at phase completion.

## Never commit

The exe, game assets, extracted files, DLLs, or any API keys or login tokens
(~/.codex, ~/.config/opencode).
