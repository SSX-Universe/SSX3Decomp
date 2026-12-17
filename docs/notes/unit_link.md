# Linking units from their compiled C++

The gradual route off splat. By default the full link takes every unit's INCLUDE_ASM object (`obj/target`: the
retail asm of each function plus the data the C++ defines). A unit listed in `config/linked_cxx.txt` links its
compiled object instead (`obj/current`, the `-DSKIP_ASM` build that objdiff compares). Each unit is switched only
when the full link still gives the retail SHA-1. When only the Sony SDK, libgcc/libc and EA's hand-written asm are
left as asm, splat can go (final cleanup, see AGENTS.md).

## Mechanism (configure.py)

- `linked_cxx_units()` reads `config/linked_cxx.txt` (one unit per line, `src/` path without the extension; NTSC
  only). `build_stuff` copies the unit's `obj/current` object to splat's object path (`obj/src/<unit>.cpp.o`)
  instead of the `obj/target` one. The plain (non `-a`) build compiles that path with `-DSKIP_ASM` too.
- `place_linked_cxx_sections()` edits splat's linker script right after the split, for the listed units:
  - the unit's undotted yaml entries (`lit4`, `sdata`, `data`, `rodata`) are files splat extracts from retail
    (`obj/asm/data/<unit>.<section>.s.o`). Compiled code makes those literals itself, so the object's own section
    takes the file's line and the file isn't linked at all. Splat also lists every object's `.data`/`.rodata`/`.bss`
    (`auto_link_sections`); for a section the unit has no dotted entry of, that line holds nothing and is removed
    so the undotted entry's place wins (a unit with both a dotted and an undotted entry of one section is refused);
  - `.gnu.linkonce.t.*` (out-of-line inline copies) goes right after the unit's `.text`, `.gnu.linkonce.r.*` and
    `.gnu.linkonce.d.*` (vtables) right after its `.rodata`. Splat's script doesn't name them, so its closing
    `/DISCARD/` would drop them;
  - `_gp = 0x004A30F0` (compiled code uses `%gp_rel`; the INCLUDE_ASM code has the offsets built in). This is not
    splat's `gp_value`, which stays unset;
  - `PROVIDE(sym = addr)` for every symbol the unit's INCLUDE_ASM build defined (`linked_cxx_asm_symbols`): the
    labels of its asm files (functions, jump tables, INCLUDE_RODATA data, splat's extracted data) with their
    addresses, the `D_`/`jtbl_` names in its source, `config/symbol_addrs.txt` and `config/linked_cxx_symbols.txt`
    (C++ names of retail `D_` labels, see below). Compiled code keeps string
    literals, jump tables and static functions local and drops `#ifndef SKIP_ASM` data, but asm still linked
    elsewhere uses those names. PROVIDE only defines a symbol no object defines, and the SHA-1 proves the address.
- `pad_owned_data()` pads a linked unit's `.text`, `.sdata`, `.data` and `.rodata` to 8 when the next yaml entry
  starts on an 8-byte boundary, like retail's objects (the INCLUDE_ASM object holds the `.text` padding as a nop).
  `.lit4` is not padded: retail packs each unit's float literals right after the previous unit's. The padding
  goes after the object's `.gnu.linkonce` lines. `.rodata` is padded to 16 when the next entry starts on a 16-byte
  boundary: retail's jump tables are 16-aligned in absolute address, so a unit ending with one is followed by up
  to 12 bytes of padding (beintnetwork ends at 0x0045A658, beintcharacter starts at 0x0045A660).

With an empty list nothing changes: the default build is the same as before.

## Switching a unit

1. Every function of the unit is `Matching` in MATCHING.md, and it isn't a member of a unity file
   (`src/ai/unity_ai.cpp`, `src/be/unity_be.cpp`).
2. Dual build (`python3 configure.py -a && ninja`), then `python3 scripts/unit_link_check.py <unit>`: it compares
   the compiled sections with the unit's yaml ranges and lists what doesn't fit. `python3 scripts/data_reloc_check.py
   <unit>` must report no mismatch: it compares the address every relocation of each function resolves to with
   retail's (check_func doesn't), and the contents of the strings, jump tables and constants the code points at.
