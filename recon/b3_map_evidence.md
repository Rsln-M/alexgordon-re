# B3 map fields and static presentation evidence — 2026-11-03

Target SHA-256: 425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b.
Fresh REA/Ghidra 12.1.4 static reads, ephemeral immutable-source import.
No original execution, annotations or saved-project edits. Full evidence is in
b3_evidence_01.json through b3_evidence_04.json (successive
session snapshots, earlier reads included in later exports). Pseudocode has
register/calling-convention artifacts; dispatch and payload claims below were
checked against assembly/initialized bytes as indicated. Library calls are
identified only, not reconstructed.

## Container re-verification and old evidence correspondence

Saved phase3_formats §3.5/3.6 remains the framing reference. Loader 0x40ab30:
old ev_14f26417… → new ev_ed5e85d5e1a250b986f23d347743f9aa69bb1ce27712e96da3d5fe63260cea9c.
Section parser 0x40b1d0: old ev_a4438e26… / ev_bc4498f4… → new
ev_a6a43e178f7ea91ad4219c256ae6a00dd53fbeaa06fdc141f19f5574e6eee3ad.
Prototype indexing, interleaved instances and layer pairs reproduce. Old WRF
reader IDs were not freshly re-read: B3 framing tests are file/Python checks,
not fresh WRF binary verification. Factory class mapping was consulted in the
saved report, not freshly re-verified here.

## Newly recovered body framing

High confidence for the documented binary operations, independent of whether
the portable renderer implements all their downstream effects.

| Function | Operation | Fresh evidence |
|---|---|---|
| 0x40e6a0 | Repeats u16 property ID, u8 representation, then virtual slot0 handler until record end | ev_dc23615e74d87643d51a04b1e963f3d0035b61441870a409e844874dc29e7af2 (assembly) |
| 0x40e6f0 | Unknown-property skip dispatch: encodings 1/4/7/8 consume4 bytes; 2/5 consume2; 3/6 consume1; 9 consumes NUL string | ev_8d0996ed976a4d8edc73a2053eced4aa846c7f9590d3677b074bdccf9d5b05af (jump table and body bytes) |
| 0x40cc00 | Prototype dispatcher: tag12 image path at+0x38, tag13 second string at+0xb8, flags and numeric/color properties | ev_a808e5fa685de7df20cde7acefb152743d67427a381a1c03afefe48977d21802 (assembly), jump tables 0x40d140/0x40d1f8 |
| 0x408360 | Fixed30-byte instance body prefix: u16 reference at+8, four groups of RGBA then secondary RGB, storing first RGB internally BGR | ev_2d90c40efcbe9a3b1fcda22338f2cb1526e0b166f31be520cf075b04470c2d1d |
| 0x408410 | Tags39..45 map to object+c,+10,+14,+18,+1c,+20,+24 | ev_c8e20f657c6534d4e59cddd622269f7fccb75c341c67fef9e143ed20ab5fad31 (assembly) |
| 0x406100 | Binary numeric read used above copies four payload bytes into float destination | ev_d6334535505384cc4f53d73055fc554b1529582757f003394091d7ffec619938 |
| 0x408880 | Reads base prefix, variable NUL name, u16 membership count and 1-based u16 instance references; assigns each instance's layer+28 | ev_dae71c4190a69dddeffcb08e19f9a4f0607e45ddf20e73dc76293e0bdc16b379 |
| 0x408910 / 0x408970 | Layer tags49/50 read binary float into+1c0/+1c4; constructor in 0x40b1d0 defaults both1 | ev_431731fae3a8fe6a7d50f54c47d1449429a0a9b1e1cf8f6fff77eaf3dec3d41c / ev_b61754b710b78cbffad98c387b487f60c7708634565323b9039cd532341265e1 |

**Correction to phase3_formats §3.5:** the layer name starts at body offset30
but is variable-length and NUL-terminated, not a fixed32-byte field. Existing
reports remain unchanged. Tag46 is not handled by the layer's own dispatcher;
its label/semantics remain unknown. Do not use it as a layer order flag.

Prototype flag mapping (0x40cc00 assembly and two-level jump table):
tags1/2/3/4/5/6/7/8/9 → masks4/2/8/1/0x10/0x20/0x40/0x80/0x100;
71/73/74/76/77/78/98 → 0x200/0x400/0x800/0x1000/0x2000/0x4000/0x8000.
These are bit mappings, not names for every gameplay meaning. Payloads in
the shipped prototypes use encoding6 (one byte). Generic skip representation
is not proof that every class handler honors arbitrary representations.

## Geometry and presentation consumers

0x406380 is the base instance draw function (vtable 0x5efbac+0x18).
Fresh assembly ev_ab7b1dd18150fcd8ec5b916eb807228cf7eb8c156a65ab2b624db2fc4ac4f7d4,
including its late non-wrapping branch, establishes position+c/+10,
local offset+14/+18, size+1c/+20, angle in degrees+24, rotation of local
corners about instance position, then subtraction of camera times layer
parallax. 0x407af0 independently exhibits the unrotated transform:
ev_e699889fcbc1fd7c4e6996648c6f1d804cbe4076de101f907f6179bf438cc3e8.
The trigonometric wrappers 0x401740/0x401760 call library functions; those
libraries were not reverse engineered. Portable std::sin/cos precision is a
design choice, not original float arithmetic equivalence.

