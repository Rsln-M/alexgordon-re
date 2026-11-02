# RESUME.md

## Where things stand

Goal at pause: study and reconstruct AlexGordon.exe (PopCap SexyAppFramework,
MSVC 2005). Phases 0 to 5a are done. Read NOTES.md first, then the latest
recon/phase*_corrections.md files, which retract several early claims.

Key conclusions so far (details and evidence in NOTES.md):
- The exe is a plain MSVC 2005 C++ build, not packed. Built June 2008.
- The framework is stock SexyAppFramework from somewhere between 1.30 and 1.33.
  SexyAppBase is the 1.33 layout plus four extra bytes at about +0x564.
  Sexy::Image has 4 extra virtuals (slots 17 to 20, names unknown).
- The game ships 2,364 loose files. There is no .pak.
- Formats are documented in recon/phase3_formats.md (Resources.dtm, .map, .wrf,
  .ini, save files).
- Nothing in src/ has ever been compiled.

## Pending decision

- Path A: matching decompilation (needs VS2005/2008, exact layouts).
- Path B: behavior-equivalent port in portable C++ (SDL2 + OpenGL ES) aimed at
  Android. Skips the old-compiler requirement. Would use a new port/ folder and
  freeze src/ as reference.

## What is NOT in the repo (recreate locally)

- AlexGordon.exe: copy from your own game copy into the project root.
  SHA-256 must be 425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b
- sexy/: git clone https://github.com/LolHacksRule/sexy
- sexy133/: git -C sexy worktree add ../sexy133 b2daf5a
  (after restoring from a bundle, run git worktree prune first)
- Game data folder (read-only):
  /mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS
- extracted/: unused (no .pak)

## Tools needed

- WSL with Ubuntu, Node.js (22.x >= 22.23.4, 24.x >= 24.22.1, or 26.12.1+), npm
- Ghidra 12.1.4 (GHIDRA_INSTALL_DIR) and a JDK (JAVA_HOME, Java 21)
- REA: npm install --global rea-agents, then npx rea-agents@latest setup
  (choose Codex). REA entry lives in ~/.codex/config.toml with startup_timeout_sec,
  tool_timeout_sec and REA_GHIDRA_STARTUP_TIMEOUT_MS raised for Ghidra.
- Codex CLI in WSL (npm install -g @openai/codex). Do not trust broad folders:
  only /home/user/re/alexgordon should be marked trusted.
- Optional: VS2005/2008 on Windows for exact layout checks, run from WSL through
  cmd.exe. Not needed for Path B.

## How to restart

1. cd ~/re/alexgordon && git status (should be clean)
2. git checkout -b <next-phase-branch>
3. Start codex. It reads AGENTS.md automatically.
4. First message: ask it to read AGENTS.md, RESUME.md and NOTES.md, confirm REA
   is connected to Ghidra, and re-verify three facts from NOTES.md with fresh
   reads (for example AddPakFile("main.pak") at 0x518040, the sObject vtable at
   0x601494 having 17 slots, and GameApp's constructor at 0x47f2f0). Do nothing
   else until those match.
5. Resolve the pending decision, then continue with the next phase.

## Never commit

The exe, game assets, extracted files, DLLs, or any API keys or login tokens
(~/.codex, ~/.config/opencode).