3. `python3 scripts/unit_link_fix_lit4.py <unit>` (then `--write`): moves the unit's `lit4` entry onto its compiled
   literals, or gives it one when they sit inside an unnamed `lit4` entry. Many lit4 entries were cut at 8-byte
   boundaries and start or end one word off. Byte-neutral for the INCLUDE_ASM build.
   For `sdata`/`data`/`rodata` that retail has inside an unnamed entry, `scripts/unit_link_carve.py --section
   <section> <unit>` splits the unit's piece off (relocated words are skipped in the compare). For a vtable or
   global the compiled code names but retail only has as a `D_` label, `scripts/unit_link_names.py <unit>` reads
   the address from the retail asm of the same function; the line goes into `config/linked_cxx_symbols.txt`.
4. Add the unit to `config/linked_cxx.txt`, `python3 configure.py -a && ninja`, compare the SHA-1
   (`scripts/verify_build.sh`). If it differs, take the unit out again and note why below.

For many units at once, link a trial script by hand (copy `SLUS_207.72.ld`, run `place_linked_cxx_sections` and
`pad_owned_data` with the candidate list, point the candidates at `obj/current/<stem>.o`, run `ld` + `objcopy`):
about 5 seconds a try, against minutes for a reconfigure. Drop the unit whose compiled object holds the first
differing byte, or that a link error names, and repeat.

## Switched units

`config/linked_cxx.txt` is the record: 386 units on 2026-12-17 (input/inputpad from the pilot, 300 units whose
sections fit their yaml ranges, then 36 after the lit4/sdata entry fixes and the vtable names, then 48 after the
rodata fixes below), plus intersect/bxtree (its wrong global fixed with data_reloc_check.py). Each batch was linked as a whole and gave the retail SHA-1.

### The rodata fixes (48 units)

- **Strings moved to their owner, yaml boundary moved** (the INCLUDE_RODATA lines go to the source whose code uses
  them, sorted by address; the boundary moves to the first of them): fe/fe and fe/felocale (the `data/locale/...`
  paths), fe/festateriderbio and fe/festateruleselect, fe/festatempcircuit and fe/feasyncfile,
  realcore/system/cmn/abortmsg and dirtysock/lobbyapi (new `.rodata` entry), realcore/system/cmn/ssort (new entry);
  then the first strings of util/ssxstatsman, util/comm/commendian, visualfx/angerfx, scripter/videngine,
  scripter/datamanager (and scsndmgr, scanimmgr, which still have a vtable blocker) and wscript/wscriptprocess,
  which sat at the end of a neighbour's range and now have their own entry.
- **`D_` externs turned into string literals** (the INCLUDE_RODATA lines stay for the asm build; GCC emits a
  file-scope initializer's literal at its definition, before later top-level INCLUDE_RODATA asm, so the asm build
  stays identical): be/bedbbolt (`kpBoltDBFilename` and its new-tags), av/ps2/ps2audioplayer, av/ps2/ps2avplayer,
  lib/path/pathcontrol, lib/path/pathevent, realcore/std/cmn/strconv, realcore/system/cmn/ssort,
  replay/playbackman, snd/cmn/ssys (the output mode names).
- **16-byte rodata padding** (pad_owned_data above) for units ending with a jump table: be/beintnetwork,
  be/beintsavefile, bx/cubicspline, ui/uiscreen, util/huffwrite, ui/uistatestack, snd/mix/sfxrevc,
  shape/cmn/cluttype, render/bxps2ds.
- **Unnamed pieces cut after a unit's own bytes**: what follows is header-inline literals retail emits per including
  unit and compiled code doesn't (`bad_alloc` from `<new>`, "BxStream SHAREDMEM", "CircFIFOBuff", "LightInst", the
  `{1, 2, 3, 0}` table, `" "` in `.sdata`), or other units' strings, jump tables and vtables kept in the range:
  camera/cameraalgolist, replay/frameptr, sound/bankmanager, worldpainter/quadtree, visualfx/fxloader,
  ui/uianimation, render/dmautil, world/worldview, visualfx/boardwakefx (the other visualfx units' jump tables and
  20 vtables), sound/icepick/worldtrigger (13 sound vtables), render/visualeffectstest (one `.sdata` word). These
  pieces are a stopgap: the header-inline literals are REVISIT items for whoever decides how retail's copies come
  out of the compiled code.
