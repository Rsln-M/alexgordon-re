# B6b bounded menu and pause evidence — 2026-11-06

Fresh static REA/Ghidra 12.1.4, immutable-source ephemeral import of owned
AlexGordon.exe SHA-256
425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b.
Full inline tool records: `b6b_menu_evidence_01.json` and `_02.json`.
Selected external DTM records and image existence/hashes:
`b6b_menu_evidence_assets.json`. No executable execution, annotations,
database changes, snapshot, dependency installation, source changes or asset
copies/writes. Session closed without snapshot. Static evidence supports
bounded conformance; no original runtime observation or visual equivalence.

## Answered: pause and menu entry

- CDialogGameMenu constructor `0x4a1000` installs class vtables and sets global
  byte `0x62f219=1`. Listener callback `0x4a12c0` clears that byte and invokes
  its dialog's virtual close callback.
- cGame update `0x47b020` calls base menu update `0x49f4a0`, then immediately
  returns if that global is nonzero, before simulation, timers and HUD updates.
  Paused modal visuals may update through the base; gameplay does not.
- cGame key-down `0x47bc50` tests key `0x1b` (Escape) after configurable gameplay
  keys and calls `0x4789e0`. That helper constructs resource module `dlgGame`
  via `0x4a1000`, then invokes its virtual show callback at slot `+0x130`.
  The configurable-key checks have precedence over Escape.
- cGame listener `0x47c260` has a seven-character menu-button comparison and
  invokes `0x4789e0` on its normal branch. Its raw comparison literal was not
  independently decoded in this bounded pass; DTM names its control btnMenu.
- dlgGame listener `0x4a1100`, with fresh assembly and literal bytes, compares
  `btnMenu` (`0x5ff9c0`), `btnRestart` (`0x6030ec`) and `btnOptions`
  (`0x6030f8`). btnMenu calls `0x47f240` then transition dispatcher `0x47ff00`
  with state2; btnRestart returns unchanged; btnOptions constructs dlgOptions.
  Other names are forwarded to base listener `0x49f190`. The actual shipped
  dlgGame resource has btnContinue, btnOptions and btnMenu (no btnRestart).
  Do not infer a functional restart menu item from the unused comparison.

## Answered: bounded launch and terminal routes

- CMainMenu constructor `0x4a5350` initializes class state. Listener `0x4a56d0`
  compares btnStart at literal `0x603f6c`, invoking `0x4a5bc0`; btnExit at
  `0x603f78` constructs dlgExit. Other original options/profiles/scores/shop
  remain outside the portable B6b scope.
- Start helper `0x4a5bc0`: when profile flag+68a is set and profile world+28 /
  level+30 are both zero, formats `DATA\MAPS\map%d-%d.map` with indices+1,
  chooses tu_jump and transition3, clearing that profile flag. Otherwise
  dispatches13. Unconditional map1-1 restart is therefore portable policy.
- CGameOver listener `0x4a4810`: exact literals btnYes at `0x602624` and btnNo
  at `0x60262c`; assembly dispatches `(ECX=10,state14)` for Yes and
  `(ECX=10,state13)` for No. Dispatcher `0x47ff00` stores originating state,
  requested state and zero elapsed, installs transition widget and marks it
  active. Destination meanings for13/14 were not traced in this bounded pass.
  Portable new-session/main-menu actions must be labeled policy.
- CWinMenu constructor `0x4ab4d0` resolves firework and sprAddPlane resources.
  Listener `0x4ab7b0` handles an eleven-character control, constructing dlgScore
  and setting its+1a4=1 before show. It does not establish immediate next-map
  progression. Portable one-level replay/menu completion choices remain policy.
- Retry lifecycle and entrance completion remain governed by existing B5d2 /
  B5f1 evidence and portable LevelSession, not reconstructed anew here.

## External assets and text, freshly read

All six selected image paths exist. ResourceStore should resolve logical keys;
no original images are copied into the repository. These are authored DTM
properties, not conclusions about animation or original rendering.

| Module/control | Logical geometry | Image/text |
|---|---|---|
| mnGame/sprMenu |686,0,114,57|menu_botton, data/shop/menu_botton.jpg|
| mnGame/btnMenu |706,9,98,35|menu = МЕНЮ; x+width=804 authored|
| dlgGame/sprBack |207,155,431,249|dialog_small|
| dlgGame/btnContinue |264,313,316,46|big_button; resume = ВЕРНУТЬСЯ|
| dlgGame/btnOptions |264,256,316,46|big_button; options|
| dlgGame/btnMenu |264,199,316,46|big_button; txtSaveAndExit = СОХРАНИТЬ И ВЫЙТИ|
| dlgExit/sprBack |207,155,434,252|dialog_small|
| dlgExit/btnYes, btnNo |260,312,163,50;427,312,163,50|button_small; ДА / НЕТ|

big_button and button_small image definitions each declare three columns and
one row. Crop one frame rather than stretching the complete sheet; state/frame
selection and button draw metrics are not investigated in this bounded pass.
Original menu font is FONT_GENERAL. Portable FONT_TUTORIAL/layout/art choices
must remain explicit policy. Supported canvas is800x600 from the DTM root.

Additional exact string keys: start_game=ИГРАТЬ, exit=ВЫХОД,
quit_game?=Вы действительно хотите выйти из игры?,
GameOver=ИГРА ЗАКОНЧЕНА! Желаете продолжить играть?,
lost_life=ВЫ ПОТЕРЯЛИ ЖИЗНЬ!, level_up=УРОВЕНЬ ПРОЙДЕН!,
game_over=ИГРА ЗАКОНЧЕНА!,
anyKey=нажмите на левую кнопку мыши для продолжения.
Do not display the original save-and-exit promise before portable saves exist.

## Remaining gaps / portable policies

Keyboard menu navigation, focus-loss pause, transformed hit testing, held-key
suppression, input consumption, accumulator clearing on resume, reduced menu
layout, launch/replay selection and unsupported options visibility are portable
design choices. Original resume base-listener name mapping, nested dialog
stack behavior, timing/fades, button masks/hover states, profiles/saving,
state13/14 destinations and completion score/progression are not fully traced.
The negative symbol-name search returned no matching procedure symbols; class
binding instead follows saved class-table vtable addresses and fresh vtable
bytes, xrefs and constructors. No claim that all original menu behavior is
reconstructed.
