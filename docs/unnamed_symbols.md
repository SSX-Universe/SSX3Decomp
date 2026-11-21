# Unnamed symbols to look at later

These are functions and variables that still have placeholder names (`func_`, `D_`, `jtbl_`, or a raw `$gp`
offset) and that turned up in functions already examined. Each entry has a number, the address, where it
was seen, and what is known so far. When you name one, rename it in `config/symbol_addrs.txt` (for
functions, `scripts/rename_symbol.py`), then delete its row here. Add new rows at the end of each table,
continuing the numbering.

A `$gp` offset is relative to `gp = 0x004A30F0`. Negative offsets near `-0x4000` are float constants in
`.lit4`; positive offsets are small globals in `.sdata`/`.sbss`.

## Functions

| # | Symbol | Address | Seen in | Note |
|---|---|---|---|---|
| 1 | `func_002CB880` | 0x002CB880 | util/menu | Probably `cMenu::drawBox(const tRect&, bool)`: calls the virtual `drawBox(rect, colour)` with #22 or #23 depending on the flag. Needs those colours named first. |
| 2 | `func_002CBE20` | 0x002CBE20 | util/menu | Probably `cMenu::sortItems`: stores its argument in #28, runs `qsort` over `Items` with #4, then `checkFocus()`. |
| 3 | `func_002CBE68` | 0x002CBE68 | util/menu | Unknown `cMenu` method, between `sortItems` and `getFocus`. |
| 4 | `func_002D4008` | 0x002D4008 | `func_002CBE20` (util/menu) | `qsort` comparator for `cMenu::sortItems`; it probably calls the function stored in #28. Sits at the end of util/menu, so it may be a file-static function. |
| 5 | `func_002CC0C0` | 0x002CC0C0 | util/menu | Probably `cMenuSys::input()`: reads pad input, uses the switch table #12 and the global #29. |
| 6 | `func_00266BA8` | 0x00266BA8 | `func_002CC0C0` (util/menu) | Called from `cMenuSys::input`. Not looked at yet. |
| 7 | `func_002CC350` | 0x002CC350 | util/menu | Probably `cMenuSys::render()`: scales two font values by #32 (0.85), then calls the top menu's virtual `render()`. Needs the `cFont` layout. |
| 8 | `func_0030B458` | 0x0030B458 | wscript/wscriptman | Probably `cWScriptMan::findMission(unsigned int)`: tries `findMission` on three `cProcessList`s at +0x2B8, +0x2B4 and +0x2BC. These offsets differ from the PSP layout (`IdleList`/`ActiveList`/`AddList` at +0x33C..+0x344), so the PS2 `cWScriptMan` layout has to be worked out first. |

## Data

