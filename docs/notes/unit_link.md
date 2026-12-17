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
- `config/linked_cxx_sections.txt` (unit, input section, address) lists sections of linked units that have a fixed
  retail address outside the unit's own ranges. Each gets an `(INFO)` output section at that address, ahead of
  `.main` so that it takes the input section before the unit's `.gnu.linkonce` globs do. INFO sections aren't
  loaded: the binary takes those bytes from wherever they already are, and the symbols get the right addresses.
  - `.sbss`/`.bss`: the binary holds no bss, only the code that addresses it (splat's `.main_bss` loses the
    object's `.bss` line);
  - `.gnu.linkonce.d/r` vtables that retail has in another unit's data, and the switch tables of inline copies;
  - an inline unit's copies of inlines that retail has in another unit (`.gnu.linkonce.t.<name>`);
  - `.lit4` of a unit with no lit4 entry, when retail's literals at the address its code uses are the same bytes.
  A line whose address lies in another *linked* unit's yaml range is skipped: that unit places its own copy. ld
  keeps the first loaded of two copies of a `.gnu.linkonce` section and loads the objects in the order the script
  first names them, so a first statement (`.lcxx.order`) names every linked object: the inline units first (their
  INCLUDE_ASM copies must win over the copies other units emit: render/tube emits inline/tube_396820's), then the
  others, each in `.main`'s order, except that a unit whose range holds a fixed section of another linked unit
  comes before it.
  `scripts/unit_link_place.py <unit>...` (`--write` merges into the table) finds the addresses: for bss and switch
  tables from retail's code references (each relocation of a Matching function into the section, paired with the
  retail instruction), for vtables from the symbol files, else the code references, else the one place retail holds
  their resolved contents, for inline copies from the function's address in the link or retail's calls to it.
- Out-of-line inline units (`src/inline/`): `#pragma implementation` emits every inline of the header, retail has
  only the copies the unit's INCLUDE_ASM lines name at its address. For those units the `.text` line is followed by
  one `*(.gnu.linkonce.t.<name>)` per INCLUDE_ASM line, in source order, each after `. = ALIGN(., 8)` (the copies are
  8-aligned, the output section's SUBALIGN(4) would drop that). `*` because two inline units of the same header
  both hold each other's copies, and ld keeps whichever it loaded first. The other copies are placed by the table or
  not linked (no glob).
- The link copy of a linked unit's object goes through `scripts/fix_linkonce_rel.py` (ninja rule `link_obj`): EE
  GCC's assembler keeps a local label (`$L12`) as the symbol of a relocation when the label is in a `.gnu.linkonce`
  section, yet stores the label's offset as the addend too, as it does for a section-symbol relocation. ld adds the
  symbol's value to that, so the switch table of an inline copy (`.word $L660` in `.gnu.linkonce.r.<function>`,
  and the `%hi`/`%lo` of its address) pointed twice as far into the function (calcLightPowf, cGameLoadState's
  widget switches). The script subtracts the label's value from those addends; obj/current stays as compiled.
- `pad_owned_data()` pads a linked unit's `.text`, `.sdata`, `.data` and `.rodata` to 8 when the next yaml entry
  starts on an 8-byte boundary, like retail's objects (the INCLUDE_ASM object holds the `.text` padding as a nop).
  `.lit4` is not padded: retail packs each unit's float literals right after the previous unit's. The padding
  goes after the object's `.gnu.linkonce` lines.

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
   For .sbss/.bss, vtables or inline copies that retail has elsewhere, and .lit4 with no entry,
   `python3 scripts/unit_link_place.py --write <unit>` adds the unit's lines to `config/linked_cxx_sections.txt`
   (keep only lines of linked units there).
4. Add the unit to `config/linked_cxx.txt`, `python3 configure.py -a && ninja`, compare the SHA-1
   (`scripts/verify_build.sh`). If it differs, take the unit out again and note why below.

For many units at once, link a trial script by hand (copy `SLUS_207.72.ld`, run `place_linked_cxx_sections` and
`pad_owned_data` with the candidate list, point the candidates at `obj/current/<stem>.o`, run `ld` + `objcopy`):
about 5 seconds a try, against minutes for a reconfigure. Remove the copied script's `.lcxx.order` block and
`.lcxx.N` lines first (placing again adds them for every unit; a second `.lcxx.order` would change the load order),
and give the candidates' objects the `scripts/fix_linkonce_rel.py` correction the build's link copies get. Drop the unit whose compiled object holds the first
differing byte, or that a link error names, and repeat.

## Switched units

`config/linked_cxx.txt` is the record: 337 units on 2026-12-17 (input/inputpad from the pilot, 300 units whose
sections fit their yaml ranges, then 36 after the lit4/sdata entry fixes and the vtable names), 338 after
intersect/bxtree (its wrong global fixed with data_reloc_check.py). Each batch was linked as a whole and gave the
retail SHA-1.

2026-12-17 (second pass), with the fixed-address sections, the inline-unit placement and the linkonce addend fix:
+221 units linked together with the retail SHA-1 (559):
- 196 `src/inline` units (of 291 fully Matching; 4 of them with their `.lit4` placed at retail's literals, they
  have no lit4 entry: commchannel_267D88, animnode_361060, monitor_2B9D88, dangerman_1441A0);
- bss / vtables in another unit's data: sound/midisys, sound/ps2soundman, intersect/worldrider, intersect/worldsphere,
  path/aipath, path/trackpath, visualfx/cheatfx;
- visualfx/visualeffectsman (`cLightGlow::m_Texture` moved to render/ps2glow.cpp, after `m_IntensityScale`, where
  retail has it);
- realcore/file/cmn/stream, render/font, visualfx/splashfx, render/bxps2deferman, intersect/worldline,
  snd/cmn/satospkr, snd/cmn/slib, snd/mix/smixlowp, worldpainter/worldpainterlayer, render/tube;
- `.lit4` with no lit4 entry, placed at retail's literals: sound/icepick/worldsound, ai/control/gatecontrol,
  ai/control/railslidecontrol, object/meshanimnode, scripter/scriptobjrider, camera/camerastatics, render/plants.

Of the units that are fully Matching in MATCHING.md, the rest are blocked for the reasons below. Unity members
weren't tried. The others were each linked alone (trial links), and the first misplaced section or the link error
says why.

## Blockers, by category

Units that are fully Matching but don't link identically yet. The reason is the useful part.

### Unity build members

`ai/*` and `be/*` units built through `src/ai/unity_ai.cpp` / `src/be/unity_be.cpp` (aigroup, cmpturn, dangerman,
focusbox, airpredictor, player, riderpath, belibrary, ridercollide, riderhandler, riderevent, ridercontrol,
aistate, rideranim, beintnewrace, beintstat, computer, beintplayer, ridermetrix). Their compiled code exists only
as one unity object, whose sections hold all members; the members' retail data ranges aren't contiguous. Needs
a unity-aware placement (one object for several yaml entries) first.

### Out-of-line inline units (`src/inline/`)

Placement solved (see Mechanism): 196 linked. The other ~100 fail for the reasons of the other categories, mostly:
- a vtable the unit emits references a virtual function that has no address in the link (no retail copy under that
  name, e.g. `OnInSeqLoop__10cInSeqCommP17cScriptPlayerMain`, `GetCustom__20cScriptPlayerChannel`,
  `Render__9cGridMesh...`, `__rtti_user`): the vtable is placed (INFO) but its relocations must still resolve. Needs
  the C++ name of the function retail's vtable slot points to (config/linked_cxx_symbols.txt) or the real name;
- an inline copy that a kept section calls but that retail has no copy of under any known name
  (`_$_13cGMCommonBase` from `_vt$13cGMCommonBase` in inline/game_244240 and loadscreens_245228,
  `__tfQ24RCMP12VIDEO_DRIVER`, `_$_15tChallengeEvent`, `__Q28cUIState10tAttrState`);
- header statics under `#pragma implementation` (`.sdata`): two inline units of one header both define them
  (`kMCReplayFileVersion` in inline/replay_2F7BE0 and replay_3A5F58: only replay_2F7BE0 is linked), or retail has
  them in an unnamed sdata entry ("defined in discarded section .sdata");
- `.rodata` that doesn't fit (inline/graphicsman_393FA8: its range holds data of other units).
### Data the INCLUDE_ASM build defines differently

- `#ifndef SKIP_ASM` data whose compiled replacement lands in a different order: be/be (`D_004A1230 "BERace"` is
  a string literal of `getState` in compiled code, so be's `.sdata` comes out reordered).
- Undotted `sdata`/`data` entries whose C++ doesn't define all of it: sound/asyncsys (`gpBankManager`'s second
  word is `0x20` in retail, zero in the compiled `.sdata`).
- Data a compiled unit defines that retail has in an unattributed range elsewhere ("multiple definition" with a
  splat data file): visualfx/cheatfx_init (`kSplashScreenCenter` in `asm/data/3A5848.sdata.s`), and the
  `kpLevel*`, `kLobbyTimeout*`, `gpSnd*Hook`, `_NetConn_*` globals.
- A unit with both a dotted and an undotted entry of one section (bx/ps2main: `.sdata` and `sdata`).

### Wrong data symbol in a Matching function (solved)

check_func counts a function whose only difference is a data symbol's name as Matching, but the link resolves the
name. `scripts/data_reloc_check.py` finds these over the whole build (2026-12-17: drawLeaves's `GrMan`, the
cBEBoltInterface switch in be/bestate, gpMidiSys in sound/midisys, the store order in visualfx/renderstateman,
cSSXScriptEngine::mpScriptEngine, switch cases in wscriptfunc/festatenetchallenge/fefullkeyboard, luno argument
types, the cController member-pointer deltas in sound/speechsys and sound/musicsys, the second textf copy). Left:
the "StlBlock" tag (fe/festatenetaccount and inline/festatenetbase use retail's copy at 0x0045CDE8, the code the
one at 0x004804A8 that `gStlBlockTag` names; bx/bxlist.h and bx/bxvector.h would need a per-unit literal) and the
out-of-line copy at 0x00394690 in inline/graphicsman_393FA8, which returns `GrMan` and so isn't
`cGraphicsMan::getGraphicsMan` (needs a name).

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

- Compiled `.lit4` with no lit4 entry: placed (INFO) where retail's code finds the literals when those bytes are
  the same (render/plants, gatecontrol, railslidecontrol and 4 more linked). Left: the `all_in_one_*_stubs` units
  (no reference from a comparable function) and units blocked by other sections (ai/control/spincontrol's jump
  tables).
- Compiled `.lit4` not found near its entry (literal order or dedup differs): camera/race/idlechasealgo,
  camera/script/scriptalgorithms, camera/trigger/triggeralgorithms, intersect/intersect_init.
- Compiled `.lit4` larger than its slot (would swallow the next entry): camera/race/allspinchasealgo,
  directionchasealgo, fromfrontchasealgo, visualfx/attachedemittertypes0, boardtrailfx, object/fencenode,
  rollermodifier.
- A unit whose literals sit after the previous unit's in a way the entries don't show yet: ai/motion/groundmotion
  (its .lit4 ends 4 bytes before all_in_one_ai's), fe/festatecredits.

### .rodata that doesn't fit the unit's range (the largest group, ~75 units)

The compiled `.rodata` (strings, jump tables, const tables, vtables) is bigger or smaller than the unit's dotted
`.rodata` entry. Typical causes:
- the range holds strings of functions that live in another unit, kept there as INCLUDE_RODATA lines of this
  source: fe/fe's range (0x200 bytes) is mostly `data/locale/...` paths, its compiled `.rodata` is 0x1C;
- strings or tables are in the neighbouring unit's range instead (be/bedbbolt has none in the yaml, compiled 0x38;
  camera/camera 0x5A against 0x168; fe/fereal 0x9F8 against 0x838);
- vtables or const tables of a class defined in a different unit than retail's.
Fix: move the INCLUDE_RODATA lines/definitions to the unit whose code uses them, then fix the yaml boundary.

### .sdata that doesn't fit

Same as .rodata for small data, ~10 units: bx/memman, fe/feasyncfile, fe/ferider, fe/festateeventselect,
fe/festatememcard, main/loadscreens, mem/memclass, mem/memlink, movie/movieplayer, object/railmannode. Also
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

### Small data (.sbss/.bss) defined by compiled code (solved)

Placed at their retail address (config/linked_cxx_sections.txt). The units first listed here are blocked by other
sections: animation/gameanimmap (.text, .sdata), camera/trigger/triggeralgorithms (an undefined
`limitPoint__11cCTBoundObjR8t4Vector`), path/pathsys (.rodata), scripter/ssxscriptengine (.text 0x64F0 against
0x62C0, .rodata), camera/trigger/cameratriggeractions (.lit4), luno/lunovar (.text). Bss that retail's sdata asm
files label (the region is in the loaded image): the compiled global and splat's label are two definitions
(object/uvscrollmodifier `gBucketMan`, ui/uivector `gUISoundNull`, bx/dynamicmem_tail `t2Vector::XAxis`): needs
the splat file carved there.

### Vtables in another unit's data

Solved where the unit emits a vtable retail has elsewhere (linkonce, or a `#pragma interface` header implemented in
another unit): INFO placement at the retail address. Still blocked:
- the reverse: retail has the vtable *in this unit's range* but the compiled unit doesn't emit it, because the class
  is declared in a `#pragma interface` header implemented elsewhere (camera/cameraalgorithms .rodata 0 against
  0x298, camera/race/lazychasealgo and lookbackchasealgo 0x78 each, wscript/wscriptmission 0xB0, scripter/scriptobj
  0x48, visualfx/opaquevirtual). cameraalgorithms.h has `#pragma interface` and two `#pragma implementation`
  units (triggeralgorithms, racealgorithms); retail's layout says each chase algorithm class had its own header,
  implemented in its own unit. Needs the header split;
- other sections of the unit: sound/scsndmgr (.text 0x348 with no range: its code is in a neighbour's range),
  scripter/scanimmgr (.rodata strings 0x55 with no range), sound/controller (same size, its code differs: order).

### Same placement, different bytes

camera/cameracontroller: every section fits and every reference resolves to the right data, but the string
literals of `createChaseAlgorithmBlend` come out in a different order: retail has "DEFAULT_3", "DEFAULT_2" and
"DEFAULT_4 Chase Camera Algorithm" right after "Spline Camera Algorithm", the compiled `.rodata` after "Relative
Chase Camera Algorithm" (where their case blocks are, in both). Moving those cases up in the source moves the code too.
