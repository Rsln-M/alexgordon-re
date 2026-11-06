# B6a HUD/tutorial presentation evidence — 2026-11-05

Fresh static REA/Ghidra12.1.4, expected immutable executable SHA256; no original
execution. Full41-record bundle `b6a_hud_evidence_02.json`; exact IDs/selectors
and four reproduced historical selectors in `b6a_hud_evidence_index.md`.
Session closed without annotations or snapshot. Addresses below refer to that
bundle; named HUD roles are analyst labels supported by INI bindings.

## HUD

Constructor `0x478a90` reads **DATA/game_menu.ini** and resolves image keys via
`0x48ac50`, fonts via `0x481540`. This establishes consumer linkage for the
external file; it is not a DTM module layout. Missing numeric keys become zero,
including `hit.space`, which the available INI omits. Draw `0x47a440` consumes
the corresponding fields. Positions from the read-only available corpus:

| Role | Image key/origin | Text font, baseline anchor | Draw rule |
|---|---|---|---|
| Score | score,0,0 | FONT_GENERAL,45,24 | `%07d`, left; original combines current and profile score |
| Lives | downitams_left,0,477 | FONT_GENERAL,75,572 | `x %d`, left |
| Level | downitams_right,676,557 | FONT_GENERAL,770,590 | `%d-%d`; right alignment with width=-1 gives actual right edge769 |
| Health | heart,132,561 | — | whole images floor(health), step=image width+space; remaining fraction clips source to nearest/even integer fraction×width |
| Oxygen | oxigen_empty,230,544; oxigen_full,278,570 | — | backdrop and source-cropped bar; bar width nearest/even(image width×air/max); bar skipped for air≤0.001 |
| Stars | stars,360,0 | FONT_GENERAL,430,24 | `%d`, right edge430; normal mode only |

Normal mode is outer+14b9==0 (`0x47a440`); alternate mode draws objective/time
instead. For map1-1 the portable normal slice can draw stars. Health images are
whole resource images; no heart-strip frame selection is supported by this code.
All HUD y anchors are baseline values forwarded by `0x4d3fa0`→`0x4d2c20` to
font virtual+28. `0x4d3fa0` alignment uses x+(width-textWidth) for align1 and
x+(width-textWidth)/2 for align0; align-1 leaves x unchanged.

Oxygen visibility has independent presentation accumulator outer+1624.
`0x47b020` assembly at0x47b3ac increments by1 up to20 while hero+552 is set,
otherwise decrements toward0. `0x47a440` draws only while positive, opacity
integer(counter×255/20). Hero water entry `0x41c010` sets+552, surfacing
`0x413900` clears it. Those two selectors reproduce B5d1 saved results exactly.
These facts support presentation derived from existing swimming state; changing
simulation or old trace schemas is unnecessary. Any simplified fade remains a
portable limit. Nearest/even follows observed x87 FIST conversion under the
existing project default-rounding model, not measured original runtime state.

## Tutorial panel

`0x47a2b0` calls `0x488550` with section **main** (bytes0x600468), destination
outer+15dc. `0x488550` assembly binds **DATA/TUTORIAL/tutorial.ini**, not the
different root DATA/tutorial.ini. It loads panel, text size, image origin and
font, adding panel origin to text coordinates. Available nested config gives:

- Panel `tutwindow` at105,436 (asset605×156).
- Text rectangle255,452,416×120, `FONT_TUTORIAL`.
- Per-key illustration centered at panel origin+(78,78), i.e.183,514.

`0x4889d0` uses opacity integer(accumulator×255/30) then `0x488750` draws panel,
illustration and text. `0x488750` measures wrapped text using `0x4d4740`, line
step20; vertically centers measured height within configured120. It passes
align-1 to `0x4d43a0`, so text is left-aligned. Font ascent/ascent-padding and
wrapping affect exact glyph y; matching clipping/layout still needs portable
verification. `0x4d43a0` supports byte-level color directives and word wrapping;
not every directive/control path is required by map1-1's eight strings.

`0x488a50` registers each map tutorial key once; `0x488b50` resolves text
through `0x48b100` and constructs **DATA/TUTORIAL/<key>.jpg**, storing loaded
resource+84 at entry+38. These are separate static panel illustrations, not
the animated world marker. All eight map1-1 JPGs and underscore TGA masks
exist in the external tutorial directory. Use original localized DTM text plus
an explicitly portable keyboard clarification where mouse controls differ.

## Framework comparison and limits

Fresh bytes0x605b04 contain23 executable function pointers followed by nonpointer
`Ctrl` bytes, consistent with historical23-slot ImageFont and sexy133's23 slots.
Fresh `0x4d9ac0` StringWidth loops bytes with previous byte, accumulating virtual
CharWidthKern; this agrees with `sexy133/source/SexyAppFramework/ImageFont.cpp`
StringWidth. Thus this bounded method/vtable check supports **match** for the
checked framework behavior, not every font-script consumer. `0x4d9b40` confirms
Prepare/active-layer maximum-width structure; decompiler loses arithmetic into
float helper calls, so detailed scale/kerning equations should be source-based
portable implementation with its confidence stated. `0x4da420` forwards DrawString
to virtual DrawStringEx. No CRT/library code was reverse engineered.

Unknown/provisional: exact original runtime screenshot, all specialized text
directives and wrapping edge cases, profile accumulated score (portable saves
deferred), objective/time alternate mode, bonus timers and full UI flow. Original
fonts/atlases are external; no original assets copied or modified.
