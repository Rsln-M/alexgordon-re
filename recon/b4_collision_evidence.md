# B4 static WRF collision slice — 2026-11-03

Implemented/tested static subset; original runtime comparison not performed.
Evidence source: root's fresh REA/Ghidra 12.1.4 reads exported cumulatively in
`b4_evidence_09.json`, immutable target SHA-256
425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b.
The collision worker inspected the complete exported records; it did not open
a separate Ghidra session, annotate a database or execute the original.

## Recovered rules

High confidence for these static operations; portable ordering remains limited
as described below.

| Address | Operation | Fresh evidence |
|---|---|---|
| 0x4045e0 | Reads five float payloads then byte flags into a 24-byte runtime record | ev_763e90be05c01c281b9dac807d498268860edc5c0ab820bb39163ffe0ee7da0b |
| 0x40d360 | Local bound rectangle vertices: left/top, left/bottom, right/bottom, right/top | ev_1e3847681bff5452b1084e7e66ba7e85c458806163fc1f1ae49e90c85b67c5c2 |
| 0x439600 | Full rectangle query plus a **separate** bottom strip: left/bottom-8, left/bottom, right/bottom, right/bottom-8; swept broadphase from full bounds | ev_07d1076a36d763c9ba11f72869a6d2d0a918ca6022cab47cc90f076450e0d0d6 |
| 0x439780 | WRF floats0..3 are endpoint coordinates. Flag bit0 selects full-rectangle/two-sided test and query mask0x20; clear bit0 selects foot-strip/one-sided test and query mask0x40. One-sided path rejects vy<=-0.0001 | ev_bc1fc83624c700e076fb1e2cae3f85fcefaae07c9fee78b6706eaf8daa28ec61 |
| 0x438f70 / 0x439130 | Projection min/max; overlap yields greatest signed negative interval separation; separated axis uses displacement projection to obtain a tick fraction, rejects near-zero speed and fractions outside0..1 | ev_f49eec238a2dc3b4971eaba5e3f0edc29d35b0d218d8acdb54275625acfab90b / ev_ae7877fb564a7af2f9d21cca28034388694efaa4de90f20682a2b46d3d815e0a |
| 0x4392c0 | Chooses largest positive axis fraction, otherwise greatest normalized penetration; equal penetration favors a diagonal axis | ev_4d45732c47e020a880d40ff3f701b0e590e7ed5f8f761000ca5ea31cf7b8634d |
| 0x438770 | One-sided axes: foot edge, its perpendicular, segment edge, its perpendicular; orients normal toward segment right perpendicular(dy,-dx) | ev_46db2b681f3efa2e13ceb6f0c0f706f84a3c86f831f55b99387c47f7ddeace57 |
| 0x4389c0 | Two-sided polygon edge normals, segment normals and segment tangent; normal orientation uses polygon/segment center separation | ev_8bf0d2e2260672018519deac7d962259bdc67609eb0e0a0d535c9ebf26ae2770 |
| 0x43aa00 | Grid broadphase rejects segment flag0x10 | ev_6f67981e8086e59ac135122f68bbf89b6594cc4588c9c4db38aa7456fd2fc792 |
| 0x43ac00 / 0x43ac90 | Capacity64; ascending fraction/depth insertion; duplicate static segment pointer suppressed | ev_8b2db2e53f2aeb5abe827c0baac937755ec9e20bda852d5bc99af31fefb90e3b / ev_423c123dbb36ba36ddcc2756d7e454f979ddd454498c5ee634567098e4c70751 |
| 0x439960 / 0x4394a0 | Negative value depenetrates along normal. Inward velocity and positive fraction first advance position by fraction*velocity, then normal/tangent response. Retains processed contact prefix and rescans after each callback | ev_19727bbc827ab6a745213f40e8807174174c54d527dd72f0e2158f31fe76c049 / ev_c2795ec149c480dd60c5cf9c035c8504fa35dd5c8956aad39df842d4318bf9c9 |
| 0x414540 | Hero callback writes resolved position/velocity; normal.y<-.2 resets support counter. Static flags2/4 set hero state bytes; flag8 invokes another behavior, outside this static solver | ev_63643bd4e2ab36b8750fcae5391b46ce3ce7da894c5fd8f51c0f20c0bd3eeb2f |

Constants re-read: double8 at0x60d0b8,
ev_5cb07326a5e23c10671fe60c86585212709f161bb4f0f41fb268f24696c10efa;
approximately-.0001 at0x60d4d8,
ev_1517579259f3d64ce261be00ce59cdafb55743a4879fb8ad0507f810b69c2f27.

Response is `v' = tangent*(1-friction) - normal_component*restitution`.
Collision stage returns position and velocity **before** final hero integration.
The original positive impact-fraction advance plus later full tangential step
is preserved; this is not a standard remaining-time integrator.

## Implementation and limits

`CollisionWorld::solve` in `port/src/collision.cpp` implements the above static
subset using float32 and explicit local bounds. Every WRF flag and fifth float
survives conversion; callbacks receive source index and flags. The fifth float
is not used by the inspected static narrowphase. Its broader meaning remains
unknown from these consumers. Asset observation: all8,534 fifth floats match
endpoint Euclidean distance within.001; that observation alone is not a runtime
semantic proof.

Portable choices: finite/positive-bound validation; reject degenerate segments;
scan all segments in file order instead of reconstructing the grid. Unknown
flag bits remain retained. Stable equal-time contact order therefore differs
potentially from the original grid, and corner outcomes are provisional.
The solver reports capacity saturation through `iteration_limit` (a portable
diagnostic). Library square root is used without reconstructing its body;
original x87/intermediate precision equivalence is not established.
Dynamic object collision, flag8 reactions, ropes, water and moving platforms
are outside this unit. Grounded means the recovered static normal predicate,
not a complete hero state machine.

## Verification

Direct C++17 compile with `-Wall -Wextra -Wpedantic`: no warnings.
`b4_collision_tests.log`:265 checks PASS, including51 WRF files/8,534 segments,
floor/wall/ceiling/slope, fast floor sweep, penetration, one-sided upward passage,
mask filtering, retained flags/fifth float, friction/restitution, malformed query
rejection, and120 repeated spawn-area settling steps on map1-1.
Numeric map1-1 fixture uses(-5831,-57), bounds(-20,-130,40,130) and settles on
WRF segment7 at y=-33. Fixture motion applies its own explicit damping/gravity;
it is a collision scenario, not proof of the complete hero integration.
