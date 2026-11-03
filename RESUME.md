# RESUME.md

## Where things stand

Path B was selected on 2026-11-02: behavior-equivalent portable C++17 with
Android as the primary target and desktop Linux for development. Historical
Phases 0–5a remain complete; B0 (documentation transition) is complete.
Read AGENTS.md, NOTES.md, this file, then recon/path_b_transition.md.
B1 Linux asset viewer is DONE. Implementation is in port/ on path-b1 (started
clean at a7cd2e8). Finalization configure/build passed; CTest 2/2 passed:
293 synthetic checks and 2,934 corpus checks, including all 2,023 JPEG/TGA/GIF
images and 907 mask pairs. The user reported normal WSLg X11 graphical smoke
PASS at 800×600, 1200×600, 600×900 and 1024×768, with clean exit. GLES 3.2,
Mesa 26.0.8, llvmpipe, max texture 16384. llvmpipe is software rendering;
GPU acceleration is not established. This external pass resolves the visible
acceptance blocker. Earlier offscreen resize and sandbox X11 failures remain
historical evidence; causes unknown. Manual clicks/physical high-DPI display
behavior were not separately reported; coordinate conversion is tested.
Read recon/b1_completion.md (current authority), then recon/b1b_results.md for
history. B2 resource foundation is DONE (2026-11-03), implemented in port/ on
path-b2 at base cddcabb. Read recon/b2_completion.md for current resource
interfaces, evidence limits, tests and missing-asset ledger. TinyXML2 11.0.0
is installed (distribution 11.0.0+dfsg-1build1); no Codex installation occurred.
B2 covers bounded DTM, CP1251, INI, manifest/XML comparison, cached images and
headless inspection. Final build and CTest 5/5 PASS; full Python comparison
agrees on 4,939 canonical records, and DTM/XML has zero differences.
Two explicit image paths are missing: welcome_board and
battons (full paths in completion report). Inspector --validate reports these
and exits 1; corpus tests assert the exact ledger. Resource-backed visible
smoke remains unverified: sandbox X11 initialization failed after decoding.
B1's external graphical pass is unchanged. B3 was approved and implemented on
path-b3 at base e62c195 (2026-11-03). B3 is BLOCKED on visible graphics
acceptance: Debug build and all 13 tests PASS; the level loads 3,053 static
candidates, then explicit SDL x11 initialization fails "x11 not available".
Read recon/b3_results.md, recon/b3_map_evidence.md and the full map1-1 coverage
ledger. It accounts for all 3,730 records: 206 decoded metadata, 3,053
provisional static candidates and 471 skipped instances (462 derived bodies
and nine secondary-image paths). Layer geometry/parallax has fresh Ghidra
evidence; lighting, batching, sampling and wrapping remain provisional.
No installation, host changes, escalation, Git commits or branch
changes are authorized inside Codex; the user handles Git manually.

Fresh corrections F-074/F-075 supersede the earlier statements where relevant:
0x5892b0 unconditionally probes basename TGA then JPEG, even with an explicit
extension; the two historical B2 exact-path misses have existing JPG bases/GIF
masks and resolve through this behavior. B2 ResourceStore keeps its explicit
path policy; its test ledger is historical policy coverage, not proof of missing
original runtime resources. 0x408880 layer names are variable NUL strings after
the 30-byte prefix, not fixed32 fields. Full evidence: recon/b3_evidence_04.json.
REA was closed without annotations or saved-database edits.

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
For B3 map bodies and image probing, recon/b3_map_evidence.md takes precedence
over phase3_formats §1.4/3.5 and earlier B2 absence interpretations.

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

- B1b verified GCC 15.2.0, CMake 4.2.3, Ninja 1.13.2, pkg-config 2.5.1,
  SDL2 2.32.10, SDL2_image 2.8.8, EGL/GLES development packages. Original
  game assets remain accessible on a read-only /mnt/c mount.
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
2. Inspect branch/status read-only; user handles checkpoint/branch operations.
   Preserve existing B1b implementation and reports; no Git mutations in Codex.
3. B1/B2 complete; B3 implementation and headless acceptance complete, visible
   acceptance BLOCKED. Read recon/b3_results.md and fresh corrections. Preserve
   prior reports and B1 external smoke provenance. Builds stay under port/build.
4. Existing B3 authorization persists. The user can run the documented
   SDL_VIDEODRIVER=x11 alexgordon_level --smoke-test command in a normal WSL
   terminal, then check interactive pan/zoom/overview, resize and clicks.
   Record user-reported results separately; do not mark B3 done before these
   pass. If a code failure reproduces, fix it within B3; no host changes.
5. Preserve B2 exact-path tests but use the fresh map image resolver for B3.
   Do not confuse policy-specific misses with absent runtime resources. All
   map1-1 candidate images currently resolve. Consult saved/new evidence before
   focused REA; do not regenerate historical outputs or reopen Ghidra by default.
6. Keep all 13 tests as regressions and record units under recon/ and NOTES.md.
   On B3 acceptance update tracker/session log and STOP. B4 remains NOT STARTED
   and requires separate authorization; gameplay/Android have not started.

## Never commit

The exe, game assets, extracted files, DLLs, or any API keys or login tokens
(~/.codex, ~/.config/opencode).
