# B6c entrance detail correction — 2026-11-06

User approved pickup/exit/water correction plan. This bounded unit adds original
rock, dust, spark and blue-ray resources over an irregular breaking-door mesh.
Accepted persistent crystal back/front composition and gameplay timing remain.

## Fresh evidence

Own immutable-source Ghidra12.1.4 session, expected executable SHA256
425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b.
Final export **b6c_exit_evidence_13.json**,52 records; earlier numbered exports
retain incremental observations. Closed without annotations or snapshot.
Initial child queries before opening returned target_unavailable, establishing
that parent session handles are not inherited; no unsupported results were used.

Seven exact historical selectors reproduce equal normalized results and IDs;
old/fresh pairs are indexed in b6c_exit_evidence_reproduction.json. In particular:

| Procedure | Fresh evidence ID | Supported observation |
|---|---|---|
|0x470410|ev_b1453a1c739ac9c912af85b803af9721abfe322f9e78f4429900b3246c96b0df|33x33 shared mesh, jitter and coordinate clipping|
|0x470410 assembly|ev_de127e33a4eef23328f21aa88993a16abcea01e788fda0b7678f680b1a1d9110|SAR16 preserves signed high word; jitter amplitude .3 cell, then clamp|
|0x46ff30|ev_991d85c306d3a573706876475f9ae88e42b84ab8756efd5a72fa0e10be691088|UVs from image-local vertices, centroid subtraction; zero velocity/rotation-speed|
|0x470060|ev_720b2659b755c477ab0c5589c5a09b33e7e48e5ef4cb6d33d762915e93898423|Recombine cell coordinates and UVs, lifetime alpha /250ms|
|0x460b70|ev_f8483b9ae45b2b8d88d608f7cad52f003411ab7fc205bd924e7b891566b42159|Five cells/tick; each triggers four one-shot emitters|
|0x42ca60 via selector0x42cf02|ev_f8927c06ce2ce2fb97f3c3f042972ba9cf8c740853e93a09386eb16baf3ccaef|Resource mappings and size/angle/color/alpha keyframes|
|0x431f50|ev_353a3b0d898a6738d72f67b166be8ce8f8b43d1db3585dbba43fb7b80f2fefed|Age +=10; strict elapsed>lifetime expiry; position then gravity/drag|
|0x431710 via selector0x431740|ev_7cbdf35222370a5c8823a36e97dd3bcd1cb0d1307e59528183778902f5410e87|Two-segment property interpolation, texture transform and tint|

0x460b70 assembly (ev_9f5ce68a8af4717c3741396a3fe27b811c980f91a482f2b4286ffd1521a78b42)
places effects at regular cell origins, not jittered centroids. Rocks choose
rocks1..5;700ms+rand<500; velocity center(-2,-7) or(2,-7), radius0..0.5.
Dust=bomb_dust and spark=dark_bomb_spark,250ms+rand<500; spawn radius0..16,
velocity center(±2,0), radius0..16. Local ray=ray,250ms+rand<250; spawn
radius0..16, velocity0; additive draw flag. Mode5 radial construction is
0x432890 (ev_2879eff934ed1e130e9cbf3c4a5d06a1d81fa4a9bcc5034b53b39f95a52ece45).
Constants and exact constructor assembly are retained in the final bundle.
Fifteen selected external assets/masks are hashed in b6c_exit_assets.json;
no original bytes copied into the repository.

Pickup-arrival supplement for root:0x42c280 assembly
ev_1bbe629cd6a3419e53e35c1115a9809ef1053c299d3004ff8891ac07f1a45aa8
starts glow_spot once at target for150ms; firework_spark twice and bomb_spark
twice,250ms+rand<150. Sparks have mode5 position radius0..24 and velocity
radius0..1.5 about zero. Constructor0x42ca60 assembly
ev_dda2d6fb35618292bf432dfe06ca7b25265ea8408112e984c3fe491fe3affa59:
0x42e8be..0x42e94d sets glow flags3,friction1,knee.3,scale5/2.5/0,
alpha0/64/128;0x42e96a..0x42ea69 sets both spark flags3,friction1,knee.1,
gravityY.01,scale1,alpha0/128/0. RGB defaults white (0x432cc0). Constant
0x60d4e0=24 read ev_03fcefd442aab06e11570eb5f5775d21cb248263aac3ee0cd3d603e05884a728;
0x5fcb78=1.5 read ev_9d15241aa5bf51d006c563d88a89802fb6c39e8e992413baffab7790330ac057;
0x5fcaf0=.01 read ev_81dc04d9a5bdd62eeeb3555f1eae2eb2e857ab7b7332235aec65046ef184ae85.

## Implementation and integration

EntrancePresentation owns normalized shared mesh points and bounded transient
particles. Geometry/UVs share vertices; cells fade without invented mesh drift.
Separate deterministic visual RNG preserves existing column-selection stream.
Effects have recovered lifetime, velocity, gravity, tint, scale/angle/alpha
keyframes. Active ticks advance particles through Open; reset clears all effects.
Maximum admitted live particles is1600:600 rocks+375dust+375sparks+250rays.
This is a bound for the supported5cells/tick subset, not a recovered pool size.

Root integrates SessionEntrance.presentation reset/tick and draws mesh then
particles above the accepted crystal pieces. Renderer supports additive ray
quads; earlier quads retain their existing blend defaults. Final open doorway
remains crystal back/front after transient effects finish.

## Verification and limits

Focused build and entrance_unit/entrance_corpus PASS2/2,13.17s in
b6c_exit_tests_final.log (root final milestone build supersedes this). New checks
cover signed bounded mesh jitter, shared-edge continuity, UV/world placement,
once-only four-effect emission, lifetime ranges, recovered left-half rock
impulse, first position update, mesh fade, reset and effects finishing after
Open. Existing corpus now requires visible extra effect textures during breakup
and forbids retired door/eye textures after Open. Five simulated render rates
compare particle choices, positions, impulses, rotations, ages and lifetimes
through two completion/reset cycles, alongside unchanged gameplay traces.

Compiled/tested is distinct from original runtime comparison. Shared RNG state,
global particle pool contention, camera equivalence, x87 precision and exact
rasterization remain provisional. Particle property interpolation uses linear
normalized phase: opaque CRT-backed wrapper0x42bc60 is not yet identified; its
library implementation was not reconstructed. Particle rotations use portable
std::sin/cos and centered image transforms; their rasterization/precision is not
compared to the original. Per-cell emitters and mesh detail
are implemented; initial ground plumes from0x460fe0, camera shake, persistent
crystal blink/lighting and sound remain omitted. No original or GUI execution
or runtime-equivalence claim. User visual recheck remains required.
