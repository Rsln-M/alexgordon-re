# RESUME.md

## Where things stand

Current authority (2026-11-04): B4, B5a, B5b, B5c1 and B5c2 are DONE; B5 OPEN.
User approved B5c2 with “go”. Current handoff: recon/b5c2_results.md and
b5c2_checkpoint_evidence.md / b5c2_evidence_index.md. B5a remains later-unit
sequence authority. Git remains user-managed on path-b5 at6f5310d with pending
B5b/B5c1/B5c2 files preserved; no Git mutations authorized.

B5c2 adds three animated checkpoints (IDs796/798/799), hero-only once activation,
latest checkpoint and stored respawn coordinates, mixed source-order registration,
terminal notices, drawing and appended --session-trace columns. Sleep/wake/idle
transitions use fresh evidence; random idle uses recovered arithmetic with explicit
portable subset seed1 (original shared seed/other consumers unknown). Reentry
preserves activation/phase. R still creates a fresh session, not death/restart.
Final Debug build and full29/29 tests PASS; focused7/7 PASS. Checkpoint corpus101
checks cover all authored coordinates, endpoint numbers, repeated/ordered contacts,
strict bounds, offscreen/reentry/reset, mixed first64 capacity and draw placement.
Activated fixture600-tick session/RNG traces agree at five simulated rates; CLI
1000-tick real-map traces agree and preserve accepted hero projection exactly.
That demonstration collects4/80 points but reaches no checkpoint. Fresh Ghidra
bundle b5c2_evidence_04.json53 queries,30 exact saved queries reproduce; session
closed without edits. No graphical/original run, installation/host/Git changes.
Graphical pickups/checkpoints, original RNG/camera and death/respawn persistence
remain unresolved. Next proposed unit B5d1 water/fall/damage needs separate
approval. Death/restart is B5d2; HUD/audio/saves B6 and Android B7 unstarted.
Stop at B5c2 completion.

Previous B5c1 handoff (historical): B4, B5a, B5b and B5c1 are DONE. B5 remains
OPEN. User approved B5c1 with “go”; pending B5b work on path-b5 at6f5310d
was preserved. Git remains user-managed; no Git mutations are authorized.
Current handoff: recon/b5c1_results.md, plus b5c1_contact_evidence.md and
b5c1_definition_index.md. B5a remains the later-unit sequence authority.

B5c1 adds181 animated static pickups (148 small,29 big,1 health,3 stars),
a portable LevelSession with one hero, score/health/star state, source-indexed
collection events, spatial registration/activity and once-only lifecycle.
Hero object contacts run before static WRF solving/integration. Serialized
bounds feed grid/activity; bonus.ini animation bounds feed interaction.
Normal parallax1 grid51x12 visits y/x cells with source order per cell and dedup.
Camera remains the B4 portable follow policy; all other actors are excluded
from this supported projection. R starts a fresh session, not death/restart.
CLI --trace preserves B4 columns; --session-trace includes actor phase/flags,
registration and event IDs. Normal CLI draws pickups and prints collection totals.

Final Debug build and full27/27 tests PASS; focused session tests cover181
once-only collections over64/64/53 contacts, all numeric effects, authored
viewport edge/nextafter, grid order/dedup, offscreen freeze/removal and reentry,
no respawn, and explicit nearest/even conversion. Full session traces agree at
five simulated render schedules. CLI1000 ticks collect4 pickups/80 points;
hero projection is byte-identical to accepted B4/B5b baseline including roll.
Fresh evidence: parent b5c1_evidence_03.json44 records, contact exports05/06
98+11 records. Both Ghidra sessions closed without annotations or saved edits.
No original/graphical run, installation, host changes, escalation or Git changes.
Graphical pickup presentation is implemented but not visually accepted yet.
Verification and limitations: recon/b5c1_verification.json and b5c1_results.md.
Next proposed unit: B5c2 checkpoints, requiring separate approval. Stop here.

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
path-b3 at base e62c195 (2026-11-03). B3 is DONE: Debug build and all 13 tests
PASS; user subsequently reported the graphical smoke test passed and controls
work fine. This is user-reported acceptance, not a Codex-observed graphical run.
The earlier sandbox "x11 not available" failure remains historical evidence.
Read recon/b3_completion.md (current authority), recon/b3_results.md,
recon/b3_map_evidence.md and the full map1-1 coverage
ledger. It accounts for all 3,730 records: 206 decoded metadata, 3,053
provisional static candidates and 471 skipped instances (462 derived bodies
and nine secondary-image paths). Layer geometry/parallax has fresh Ghidra
evidence; lighting, batching, sampling and wrapping remain provisional.
No installation, host changes, escalation, Git commits or branch
changes are authorized inside Codex; the user handles Git manually.

