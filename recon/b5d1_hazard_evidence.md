# B5d1 water/fall/damage contract — 2026-11-04

Static evidence from REA/Ghidra12.1.4, ephemeral-source-immutable. No original
execution. Authority: b5d1_evidence_08.json72 records plus
b5d1_constants_evidence_01.json1 record. Both sessions closed without annotations,
snapshots or retained database edits. Old/new IDs are in b5d1_evidence_index.md;
28 earlier query selectors were reread. Decompiled hidden-register arguments
require assembly; a changed decompiler expression is not a changed instruction.

## Environment and reachability

0x40ab30 copies64 bytes from file offset9 into map+0x178. Local map1-1 header
is0x0b: bits1 and2 enable surface-water behavior, bit4 is clear.0x41ce50 tests
water-enable bit2 and either clear bit1 or strict `(bby+y+height)>0`.
0x41ce90 uses `(height*.5+bby+y)>0` instead.0x414420 updates the former water
contact flags and normal floor grace (counter>6 sets air, counter0 clears).
0x412cbc..0x412cd4 runs normal movement, then enters swimming only when
midpoint water holds AND jump stage+0x574 is0.0x41c010 sets swimming, clears
boost and fills air; it does not select a clip until the next swimming update.

0x412310 resets to swimming/looping swim_idle when flags2 AND (clear bit1 OR
stored spawnY>0). This intentionally differs from midpoint entry. Map1-1 has no
bit4 hazard; falling alone does not supply a separate lethal threshold.
0x412d20..0x412d81 implements bit4 damage-.25 when current-animation bottom>-1
and controller+0x14 is false, with zero impulse and hero source.0x5ffe34+0x14
binds0x47e660, whose two special-mode fields are zeroed by0x47d9a0 in the
supported normal session. No arbitrary map-bottom kill plane is implemented.

## Swimming and air

See b5d1_water_review.md for assembly-derived ordering and clip table. The
following gates in that intermediate review are now resolved: constant reads,
zero impulse arguments, controller clamp binding, initialization+214, loop flags
and map-header copy. The math-helper identity remains an explicit inference.

0x4111f0/bytes0x5fcc44 bind indices11/12/13 to swim/swim_idle/swim_idle_in and
index21 to damage.0x413900 selects reverse nonloop13 from idle toward moving,
forward nonloop13 from moving toward idle, holds its direction through endpoint,
then looping11/12. Endpoint means cycles differs from previous_cycles after the
tick-start advance.0x40e840/0x401400 confirm CL index, AL reverse and stack loop.

0x413900 calls capped acceleration0x41fa00 before .97f drag. Horizontal delta
is direction*.1f, cap2. In surface maps: y<90 adds.6f; y90..120 with vy<=-.1f
multiplies vy by.4f; otherwise jump gives-.1f or vertical input*.1f with cap1.5.
Unbounded water always uses vertical*.1f/cap1.5. Add.001f in all cases.
Before drag, the swim-definition test `swim.bby+y-1.5*swim.height<0` permits a
held-jump exit: reset visual/time scales, subtract3, start50 normal boost ticks,
select jump_up, clear swimming/air and return. Local threshold is y<127.
Without jump, only already-selected idle12 at this surface test fills air.
Other cases call0x41c080: subtract10, clamp, then if air<.01 attempt damage-1
with zero impulse and add maximum_air*.33f even if immunity rejects damage.
0x410840 clamps air to[0,max]; vtable0x5ffe34+0x10 binds it.0x47d9a0 sets
health4/max5 and air0/max40000; reset/entry fills water air.

0x413d6b..0x414051 starts boost100 on either crouch edge, or a jump press only
without a surface, provided prior unsigned timer<=50. Drain20 extra, decrement,
then `(100-timer)<50` supplies49 thrust updates and duration factor.3. Horizontal
input adds direction*.3f after drag; otherwise vertical*.3f, or-.3f with no
vertical input unless current clip is swim. Attack scaling is presentation-only:
0x411960 writes hero+214=0 and0x4015e0 scales interaction bounds only for nonzero
that flag. Bounds still change when the selected INI clip changes.

Constant bytes verify promoted-float doubles (.97f,.4f,.001f,.3f,.33f,.6f,.1f),
exact caps/bands/drains and12.566370964050293 at0x60d600. The CRT candidate
0x5dedd0 is identified only as an opaque library math helper; no library internals
were reconstructed. Using std::sin for its visual pulse is **inference**.
The pulse, renderer trigonometry and x87 precision are not conformance claims.
Duration scaling0x410140 uses nearest/even rounding, then integer frame-step
recalculation without resetting animation phase. The unused INI swim_boost
section is not substituted for the recovered time scaling.

## Damage and integration boundary

0x41d250 assembly rejects negative delta when immunity>0; rejects all requests
for death/win state; conditionally rejects source206/state1 when controller+14
holds. Accepted requests first add impulse. Negative delta calls0x410dd0,
which invokes virtual+0x0c; table0x5ffe34 binds health clamp0x4108d0. Then set
immunity100, flash5, pending-damage flag and health<=0 death state. Nonnegative
requests add impulse without healing. The original global cheat byte is outside
the normal session (assumed false); no cheats or win-state path are implemented.
0x4126b0 decrements immunity at tick start; flash cycles5..-5.0x414727..0x414737
hides the hero when immune and flash>=0.0x4134b7..0x4134e7 selects nonloop damage
from the pending flag and holds until its animation endpoint, after normal drag,
acceleration/gravity but before jump progression.0x412ed1 clears pending damage
before object callbacks; damage arriving at contacts is consumed next tick.

Portable code keeps health/air in LevelSessionState (shared HeroVitals base) and
motion/timers in HeroSimulation. HeroLevel supplies current-clip bounds/endpoint
and decoded swim/normal definition bounds. Contacts still precede static WRF and
integration. Negative-damage count and environment/timer/death-request state are
appended to session traces; legacy hero columns remain intact.

B5d1 deliberately exposes a death request and holds hero physics/animation on
following updates. This is **portable inspection policy**, not reconstructed
death progression. The request tick may still finish movement/WRF integration.
B5d2 owns death animation, lives, restart, pickup/checkpoint persistence and
respawn. R remains a fresh-session reset. Existing B4 normal arithmetic/idle,
startup-grace/camera/attached-object limits remain; ordinary B4 physics was not
reconstructed again or silently changed by this unit. Full water clipping,
reflections, particles and audio remain deferred; sine pulse and presentation
have no original graphical acceptance. No original-runtime equivalence claimed.