| # | Symbol | Address | Seen in | Note |
|---|---|---|---|---|
| 9 | `D_00445D38` | 0x00445D38 | `cCrowdRender2D_init__Fv` | crowdrender2d table: starts with 0, 0x10, then the strings "an00", "an01", "an02", ... (crowd animation names?). |
| 10 | `D_00445D3C` | 0x00445D3C | `cCrowdRender2D_init`, `cCrowdRender2D_purge` | Inside #9 (the 0x10 word, perhaps a count). |
| 11 | `D_00445D40` | 0x00445D40 | `cCrowdRender2D_init__Fv` | Inside #9: the animation name strings. |
| 12 | `jtbl_00486630` | 0x00486630 | `func_002CC0C0` (util/menu) | Switch jump table in `cMenuSys::input` (#5). |
| 13 | `D_004866B8` | 0x004866B8 | `cEnumMenuItem::render` | String "-- Invalid --", shown when the value matches no tag. Will become a string literal. |
| 14 | `D_004866E0` | 0x004866E0 | `preRender__12cIntMenuItem` | String "-9999999": the widest value, used to size the item. |
| 15 | `D_004866F0` | 0x004866F0 | `preRender__14cFloatMenuItem` | String "-9999999.999": the widest value for float items. |
| 16 | `D_00486C50` | 0x00486C50 | `cSpaceMenuItem::cSpaceMenuItem` | vtable: `_vt$14cSpaceMenuItem`. |
| 17 | `D_00486CA0` | 0x00486CA0 | `cNullMenuItem::cNullMenuItem` | vtable: `_vt$13cNullMenuItem`. |
| 18 | `D_00486D90` | 0x00486D90 | `cPopMenuItem::cPopMenuItem` | vtable: `_vt$12cPopMenuItem`. |
| 19 | `D_00486DE0` | 0x00486DE0 | `cSubMenuItem::cSubMenuItem` | vtable: `_vt$12cSubMenuItem`. |
| 20 | `D_00486E30` | 0x00486E30 | `cEnumMenuItem` constructors | vtable: `_vt$13cEnumMenuItem`. |
| 21 | `D_00486E80` | 0x00486E80 | `cBoolMenuItem::cBoolMenuItem` | vtable: `_vt$13cBoolMenuItem`. |
| 22 | `D_004D5380` | 0x004D5380 | `func_002CB880` (util/menu) | `tARGB` in `.bss`: a menu box colour (focused or unfocused), set up by a static constructor at startup. |
| 23 | `D_004D5390` | 0x004D5390 | `func_002CB880` (util/menu) | The other `tARGB` box colour, next to #22. |
| 24 | `D_004875C0` | 0x004875C0 | `cCrowdRender2D_init__Fv` | String "data/textures/crwd.ssh": the crowd texture file. |
| 25 | `D_004875D8` | 0x004875D8 | `cCrowdRender2D_constructCrowdAnim2D__FPv` | String "cCrowdAnim2D": memory allocation tag. |
| 26 | `D_00445DD0` | 0x00445DD0 | `cCrowdAnim2D_cCrowdAnim2D__FPvT0` | Starts with 0xFFFFFFFF words: an initial table or "unset" markers. |
| 27 | `D_0048DAF8` | 0x0048DAF8 | `md5_finish` | MD5 padding block (0x80 then zeros): `pad`, static in `md5_finish`. Already matched as a local static; it only needs the data split. |

## `$gp`-relative globals and constants

| # | Offset | Address | Seen in | Note |
|---|---|---|---|---|
| 28 | `+0x23CC($gp)` | 0x004A54BC | `func_002CBE20` (util/menu) | Static used during `cMenu::sortItems`: holds the sort argument (a compare function?) for the comparator #4, cleared afterwards. |
| 29 | `+0x300($gp)` | 0x004A33F0 | `func_002CC0C0` (util/menu) | Global read by `cMenuSys::input`. |
| 30 | `+0x2A74($gp)` | 0x004A5B64 | `cCrowdAnim2D_cCrowdAnim2D__FPvT0` | crowdrender2d global. |
| 31 | `+0x2A90($gp)` | 0x004A5B80 | `cCrowdRender2D_init`, `cCrowdRender2D_purge` | crowdrender2d global. |
| 32 | `-0x3FF4($gp)` | 0x0049F0FC | `func_002CC350` (util/menu) | Float constant 0.85 (font scale in `cMenuSys::render`). |
| 33 | `-0x3FF0($gp)` | 0x0049F100 | `input__12cIntMenuItem` | Float constant -0.1: stick dead zone. |
| 34 | `-0x3FEC($gp)` | 0x0049F104 | `input__12cIntMenuItem` | Float constant 0.1: stick dead zone. |
| 35 | `-0x3FE8($gp)` | 0x0049F108 | `input__12cIntMenuItem` | Float constant 0.1: acceleration step. |

## Names to double-check

| # | Symbol | Address | Note |
|---|---|---|---|
| 36 | `zeroValue__12cIntMenuItem`, `input__12cIntMenuItem` | 0x002CD578, 0x002CD5A0 | Named `cIntMenuItem` from PSP vtable matching, but they use `cCharMenuItem`'s layout (byte `Value`, `AccelCount` at 0x20). They are probably `cCharMenuItem` methods; check the neighbouring functions and the vtables. |
