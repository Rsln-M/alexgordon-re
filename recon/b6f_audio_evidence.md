# B6f audio contracts — 2026-11-06

Fresh read-only Ghidra evidence: b6f_evidence_03.json (66 records); selectors/IDs
in b6f_evidence_index.md. No original execution. Confidence high for explicit
sound requests; medium for portable edge/cadence projection. Two old selectors
reproduce exactly; other historical audio claims were not comprehensively audited.

- Jump helper0x41bf70 requests HERO_JUMP or HERO_DOUBLE_JUMP. Landing0x4131d0
  requests HERO_LAND; damage0x41d250 requests HERO_DAMAGE. State update0x4126b0
  requests HERO_DEATH and HERO_WIN. Swim update0x413900 requests
  HERO_WATER_ATTACK and manages separate continuous sounds.
- Pickup contact0x45b570 requests its definition sound before collection;
  definition loader0x45b370 reads bonus.ini. External authored mappings for
  supported kinds0/1/12/13/18 are BONUS_COIN_SMALL/BONUS_COIN_BIG/BONUS_LIFE/
  BONUS_ARMOR/BONUS_SLEEP (lucky_star deliberately follows the shipped setting). Checkpoint0x459090 requests CHECKPOINT once.
- Hero/turtle0x440bf0 requests HERO_MONSTER; defeat0x44aa60 requests definition
  sound at+2a5. External turtle.ini sound/stun=TURTLE_STUN. Secret0x47cdd0
  requests nonpositional feedback0x496ad0; inferred mapping FOUND_SECRET based
  on external manifest/config. Exact register string argument is not recovered
  in pseudocode, so this mapping is explicitly provisional.
- Entrance contact0x46fce0 requests WIN_FLAG. Update0x460fe0 requests
  WIN_START_DESTRUCTION and WIN_FINISH_DESTRUCTION at phase transitions.
- Hero resource loader0x4111f0 loads feedback from cat.ini.0x496ee0 loads
  name/period/offset, clears last-play time;0x496f90 gates by global elapsed
  time >= last+period+offset. Tutorial0x4783f0 requests that feedback in range;
  external objects/tutorial/tutorial.ini has snd_talk name=TUTORIAL_SPEECH,
  period500ms. Precise global clock/RNG phase and overlapping cue behavior
  remain unknown. Portable cadence uses fixed simulation ticks and fresh
  independent feedback clocks; tutorial speech is limited to one request per prompt transition after the500ms gate.
- Dispatcher0x496b60 resolves key via0x4969f0, selects variant via0x4967f0,
  applies distance/volume/pan then one-shot playback. Pan coefficient multiplies
  clamped horizontal position, not a constant stereo balance. Definition
  loader0x4964d0 supplies defaults400 for range/pan distance. Portable backend
  centers cues currently; full original attenuation/position is deferred.
  Variant0x4967f0 uses shared MSVC RNG; independent portable audio RNG preserves
  gameplay and is explicitly not the original shared stream.
- Music0x47ee30 loads menu.ogg as track0.0x47ef00 loads theme1..5/bonus as
  tracks1..6;0x47f160 selects gameplay track using shared RNG/history and
  transitions. Port uses menu.ogg and theme1.ogg for this single-level slice:
  deterministic portable selection, no original playlist/fade equivalence.
- UI BUTTON is present in external manifest. Portable menu activation/volume
  preview uses it by policy; original button callback timing is not established.

135 sound manifest entries resolve;139 loose sound Ogg files exist, four are
not in the manifest. Unit/corpus tests cover catalog construction and Ogg
framing only until SDL2_mixer is installed; these checks are not audio decoding.
Audio device failure, focus pause, settings preview, bounded32-channel overflow
and reset/load clearing are portable host policies.
