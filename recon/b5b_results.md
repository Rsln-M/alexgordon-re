# B5b derived definitions and folder links — 2026-11-04

**B5b DONE; B5c gameplay is not authorized.** Started clean on user-supplied
path-b5 at6f5310d. No Git mutations, installations, host changes, GUI launch or
original execution. B4 remains complete; the playable slice still has only
the hero and static WRF collision. B5b adds structural object definitions.

## Completed units

1. Fresh, focused Ghidra evidence for prefixes, forwarding, parent capability,
   initialization/registration and common tick/contact ordering.
2. Opt-in `decode_object_scene` using the existing bounded scene reader;
   original indices, explicit geometry presence, raw tags/flags, layer and folder
   links. Hero CLI consumes this scene and reuses its sole hero definition.
3. Synthetic, real-map and regression verification; evidence index and handoff.

All persistent outputs are under recon/. Final cumulative binary authority is
b5b_evidence_05.json:80 records from Ghidra12.1.4, immutable-source ephemeral
import. Session closed without annotations, snapshot or saved-database edits.
b5b_evidence_index.md retains old/fresh IDs:33 exact saved queries reproduce
with identical normalized results. Changed-length vtable queries have new IDs;
overlapping bytes agree. This is fresh static evidence, not runtime observation.

## Reproduced structural contract

Factory0x40d460 and the following vtable reads bind the class property slot0
and Read slot4. All use the30-byte prefix0x408360, with folder thunk0x4059c0.
The complete IDs are in the index. Base handler0x408410 and its assembly map
tags39–45 to x/y/local-x/local-y/width/height/angle. Custom handlers below forward
other tags to it, directly or through the indicated chain. Confidence:high for
these reads/forwarding; initialized interaction geometry is a separate concern.

| Types | Vtable addresses | Property forwarding |
|---|---|---|
| 10 | 0x5efdb4 | 0x408410 |
| 100 | 0x5efb0c | 0x405960 →0x408410 |
| 201 /202 | 0x5fd48c /0x5fd534 | 0x435180 →0x408410 |
| 203 | 0x5fd5dc | 0x408410 |
| 204 | 0x5fd3ec | 0x434bb0 →0x408410 |
| 207 | 0x5ff914 | 0x478700 →0x408410 |
| 212 | 0x5f0194 | 0x408410 |
| 213 | 0x5feb74 | 0x45ad00 →0x408410 |
| 1001 | 0x5fce14 | 0x41f3a0 →0x408410 |
| 1103 | 0x5fecfc | 0x45b650 →0x408410 |
| 1104 /1105 /1106 | 0x5feacc /0x5fefe4 /0x5eff9c | 0x408410 |
| 1107 | 0x5fe614 | 0x44b580 →0x440950 →0x408410 |
| 1127 | 0x5fd04c | 0x408410 |

Loader0x40b1d0 reads instances/layers, then resolves parent references through
0x40b110 before initializing instances at virtual+0x14. Parent references are
1-based into the original instance array. Resolver0x40b110 queries parent
virtual+0x3c; folder0x406020 assembly returns this. Insertion0x405670 writes the
parent and stores the child, appending when folder+0x1c2 is zero; other modes
sort. Folder tags47/48 target+0x1c0/+0x1c2 (0x405960 assembly). Layer reader
0x408880 assigns membership pointers sequentially, supporting last assignment.

Local corpus checks: all3524 instances now frame to exact body EOF. Original
471 skips reconcile individually by index/offset against the unchanged B3
ledger:1 hero,461 nonhero derived,9 plain secondary-image instances. Entrance487
and flag488 have raw parent_ref525 and resolve to folder524. Folder524 is the
only instance without x/y position tags and has no layer; its children are487,
488 in source order. Secondary images remain metadata, without new rendering.

## Dispatch contract and remaining gameplay gates

These are recovered constraints for later gameplay, not implemented actors:

- Initializer0x428f10 calls0x408560 then virtual+0x9c. It is **not** a tick or
  contact dispatcher.0x408560 performs prototype image/alpha initialization;
 0x4095a0, for example, changes omni geometry before it. Serialized geometry
  must not be mistaken for initialized collision bounds.
