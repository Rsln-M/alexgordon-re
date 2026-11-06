# B6a font/HUD handoff — 2026-11-05

User authorized B6a with “go”. Implementation/automated verification PASS;
**graphical acceptance pending. B6 remains OPEN.** B6b and Android unstarted.

## Completed units

- External bitmap font descriptions/atlases: all8 manifest fonts load, preserving
  CP1251 byte slots, masks, widths, kerning, glyph bearings and baseline metrics.
  Bounded parser/layout rejects unsupported commands and malformed data; UTF8,
  wrapping, explicit line step, scaling and clip-adjusted UVs tested.
- Normal-mode HUD reads `data/game_menu.ini`: seven-digit current-session score,
  lives, level1-1, stars, whole/fractional health hearts and source-cropped oxygen.
  Oxygen fades over20 simulation updates using a separate presentation counter;
  R resets it. Session state and every existing trace schema stay unchanged.
- Nested `data/tutorial/tutorial.ini` supplies the original tutorial panel and
  eight external static per-key illustrations. Original Russian DTM text uses
  FONT_TUTORIAL, explicit20px line step, ascent-padding, vertically centered
  measured height and30-tick alpha. Separate Russian keyboard clarification and
  Enter/R status instructions are portable presentation. Old ASCII helper/tests
  retained for historical regressions; normal view uses the bitmap fonts.

## Evidence and verification

Fresh static Ghidra:41-record primary `b6a_hud_evidence_02.json` and5-record
baseline followup `b6a_hud_baseline_evidence_01.json`; initial19-record export
retained. Four selected historical selectors reproduced identically. Both
sessions closed without annotations/snapshot. Full index and limitations:
`b6a_hud_evidence_index.md`, `b6a_hud_evidence.md`,
`b6a_tutorial_baseline_review.md`. Main original consumers: HUD constructor
0x478a90, draw0x47a440, update0x47b020; tutorial config0x488550,
draw0x488750/0x4889d0; wrapping0x4d43a0/0x4d4740.

ImageFont23-slot table0x605b04 plus StringWidth0x4d9ac0 support a bounded
framework match with sexy133. Detailed script/metric implementation is
source-derived; no full framework reconstruction or library RE.

- Build PASS without warnings; full47/47 CTest PASS111.03s, retaining all43
  previous tests. Final focused4/4 PASS2.30s after adding numeric tutorial
  baseline assertions. Font45 synthetic/1821 corpus checks; all8 fonts load.
- HUD tests cover live labels, original coordinates, partial hearts, oxygen
  ratio/alpha, all8 Russian prompts/illustrations, exact one-line517 and
  four-line487 baseline cases, screen/UV bounds, status instructions and reset
  of presentation inputs. Screen viewport/input regression remains covered by
  the preserved suite; no physical DPI or GPU rendering claim.
- Six1000-tick CLI schemas compared byte-for-byte with pre-B6a baselines at
  simulated30/60/100/120/144Hz. Results/executable identity:
  `b6a_trace_final_comparison.json`. Frozen233-file comparison includes exe,
  src and prompts. Aggregate result: `b6a_verification.json`.
- No original or GUI execution, dependency installation, asset writes/copies,
  host changes, Git mutations or pushes. Existing user-managed path-b5 work
  preserved at b9a8634. Git diff whitespace check PASS.

## Graphical acceptance and limits

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Check HUD counters after pickups, hearts after damage/healing, oxygen on swimming
and surfacing, Russian tutorial panels with their illustrations, Enter retry,
completion and R reset. Resize to wide/tall windows and confirm readable text
inside the800×600 canvas. Graphical readability/fidelity awaits user observation.

Missing atlas glyphs visibly fall back to `?` and are counted; FONT_TUTORIAL
lacks some punctuation used by original strings, including guillemets. Word-wrap
edge cases, color directives, layer effects, point-size variants and integer
rasterization are not fully reproduced. Profile accumulated score is deferred
with portable saves; HUD shows the current session score. Level label1-1 matches
the currently supported slice. Objective/time alternate modes, bonus timers,
menus/pause/dialog flow, settings/saves/audio belong to later B6 units. Existing
gameplay/camera/RNG/x87/fidelity limits remain. No runtime-equivalence claim.

STOP after B6a for graphical acceptance. B6b requires separate authorization.
