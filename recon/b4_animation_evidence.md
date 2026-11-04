# B4 animation subset — 2026-11-03

Implemented eight named clips (`stand`, `run`, `walk`, `crouch`, `brake`,
`jump_up`, `jump_down`, `jump_double`), fixed-point playback and normal,
unrotated frame quads. This is evidence-based conformance for this subset,
not original-runtime equivalence. No original execution occurred.

## Fresh static sources

The root agent captured these Ghidra 12.1.4 reads in this B4 session. This
unit reread their full relevant pseudocode/assembly from cumulative bundles
`b4_evidence_02.json`, `b4_evidence_05.json`, `b4_evidence_09.json`,
`b4_evidence_10.json`, `b4_evidence_11.json`; it did not
open another REA target or edit an analysis database.

| Address | Evidence ID | Recovered rule |
|---|---|---|
| 0x4012d0 | ev_caa866fb07a3b33a962cb63351a8b0db43c27ef54ae36d3bb097cf7dcee63828; assembly ev_7c14c4f533f3b4a321bd9bd4b9031aa9c0d6b2efe63e93f189f3934ddb9c2067 | Reads image/name, frames, signed16 time, bounds, sprite offsets, flip corrections and reverse. Duration is integer `time*100/1000`; image row count becomes frame count. |
| 0x5efaa4 | ev_196f05f83e89e1ebc4b16a789f9fa1b5690f8d3462cc1d5153f2a1d4c87fc17f | String table maps reads to `name,frames,time,bbx,bby,bbxs,bbys,sprx,spry,flip_dx,flip_dy,reverse`. |
| 0x401270 / 0x5efa9c | ev_39c1323c1363b2a89aa32a93b1b781dd57e562defa9195a3c203bf5f60ffb9c8; assembly ev_a595aa4791acc7d94ccb522e0064637842c4ddd7c9c6d5b7f327ec65cb4d46ab; string ev_bf6a92d2fafbcb160fe45024b32c4825874e08d41160ba64be455903690314bf | Nonempty field uses atol; missing/empty field uses a second INI lookup with section string0x5efa9c=`default`. |
| 0x40e840 | ev_af16649a9e4d584bd3d89c9ce61d992f54aedc9e45e9012c718bf28e0b4dd43e | Unchanged animation/actual mode flags retain playback; change/force resets counters. Clip-level reverse with request reverse0 therefore resets on repeated selection (actual flag1 differs request0). Length=`frames<<10`; at duration scale1, fixed step=`length/duration_ticks`. Other scales not implemented. |
| 0x401400 | ev_7d4c78125645e3a6c3628117d62fb4e688907456660e1c55e47aa51b13cb2551 | Starts position0, or length-1 for requested/clip reverse. Flags4 active,2 reverse,1 loop; counters start0. Nonzero starting-frame argument not exposed. |
| 0x401450 | ev_73c1e2dd843a3b94a86ff8bb4217089f0c635c9ca8b92da30d23797fb8ceef9d | Dispatches by active/reverse/loop flags. Hero update0x4126b0 calls playback before changing movement states. |
| 0x401540 | ev_61712566b6c1eb262925261701c8b0458225db4e09f92fcdf5dc0786387e5989 | Forward loop adds fixed step, wraps by subtracting length once when position>=length; increments cycle counter. |
| 0x401580 | ev_3bd674ebef82759e68a91c876ccc2e3430f6786b971c00fbd7cab76beae3419d | Reverse loop subtracts step and adds length once below0. |
| 0x4015b0 / 0x401450 | ev_d807f8bea81439db2d94ad781eb793f23b645b39178781f913f3e271834c81fd / ev_73c1e2dd843a3b94a86ff8bb4217089f0c635c9ca8b92da30d23797fb8ceef9d | Nonlooping playback clamps to endpoint and increments cycles on each subsequent crossing attempt; it does not automatically disable itself. |
| 0x4015e0 | ev_4d61d83fdfdb28685da2ea8a51444e633497989e4366eed81425331428d2c4e2 | At scale1 sprite offset is sprx/spry. Mirrored X=`flip_dx+2*bbx+bbxs-sprx-frameWidth`; corresponding Y formula exists but vertical mirroring is outside this API. |
| 0x4d4da0 / 0x4d4db0 | ev_69dacf57085566026864f2ddde228e5f8c2a65d24361bb3ea19d9b45bfb9d654 / ev_96a5de379097b4abf485ab814288f873dfdb177d5b3fb39ba71c2ca70cd068f1 | Frame height=image height/rows, width=image width/columns. Hero subset uses single-column strips. |
| 0x4146f0 | ev_436472295f7ad888561cd8ab59e8f8b0cffb1d4df02c1e824d7e84298be24c70 | Normal draw uses sprite offset, frame dimensions and integer frame=`position>>10`. Animation index0 adds a bob; special-state draw paths are not reproduced here. |
| 0x4019d0 | ev_13407665177aab0922b87f3079d8b374d1c09e09cd0a85572f63e986c987298b | Vertical-strip UVs: frame*cellHeight/imageHeight through (frame+1)*cellHeight/imageHeight; X mirror reverses corners. B4 fresh query reproduces the same content-addressed evidence ID used previously. |
| 0x41fa60 | ev_098f945ba71887e5208dfd33b4ab1795897c436aba2349c4915513532aa2e36d | ABS helper used by index0 bob. No library-code reconstruction. |
| 0x5fcbe4 / 0x4111f0 | ev_61a28084fe0cd69f407ef0e178b3baf4178d226ad7f80d7fedbc1a72efc8f204 / ev_c5c800e4bf02bc98fd74e9e016ac9c3aea019877d4b0144897abc1218b9f87f5 | Initial section order is run,stand,walk; index0 bob belongs to run. |

## Asset observations and portable policies

External `data/objects/hero/cat.ini` supplies core sections and `[default]`
bounds(-20,-130,40,130). TGA requests resolve through B3's corrected
`load_map_image`: JPG bases and prefixed TGA masks exist. No original assets
were copied. Corpus confirms integral vertical strips for all eight clips.

The loader falls back to `[default]` for missing/empty numeric fields, matching
the fresh0x401270 assembly and0x5efa9c string read. Missing images/paths, out-of-range int16 fields,
nonpositive frame/duration, invalid frame indices and nonintegral strips fail
explicitly as portable validation policies. Original malformed-input behavior
is not claimed. The player uses wider counters and only duration scale1.

Presentation limits: run bob (absolute sine of normalized phase times8), secondary lighting, rotated/tiled geometry,
special-state distortion, shadows, vertical mirroring and non-unit scale are
omitted. Idle variant selection/randomness and full state transitions belong
to gameplay integration, not this clip player.

## Verification

Manual C++17 compile with `-Wall -Wextra -Wpedantic` passed without warnings.
`port/build/hero_animation_tests_manual`: initial synthetic204 checks PASS;
with external asset root8230 checks PASS. After reverse-selection review fix,
CMake target `hero_animation_tests` builds warning-free; synthetic206 checks
PASS and external corpus8232 checks PASS. Tests cover numeric evidence expectations
(run step219/wrap tick71, stand step136/wrap76, jump step143/clamp51), retained
phase/force reset, reverse/loop endpoints, repeated clamped cycle counts,
default bounds, mirrored offsets, frame UVs, invalid strips and1000 playback
ticks for each real clip, including actual/requested reverse mismatch resets.
CMake integration is root-owned and complete; milestone regressions remain
root-owned and pending at this unit's handoff.
