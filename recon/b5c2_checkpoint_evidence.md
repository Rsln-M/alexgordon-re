# B5c2 checkpoint contract — 2026-11-04

Fresh REA/Ghidra authority: `b5c2_evidence_04.json` (53 queries), exact IDs and
prior-query reproduction in `b5c2_evidence_index.md`. Confidence high for decoded
instructions and assignments below; no original runtime observation.

- Factory `0x40d460` constructs cActionUnit via `0x40e740`, installs checkpoint
  vtable `0x5feacc`, sets category8 at+0x6c. Vtable slot17 is the shared null
  stub `0x59bf90` (identified only). No kinematic interest/response fields are
  inferred from checkpoint+0x218, which is its activation byte.
- `0x458f60` computes authored bounds using `0x408030`, stores initial position
  in+0x1d8/+0x1dc, loads preset using `0x459230`, selects its eight-animation
  table at+0x20, then selects index0 with AL0/CL0, loop1, force1. Activation=0.
- Preset `0x4591a0` loads sleep,wake_up,idle1..idle6 in exactly that order,
  via shared `0x4012d0`. The exploratory query0x459190 resolves destructor
  0x459160; its string-storage cleanup is identified/excluded from behavior.
- `0x459090` checks contacting type1001 AND activation0. Sets activation1,
  selects index1 (wake_up), nonloop, nonreverse, no force. If map context+0x5c
  exists, stores checkpoint current x/y in that object's+0x1d8/+0x1dc. No peer
  checkpoint is cleared; repeated contact has no effect. Context initialization
  `0x4103d0` assembly stores result of `0x40b180` at+0x5c; `0x40b180` returns
  first type1001. This establishes binding to the one supported hero.
- Callback ends by calling `0x4086f0` with CHECKPOINT and volume1. That routes
  to audio `0x496b60`; audio is deferred B6, with a portable event/terminal
  notification now. It is not evidence of a text popup.
- `0x458fe0` calls animation step `0x401450`, compares current/previous cycle
  counters. At endpoint while sleeping, selects index0 with loop0/reverse0,
  so the initial looping sleep resets once into nonlooping sleep. Thereafter
  unchanged selection retains its phase per `0x40e840`.
- At endpoint while activated, `0x45900e..0x45906e` updates game RNG dword
  `0x628aec = old*0x343fd+0x269ec3`, takes `(state>>16)&0x7fff`, selects
  `2+floor(value*6/32768)`, nonloop/reverse0. Same selection retains phase;
  a held endpoint can therefore draw again next tick. This is game-code
  selection, not CRT rand reconstruction. Original seed and other consumers
  remain unknown; portable subset seed1 is an explicit provisional policy.
- Vtable slots9/10=0x458fe0/shared RET0x50b9c0; slots11/12 shared RET. Tick
  `0x40acc0` performs activity and slot9/10 for all registered actors, then
  object contacts, then hero static solving/integration. Contact callback
  counterpart precedes outer, stable sorted queue first64/dedup, from
  `0x439ed0`, `0x43ac00`, `0x43ac90`; same admitted no-response subset as B5c1.
- Activity slot32=`0x4291a0`, bounds slot31=`0x429200`: authored swept bounds,
  zero grace from0x40e740. Activation slot33=`0x474e30` delegates slot40 to
  `0x429290`, restoring initial position only, not animation/activation state.
  Deactivation slot34 is shared RET. Thus offscreen phase freezes, reentry
  resumes and cannot reactivate a checkpoint. Restart lifecycle is NOT derived.
- Registration `0x40a5d0` inserts source-instance order into shared unit-parallax
  cells. Checkpoints must interleave with pickups there, not append as a family.
  `0x407ea0` grids authored bounds. Interaction uses selected animation bounds
  (`0x40e840` -> `0x4015e0`, rectangle access0x40d2f0/0x40d360). Draw slot6
  `0x40e9b0` uses selected frame/shared0x4019d0 path, subject to existing
  portable renderer limitations.

Read-only corpus: IDs796/798/799 on layer23, positions(-1960,-560),
(831,-179),(3409,-82); authored local bounds(-60,-57,117,99), angle0,
unparented. INI all eight interaction bounds(-80,-150,160,300). Sleep20 frames/
200 ticks, wake4/20; idle1..3 10/50, idle4 20/100, idle5..6 15/75. Numeric
framing/config observations alone do not establish gameplay semantics.

Portable fresh-session reset reconstructs these initial states and initial
hero spawn, clears latest checkpoint and uses seed1. Original death/life/
restart and pickup/checkpoint persistence remain B5d2. Camera remains the B4
portable follow policy; excluded actors can affect full-game queues/RNG.