0x409e80 sets camera globals from map+118/+11c, screen half-width/half-height
from+100/+104, adds caller viewport offsets, then iterates layers in file
order: ev_3d1d6044ae3b31adc82a00af1ac6baf1aa73f423d1df44928c7509ae4373f53e.
At viewport origin, portable logical transform at zoom1 is
`screen = position + rotated_local - camera*parallax + (400,300)`.
Free pan, zoom, initial view and map clamping are viewer policy. Hero-follow
camera behavior is not recovered or implemented in B3.

0x4019d0 reorders corners/colors for horizontal mask0x80 and vertical0x100,
and passes mask0x10 to the graphics draw-mode setter (0x4d2840). Evidence:
ev_13407665177aab0922b87f3079d8b374d1c09e09cd0a85572f63e986c987298b,
ev_de61bb2718c35cb6ae23daf2e3715c2dc16707608aeb487b77b4c51969fabd93.
Mask0x200 selects the texture-coordinate wrap branch in 0x406380.
The viewer leaves special draw modes unsupported; wrapping is provisional
as described below. It does not reproduce
the second vertex-color stream. Unsupported paths must appear in the ledger.

0x408560 loads prototype image references and multiplies each instance alpha
by prototype bytes+13b..13e using integer right-shift8:
ev_d1e021f7cfe5aa790f3c284e50d0bc1f0b2e5382e2c8347b2b183d69ef2a2e74.
Prototype tags18..21 select these alpha bytes (0x40cc00). Additional lighting
and color preparation in 0x408bf0 is not implemented. Byte decoding alone
does not prove lighting fidelity.

## Ordering and limits

0x408840 draws active entries in the layer vector:
ev_a4ac094e05d58e44f783d3fe0c9f2fabfe361856e8caf72c9a72b080c2afe4e7.
0x40a300 groups layer entries by equal image and secondary resource pointers,
then increasing creation ID+54:
ev_1c6c87a8e306310458bcaad0341f48704496246a7f27ce8e55e63b0a53ce7c5e.
0x40a5d0 builds the spatial structures and 0x40c970 inserts newly visible
objects by grid traversal (fresh bundles). Initial group discovery can depend
on the visible cells. A static path-group/file-index order is **provisional**;
it does not reproduce that grid/history-dependent visibility order.

0x40b110 resolves the base prefix's 1-based reference and 0x405670 inserts
into folder structures (bundled). All 3,062 plain map1-1 instances have zero
in this field (local corpus observation); nonzero references remain
unsupported for static presentation. Derived fixed prefixes/behavior,
lighting, animation, water, skew and gameplay remain unknown/unimplemented.

Evidence demonstrates static binary operations only. Visible viewer checks,
reader tests and original runtime equivalence are separate claims. No original
runtime comparison is permitted or claimed.

## Image resolution correction and selected rendering limits

**Fresh correction to phase3_formats §1.4/F-040:** 0x5892b0 strips the requested
extension, then unconditionally calls the TGA and (if unsuccessful) JPEG
loaders. The saved claim that both calls are guarded by matching extensions
is not reproducible. Assembly 0x589440–0x58950c has no such comparisons:
ev_a3dc9dbddb9f00ea001a7d540f9ce5f555fa0ed0a1df7b2643379088cf53859c;
pseudocode ev_c19df19d1f4907e68cecc32b06a2884d986eacc3cebd763a7031011e24ce8088.
Old F-040 ID ev_2cd51d19… (see original evidence index) remains historical;
use the new IDs for these corrected branches. PNG/GIF/J2K/JP2 branches still
check the original extension or no extension. Prefix-mask recursive lookup
uses this same function. Codecs themselves are libraries, not reconstructed.
This explains why map prototypes request .TGA while many base assets are JPG.
No filesystem substitution/renaming is necessary. B2's exact-extension API
and tests remain portable policy, not binary loader conformance. Map-specific
resolution now follows the freshly verified TGA/JPEG behavior.

0x406380's wrap branch starts from integer-rounded position+local offset,
positive modulo image dimensions, then derives source spans from instance
size. Shader `fract` repetition is a provisional replacement for the original
split quads. Rotated wrap and second-image paths remain unsupported.
Primary-color geometry may be displayed when secondary RGB is present, but
the ledger explicitly marks omitted secondary lighting. The second color
stream reaches D3D vertices through 0x4019d0 → 0x4d4a30 → 0x4d2220 →
0x4b42c0 → 0x4b4330 (fresh b3_evidence_04.json). Its exact color-combination
state and full lighting preparation remain unknown; no lighting fidelity is
claimed. 0x4b2fa0 records draw-mode state values; additional draw modes remain
unsupported. Nearest sampling and GLES interpolation also remain provisional.