- Prototype0x40cb40 zeros flags+6;0x40cc00 jump tables/assembly and helper
 0x40ca90 establish the16 raw set/clear bits exposed by scene_prototype_flags.
 0x40a300 registers bit8 objects, selecting a separate list for bit0x1000.
  Setup0x40a5d0 distinguishes prototype bit2 and excludes type100 from one
  spatial setup pass. These definition bits are not instance state+0x30.
- Tick0x40acc0 tests instance+0x30 bit1, evaluates activity through virtual+0x80
  or parent helpers, transitions bit2 with virtual+0x84/+0x88, and calls
  slots9/10 for eligible entries. It then calls collision0x439ed0, followed by
  separate eligible slot11 and slot12 passes. Further temporary/deletion queues
  are present; no claim of a complete lifecycle reproduction is made.
- Collision0x439ed0 visits later list entries for each outer entry, gates pairs
  with active bits and instance+0x6c versus actor+0x218 masks, and applies
  response-mask+0x21a branches. Helper0x43ac00 caps the callback queue at64,
  rejects duplicates through0x43ac90, and inserts by ascending float at record+8,
  retaining insertion order for equal values. Its assembly confirms this order.
  After the outer pair scan,0x439ed0 calls the queued counterpart's virtual+0x34
  with the outer actor, then the outer actor's+0x34 with that counterpart.

No simple all-pairs overlap loop or guessed active defaults were introduced.
Per-class initialized masks/bounds, full list registration order, exact contact
geometry/time interpretation and controller callback binding still gate B5c1.
Static structure/ordering evidence does not establish those gameplay outcomes.
Queries at mistaken selectors0x408f30/0x4595a0 resolved enclosing drawing
routines; retained for audit but excluded from conclusions. Other interior
selectors preserve provider-returned enclosing routine identities in the bundle.

## Portable API and safety policy

ObjectScene contains SceneData plus one links entry per original instance and
raw flags per prototype. SceneInstance.original_index is a zero-based source
identity, never a compacted actor ID. geometry_present distinguishes absent tags
from explicit zero; position() is empty unless both x/y tags exist. Other
geometry values without presence bits must not imply authored geometry.

Folder children are source-order relationship metadata, not transformed geometry
or a simulation-order vector. Only type100 folder capability is implemented;
other parent capabilities produce a diagnostic and preserve the raw reference.
Out-of-range/self/cyclic parents throw, using iterative linear graph validation.
Malformed extents/tags, unexpected interpreted encodings, nonfinite geometry
and budget overruns throw. These are portable safety policies, not claims about
the original handling malformed input. Unknown types stay opaque. All unhandled
tags retain offsets, encodings and payload bytes; instance-specific property
effects/defaults remain for their gameplay unit.

Pure scene types have no SDL/GLES dependency. HeroLevel accepts the decoded
hero or retains its B4 fallback; no duplicate hero or other actor is spawned.
The default decode_scene API preserves B3 decoding/coverage, and the historical
B3 ledger is unchanged. The viewer and object decoder share the flag reader.

## Verification and next action

Debug configure/build PASS without warnings. Full CTest22/22 PASS; subsequent
strengthened historical-identity object tests2/2 PASS. Logs: b5b_configure_final.log,
b5b_build_final.log, b5b_tests_final.log, b5b_objects_final.log. New tests include
all16 admitted derived types, truncated prefixes/tags/strings, encoding/finite
checks, shared tag budgets, unknown types, invalid parents, and a10000-folder
chain/cycle without recursive traversal. Real-map checks verify exact source
payloads, EOF, all type counts and all471 historical skip identities/offsets.

B4 fallback and object-scene HeroLevel paths agree at every tick of the200-tick
movement/roll trace and after reset. CLI1000-tick traces agree across simulated
30/60/100/120/144Hz schedules. New b5b_trace_100.tsv is byte-identical to the
accepted B4 roll baseline, including angle: b5b_trace_comparison.json. No GPU,
Android, graphical or original-runtime equivalence claimed. Artifact hashes and
immutable-history checks are in b5b_verification.json.

Next proposed unit: **B5c1 only**, mixed pickup definitions and a portable level
session, starting with definition loading/tag75/157, initialized masks/bounds,
controller binding and simultaneous-contact order/dedup. Checkpoints, water/
damage, death/restart, turtles and exit remain later B5 units. Stop here for
separate approval; continue user-managed Git on path-b5.
