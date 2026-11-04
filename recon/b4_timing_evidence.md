# B4a timing and update order — 2026-11-03

Fresh REA/Ghidra 12.1.4 static observations of immutable AlexGordon.exe,
SHA-256 425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b.
No original execution, annotations or saved-project changes. Full evidence
in b4_evidence_06.json (superset of earlier numbered exports).

## Recovered scope (high confidence)

* Base constructor 0x508f10 initializes frame interval at +0x454 to 10 ms,
  update multiplier +0x490 to 1.0 and VSync-update byte +0x5b0 to zero.
  Pseudo ev_7be09c7d46407584cb2ae33756bc8ffb7b6c484022cf1c5e961f6292e1301be4;
  assembly ev_28aae1cb460902f11b97aac27d2fcacefcf048d3c56a146ebf9f2cefd20e2b4d.
* Process 0x5161d0 schedules integer updates using interval/multiplier,
  with a separate fractional callback when enabled:
  ev_4aad73b1d7fcce13106964bcd5a82f0c14b1a6c9561d754b9bc19802f858e98a.
  0x5103f0 dispatches primary slot8; 0x510380 increments update count,
  updates widgets unless minimized, then music/image housekeeping.
  ev_e8fe8889f9141a17f2e4504c127e4db7f4207fea91af05e91b8897f8f09d59a5;
  ev_22931775a4e21710a75273b18f4d91dd360d18819c043b89afb2332662e8a967.
* 0x5103c0 forwards UpdateF only when +0x5b0 enabled and not minimized:
  ev_8304c9e18a26f803fe9fe3e9cd687c6f2a1572f90f2bab3935d051051a591556.
* cGame primary slot22 points to 0x47b020 (vtable bytes at 0x5ffcf4,
  ev_d5766839e0ea1ce55d95ac39be3a04037552acb3c759253759f91f98b5877ef4).
  It advances its gameplay timer by10 on its eligible path and invokes
  0x410590, which invokes map update 0x40acc0. Evidence:
  ev_8163b3af3240394728251f09eab2bcfa6d837d393de9314c29cf7ef61c0570de;
  ev_796555396d394fddb12db24665fbd8709341826b7b48b54ac8140d5e36d3a018.
* 0x40acc0 runs active objects' slots9/10 first, updates dynamic collision
  structures via 0x439ed0, then separate all-object slot11 and slot12 passes.
  Hero slot9 = 0x4126b0, slot10 = 0x4146c0, slot11 = 0x414100,
  slot12 = 0x412fd0. Evidence:
  ev_1bf74971628b6a890eadec1efbfd81445824dc995d5727ba402b4ae7f301a652;
  hero vtable ev_9fc81b5b45cd76c9c0e9b74401de7e11a732ea441a5c96c095df7d9e6d83de95.

## Framework comparison and limits

Compared relevant control flow to sexy133/source/SexyAppFramework/
SexyAppBase.cpp DoUpdateFrames/DoUpdateFramesF/Process and WidgetManager.cpp
UpdateFrame: integer and fractional widget update separation agrees.
This is a method-body comparison, not a new whole-class match classification.
Saved phase4_evidence slot9/10/7 claims reproduce; fresh IDs above replace
old session references for this unit. Old constructor layout observations
are interpreted with phase4e precedence, not the superseded +0x5ec theory.

A bounded initialized-byte search of .text 0x401000..0x5e0000 for displacement
54040000 found25 occurrences (ev_7748d87e436f55b581c33a65178cee3fa6b719c388c707bf73079b021f360a52).
Inspected framework accesses are reads except constructor initialization.
This is not proof against aliased/computed writes or dynamic rate changes.
The combination of constructor scheduling and gameplay's explicit10ms units
supports fixed100Hz for the normal B4 slice. Runtime cadence, focus/modal
scheduling and original rendering rates remain unobserved.

Portable design: integer10ms ticks independent of rendering, tick-indexed
input traces and no fractional hero simulation. Stall/focus handling and
camera policy must be labeled separately; no runtime-equivalence claim.
