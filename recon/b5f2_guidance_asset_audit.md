# B5f2 tutorial/secret asset audit — 2026-11-05

Read-only source/corpus observations, not fresh binary verification. The original
executable was not run. Metadata only; no asset copied or modified.

Reused `tools/inventory_b5a.py` (`container`, `tags`, `inventory`) against the
external `data/maps/map1-1.map` and original B3 coverage ledger. Its historical
derived-prefix inference is superseded for these types by the B5b dispatch audit:
`recon/b5b_results.md` lists type207 property dispatch `0x478700 → 0x408410`
and type212 `0x408410`. Those are saved evidence, not freshly reread here.

| Original ID | Type | Position | Tag97 key | Layer | Parent reference |
|---|---|---|---|---|---|
| 74 | 207 | -4132,-122 | tu_turtle | 23 | 0 |
| 75 | 207 | -5323,-190 | tu_money | 23 | 0 |
| 602 | 207 | 5576,-68 | tu_exit | 23 | 0 |
| 603 | 207 | -771,-71 | tu_water | 23 | 0 |
| 797 | 207 | -2056,-551 | tu_checkpoint | 23 | 0 |
| 800 | 207 | 440,-69 | tu_water_jump | 23 | 0 |
| 801 | 207 | 1328,21 | tu_hit | 23 | 0 |
| 3482 | 207 | -1140,-598 | tu_star | 23 | 0 |
| 3387 | 212 | -750,-708 | — | 38 | 0 |

All tutorials use prototype22, authored local rectangle `[-40,-60,80,98]`, zero
rotation, tag51 `checkpoints`. Secret uses prototype104, authored local rectangle
`[-32,-32,200,200]`, zero rotation, tag51 `fx`. No folder-linked secret siblings
exist in this map's serialized parent references. This is file metadata; runtime
initialization can replace interaction bounds and must be established separately.

`Resources.xml` contains all eight Russian tutorial strings; the portable DTM
reader already supports key lookup and CP1251→UTF8. Subjects are coins, turtle
avoidance/stomp, exit, swimming, checkpoint recovery, leaving water, health and
stars. Some original text mentions mouse controls that the current keyboard-only
host does not expose. A portable adapted prompt should state the actual host
controls and remain explicitly provisional. Existing scene/session/host code has
no text/font renderer; current feedback uses the terminal.

`data/objects/tutorial/tutorial.ini` supplies runtime strips: `idle`, `speak0`
through `speak5`, `direct_left`, `direct_right`, `direct_up`. Names have `.tga`
suffixes, while color files actually exist as JPEG and masks as underscore TGA;
the existing `load_map_image` probe resolves this pattern. Example idle is a
52×940 image (10 vertical frames),1000ms duration; speech/direction clips have
10 frames,700ms durations. Defaults: sprx=-26,spry=-58,bbx/bby=-70,
bbxs/bbys=140. Several sections override sprx/spry. Do not use the prototype's
80×98 `data/proxy/common/tutorial.tga` as the runtime avatar: it is the serialized
proxy image and a separate runtime strip set exists. Exact runtime clip selection
and proximity behavior require root's focused Ghidra audit.

Two existing UI INIs differ. Both place `tutwindow` at (105,436), with text y16,
height120 and `FONT_TUTORIAL`. `data/tutorial.ini` uses text x16,width550;
`data/tutorial/tutorial.ini` uses text x150,width416 and avatar image x/y78.
The `tutwindow` resource points to existing `data/images/gamemenu/tutwindow.gif`
(605×156). Which config the executable actually reads requires binary evidence.

The manifest's `FONT_TUTORIAL` resolves `images/font/menu.txt` and atlas
`menu.gif`/`_menu.gif` (2117×24). Its declarative script contains CharList,
WidthList, RectList, OffsetList, a Main image layer, ascent18, space width6,
point size14 and ascent padding1. No parser currently exists in the portable
code. Full font support remains B6; adding a small original ASCII bitmap overlay
for adapted instructions is a bounded portable presentation choice. The
unmodified external UTF8 text can additionally be emitted to the terminal.

Visibility limit: `LevelScene` draws only supported type200 static sprites;
type207/212 are structurally decoded but currently omitted as actors. The
runtime tutorial avatar is therefore absent before B5f2. This audit establishes
that visible assets needed to add it are available, but does not establish
whether every deferred geometry/effect is harmless to the full route. Route
testing and graphical acceptance remain the checks for concrete blockers.

## Portable overlay helper implementation

At root's request, added `port/include/alexgordon/guidance_overlay.hpp`,
`port/src/guidance_overlay.cpp` and focused `port/tests/guidance_overlay.cpp`.
`portable_hint(key)` covers all eight map1-1 keys with English instructions
adapted to the actual keyboard host. Unknown keys return empty.
`guidance_overlay(text)` returns logical800×600 screen quads for a dark panel
at (12,504),776×84 and self-authored uppercase5×7 ASCII glyphs at2px scale.
Words wrap at62 cells, at most3 lines; long inputs are bounded/clipped with an
ellipsis. Whitespace-only text produces no panel. Lowercase normalizes to
uppercase and unsupported bytes have a visible question-mark fallback. Atlas
and backing images are immutable static allocations reused between calls.

This helper has no SDL/GLES calls, asset access, dependencies or original-font
claim. Appearance and English adaptation are provisional portable policy; no
font-script parser or original dialog layout is introduced. Root owns CMake,
host integration and original UTF8 terminal feedback.

Standalone C++17 compile with `-Wall -Wextra -Wpedantic` completed without
warnings. Probe passed10395 checks: all8 hints available, panel/glyph bounds,
UV bounds, arbitrary long input, whitespace, at most3 rows, bounded output,
distinct visible letter/digit shapes, lowercase and unsupported-byte handling,
and atlas reuse. Output: `recon/b5f2_guidance_overlay_probe.log`. These checks
establish portable layout properties, not original visual equivalence; graphical
acceptance remains pending with root's integrated build.
