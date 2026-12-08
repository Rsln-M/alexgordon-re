# AGENTS.md: AlexGordon.exe study project

Read this file, then NOTES.md and RESUME.md, at the start of every session.

## Host selection

Read ENVIRONMENTS.md and `.environment.local` (if present) at session start.
The user can say “environment: home” (CachyOS) or “environment: work” (WSL).
Persist an explicit selection with `python3 tools/dev.py select home|work`.
Use that host's asset paths and package commands; recheck installed tools.
Historical work-PC toolchain results do not imply tools exist in a fresh clone.
Prefer `python3 tools/dev.py build|test|run` for host-specific desktop commands.

## Project

Study AlexGordon.exe on a copy I own and reproduce its observable behavior in
portable C++17, with Android as the primary target and desktop Linux for
development. This is a study/preservation project.

Status: Phases 0 to 5a are done (recon, class map, framework diff, file formats,
startup/loader, sObject/sSprite foundation). Details are in NOTES.md.

**Decision: Path B selected, 2026-11-02.** The portable implementation uses
SDL2 and direct OpenGL ES rendering. New portable saves are preferred; legacy
save import is deferred. The first private Android build will use locally
staged assets. See `recon/path_b_transition.md` for the approved roadmap.

Historical Phases 0–5a and their corrections remain intact. The old matching
roadmap is historical reference, not the next-work queue. Reverse engineering
continues on demand for specific behavior needed by the port; do not require
full reconstruction of every class before implementing playable slices.

## Folder guide

- AlexGordon.exe: the target. Read-only. Never run it. Never modify it.
  SHA-256 425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b
- NOTES.md: project memory (phase status, class table of 207 classes, findings
  F-nnn, open questions, verification log, session log). Update it after each
  unit of work.
- RESUME.md: restore and restart instructions.
- prompts/: saved prompts. Do not edit.
- recon/: evidence and reports (recon report, phase*_evidence.md,
  phase*_corrections.md, phase*_handoff.md, phase3_formats.md,
  data_inventory.md, sexyappbase_layout.md, parser outputs). Add new files; do
  not rewrite history. All exports and evidence bundles go here.
- tools/: scripts and tables we wrote (class_table*.json, parse_map.py,
  parse_wrf.py, parse_dtm.py, sexyappbase_*.py). Reuse before writing new ones.
- src/: FROZEN reference reconstruction, including src/framework/ and its
  README.md. Never delete, move, rename, or modify any existing src/ file.
  Nothing here has been compiled or behaviorally verified. Consult later
  correction reports before trusting code or comments.
- port/: location for all new portable implementation work. Not created during
  the documentation transition. No MSVC ABI, padding, or vtable-layout matching
  is required here; use portable types and modern ownership.
- sexy133/: framework baseline (commit b2daf5a). Compare against this. Never
  edit it. (git worktree; not tracked)
- sexy/: the public framework repo at HEAD. History lookup only. Not tracked.
- extracted/: unused (the game has no .pak). Not tracked.
- Game data (read-only, outside the repo):
  /mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS/
  The game ships 2,364 loose files under data/. There is no .pak. data.txt and
  profile.dat in the game root are my own local files, not game content.

## Rules

1. Use the `rea` CLI (`rea-agents`) directly via bash with the Ghidra provider
   (not the REA MCP server) for all facts about the binary, saving verbose
   outputs and evidence bundles under `recon/`. Cite function addresses for
   every claim. Anything unsupported must be labeled "inference" or "unknown".
   Never present a guess as fact.
2. Evidence IDs are content-addressed and can be re-verified, but a new Ghidra
   session may not resolve old ones. When you re-read something, record the
   new evidence ID next to the old one and flag any claim you cannot reproduce.
   Reading an old report is not fresh binary verification. Do not modify the
   Ghidra project or analysis database without approval. Consult saved reports
   first; do not open a new binary session merely to begin portable work.
3. Never store anything needed across sessions in /tmp. Save exports under recon/.
4. Do not reverse engineer library code (CRT, STL, zlib, libpng, IJG JPEG).
   Identify and label only.
