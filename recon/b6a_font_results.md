# B6a bitmap font unit — 2026-11-05

Implemented `port/include/alexgordon/bitmap_font.hpp`, `port/src/bitmap_font.cpp`
and `port/tests/bitmap_font.cpp`. Original assets remain external/read-only.

## Implemented and tested

- Bounded descriptor reader: definitions, byte character lists, widths,
  rectangles, bearings, kerning pairs, ascent/padding, line spacing, point size,
  optional layer offsets/spacing/height and layers in creation order. Quoted
  backslash escapes are supported (needed by shipped kerning pairs).
- Unknown commands, malformed/truncated lists/quotes, incomplete layers, invalid
  metrics, rectangle bounds, command/value/depth/input budgets reject explicitly.
- Manifest font lookup and existing image probe/mask path load external atlases.
  All eight manifest font descriptions load; each has one Main layer. Corpus
  glyph counts: GENERAL160, STAGE76, STAGE_NAME79, STAT_DARK160,
  STAT_LIGHT160, MESSAGE160, TUTORIAL160, STORY160.
- UTF-8 maps to CP1251 byte slots. Missing/unsupported/malformed characters
  visibly fall back to `?` and increment `missing_glyphs`. Missing-glyph policy
  is portable, not recovered original behavior. Tabs become spaces; CR skips.
- Widths and next-character kerning, glyph bearing, baseline, multiple layers,
  scaling, multiline, greedy word wrapping and long-word splitting. Explicit
  `TextStyle.line_step` overrides font line height (tutorial uses20). Logical
  rectangle clipping adjusts positions and UVs together.
- Input16KiB, maximum4096 lines and65536 quads bound text layout. Running line
  width avoids quadratic work for long unwrapped strings. Word-wrap policy,
  scale arithmetic, fallback, layer creation ordering and limits are portable.

Focused checks PASS:45 synthetic unit checks and1821 external-corpus checks;
CTest2/2 PASS,1.08s (`b6a_font_tests.log`). Build without warnings
(`b6a_font_build.log`). Root owns integrated/full regression verification.

## Baseline / binary distinction

Compared read-only `sexy133/source/SexyAppFramework/ImageFont.cpp`:
LayerSet* command handling, byte-indexed glyphs, forward kerning, baseline
`baseline - ascent + layer offset + char offset`, and descriptor escaping in
`DescParser.cpp`. Native evidence is independently supplied in
`b6a_hud_evidence.md`: ImageFont vtable0x605b04 has23 entries; StringWidth
0x4d9ac0 supports a bounded framework match. Fine arithmetic in CharWidthKern
0x4d9b40 remains source-derived; portable float quad scaling is not an original
integer-rasterization claim. No copying or modification of framework source.

## Limits

All shipped descriptions are single-layer and use the implemented subset;
unsupported scripts fail rather than silently dropping features. Point-size
selection/tags, color-add/multiplier, arbitrary glyph-order effects, caching,
font variants and full baseline parser compatibility are outside this unit.

FONT_TUTORIAL does not define some punctuation used by the original DTM text,
including guillemets in tu_jump/tu_doublejump/tu_water. The reader preserves
actual atlas byte slots and reports/falls back for absent glyphs. All tutorial
strings produce text; zero missing glyph coverage is explicitly not claimed.
Fonts render in external image colors with per-vertex tint; no original runtime
or graphical equivalence is asserted. No original/GUI run or install occurred.