- **`.sdata` cuts and undotted entries**: input/padcache, fe/festatecharselect, util/bxustr, world/world, ui/uitext,
  world/streamman, object/railmannode, replay/frame, visualfx/ps2lensfx, visualfx/transitions (their `#ifndef
  SKIP_ASM` strings such as `" "` and `"|"` stay for the asm build).

A jump table splat migrates into a function's asm (when its new range is the function's own unit) must not keep an
INCLUDE_RODATA line, and data after it must come after that INCLUDE_ASM (wscript/wscriptprocess).

Of the 953 units that were fully Matching in MATCHING.md, the rest are blocked for the reasons below. Inline units
(src/inline, about 280) and unity members weren't tried. The other ~320 were each linked alone (trial links), and
the first misplaced section or the link error says why.

## Blockers, by category

Units that are fully Matching but don't link identically yet. The reason is the useful part.

### Unity build members

`ai/*` and `be/*` units built through `src/ai/unity_ai.cpp` / `src/be/unity_be.cpp` (aigroup, cmpturn, dangerman,
focusbox, airpredictor, player, riderpath, belibrary, ridercollide, riderhandler, riderevent, ridercontrol,
aistate, rideranim, beintnewrace, beintstat, computer, beintplayer, ridermetrix). Their compiled code exists only
as one unity object, whose sections hold all members; the members' retail data ranges aren't contiguous. Needs
a unity-aware placement (one object for several yaml entries) first.

### Out-of-line inline units (`src/inline/`)

`#pragma implementation` makes such a unit emit every inline of its header and its vtables, far more than the run
of copies retail has at that address (e.g. inline/gamestate_243A70: 0x5FC bytes of code for a 0x10-byte range).
Linking them would need the script to place only the unit's own `.gnu.linkonce.t.<name>` sections, in order.

### Data the INCLUDE_ASM build defines differently

- `#ifndef SKIP_ASM` data whose compiled replacement lands in a different order: be/be (`D_004A1230 "BERace"` is
  a string literal of `getState` in compiled code, so be's `.sdata` comes out reordered).
- Undotted `sdata`/`data` entries whose C++ doesn't define all of it: sound/asyncsys (the word at 0x004A3618,
  between `gpBankManager` and `gLongJumpPredicted`, is `0x20` in retail; the compiled `.sdata` has no variable there).
- Data a compiled unit defines that retail has in an unattributed range elsewhere ("multiple definition" with a
  splat data file): visualfx/cheatfx_init (`kSplashScreenCenter` in `asm/data/3A5848.sdata.s`), and the
  `kpLevel*`, `kLobbyTimeout*`, `gpSnd*Hook`, `_NetConn_*` globals.
- A unit with both a dotted and an undotted entry of one section (bx/ps2main: `.sdata` and `sdata`).

### Wrong data symbol in a Matching function (solved)

