# B6a tutorial baseline follow-up — 2026-11-05

Read-only review of saved `b6a_hud_evidence_02.json`, no new Ghidra session.

`0x4d43a0` (`ev_d27da446ddda1a30bdf0339d2fe5b25701dd328a323c3ebf42a9e6798dcf349b`)
initializes baseline offset to font virtual+4 minus virtual+8. Font table
`0x605b04` identifies those inherited getters as GetAscent/GetAscentPadding,
consistent with sexy133 Font.cpp. Therefore first baseline adds **ascent-padding**,
not ascent alone. Available menu.txt has18 and1 respectively.

`0x488750` assembly (`ev_7af41db5259663ab79b38755abf2c7f31cd78837a347dbc5919fdd54f5f240ac`)
uses signed division toward zero `(configuredHeight-measuredHeight)/2` before
adding text top. It does not clamp negative offsets to zero. This is separate
from glyph clipping.

**Framework-source-backed inference, not complete fresh binary verification:**
sexy133 Graphics::WriteWordWrapped returns `aYOffset+GetDescent()-lineStep`,
where nonempty text advances aYOffset once per written line and starts at
ascent-padding. Thus measured height is
`fontHeight-padding+(lines-1)*20`, rather than `lines*20`.
The saved decompiler for0x4d43a0 erases this final return arithmetic; exact fresh
binary verification would require new assembly evidence. Existing bundle confirms
initial offset,20px step and final GetDescent call, but not every return operation.
Corpus menu font's maximum glyph rectangle height24 and padding1 imply
`23+(lines-1)*20` under this baseline formula. For an ordinary one-line message,
text top452 and120-high rectangle give first baseline517 (452+48+17).

Root's initial `lines*20`, clamp and +ascent formula yields baseline520 in that
case, a3px difference. Specialized empty/trailing-newline and long-word wrapping
can differ and should remain provisional unless separately covered.

## Fresh tail verification supersedes inference above

At root request, a focused new immutable Ghidra session collected five records
in `b6a_hud_baseline_evidence_01.json`, then closed without annotations/snapshot.
`0x4d43a0` assembly `ev_7826f6e44b5a8414437b2ddbd77b0f7a160c8c770fc3e08d5d2734d6b77cf6f2`
confirms initial ascent-padding at0x4d4434..444a; each wrapped/final line advances
yOffset by lineSpacing. At0x4d46f9..4703 it calls font virtual+0c(GetDescent),
subtracts lineSpacing from final yOffset, adds descent, and returns that result.
`0x4d4740` assembly `ev_8c8a696ee018afe1a5f38528611079b6b1025fb3cdc3e0a1e21eefced2db62c9`
returns this result unchanged. Fresh getters0x4d2340/2350/2360 confirm ascent,
ascent-padding and descent=height-ascent fields consistently with sexy133.
Thus ordinary N-line measured height **fontHeight-padding+(N-1)*20** is now
fresh binary-supported. Available menu metrics produce23+(N-1)*20. Empty or
trailing-newline paths still follow their distinct line-count rules; wrapping
policy equivalence beyond tested strings remains provisional.
