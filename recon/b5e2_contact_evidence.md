# B5e2 contact and drop contract — 2026-11-05

Fresh REA/Ghidra12.1.4 immutable-source reads; original SHA256 matches AGENTS.md.
Final cumulative bundle: b5e2_evidence_10.json (49 records); session closed.
No original run, annotations, snapshot or retained database edits.

## Recovered normal turtle contact

- Fresh cWarrior vtable0x5fe614: +34=0x440bb0, +94=0x44aa60,
  +a8=0x440bf0, +ac=0x47ec50 (returns0), +b0=0x50b9c0 (no-op).
  Thus variant7 uses the ordinary height branch even during double jump;
  the alternate attack-direction/immunity-window branch is unreachable here.
- 0x440bf0 compares hero current animation bottom against turtle
  y+bby+height*.8. Strictly above defeats a normal turtle (flags233/235
  clear from0x44a7a0/0x44f080); equality or below damages the hero.
  No downward-velocity requirement. Damage is minus coll_damage; impulse X
  is damage_vel_x*sign(hero centerX-turtle centerX); Y is -damage_vel_y
  when hero bottom is strictly above turtle midpoint, otherwise positive.
- Hero0x41d250 applies existing immunity/death gates. Turtle masks0x72 and
  category4 (0x44a7a0), hero response0xb72 (0x412310) have no matching
  physical-response bits against each other. Existing solid rectangle contact
  detector is sufficient; no generic physical-response implementation needed.
- Defeat0x44aa60 ignores repeated state16, increments enemy-defeat count,
  calls0x44a9f0: vy=-10, phase16, category/interest/response=0, spawn drops.
  Current clip/facing/horizontal velocity retained. 0x44f080 advances animation,
  adds gravity, no patrol/damping in phase16. Assembly0x44f607..0x44f643
  disables when the current sprite/image rectangle misses viewport (not the
  initial/current/patrol union used for activity); deactivation0x44a9a0 also disables, preventing resurrection.
  Cleared terrain masks bypass WRF (0x439960), integration remains0x439ba0.
- Bounce0x440f75..0x440fa7 supplies immediate (0,-impulse_vel) and boost
  (0,-impulse_vel) for impulse_time. 0x41bed0 checks death/win gates,
  selects animation8, sets remaining/total=time*100/1000-1 (250ms=>24),
  clears double jump. 0x4131d0 uses remaining/total for boost each tick;
  new jump/double-jump selection0x41bf70 restores normal50-tick boost.

## Reachable drops

- 0x4403d0: normal mode only, count=min+floor(rand15*delta/32768),
  center at turtle current collision-bounds center; preset min5/delta7,
  angles0..180 degrees. 0x45d350 spaces count angles over [a0,a1),
  velocityX=cos(angle)*(1+rand15*2/32768),
  velocityY=-sin(angle)*(3+rand15*5/32768), independent draws.
- 0x45d210 uses a separate context random state for kind selection with
  rand15*1000/32768. Cumulative weights life/health/bigcoin/smallcoin:
  life=5 if lives>=3 else (3-lives)*21/3; health=20 if health>=4,
  otherwise truncate((4-health)*50*.25); low-lives branch health=45
  if health>=4, otherwise truncate((4-health)*80*.25).
  Bigcoin weight100; smallcoin500 plus remainder; kinds12/13/1/0 only.
- 0x45d350/0x45b6b0: life/health have zero gravity; coins gravity.3.
  All four kinds retain constructor expiry1000 ticks (the life/health branch
  zeros0x254/0x258 only, not lifetime0x264). Dynamic actors added after tick0x40acc0;
  0x45b780 initializes enabled/active, solid local flags0xf and grace500.
- 0x45cf90: animation then velocity*.98 (double intermediate), owner
  suppression clears if previous tick did not touch owner OR old age>20,
  increments age; expires only when age>limit. Restitution<.1 becomes0.
  Map water bits2/(bit1 clear or y>0) suppress gravity. Clear owner-touch
  flag before contacts; callback0x45d140 sets it on ignored owner contact.
- 0x45d080: bounce restitution*=.92 on each terrain callback; initial1,
  friction.5, mask0x62. 0x45d140 collection disables/masks0 and invokes
  0x410980: count/score, health+1, life+1. No direct defeat-score award.
  0x45b8b0 flashes during final100 ticks in10-tick bands.

## Policies and limits

Separate portable seed1 streams for drop count/velocity and kind selection
preserve accepted checkpoint/turtle streams. Original global seed and consumer
ordering remain unknown. Existing WRF equal-time order and x87/camera limits
remain. Life/health glow overlays and sounds are outside current presentation,
like prior pickup effects. Portable numeric/identity validation is not claimed
as original behavior. Existing historical evidence IDs are retained; a generated
index will compare identical fresh selectors against saved exports.

Audit corrections:0x5de530 is identified as a CRT float-to-int helper by its
SSE2 truncating-conversion entry signature (read32 bytes only for identification;
no library reconstruction). Health-weight conversion is truncation, correcting
the initial nearest-even interpretation. Hero animation helper0x40e840 uses CL
as clip index; bounce and normal first jump0x41bf70 both select8. Loader
0x4111f0 has explicit destinations, so call-list order alone is not index order.
The two CRT trig calls0x5def00/0x5dedd0 are identified as cosine/sine by
call-site interpretation (inference); their library implementations are excluded.
Portable std::cos/std::sin and float storage do not claim CRT/x87 equivalence.

Dynamic-drop activity in the port uses current animation bounds and500-tick
grace, saturating its offscreen counter. This is explicit portable subset
policy; complete original dynamic activity geometry/registration is unknown.
