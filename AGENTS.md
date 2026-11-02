# AGENTS.md: AlexGordon.exe study project

Read this file, then NOTES.md and RESUME.md, at the start of every session.

## Project

Study and reconstruct AlexGordon.exe (PE32, MSVC 2005, PopCap SexyAppFramework,
not packed, RTTI present) on a copy I own. This is a study/preservation project.

Status: Phases 0 to 5a are done (recon, class map, framework diff, file formats,
startup/loader, sObject/sSprite foundation). Details are in NOTES.md.

**Open decision (do not assume an answer; ask me):**
- Path A: matching decompilation (needs VS2005/2008, exact layouts, byte-level checks).
- Path B: behavior-equivalent reimplementation in portable C++ (SDL2 + OpenGL ES,
  target Android). Reuses the file-format and class knowledge in NOTES.md and
  recon/. Would use a new port/ folder; src/ becomes frozen reference.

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
- src/: reconstructed C++ for the matching-decompile path (Main.cpp, GameApp.*,
  ResourceLoader.*, stubs.h). src/framework/ is a copy of the framework with
  SexyAppBase.h patched to match the binary; record every change to it in
  src/framework/README.md.
- sexy133/: framework baseline (commit b2daf5a). Compare against this. Never
  edit it. (git worktree; not tracked)
- sexy/: the public framework repo at HEAD. History lookup only. Not tracked.
- extracted/: unused (the game has no .pak). Not tracked.
- Game data (read-only, outside the repo):
  /mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS/
  The game ships 2,364 loose files under data/. There is no .pak. data.txt and
  profile.dat in the game root are my own local files, not game content.

## Rules

1. Use REA with the Ghidra provider for all facts about the binary. Cite
   function addresses for every claim. Anything unsupported must be labeled
   "inference" or "unknown". Never present a guess as fact.
2. Evidence IDs are content-addressed and can be re-verified, but a new Ghidra
   session may not resolve old ones. When you re-read something, record the
   new evidence ID next to the old one and flag any claim you cannot reproduce.
3. Never store anything needed across sessions in /tmp. Save exports under recon/.
4. Do not reverse engineer library code (CRT, STL, zlib, libpng, IJG JPEG).
   Identify and label only.
5. Framework code: compare against sexy133/ instead of reconstructing from
   scratch. Record match / modified / absent with concrete differences.
   "Match" requires equal vtable size AND at least one method body that agrees.
   Never conclude "match" from names alone.
6. Game classes (cXxx, CXxx, sXxx) are game code, reconstructed from the binary.
   Namespaces vary per class; read them from the RTTI names.
7. Work in small units (one class or function group at a time). Record each
   unit in NOTES.md before the next.
8. Reconstructed code gets a comment above each function:
   // Original: 0xADDR  Confidence: high|medium|low  Verified: yes|no
   Use "Verified: yes" only for code that was compiled and compared. Do not
   modernize, fix, or add features on the matching-decompile path. Do not guess
   missing behavior; leave a TODO with the address.
9. Do not assume a file exists. If something the code refers to is missing, say
   so and work from what is there.
10. Do not run AlexGordon.exe. Do not modify anything outside this project
    folder without asking me first. Do not use full-access or sandbox-bypass modes.
11. When a phase is done: update the phase tracker and session log in NOTES.md,
    give a short summary plus the top unresolved questions, then STOP and wait
    for my go-ahead.

## Efficiency rules

Work through several classes per session instead of stopping after each one.
After each class, record it in NOTES.md and continue. Before reporting,
self-review each function: re-read the cited instructions once and confirm the
code matches. Keep reports short: a table of classes done, new findings, open
questions. Stop only at the end of a phase or when blocked.

## Tooling notes

- REA is registered as an MCP server in ~/.codex/config.toml (Ghidra 12.1.4).
  The first analysis of the exe is slow; allow it time.
- No compiler is currently set up in WSL. Nothing in src/ has ever been
  compiled. A Windows toolchain (VS2005/2008 for exact layouts, or any modern
  MSVC for syntax checks) can be run from WSL through cmd.exe if installed.
  The layout assertions in src/framework/ are only expected to pass with
  VS2005/2008.

## Git hygiene

- Commit before each session. Use one branch per phase (git checkout -b phaseN).
- Never commit the exe, game assets, extracted files, or DLLs.
- Do not push anywhere. The repo is private and local.
