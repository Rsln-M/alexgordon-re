# B6b menu/pause flow handoff — 2026-11-06

Authorized by user “go”; scope is the bounded B6b menu/pause/dialog slice.
B6 remains open. Graphical acceptance of B6a/B6b is still pending.

## Implemented

- PlayerFlow separates main, play, pause, life retry, game over, completion and
  confirmation. Launch waits at main menu; New Game resets the supported level.
- Keyboard arrows/Tab select, Enter/Space activate, Escape pauses/resumes/goes
  back; mouse coordinates use existing letterbox/high-DPI800x600 transforms.
  The original menu_botton image supplies a clickable pause control. R direct
  reset is removed; destructive reset/menu/quit choices confirm, Cancel first.
- Pause, modal, unfocused/minimized states freeze simulation and oxygen fade.
  Focus loss opens pause; focus return alone does not resume. Transitions drop
  wall-time/remainder and block held gameplay keys until released. Death/win
  animations finish before the terminal screen is shown. Retry queues the
  existing LevelSession checkpoint restore; full reset starts three lives anew.
- External original background/fonts/plate remain read-only. Reduced layout,
  FONT_TUTORIAL labels, navigation, confirmations and single-level replay are
  portable policy. Original save-and-exit is not promised. Original profile /
  map/shop/progression/options, settings/saves/audio and Android remain later.

## Evidence and verification

Fresh static REA/Ghidra42 records and selected external DTM properties/six
existing image hashes: b6b_menu_evidence_01.json, _02.json, _assets.json;
index/report b6b_menu_evidence_index.md / b6b_menu_evidence.md. Three prior exact
queries reproduce. Root reviewed the fresh pause update/callback exports.
High-confidence bounded pause support:0x4a1000 sets62f219,0x47b020 gates gameplay,
0x4a12c0 clears it. Escape0x47bc50 calls opener0x4789e0. Original launch and
terminal state13/14 progression remain partially unknown; replay is policy.

Focused3/3 PASS (b6b_focused_review.log):143 unit flow checks;379 including real
session integration;10804 menu geometry checks. Covers cancellation/confirmation,
invalid hidden actions, input latch, partial-tick discard, long-pause resume,
viewport edges/high DPI/letterboxing, pause state/RNG trace preservation,
byte-equality with uninterrupted play and lethal retry versus fresh reset.
Final build without warnings; full50/50 CTest PASS170.96s (all47 prior tests
retained). Allsix1000-tick schemas agree at30/60/100/120/144 simulated Hz
(30 comparisons);233 frozen exe/src/prompts hashes unchanged. Final executable
and implementation/test hashes are bound in b6b_verification.json.
No original or portable GUI execution; no GPU/visual equivalence claim.

No installation, original execution, asset writes/copies, host changes, Ghidra
annotations/snapshot or Git mutations. Existing path-b5 at b9a8634 and earlier
uncommitted B5/B6 work preserved. User requests commit commands at each phase
closeout; AGENTS.md records this preference.

## User graphical acceptance

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Check main New Game; movement/jump; Escape and mouse menu pause; held Space on
resume; focus loss/return; resize wide/tall; Retry after life loss; restart,
return-to-menu and quit cancel/confirm; completion replay. Confirm B6a HUD,
Russian prompts and illustrations remain readable. Top limits: portable reduced
art/layout, missing original font punctuation, no saves/settings/audio, original
profile/progression/dialog timing and existing gameplay fidelity limits.

STOP after B6b implementation/automated verification. Next B6 unit requires
separate approval after graphical review.

## Commit commands

These capture earlier pending B5/B6 implementation/evidence along with B6b;
shared files contain cumulative changes, so this is not a B6b-only commit.
No original assets or executable are included; ignored builds stay untracked.

```bash
git switch -c path-b6
git add AGENTS.md NOTES.md RESUME.md port recon tools/check_port_presentation.py
git diff --cached --stat
git commit -m "feat: complete B5 gameplay and add B6 fonts HUD and menu flow"
```