B4 was authorized with “go” and implemented on path-b4 (2026-11-03).
Final Debug configure/build PASS without warnings; full CTest20/20 PASS.
Original B4 authority: recon/b4_results.md plus b4_timing_evidence.md,
b4_collision_evidence.md, b4_animation_evidence.md and b4_movement_evidence.md.
port/build/alexgordon_hero provides the normal hero/static-WRF map1-1 slice,
keyboard movement/jump/double jump, eight clips, player-layer insertion and
portable follow camera. Fixed100Hz normal simulation is now evidence-supported.
Per-tick physics and animation traces match at simulated30/60/100/120/144Hz
render schedules; these are not GPU measurements. Static contact ordering,
camera, detailed state/effect behavior and x87 precision have documented limits.
B4 visible smoke failed in sandbox with “x11 not available” (historical).
User subsequently reports smoke PASS and interactive behavior working except
the double-jump roll animation does not complete; double-jump movement works.
B4 remains OPEN for correction acceptance, not general display acceptance.
User approved the correction plan with “go”. The missing tick-driven rotation
and centered pivot are now implemented; see recon/b4_roll_correction.md (latest
handoff) and NOTES.md §11.14. Focused5/5 and full20/20 tests PASS. All old
1000-tick trace columns are unchanged; new angle traces agree at five simulated
render rates. User visual recheck of the rebuilt roll remains required before
closing B4. Existing B4 authorization persists; no B5 work authorized.
Fresh REA export b4_roll_evidence_01.json retained; session closed without
annotations or retained edits.

Latest user report (2026-11-04): viewer window does not open; terminal output
reaches X11/GLES context creation and controls without an error. Source review
found the first draw/swap was gated on keyboard focus. hero_main now presents
before checking focus and keeps drawing while unfocused with gameplay paused.
Rebuilt without warnings; focused5/5 regressions PASS, including cross-rate
traces (recon/b4_window_build.log, b4_window_tests.log). This is a candidate
fix; host visibility remains unverified. Retry the same normal terminal command
and capture the new initial-frame/drawable/flags lines if still invisible.
No GUI launch/host changes attempted; historical sandbox X11 failure is distinct.

Follow-up: user reports no visible window and WARN:COPY MODE. Local Weston log
confirms shared-memory open Input/output error and copy-warning enabled;
WSLg1.0.73.2. Leading diagnosis is WSLg transport failure (Microsoft WSLg
issue1456/discussion312); see recon/b4_wslg_display_diagnostic.md. Suggested
external step: save WSL work, `wsl --shutdown` from Windows PowerShell, reopen
Ubuntu, retry. No shutdown or host changes performed. If persistent, obtain
WSL version and new startup output, then recheck logs; no guaranteed fix claimed.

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
3. B1/B2/B3 complete. Read recon/b3_completion.md and fresh corrections.
   Preserve prior reports and external smoke provenance. Builds stay under
   port/build. B3 visible acceptance is user-reported; original runtime
   equivalence and renderer-specific measurements are not established.
4. B4, B5a, B5b, B5c1 and B5c2 are DONE. Read NOTES.md §11.18 and recon/b5c2_results.md;
   consult b5a_results.md for inventory and later units. Do not repeat completed
   timing/hero/collision reconstruction or WSLg diagnosis. Preserve cumulative
   bundles and historical traces. B5d1/later gameplay requires separate approval.
5. Preserve B2 exact-path tests but use the fresh map image resolver for B3.
   Do not confuse policy-specific misses with absent runtime resources. All
   map1-1 candidate images currently resolve. Consult saved/new evidence before
   focused REA; do not regenerate historical outputs or reopen Ghidra by default.
6. Keep all29 CTest entries as regressions, including object, pickup, checkpoint and session tests.
   User handles Git. Stop at B5c2 completion; approve the next bounded unit
   before implementation. Android and complete-level gameplay remain unstarted.

## Never commit

The exe, game assets, extracted files, DLLs, or any API keys or login tokens
(~/.codex, ~/.config/opencode).