check_func counts a function whose only difference is a data symbol's name as Matching, but the link resolves the
name. `scripts/data_reloc_check.py` finds these over the whole build (2026-12-17: drawLeaves's `GrMan`, the
cBEBoltInterface switch in be/bestate, gpMidiSys in sound/midisys, the store order in visualfx/renderstateman,
cSSXScriptEngine::mpScriptEngine, switch cases in wscriptfunc/festatenetchallenge/fefullkeyboard, luno argument
types, the cController member-pointer deltas in sound/speechsys and sound/musicsys, the second textf copy). Then (same day): the
"StlBlock" tag is a literal in the bx/bxvector.h and bx/bxlist.h template inlines (retail has one copy per object
that instantiates them, right after online/event.h's "NetEvent" and "ChatEvent"; gStlBlockTag is gone),
`cGraphicsMan::getGraphicsMan` returns `GrMan` (retail 0x394690 sits where July 17 has
.gnu.linkonce.t.getGraphicsMan__12cGraphicsMan, between RenderFullScreenEffects and SetSpecID) and the code that loads `TheGraphicsMan` names it directly, and cMidiSys owns MIDI_Open, MIDI_Play
and EchoCallback. The 49 vtables that were `unresolved` (compiled name, retail D_ label) are in
config/linked_cxx_symbols.txt. Of the functions the check skipped although MATCHING.md had them as Matching, 35
were false matches: objdiff doesn't pair a compiled weak `.gnu.linkonce.t` copy with retail's symbol, reports 0%
and marks no row, and scripts/match_rules.py counted that as a match. It now compares the rows.

### Symbols only the INCLUDE_ASM build had a name for (solved)

Compiled code references a vtable or global by its C++ name, but retail's copy is an unnamed `D_` label (in
INCLUDE_RODATA or splat data), so nothing defines it: `_vt$19cGenericStreamPause` (main/streampause),
`_vt$15cScriptObjEvent`, `_vt$12cSndPlayOpts$9cSoundSys`, `_4luno$gLunoNil` (luno/lunovm, luno/lunotable: the
definition in lunovar.cpp is `const`, so internal), and libgcc's `__pure_virtual` (0x00411530, inside
`__muldi3`'s asm) for every vtable with a pure virtual. `config/linked_cxx_symbols.txt` names them for the link
(108 lines from `scripts/unit_link_names.py`); they can move to symbol_addrs.txt once the asm and the
INCLUDE_RODATA lines use those names. unit_link_names.py also prints `D_` names whose retail operand looks like
another `D_` address (fe/festaterewards, fe/debugfe); data_reloc_check.py shows those operands are the same address,
so those lines are misreads, not wrong labels.

### Jump tables in another unit's rodata

