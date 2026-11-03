# B3 static map viewer — 2026-11-03

**B3 BLOCKED on visible graphics acceptance.** Implementation and automated
acceptance are complete; no graphics pass or original runtime comparison is
claimed. User approved the B3 plan with “Approved”. Initial branch path-b3,
clean base e62c195. No Git mutation, installation, escalation or host change.

## Completed units

- Bounded MAP/WRF readers, raw headers/names/record offsets/bodies and exact
  float bits; headless `alexgordon_maps` and full independent Python oracle.
- Tagged prototype metadata, plain type200 instance headers/geometry and
  variable-length layer names, memberships and parallax. Derived bodies stay
  opaque. Every source record is represented in coverage.
- Static scene with image cache, recovered map image probing, prefix masks,
  rotation/mirroring/alpha, provisional world-texture repetition and ordered
  GLES quads. Viewport remains 800×600 with aspect-preserving letterboxes.
- `alexgordon_level`: default map1-1, `--map`, `--inspect`, `--coverage`,
  camera pan/zoom/overview and bounded graphics smoke. Map/asset roots remain
  external. Runtime reads never write the source assets.
- Pure camera and transform tests plus synthetic GLES pixel checks prepared
  for a visible backend. New code is under port/; Python is development-only.

Read [fresh binary evidence/corrections](b3_map_evidence.md). The final static
evidence export is [b3_evidence_04.json](b3_evidence_04.json), 89 records.
Earlier exports retain incremental observations. REA/Ghidra 12.1.4 session
closed; original SHA-256 matched. No annotations or saved-database edits.

Two corrections matter for future work:

- **F-074:** 0x5892b0 always tries basename TGA then JPEG, even for an explicit
  extension. Old extension guards do not reproduce. The two B2 exact-path
  misses (`welcome_board.gif`, `battons.gif`) have existing JPG bases/GIF
  masks and resolve with this behavior. B2 API/tests stay unchanged portable
  policy; the misses are not established missing original-runtime resources.
- **F-075:** 0x408880 reads a variable NUL-terminated layer name after the
  30-byte prefix, not a fixed32-byte name. Old reports remain historical.

## Verification

```sh
cmake -S port -B port/build -G Ninja -DCMAKE_BUILD_TYPE=Debug \
  -DALEXGORDON_TEST_ASSET_ROOT="/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
cmake --build port/build
ctest --test-dir port/build --output-on-failure
```

Debug build PASS without warnings; **13/13 CTest PASS**, 26.48 seconds.
Final logs: [configure](b3_configure.log), [build](b3_build_final.log),
[CTest](b3_tests_final.log), [test details](b3_test_details.log),
[CLI](b3_cli.log), [source hashes](b3_sources.sha256).

| Area | Result |
|---|---|
| MAP/WRF synthetic | 331 checks; truncations, invalid framing/counts/indices/tallies, budget limits, float-bit preservation |
| MAP/WRF corpus | 51 maps, 51 WRFs; 311,049 instances/8,534 segments; 631,858 checks including synthetic |
| Independent container oracle | 329,110 canonical rows agree, every raw body/float bit included |
| Scene decoder | 53 synthetic checks; 97 with map1-1, unknown fields/encodings, strings, members, budgets and numeric bounds |
| Static scene | 42 synthetic checks;51 with corpus: geometry/parallax/rotation/mirror/alpha/wrap, masks, path probing, exact skips |
| Camera | 470 checks: inverse transforms, pan/zoom bounds/culling and HiDPI viewport composition |
| B1/B2 regressions | All five existing tests pass; codecs/masks, resources and full DTM oracle retained |

The [coverage ledger](b3_map1-1_coverage.tsv) has **3,730 source records**:
206 decoded metadata; 3,053 provisional static candidates; 471 skipped instances.
The skipped instances are exactly 462 derived bodies plus 9 secondary-image
paths. Corpus tests reject any additional skip category. All candidate image
loads succeed. Lighting is omitted on 2,432 candidates; 1,807 use provisional
shader wrapping. These sets overlap. “Candidate” does not mean graphically
verified. At camera origin 86 quads survive screen culling.

Structural tests establish reader agreement, not gameplay or visual fidelity.
Within-layer image grouping approximates the original grid/history-dependent
ordering. Secondary lighting, sampling, trigonometric precision and wrap
interpolation remain provisional. Rotated wrap, secondary-image rendering,
additional draw modes, mask-only image construction and derived gameplay/
effect bodies remain unsupported. WRF flags/fifth float semantics and hero
timing/physics remain unknown. No gameplay, audio/fonts or Android work.

## Graphics blocker and restart

Attempted once after headless level loading:

```sh
SDL_VIDEODRIVER=x11 port/build/alexgordon_level \
  --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS" --smoke-test
```

Exit 1: **SDL video: x11 not available**; [graphics log](b3_graphics.log).
No synthetic framebuffer or real-level graphics checks ran. No offscreen
fallback, host fix or escalation attempted. B1's earlier external graphical
pass remains its own historical acceptance and does not validate B3.

Run the same command in the user's normal WSL terminal. Acceptance requires
four synthetic window-size passes (800×600, 1200×600, 600×900, 1024×768), five
real-scene camera draw passes and clean exit. Then manually verify pan/zoom,
overview, resize and clicks with the interactive command (omit --smoke-test).
Record externally supplied results as user-reported, not Codex-observed.
If the synthetic smoke fails, preserve its exact message and investigate the
portable code without changing host configuration. Existing B3 authorization
persists for finishing this acceptance; B4 is not authorized.

Build/test fixtures stay under ignored port/build; no original assets copied
into Git. Frozen src/, framework baselines, historical reports, prompts and
original inputs remain unchanged. Final Git whitespace checks pass. User
handles Git checkpoint/branch operations manually; never push.