5. Framework code: compare against sexy133/ instead of reconstructing from
   scratch. Record match / modified / absent with concrete differences.
   "Match" requires equal vtable size AND at least one method body that agrees.
   Never conclude "match" from names alone.
6. Game classes (cXxx, CXxx, sXxx) are game code, reconstructed from the binary.
   Namespaces vary per class; read them from the RTTI names.
7. Work in small units (one behavior, class, function group, or testable port
   capability at a time). Record each unit in NOTES.md before the next.
8. Historical matching reconstruction uses the function annotation:
   // Original: 0xADDR  Confidence: high|medium|low  Verified: yes|no
   Use "Verified: yes" only for code that was compiled and compared. Do not
   modernize, fix, or add features on the matching-decompile path. Do not guess
   missing behavior; leave a TODO with the address. These rules do not authorize
   edits to frozen src/. New port code must link reproduced behavior to reports,
   original addresses and confidence, but does not need matching layouts or
   per-function binary-comparison annotations. Separate build/test success from
   behavioral conformance; provisional behavior must be explicitly labeled.
9. Do not assume a file exists. If something the code refers to is missing, say
   so and work from what is there.
10. Do not run AlexGordon.exe. Do not modify anything outside this project
    folder without asking me first. Do not use full-access or sandbox-bypass modes.
    Do not modify original game assets. Do not install dependencies without
    approval. Never commit original game assets; a user-created gitignored
    read-only copy under local_assets/ is permitted for sandboxed builds/tests,
    while keeping the original external copy untouched.
11. When a phase is done: update the phase tracker and session log in NOTES.md,
    give a short summary plus the top unresolved questions, then STOP and wait
    for my go-ahead.

## Efficiency rules

Work through several small units within an authorized phase. Record each unit
in NOTES.md and continue. For binary-derived behavior, re-read the cited
evidence before reporting; for portable code, run the relevant build and tests.
Keep reports short: completed units, new findings, verification, open questions.
Stop at phase completion or when blocked. Phase completion does not authorize
the next phase or dependency installation.

## Portable verification

- Keep a separate Path B tracker (B0 onward); preserve old phase numbering.
- Test readers against the available asset corpus and malformed/truncated
  inputs. Exact byte coverage proves framing, not gameplay semantics.
- Verify 800×600 viewport/input transforms, alpha masks, and text encoding.
- Use deterministic input traces and evidence-derived numeric checks for
  movement/collision; compare across rendering rates and later Linux/Android.
- Record implemented, tested, compared, provisional, and unknown behavior
  separately. Without original runtime observations, claim evidence-based
  conformance rather than runtime equivalence.
- Keep originals read-only. Desktop asset configuration is `--asset-root`
  (game root containing data/), falling back to `ALEXGORDON_ASSET_ROOT`.
  Put saves/build artifacts in ignored workspace-local locations, never beside
  the source assets. Store persistent evidence under recon/, not /tmp.

## Tooling notes

- Use the `rea` CLI (`rea-agents`) directly via bash with the Ghidra 12.1.4
  provider (`GHIDRA_INSTALL_DIR`); do not register the bulky REA MCP server.
  Redirect or export verbose CLI outputs/evidence JSON into `recon/` rather
  than dumping them to stdout. The first analysis of the exe is slow; allow
  it time.
- At transition review, the usual C++ compiler, CMake, Ninja, pkg-config and
  Android tools were not on PATH; recheck before proposing setup. Nothing in
  src/ has ever been compiled. A Windows toolchain (VS2005/2008 for exact layouts, or any modern
  MSVC for syntax checks) can be run from WSL through cmd.exe if installed.
  The layout assertions in src/framework/ are only expected to pass with
  VS2005/2008. That toolchain and those assertions are not required for Path B.

## Git hygiene

- Commit before each session. Use one branch per phase (historical phaseN;
  Path B uses path-b-transition, path-b1, etc.). Report any sandbox restriction
  that prevents this; never bypass the sandbox.
- Never commit the exe, game assets, extracted files, or DLLs.
- Do not push anywhere. The repo is private and local.
- At the end of each phase, provide the commands for committing the changes
  directly in the response for terminal use, not in an .md file (user request,
  2026-11-10). Git remains user-managed per the current handoff.