Asm elsewhere references a jump-table case label (`.L0012CCC0`) of the unit: the table sits in another unit's
`.rodata`, and compiled code would put its own copy in the unit's. ai/control/wipeoutcontrol and spincontrol,
ai/ai: their tables (`jtbl_00457FA0`...) are inside ai/player's `.rodata` range, the tail of the unity object, which
suggests retail's AI unity build covered ai/control/* and ai/ai too. Also be/beintbagt, lib/spch/spchrule,
camera/trigger/cameratriggerman, network/dsockchannel (their tables are in a neighbour's range).

### Float literals that don't fit

- Compiled `.lit4` with no lit4 entry and no single place for one (the literals occur more than once nearby):
  the `all_in_one_*_stubs` units and others with the same 0x114-byte block (cfm_sav colours), render/plants,
  ai/control/gatecontrol, ai/control/railslidecontrol, ai/control/spincontrol.
- Compiled `.lit4` not found near its entry (literal order or dedup differs): camera/race/idlechasealgo,
  camera/script/scriptalgorithms, camera/trigger/triggeralgorithms, intersect/intersect_init.
- Compiled `.lit4` larger than its slot (would swallow the next entry): camera/race/allspinchasealgo,
  directionchasealgo, fromfrontchasealgo, visualfx/attachedemittertypes0, boardtrailfx, object/fencenode,
  rollermodifier.
- A unit whose literals sit after the previous unit's in a way the entries don't show yet: ai/motion/groundmotion
  (its .lit4 ends 4 bytes before all_in_one_ai's), fe/festatecredits.

### .rodata that doesn't fit the unit's range (~50 units left)

The 48 units above are fixed. What is left, by cause:
- **Jump tables not 16-aligned in retail after strings**: compiled code aligns a jump table to 16 inside the
  object, retail's sits at 8 mod 16 (the original linker placed objects differently): be/beintscore, be/beintbolt,
  be/beintbagt, be/beintecon, be/bestate, scripter/bxscriptengine (table at 0x00481F68), and others with strings
  before a table. GNU ld can't reproduce that without moving the object.
- **Jump table order**: util/menu's `input` table is first in retail's range (0x00486630), last in the compiled
  `.rodata`.
- **Header-inline literals inside the range** (not at its end, so no cut helps): mem/memprintf, object/debouncenode,
  intersect/worldsphtree, main/crowdman2d (`LightInst`), be/bedbprofile (`CircFIFOBuff` after a 3-word table).
- **Dead assert strings retail kept** (`n < this->size()` from gamelink.h, gamelink_real.cpp paths): util/bxmemcard,
  util/gamelink_real.
- **Vtables under `#pragma interface`**: the camera headers keep cLazyChaseAlgorithm's and the others' vtables out
  of camera/cameraalgorithms, camera/race/lazychasealgo, lookbackchasealgo; wscript/wscriptmission and
  scripter/scriptobj have their vtables as INCLUDE_RODATA.
- **Linkonce vtables placed elsewhere** (compiled `.gnu.linkonce.d` follows the unit's `.rodata`, retail's copy is
  in another unit's range): scripter/scsndmgr, scripter/scanimmgr, sound/midisys, sound/ps2soundman,
  intersect/worldsphere, intersect/worldrider, path/aipath, path/trackpath, sound/controller, visualfx/cheatfx,
  visualfx/opaquevirtual.
- **Strings shared by several units** (one copy in retail, each compiled unit makes its own): object/instancenode
  (`DeadNode`), object/movenode (modifier names), object/animnode (`AnimMats`), ui/uitextscroll (`UITEXTTEMP`),
  visualfx/aivisualeffectsman, mem/memclass and mem/memlink (`%s HIGH`), sound/bankmonitor (`pathxSND` used by
  soundsys, and its rodata order isn't its text order).
- **A neighbour's range holds them**: camera/trigger/cameratriggerlist and other camera units (strings and vtables in
  racealgorithms' range), decoder/ps2/rcmp_ps2_sony_codec (type-name strings `Q24RCMP5CODEC...`),
  realcore/system/ps2/threads (strings in range, compiled only the table), the dirtysock units (their strings are in
  the middle of an unnamed rodata entry).
- fe/felocale's `.text` differs; dirtysock/lobbyapi's `.sdata` (0x1FE bytes) has no entry yet.

### .sdata that doesn't fit

Same as .rodata for small data, ~10 units: bx/memman, fe/ferider, fe/festateeventselect, fe/festatememcard,
main/loadscreens, mem/memclass, mem/memlink, movie/movieplayer, sound/banksys, sound/crowdsys, visualfx/lensfx. Also
static members defined in a different unit than retail's (`_10cLightGlow$m_Texture` is defined in
visualfx/visualeffectsman.cpp, retail has it among render's `.sdata`), and C++ definitions under `#ifdef SKIP_ASM`
whose retail bytes sit in an unnamed entry far from the unit's other data ("multiple definition" or "defined in
discarded section .sdata": render/ps2scratchpad, world/wscriptcache, bx/bxstring, wscript/wscriptman,
online/setupman, sharedfileio/llsharedfileio, the `kpLevel*` globals).

### .text size differs

The unit's compiled code is bigger or smaller than its retail range: functions or static helpers that retail has
in a neighbouring unit (split points), or inline copies emitted into the unit: intersect/intersect (0x7880
against 0x40E0) with intersect_init / intersect_tail / overlaplist, luno/lunovar (0xF4C against 0xCA0),
fe/festatenetaccount, fe/debugfe, ai/motion/wipeoutmotion, movie/ps2/ps2videodriver, object/skybox.

### Small data (.sbss/.bss) defined by compiled code

Splat's script has no `.sbss` lines and lists `.bss` only per object in the NOLOAD bss section, so a compiled
unit's own uninitialised globals or statics are dropped ("defined in discarded section .sbss") or land at the
wrong address: animation/gameanimmap, camera/trigger/triggeralgorithms, path/pathsys, scripter/ssxscriptengine,
camera/trigger/cameratriggeractions, luno/lunovar (0x38C of .bss). Needs NOLOAD output sections at the retail
addresses (the binary doesn't contain bss, only the code that addresses it).

### Same placement, different bytes

camera/cameracontroller: every section fits and every reference resolves to the right data, but the string
literals of `createChaseAlgorithmBlend` come out in a different order: retail has "DEFAULT_3", "DEFAULT_2" and
"DEFAULT_4 Chase Camera Algorithm" right after "Spline Camera Algorithm", the compiled `.rodata` after "Relative
Chase Camera Algorithm" (where their case blocks are, in both). Moving those cases up in the source moves the code too.
