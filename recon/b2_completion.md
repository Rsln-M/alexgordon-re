# B2 resource foundation — 2026-11-03

B2 DONE. B3 has not started.
User authorization: approved B2 plan followed by “Implement the plan”; resumed
with “continue” after host TinyXML2 installation. Branch path-b2, base cddcabb;
Git operations remain manual. No installation/escalation/host change performed.

## Implemented and compared

- Bounded C++17 DTM reader: header/index, full module tree, ordered raw
  properties, image/string tables and typed lookup. Preserves source bytes,
  preambles, unknown fields and own/subtree extents. Duplicate index names or
  resource keys fail explicitly. See port/include/alexgordon/resources.hpp.
- CP1251 to UTF-8 with original bytes and undefined-byte positions retained;
  INI raw lines, first-section/key lookup and decimal-prefix integer conversion.
- TinyXML2 manifest reader with groups, sequential defaults and attributes;
  separate Resources.xml comparison (never a runtime replacement for DTM).
- ResourceStore shared immutable decoded images, successful-load caching and
  clear/retry behavior. Explicit extensions preserved; extensionless bases and
  prefix masks probe TGA/JPEG/GIF. No suffix fallback. Mask-size mismatch fails.
- Headless inspector: --summary, --module, --image, --string, --validate and
  canonical --dump. Viewer adds --resource-image, mutually exclusive with
  explicit image/mask options. Both retain asset-root/environment configuration.
- Python development oracle imports existing parse_dtm functions without
  invoking its report-writing main. Full properties/extents are compared, not
  merely totals. Python is required only for configured external corpus tests.

Build/test outcomes establish portable implementation and format agreement,
not original runtime equivalence. No new REA session or binary verification.

## Saved evidence and confidence

Reports were re-read; this is not fresh Ghidra verification or new evidence IDs.

| Reproduced area | Saved report / original addresses | Confidence / limit |
|---|---|---|
| DTM framing/index/tree | phase3_formats §3.4; 0x48a5d0, 0x48d670, 0x48d6d0, 0x48d3e0, 0x48d5a0 | High for documented framing; native/Python/corpus compared |
| Image/string definitions | phase5a_evidence §2; 0x48a790, 0x48d210, 0x48cc30, 0x48ca80; lookup consumers 0x48ac50 / 0x48b100 | High for saved table framing/metadata; full original loading body not reconstructed |
| INI lookup | phase3_formats §3.1; 0x48ffd0, 0x48fe80, 0x48fe10, 0x48ff20, 0x4901a0 | Medium for implemented documented subset; unusual grammar provisional |
| Manifest | phase3_formats §3.3; 0x516bf0 / 0x4f8710; sexy133 ResourceManager.cpp | High for shipped schema; defaults modeled against baseline, not independently proven binary match |
| Mask convention | phase3_formats §1.4 / F-040; 0x5892b0 | High for prefix/channel convention; cross-codec probing/cache policy are portable design |

## Verification

TinyXML2: pkg-config 11.0.0; both installed distribution packages
libtinyxml2-dev/libtinyxml2-11 are 11.0.0+dfsg-1build1. /mnt/c remains read-only.
No downloads or implicit installation during configure.

Commands (run from repository root):

```sh
cmake -S port -B port/build -G Ninja -DCMAKE_BUILD_TYPE=Debug \
  -DALEXGORDON_TEST_ASSET_ROOT="/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
cmake --build port/build
ctest --test-dir port/build --output-on-failure
```

- Configure/build PASS without warnings; CTest **5/5 PASS**, 18.98 seconds.
  Resource synthetic suite: 441 checks; resource corpus run: 6,953 checks
  (including synthetic checks). B1: 293 synthetic and 2,934 corpus checks.
- DTM: 29 index records, 293 nodes, 170 image definitions, 290 strings.
  Root own record is 175 bytes. Independent Python comparison passes all
  **4,939 canonical records**, including every header/index field, node name,
  type/subtype/extent/property, table preamble and image/string property.
- Resources.xml: zero module/name/type/property/image/string differences.
  CP1251 localized reference text agrees; no undefined bytes in DTM corpus.
- All 82 INI files parsed (7,701 lines); corpus lookups and fixed splash timing
  values checked. Manifest: 8 fonts and 135 sounds, all paths resolved.
- All 170 image definitions accounted for: 168 decode, 110 with prefix masks;
  two missing paths are documented below. Loading background is 800×600.
- Synthetic tests cover every fixture truncation, malformed header/ranges/
  index/lengths/counts, duplicate index/resource keys, depth/node/property/byte
  budgets, integer bounds, INI behavior, XML errors/defaults, image-cache retry,
  masks, explicit-extension preservation, ambiguity and unsafe paths.
- B1 viewport/input/codec/mask regressions are retained. No original execution.

Persistent results: [configure](b2_configure.log), [build](b2_build.log),
[final CTest](b2_tests.log), [detailed CTest](b2_test_details.log),
[CLI and independent oracle](b2_cli.log), [graphics attempt](b2_graphics.log),
[source hashes](b2_sources.sha256). Earlier unit results remain in
b2_reader_tests.log, b2_resource_tests.log and b2_validation_initial.log.

## Coverage ledger and remaining limits

| Resource | Missing explicit path | XML attribute consumer (local data observation) |
|---|---|---|
| welcome_board | data/images/menu/welcome_board.gif | SPRITE_MODULE welcome, _keyImg |
| battons | data/images/map/battons.gif | BTN_MODULE btnPlay, _keyImg |

Corpus tests assert this exact ledger rather than accepting arbitrary failures.
The general inspector does not suppress it: --validate exits 1 with two errors,
168 decoded, 110 masked, 82 INIs, 8 fonts, 135 sounds, zero XML differences.
No substitute asset or original handling is inferred. Whether these references
are reached by the original runtime and how it handles absence remain unknown.

Resource-backed graphics smoke resolved/decoded loading_back, then explicit
SDL_VIDEODRIVER=x11 failed initialization: “x11 not available” (exit 1).
Visible B2 rendering is unverified in this environment; no host fix or bypass
attempted. B1's earlier user-reported X11 pass remains historical acceptance.
Optional external check, in the user's normal WSL terminal:

```sh
SDL_VIDEODRIVER=x11 port/build/alexgordon_viewer \
  --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS" \
  --resource-image loading_back --smoke-test
```

Reader budgets, duplicate rejection, overflow errors, mask mismatch rejection,
cache lifetime, lazy loading and cross-codec mask selection are portable policy.
Preload/columns/rows are metadata only; original preload timing/sprite animation,
font glyph rendering, audio playback and UI object construction are not added.
No edits to frozen src/, old reports, original assets or executables. No assets
copied into Git; generated fixtures/builds stay under ignored port/build.

## Next milestone

B3 requires separate authorization: map1-1 viewer, required prototype/instance/
layer decoding, camera and unsupported-type coverage ledger. Use saved reports
first and targeted REA only for needed body semantics. Do not resume historical
Phase 5b or implement gameplay/Android merely because B2 is complete.
