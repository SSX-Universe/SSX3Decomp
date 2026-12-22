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
    so the undotted entry's place wins. A unit with both a dotted and an undotted entry of one section is accepted
    when the two entries follow each other (the C++ defines the first part, the INCLUDE_ASM build takes the rest from
    retail): the compiled section takes the first one's place and the other line goes (round 8); otherwise refused;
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
  goes after the object's `.gnu.linkonce` lines. `.rodata` is padded to 16 when the next entry starts on a 16-byte
  boundary: retail's jump tables are 16-aligned in absolute address, so a unit ending with one is followed by up
  to 12 bytes of padding (beintnetwork ends at 0x0045A658, beintcharacter starts at 0x0045A660).
- **Absolute alignment** (round 5): retail's 16-byte alignment in `.rodata` (`.align 4`, jump tables) is absolute,
  while each object's `.rodata` starts on 8: be/beintscore's starts at 0x0045A858 with "BEScoreInt" and its table
  is 0x18 bytes in, at 0x0045A870; the compiled object has it 0x10 in. For a linked unit whose `.rodata` entry starts
  off a 16-byte boundary (`ABS_ALIGN_BASES`), the link copy is assembled again from the compiler's output (ninja
  rule `link_obj_abs`: `-S`, `scripts/abs_align.py`, the gcc driver on the `.s`, strip, rename_static_init,
  fix_linkonce_rel), with every `.align 4` of `.rdata` turned into `.align 3` plus the 8 bytes of padding the
  final address needs. `-S` then `-c` on the `.s` gives the same object as `-c` (checked), and obj/current is not
  touched.
- **Static initialiser stubs in another unit** (round 5): for a linked unit with a `-` in config/static_inits.txt
  (retail has its `$I`/`$D` stub in a `_stubs`/`_tail` unit; `STI_ELSEWHERE`), the same rule passes
  `abs_align.py --sti I,D`, which puts `_GLOBAL_$I$...`/`_GLOBAL_$D$...` in sections of their own, `.text.sti_I` /
  `.text.sti_D`; config/linked_cxx_sections.txt places them (INFO) at the retail stub, which the stub unit's asm
  still provides. A unit whose stub retail has in its own range names it in static_inits.txt instead; four units
  had a hand-written C++ stub besides GCC's (an extra 0x20 bytes of `.text`), now GCC's carries the name.
- **Splat data labels made local** (round 5): configure writes `obj/splat_data_labels.txt`, the labels of every
  `asm/data` file the link still assembles (all but the undotted entries of linked units), and each link copy goes
  through `objcopy --localize-symbols` with it. A compiled global that retail has inside such a file (dirtysock's
  `_NetConn_*`, `_CryptXOR_*`, `_Rpc_bStarted` in unnamed `.sdata` entries) is then defined once, by splat's label,
  and the compiled section, placed at the same address, keeps its own references. Undefined symbols stay global.
- **`.sdata` with no entry** (round 5): `unit_link_place.py` places a unit's `.sdata` at the address retail's code
  uses when the unit has no sdata entry, all references agree on one base and retail has the same bytes there (the
  `" "` header literal of the fe inline units, be/bestaterace's "BERace", dirtysock/lobbyapi's 0x1FE bytes).

- **Small data and read-only items placed one by one** (round 6): a unit's compiled `.sdata` whose items retail has
  in several places (header strings retail kept once, in another unit's range; globals in unnamed sdata entries), or
  `.rodata` items (jump tables, strings) that retail has outside the unit's own `.rodata` range (the ai/control
  units' tables are in ai/player's range, the dirtysock C units' strings in unnamed entries). `unit_link_place.py
  --sdata-items --rodata-items` gives one line per item, `<unit> .sdata.0x<offset> <address>` (`.rodata.0x<offset>`),
  where the offset is the item's in the compiled section: items start at the section's symbols and at the 4-aligned
  offsets the code refers to (a reference to an odd offset is a string's tail), each item where retail's code finds
  it. For a unit with an sdata (or rodata) entry of its own only the items outside it get lines; for one without,
  an unreferenced item follows the one before it. The rule `link_obj_abs` then runs `scripts/split_sdata.py` on the
  compiler output (before abs_align.py): `.rodata` items move to `.rodata.0x<offset>` sections in the same file
  (`.previous` state kept); `.sdata` items move to a second file, because EE GCC's assembler only makes `lw $2,sym`
  $gp-relative for a symbol in a section named `.sdata` (or an undefined one declared `.extern sym,size`): the code
  file declares the moved labels `.extern`, local labels that cross get a global name (`sdata$<stem>$LC4`), and the
  two objects are joined with `ld -r`. Those names stay global, and the joined object's splat labels are weakened
  instead of made local: localized after `ld -r`, a $gp-relative relocation would be off by the gp0 `ld -r` writes.
  Every line becomes an INFO section; small data and moved `.rodata` items may overlap another linked unit's range
  (retail kept one copy of a string two units define: mem/memclass and mem/memlink's "%s HIGH").
  split_sdata.py counts the unlabeled 8 bytes the assembler adds to `.rodata` for an `li.d` whose low word isn't
  zero (fe/fepopup's 1.05), so the item offsets agree with the object's.
- **Jump-table case labels** (round 6): `linked_cxx_asm_symbols()` PROVIDEs the `jlabel .L<address>` labels of
  linked units' asm too: a jump table retail has in another unit's range (still asm) names them.
- **Partial functions kept as asm** (2026-12-18): a linked unit may hold functions that don't match yet. Their
  compiled code must not reach the executable, so the link copy keeps retail's asm for them, at the same place;
  the source is unchanged and obj/current (what objdiff compares, so MATCHING.md's percentages) still has the C++.
  `config/linked_asm_funcs.txt` (unit, symbol) lists every Partial function; `scripts/matching_report.py` rewrites
  it with MATCHING.md (the commit hook), so a function switches to its C++ at the next configure after it matches.
  A stale line only keeps a matching function as asm, which still links; a function that stops matching without
  its line fails the SHA-1. configure.py (`ASM_KEEP`) sends every linked unit with a listed function through
  `link_obj_abs`, where `scripts/asm_keep.py` works on the compiler output (after abs_align.py):
  - `cut`: the function's code (`.ent` to `.end`) is cut, and the .text after it goes to a section of its own,
    `.text.lcxx<N>`. Its data stays where GCC put it (string literals before the function, which retail's asm
    uses as well), except: its jump tables get retail's words (`jtbl_XXXXXXXX` from the function's asm, an
    INCLUDE_RODATA file or splat's data, in address order; counts and lengths must agree) under the retail name,
    the case labels written `lcxx.L<address>` (EE GCC's assembler keeps `.L` names local, so a reference to the
    piece's `.L` label wouldn't resolve); the `li.s` float literals EE GCC's assembler puts in .lit4 (-G8, both
    halves nonzero) give way to retail's: the .lit4 words the function's asm loads from $gp, read from the retail
    executable; with -G0 an `li.d` whose low word isn't zero leaves its double in .rdata (`--g0`). A cut static
    initialiser (`__static_initialization_and_destruction_0`, named by config/static_inits.txt) is called by its
    retail name, which rename_static_init.py accepts;
  - the function's asm goes to a piece, `<obj>.s.keep<N>.s`: the INCLUDE_ASM expansion without the `.section
    .rodata` block splat migrates a jump table into, in a section `.text.keep` (binutils gives `.text` 16-byte
    alignment, which would pad the part before it);
  - `merge`: the pieces are assembled with binutils, like every INCLUDE_ASM object (EE GCC's assembler pads short
    loops), their empty sections removed, and `ld -r` with a small script interleaves `.text`: part 0, piece 1,
    part 1, ... (the sdata split's second object joins in the same step). Splat's labels are weakened, not
    localized, as after the sdata join.
  `scripts/unit_link_place.py` skips the kept functions (their compiled references say nothing).

- **Plain `.text` of inline units** (round 8): an out-of-line inline unit can also have ordinary functions (the
  `func_` stand-ins for copies with no known name, a member it defines out of class). They are the unit's `.text`,
  which the script used to place ahead of the copies, while retail has them at their INCLUDE_ASM position
  (inline/punchfx_2F7BA0's func_002F7BC8 follows the two replay-frame copies). The link copy of an inline unit
  (ninja rule `link_obj_inline`, `scripts/fix_linkonce_rel.py --inline-text`) renames `.text` to
  `.gnu.linkonce.t.<its first function>`, which the unit's per-INCLUDE_ASM `*(.gnu.linkonce.t.<name>)` lines place.
  The functions of that `.text` must be consecutive INCLUDE_ASM lines (13 units linked this way, none of the linked
  ones changed).
- **Placement additions** (round 8, `unit_link_place.py`): a small common symbol (an uninitialised definition with
  no section, `cChaseCameraController::persistentPlayerChoiceType`) gets a `.scommon` line at its symbol-file
  address (ld's input section name for the object's small commons; one per object only); `.sbss`/`.bss` that no
  comparable function refers to are placed from the link addresses of their global symbols when those agree; when
  one base doesn't hold a unit's whole `.sdata` (no sdata entry), `--sdata-items` places it item by item
  (main/gamestate: an unreferenced `" "` leads its "hud"); with an own range, an item that retail holds a copy of at
  the place it would have in that range stays there even when the code refers to another copy. pyelftools leaves
  the MIPS special section indices (0xFF03 small common) as numbers; `data_reloc_check.Obj` names them (the
  IndexError on camera/race/racealgorithms).
- **Symbol assignments** (2026-12-22, defining the zero-initialised variables): a line `<unit> =<symbol> <address>`
  assigns the symbol outright in the linker script (`"name" = 0xADDR;`, next to the PROVIDE lines, which it
  replaces for that name). `unit_link_place.py` writes one per symbol when an object has more than one common of a
  kind (C globals in retail's common area: dirtysock/rpc-e's `_Rpc_b*`, lib/ioprpc's `_IopRpc_bUp`/`_IopRpc_pRecv`;
  C++ POD class statics: bx/memblockman's pools). A reference to a common goes through its symbol, and bss holds no
  bytes, so the assignment is all the link needs. It doesn't work for a `.sbss`/`.bss` variable, global or not: the
  assembler turns the references to it into section-relative ones, so its section needs its retail base, and its
  variables must be laid out as in retail (a variable retail has apart, among the commons, goes in another unit:
  render/bxps2ds's mTexStats is defined in render/bxps2tex).
- **Zero-initialised variables and the INCLUDE_ASM build**: a definition outside `#ifdef SKIP_ASM` lands in the
  INCLUDE_ASM object too, which the PAL builds (and the NTSC build, for units not linked from C++) link. A global
  whose retail name is in config/undefined_syms_auto.txt (all the retail `.bss` ones) is assigned there, so it may
  stay outside; a file static (the asm's references become section-relative) and a gp-addressed global that only
  has a PROVIDE (most `.sbss` names and small commons) go under `#ifdef SKIP_ASM`.

With an empty list nothing changes: the default build is the same as before.

## Switching a unit

1. Every function of the unit is `Matching` in MATCHING.md, or Partial and listed in config/linked_asm_funcs.txt
   (kept as asm, see Mechanism), and it isn't a member of a unity file (`src/ai/unity_ai.cpp`, `src/be/unity_be.cpp`).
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

5. **After every unit-link round, check the PAL builds**: `scripts/pal_check.sh` (NTSC clean link, `pal_port.py
   eu100/eu200 --write`, both PAL clean links, the three SHA-1s), then commit `config/eu100` and `config/eu200` if
   they changed. The PAL builds link every unit from its INCLUDE_ASM build, and pal_port takes the names that build
   needs from the NTSC link: a newly linked unit's object no longer defines its jump tables and literals, so
   `pal_port.py` reads them from the unit's NTSC asm instead (`linked_asm_labels`). Round 7 broke PAL v2.00 that way
   before this existed (`jtbl_004700C0` lost, `D_00470098` grew over it and splat moved it into a function's file).

For many units at once, link a trial script by hand (copy `SLUS_207.72.ld`, run `place_linked_cxx_sections` and
`pad_owned_data` with the candidate list, point the candidates at `obj/current/<stem>.o`, run `ld` + `objcopy`):
about 5 seconds a try, against minutes for a reconfigure. Remove the copied script's `.lcxx.order` block and
`.lcxx.N` lines first (placing again adds them for every unit; a second `.lcxx.order` would change the load order),
and give the candidates' objects the `scripts/fix_linkonce_rel.py` correction the build's link copies get. Drop the unit whose compiled object holds the first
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

2026-12-18 (round 4), 607 -> 622:
- the chase camera classes whose vtable retail keeps in their own unit moved out of the `#pragma interface` header
  camera/cameraalgorithms.h into one header per unit, with no `#pragma interface` (camera/race/lazychasealgo.h,
  lookbackchasealgo.h, idlechasealgo.h, directionchasealgo.h, allspinchasealgo.h; DEFAULT_2 and DEFAULT_4 joined
  DEFAULT_3 in fromfrontchasealgo.h). Their first non-inline virtual is defined in that unit, so GCC emits the
  vtable there, in reverse declaration order like retail (DEFAULT_4, 3, 2; POST_RACE_1, SUPERPIPE, SPOKE). Linked:
  camera/race/lazychasealgo, lookbackchasealgo, idlechasealgo (its lit4 entry now starts at 0x39d594, where its
  code's first literal is), fromfrontchasealgo (lit4 entries of fromfront, direction and allspin moved onto their
  literals: fromfront's getRestDrop loads 0x0049CF04, which the yaml had in triggeralgorithms' entry);
- animation/rideranimbase: `initMaps`'s variant list is a local initializer (472 tAIAnimIDs, GCC emits it as the
  first .rodata literal, where retail's D_00489D60 is), `kRiderSequencerNames` holds its string literals and is
  defined at the end of the file (retail has those strings after the others, the two short ones in a new `.sdata`
  entry at 0x3a4e00); `cRiderAnimBase::AIAnimEventMap` is defined in animation/animdatabase.cpp, after
  `TheAnimDataBase`: retail has it at 0x004A3DFC, in 4-aligned small data before rideranimbase's 8-aligned strings,
  which one object can't give;
- bx/memman and bx/memblockman: "dev9" (0x004A3EB0) is bx/ioploader's string (its startPowerOffThread uses it), so
  memman's `.sdata` starts at 0x3a4eb8, and `cMemBlockMan::m_initialized` (0x004A3EC8) has its own `sdata` entry
  instead of being the start of bx/ps2main's. memblockman's TMemContainer template copies are dropped in favour of
  inline/memblockman_3200E8's (linked, loaded first).

- lit4 entries one word too long, whose last word is the next unit's first literal (`scripts/unit_link_fix_lit4.py`
  reports "-> start/end" 4 bytes off; the retail code that loads the word says whose it is): the next unit in code
  order gets its own lit4 entry there. object/keyframeanim (its last word is object/meshanimnode's, which had an
  INFO line instead), scripter/scriptobjcammgr (scripter/bxscriptengine's literal), visualfx/punchfx
  (visualfx/attachedemitterfx's five), render/ps2lightman (render/plants', which had an INFO line), and the other
  way round ai/motion/groundmotion (its entry's first word is railslidemotion's) and fe/festatecredits (its first
  word is festatecharsetup's). All six linked. Same for two inline units: inline/focusbox_144368 (its entry's first
  word is inline/dangerman_1441A0's, which now has an entry instead of its INFO line) and inline/nash_328360 (first
  word intersect/aifwddiff's). The lit4 entries of visualfx/attachedemittertypes0, boardtrailfx, object/fencenode
  and rollermodifier now cover all their literals (the unnamed entries after them were theirs); those units are
  blocked by other sections.

2026-12-18 (round 5), 622 -> 659 (mechanisms in "Mechanism" above):
- absolute jump-table alignment: be/beintbolt, be/beintscore, be/bestate, scripter/bxscriptengine;
- static initialiser stubs: util/all_in_one_util2, visualfx/attachedemittertypes0 and 10, animation/cfmsavcurves
  (GCC's `$I` stub named instead of a hand-written one); util/all_in_one_util, bx/dynamicmem_tail,
  network/all_in_one_network, object/uvscrollmodifier, world/worldinterface (stubs placed at the `_stubs`/`_tail`
  unit's address);
- splat labels made local: crypt/cryptxor, dirtysock/lobbyapi, dirtysock/netconn, dirtysock/rpc-e;
- `.sdata` with no entry placed: 13 fe inline units (ovstates_21C640, ovstatepause_2215F0, ...: their `" "`),
  be/bestaterace, fe/festateselectmultiplayermode;
- movie/movieplayer (its `D_004A2E98 ""` is defined in the compiled build too, no longer `#ifndef SKIP_ASM`);
- fe/ovstatehiscorelist, main/gamemode, lib/spch/spchrand, render/ps2scratchpad, sound/icepick/worldtriggermanager
  (placement lines only).

Byte-neutral yaml fixes made on the way, for units still blocked: online/voipman (`.rodata` cut after "cVoipMan",
the vtables after it are network's; `sdata` starts at 0x3a43f4, where VoipMan is, so usbkeyboard's is 4 bytes),
camera/race/directionchasealgo and allspinchasealgo (`.rodata` cut after their vtables: what follows is the
header-inline literal block `bad_alloc` / `{1, 2, 3, 0}` / "BxStream SHAREDMEM" and other units' strings, a REVISIT
stopgap like the cuts above).

2026-12-18 (round 6), 659 -> 718:
- util/consoleconfig merged: cOpaqueVirtual was cConsoleConfig (`_vt$14cConsoleConfig`, `_$_14cConsoleConfig`,
  func_002D3FD8 = `_$_17cPS2ConsoleConfig`), visualfx/opaquevirtual is now inline/consoleconfig_2D4030 (an inline
  unit of consoleconfig.h, `virtual ~cConsoleConfig() {}`); the gallery's 0x1DFAA0 is
  `cFEStateRewardGalleryBase::getIconID(int)` (both vtables' slot 26, among the base's inline copies), not the
  CheatChars override. config/eu100 still names visualfx/opaquevirtual: PAL configs regenerate with pal_port.py;
- per-item `.sdata`/`.rodata` placement (Mechanism above): ai/control/spincontrol, wipeoutcontrol, be/beintbagt,
  bx/bxstring, dirtysock/buddyapi, dirtydnas, dirtyelf, fe/festatedebug, fe/ferider, ovstateprofile, ovstatereplay,
  lib/spch/spchrule, mem/memclass, mem/memlink, network/dsockchannel, object/fencenode, sharedfileio/*,
  sharedlogin/*, sound/banksys, crowdsys, ssxSpeech, util/bxmemcard, gamelink_real, five visualfx units,
  world/worldcache, wscriptcache, camera/trigger/cameratriggerlist and cameratriggervolumes, checksum/checksumcrc32,
  fe/festatelegal, object/animnode, instancenode, movenode, railmodifier, render/particle, scripter/scanimmgr,
  scsndmgr, snd/cmn/sst, ui/uitextscroll and 11 inline units; the ordering "differs" cases (fe/ferider, mem/memclass,
  memlink, sound/crowdsys) were small data retail split over places, not a definition order;
- object/flagnode: `cGridMesh`'s slots 1-7 are pure (retail's vtable 0x004938E0 has `__pure_virtual` there), which
  linked inline/flagnode_2F82E0 and flagnode_361750; `cCTBoundObj::limitPoint` is pure too (vtable 0x0045C3A0), but
  camera/trigger/triggeralgorithms still needs `_vt$11cCTBoundObj`'s name and stops at a `.text` shift.

2026-12-18 (round 7, the header-literal source pass), 718 -> 746:
- **Why the blocks exist.** EE GCC 2.95 (our compiler) writes the string literals of an inline body into
  `.rodata`/`.sdata` at the point where it parses the body, used or not, `#pragma interface` or not (checked with a
  two-function test: the literals of an unused in-class virtual and an unused free inline land between the
  surrounding functions' literals). Retail's compiler didn't: its header literals sit *after* the unit's own data
  (gamecomm: "%s:%d:%d", a table, "RpcAlloc", then "NetEvent"/"ChatEvent"/"StlBlock", then "cGameComm"), and only in
  units that compile the body. July 17 shows the same (bx/math3d.h's assert strings after mem/memstd.cpp's own). So
  retail emitted an inline's literals only when it emitted the function (inlined or out of line), as a
  function-at-a-time compiler does, and a unit's include set alone doesn't give retail's blocks. What source can do:
  keep literal-bearing bodies out of the headers every unit parses, so they are parsed only by the unit that emits
  the copies (src/inline/README.md, "Bodies with string literals").
- online/event.h and online/setupman.h: the event `clone()` bodies ("NetEvent", "ChatEvent") moved into
  online/eventinline.h and the new online/setupmaninline.h, included only by inline/event_267E18, event_268790,
  setupman_268658 and setupman_269008. 43 objects lost the strings (every fe/net screen through
  fe/festatenetbase.h, lobbyman, setupman). `BuddyMan::onReceiveMessage` now matches (its string label numbers, see
  docs/problematic_functions.md). Linked: 13 inline units (bxlist_1DB718, bxvector_1DB778, debugfe_1DBAB8,
  fe_1DCAC0, festatenetaccount_1E0880, festatenetbase_1DE7B0, festatenetconfig_1DF580/1E0950, festatenetcreate_1DF780/
  1E0CA0, festatenetmainmenu_1DF5C8/1E0E98, festateruleselect_1DF3E0, setupman_269008), fe/festaterelogin,
  fe/ovstateonlinechat, online/setupman;
- main/loadscreens.h: the bodies with literals ("118loadoutlodge", "110ctrl_load", the progressive-scan prompts...)
  into main/loadscreensinline.h (inline/loadscreens_245228 only): inline/loadscreens_243AB8 linked;
- fe/festateoptions.h: `cFEPopupOptionReset::onCreateScreen`/`onWidgetEvent` ("111resetopts") into
  fe/festateoptionsinline.h (inline/festateoptions_1DE9F8 only): fe/festatenetmainmenu and
  inline/festateoptions_1DDEE8 linked;
- fe/ovstates.h's cOVState constructor (`strcpy(mszChatBuff, " ")`) puts a `" "` at the start of the `.sdata` of the
  ~48 units that include the header and never use it; retail's fe unity units have two copies for all of fe. Moving
  the constructor into a header of its own doesn't work: ovstates.h's own subclasses (cOVTemplate_Simple,
  cOVTemplate_Dialog...) have in-class constructors that must see its body to inline it (8 functions dropped,
  `cOVStateManager::pushOverlay` to 86%). Instead `unit_link_place.py --sdata-items` gives an unreferenced string
  literal with no symbol an INFO line where retail's small data holds the same bytes (nothing addresses it; REVISIT
  with the rest of this problem). Linked: main/game, fe/ovstatepause, festatememcard, festateprofile,
  ovstatepreevent, festateeventselect, ovstatemission, ovstateautosave.

What the scan of the remaining candidates shows (scratch tools: compiled `.rodata` strings that retail's range lacks,
aggregated over units):
- the fe units' own strings shared between fe files (`kT_CMNYes`, `kT_CMNContinue`, "TransitionOut", "Menu0000",
  "cKeyboardPopup", the `cFEState*` allocation tags...): retail compiled fe as unity units (one copy per unity
  object), so each compiled fe unit has copies retail keeps once. Per-item placement handles strings retail's code
  finds elsewhere, but the order of what stays in the range still differs for most (fe/fepopup, festatemainmenu,
  festateruleselect, fereal, festateoptions, festatecharsetup, ovstatelodge, ovstatenewrecord, ovstaterewardslist,
  festatetitle): a unity-aware placement, not a header fix;
- retail blocks our units lack ("bad_alloc", `{1, 2, 3, 0}`, "BxStream SHAREDMEM", "CircFIFOBuff", "LightInst" in
  ~50 ranges, always after the unit's own data): needs the bodies emitted after the unit's code, which the compiler
  can't do from a header parsed first. Left; `bad_alloc` is the `<new>` header's `bad_alloc::what()` (GCC 2.95's
  libstdc++), which the tree doesn't have;
- "StlBlock" (the bx/bxvector.h and bx/bxlist.h template allocators) in fe/festatenetaccount, festatenetmessenger,
  online/setupman's neighbours: instantiated templates, left;
- inline/event_267E18, event_268790: `_$_15tChallengeEvent` (no retail copy); inline/game_244240 and
  loadscreens_245228: `_$_13cGMCommonBase`; inline/festateoptions_1DE9F8: its `.sdata` (retail's bytes at the
  referenced address differ); inline/ovstatetrophy_2223C0: cFont copies with no address.

2026-12-18 (partials kept as asm), +15 units whose only non-matching functions are partials, linked with their
partials as retail asm: ai/motion/railslidemotion, animation/animmodel, bx/blockman, dirtysock/lobbysort,
intersect/riderspheretree, lib/spch/spchevnt, object/flexbridgenode, object/parentmodifier, realcore/file/ps2/cdvd,
render/irradiance, render/ps2bezierman, render/ps2screentint, tagfile/tagfile, util/huffread,
visualfx/dynamicsprayfx. Byte-neutral fixes on the way: visualfx/avalanche's lit4 entry starts at 0x3a03dc (its
code's literals; the old start, 0x3a0430, was its last three words) and visualfx/boardsparkfx has its own at
0x3a043c instead of an INFO line; visualfx/dynamicsprayfx's lit4 entry covers its 0x198 bytes (three unnamed
entries after it were its); render/ps2bezierman's starts at 0x3a1a24 (0x3a1a20 is nobody's in the asm); main/memcard's
ends at 0x39efd4 (the next word is another unit's); main/memcard's getProductCode uses a string literal for D_0047C3A8.

The other partial-holding units, each trial-linked alone with the mechanism (first misplaced section or link
error; none of these is the cut itself, the same differences are in obj/current):
- header literals / strings compiled code emits that retail's range doesn't hold, or the reverse: online/lobbyman
  (online/event.h's "NetEvent" leads its `.rodata`), fe/messagecenter (`.sdata` "ps2x"/"ps2sq"), fe/ovstatemap
  (`" "` leads `.sdata`), sound/ssxMusic (`.rodata` order), lib/path/pathaction (retail's range has format strings
  the compiled `.rodata` lacks), av/cmn/avsubtitle (`.rodata` 0x49 against 0x190), snd/ps2/snddrv (`.rodata` 0x7
  against 0x78), render/bxps2tex (`.sdata` 0x10 against 0x140);
- `.lit4` that doesn't fit: render/ps2graphicsman (0xc0 against 0xa0), main/gamerender (FrustumCallback's
  operator() makes two copies of 1.2124 where retail has one), main/gamestate (its first function's 277.78 isn't in
  retail's range), render/vifpacket (buildSinTable's pi/256 likewise), fe/ovstatehud (0x230 against an 0x14 entry),
  sound/ssxSFX (`.lit4` and `.rodata` differ), render/ps2glow (no lit4 entry, `.sdata` differs);
- small data: main/memcard (retail's range ends with 0x10 zero bytes the compiled `.sdata` lacks), render/bxshadow
  (the FLT_MAX bounds REVISIT exception);
- `.data` with no range of its own: lib/spch/spchpick (0x4b0), lib/path/pathinit, lib/path/pathnode;
- `.text`: visualfx/avalanche (0x5220 against 0x4df8: inline copies retail has elsewhere), camera/race/racealgorithms
  (also: unit_link_place.py stops with an IndexError on it, so its `.sbss` isn't placed);
- wscript/wscriptfunc has both a `.data` and an undotted `data` entry (configure refuses it); ai/rider and
  fe/all_in_one_fe2 are unity units (not tried).
render/ps2graphicsman's matching code names `D_0` (VU1 micro address 0): config/linked_cxx_symbols.txt has it.

2026-12-18 (round 8), 761 -> 791 (mechanisms in "Mechanism" above: plain `.text` of inline units, placement
additions, adjacent dotted/undotted entries). Every unlinked unit (217, unity members aside) was trial-linked alone,
then the inline units, link errors and "same placement" cases again with the new tooling, then the units whose first
difference was a data section:
- plain `.text` of inline units at its INCLUDE_ASM position (13), then 9 more found by the second sweep: inline/railslidemotion_141040, debugfe_1DC900,
  festaterewards_1DF9D8, ovstateautosave_222218, musicsys_2BAC30, speechsys_2BACF0, punchfx_2F7BA0,
  trickboostfx_2F7EC8, splashfx_2F7F90, snowfall_2F8168, wscripttask_30D420, rollermodifier_361C78, plants_3964C8,
  then handplantmotion_141320, uiengine_1411A8, rider_140738, wipeoutcontrol_142228,
  festateoptions_1DE9F8, radarriderinfo_21CB70, menu_2D39F8, uilistbox_3A65A0, uiscreen_3A5F60;
- lit4 entries fixed with `unit_link_fix_lit4.py` for every candidate (byte-neutral; fe/ovstatehud's entry now covers
  the unnamed 0x21C bytes after it, render/vifpacket's and main/gamestate's start one word earlier), main/gamerender's
  sdata (0x3a3a10) and lib/spch/spchpick's data (0x3516c0) carved: main/gamerender, camera/trigger/cameratriggeractions,
  scripter/all_in_one_scripter, lib/spch/spchdata, dirtysock/cryptssc2, render/ps2glow;
- main/gamestate (`.sdata` per item: the unreferenced `" "` before "hud");
- decoder/ps2/rcmp_ps2_sony_codec_chunk_types: `kSonyCodecChunkTags` has its C++ definition (`#ifdef SKIP_ASM`, the
  INCLUDE_RODATA line stays for the asm build); the compiled unit had no `.rodata` at all.

PAL: main/gamestate is the first linked unit whose kept (Partial) function has a jump table, and asm_keep.py's
`lcxx.L<address>` case labels are global symbols of the NTSC ELF; pal_port.py copied them into
config/eu100/symbol_addrs.txt as functions, and the PAL asm build's table then referenced undefined names. pal_port.py
skips `lcxx.` names now (they are code labels, like the `.L` ones).

What the sweeps left, by first difference (besides the `.rodata` header-literal / fe unity cases of rounds 6-7):
- fe/fememcard: linked identically (NTSC) with `cFEPopupConfirm::mUsePreFE` defined at the end of the file (retail's
  `.sdata` has it after the unit's "off"/"on"; the setUsePreFE copy and its caller addressed it 0x10 off), but the PAL
  asm build then put the variable in `.text`: after an INCLUDE_ASM block GCC still believes it is in `.sdata` (the
  last section it switched to itself) and emits no section directive. Reverted; it needs the definition at the end
  in the C++ build only, or an INCLUDE_ASM that restores the section (`.pushsection`/`.popsection`);
- wscript/wscriptfunc (configure accepts its two `.data` entries now): retail's `.data` holds every function's
  `types[]` table (and GetScriptSectionMode's sModes first, then the unreferenced D_00445E60). In the source the first
  30 tables are also file-scope `D_` arrays in both builds and the functions' own `static const` copies go to
  `.rodata`. Fix: non-const function statics, the `D_` arrays out of the C++ build and the whole range one undotted
  entry for the asm build. Not done (104 tables, matching risk);
- lib/path/pathinit, pathnode, pathserv: the unnamed `.data` entry at 0x34fd48 holds pathlibauthor, then frame
  (`.eh_frame`-style CIE/FDE) data for PATHI_serviceaction and others, then pathserv's globals: the path library was
  built with exception frames (or as one unity object), which `-fno-exceptions` code doesn't give;
- lib/spch/spchpick: its `.data` places now, but the static functions after SPCH_SetPreLoadTicks come out in another
  order than retail's (iSPCH_DecodeWeight, iSPCH_OneChosen, iSPCH_ChooseSingleSentence, ...);
- main/memcard: retail's range ends with two unreferenced `""` (D_004A2CC0/C8) and has no "%d" (its code uses
  another copy); no source construct found that gives them;
- sound/asyncsys: the unreferenced word 0x20 at 0x004A3618 needs a variable with no known name;
  wscript/wscriptman: likewise three unreferenced `const char*` ("LSHIFT + CROSS", "CROSS", "TRIANGLE") in its sdata;
- bx/ps2main: retail's "cd:" is at 0x004A3ED8, 4 bytes after gDiscTrayClearRequest, the compiled one 8-aligned after
  it: the three ints are probably another unit's (a split inside ps2main.cpp);
- render/vifpacket: a render unity in effect (its `.bss` holds cSimpleTube, cPlants, cfm_sav... in retail's order
  elsewhere: references give four bases); its `.sbss` now places from its symbols;
- fe/hudradar, inline/ovstatehud_21CBA0: function-local `.sbss` statics in another order than retail's (bases 4
  apart); per-item `.sbss` placement (rewriting `.lcomm`) would take them;
- camera/race/racealgorithms: places now (`.scommon`), stops at `_vt$13cCameraTarget`, which retail doesn't have
  (no place holds its contents; its slots name functions that don't exist);
- inline/uiicon_3A4DF0: its out-of-class `cUIIcon::tAttrIcon::tAttrIcon` (func_003A4EB0) defines the global name
  retail has at 0x0021CCC8, so the constructors call the wrong copy; inline/ps2lightman_394C68 (`.text` 108 bytes);
- visualfx/cheatfx_init: `.bss` references give bases 0x20000 apart (a %hi/%lo pairing artefact in
  unit_link_place.py, not followed);
- the fe `.sdata` units (festatebigradio, festatecharequip, fepopup, fefullkeyboard, festatenetconfig,
  festatenetcreate, festatenethelppopup, messagecenter) and scriptdbobject, util/menu, lensfx, airstreamer,
  ps2visualeffectsman, render/bxps2tex: the own range's size still differs (fe unity copies).

Of the units that are fully Matching in MATCHING.md, the rest are blocked for the reasons below. Unity members
weren't tried. The others were each linked alone (trial links), and the first misplaced section or the link error
says why.

## Blockers, by category

Units that are fully Matching but don't link identically yet. The reason is the useful part.

### Round 5 sweep (2026-12-18): what the remaining 276 stop at

Every fully Matching unit that wasn't linked was trial-linked alone again with the round 5 mechanisms (absolute
alignment, localized splat labels, `.sdata` with no entry, the stub sections) and the placement lines
`unit_link_place.py` finds. First failing section or link error, with examples:
- **147 `.rodata`** (the big one). Of those compared byte for byte (scratch tool, compiled `.rodata` against the
  retail range): ~20 are the compiled bytes followed by more retail bytes, mostly the **header-inline literal block**
  `bad_alloc` / `{1, 2, 3, 0}` / "BxStream SHAREDMEM" / "CircFIFOBuff" / "LightInst" that retail has in 50 unit
  ranges (none of them linked) and compiled code doesn't emit (ai/control/ubergrindcontrol, mem/memprintf,
  main/crowdman2d, visualfx/opaquevirtual); ~40 differ in content, mostly **header literals compiled code emits and
  retail doesn't**: online/event.h's "NetEvent"/"ChatEvent" (its inline `clone()` bodies) lead the `.rodata` of every
  fe/net unit that includes it, retail has them in only 4 units (fe/ovstatehud, luno/lunovar, network/gamecomm, one
  unnamed), after the unit's own strings; also "TransitionOut", "OV_darkblue", "118loadoutlodge" (fe templates) and
  shared strings (object/instancenode "DeadNode", object/animnode "AnimMats", ui/uitextscroll); ~57 have no
  `.rodata` range of their own (inline units, dirtysock C units, vtables in `.gnu.linkonce`). EE GCC 2.95 emits the
  string literals of every inline function it parses, used or not (checked: in-class, out-of-class, `#pragma
  interface`; only uninstantiated templates don't), at the point of the header, so which header a unit includes
  decides these blocks. Getting them right means reconstructing retail's header set (which units include `<new>`-like
  `bad_alloc::what`, event.h), a source-level pass;
- **35 `.text`**: the unity units (ai/be/fe/main/scripter/sound `all_in_one_*`) still differ after their stubs moved
  (inline copies retail has elsewhere, `.sbss` of the `_stubs` units), intersect/intersect (0x7880 against 0x40E0) and
  intersect_init, luno/lunovar, fe/debugfe, fe/festatenetaccount, movie/ps2/ps2videodriver, object/skybox, the inline
  units whose copies retail has in a neighbour (inline/rider_140738, uiscreen_3A5B98, uisound_3A4DA8, menu_2D39F8);
- **25 undefined references**: a vtable slot or call to a function with no address in the link
  (`IsInSeqReadyForRemoval`, `IsOk__9cGridMesh`, `GetCustom__20cScriptPlayerChannel`, `limitPoint__11cCTBoundObj...`,
  `getIconID__25cFEStateRewardGalleryBasei`, `_$_14cConsoleConfig`), and jump-table case labels of the ai/control
  units (`.L00134A0C`: their tables are in ai/player's range). Round 6 solved the labels, consoleconfig, getIconID and
  cGridMesh; left (8): the interface classes cInSeqComm (inline/ssxscriptengine_283C20, 2847E8, 2849C8),
  cScriptPlayerChannel (inline/scriptentity_284850, 284888), cWorldIntersectType (inline/worldinttypes_340A08),
  cSoundManager (inline/soundsys_2B9138), cAIStateHandler (inline/ai_144068). Their compiled vtables don't match any
  retail vtable with the unresolved slots as `__pure_virtual`, so making them pure isn't enough: the base vtables
  need a slot-by-slot check first;
- **25 `.sdata`** (round 6: the per-item placement linked bx/bxstring, dirtysock/buddyapi, fe/ovstateprofile,
  fe/ferider, mem/memclass, memlink, sound/crowdsys, visualfx/snowfall and others; left: fe/festatememcard,
  festateeventselect, visualfx/lensfx, scriptdbobject, airstreamer, ps2visualeffectsman (their own entry's size or
  order puts a neighbour off), sound/hudradar, ssxAudio (`.sbss` references disagree), wscript/wscriptman (retail's
  sdata range has a second word, a pointer to "LSHIFT + CROSS" at 0x00489A10 that the compiled unit doesn't define:
  the range is probably cut wrong)): compiled small data that retail has in several places (`unit_link_place.py`: 2-5 bases from the
  references: bx/bxstring, dirtysock/buddyapi, fe/ovstateprofile, sound/speechsys, visualfx/snowfall...), or in a
  different order (fe/ferider, fe/festatememcard, mem/memclass, mem/memlink, sound/crowdsys, visualfx/lensfx). A
  per-literal placement (each `.sdata` item in a section of its own, through the `.s` rewrite) would take the first
  group;
- 9 linkonce vtables (the camera trigger/script units, bx/dynamicmem), 8 same placement but different bytes (be/be's
  "BERace", camera/cameracontroller's string order, sound/asyncsys's word at 0x004A3618, online/voipman), 6 `.lit4`
  of the `_stubs` units, 6 inline copies with no retail name (`_$_13cGMCommonBase`...), the rest one or two each.

Leads checked this round:
- util/consoleconfig: cOpaqueVirtual *is* cConsoleConfig. The PSP map has `cConsoleConfig::~cConsoleConfig` and
  `cPSPConsoleConfig::~cPSPConsoleConfig` among all_in_one_util.obj's inline copies (0x0044C43C, 0x0044C4B0), so the
  destructor is inline; nothing in retail constructs a cOpaqueVirtual (no store of 0x00487480 but the two destructor
  copies; `__17cPS2ConsoleConfig` stores only its own vtable, the base store is dead); and the cPS2ConsoleConfig
  vtable's destructor slot (0x00486798 + 0xC) points at func_002D3FD8, which stores 0x00487480. So
  `_vt$14cOpaqueVirtual` = `_vt$14cConsoleConfig`, `_$_14cOpaqueVirtual` = `_$_14cConsoleConfig` and func_002D3FD8 =
  `_$_17cPS2ConsoleConfig`, emitted in retail by the util unity object (the copy sits among menu.h's). Merged in
  round 6 (inline/consoleconfig_2D4030; its `.rodata` range still holds the header-literal block above, so it
  doesn't link yet);
- main/ssxapp: as round 4 found (small data order, `.rodata` 0x1242 against 0x1a08), not followed;
- movie/movieplayer: done (its `""` is a plain definition now, linked).

### Round 6 sweep (2026-12-18)

The 197 fully Matching units not tried in round 6's first pass, trial-linked alone with the per-item placement
(`--sdata-items --rodata-items`): 23 IDENTICAL (linked), the rest stop at: 89 `.rodata` (mostly the header-literal
blocks above, the source pass of task 4), 29 `.text` (unity units, inline copies retail has in a neighbour), 25 same
placement but different bytes (be/be, camera/cameracontroller, dirtysock/netconnps2's 16, fe/fememcard's call to
`cFEPopupConfirm::setUsePreFE`, decoder/ps2/rcmp_ps2_sony_codec_chunk_types), 10 linkonce vtables or copies, 7 link
errors (discarded `.sdata`/`.sbss` of header statics: inline/festateoptions_1DDEE8, ovstatehud_21CBA0,
loadscreens_243AB8, world/chunkresolve; ai/ai's table bytes), 6 `.sdata`, 4 `.bss` (camera/race/*chasealgo: the
`.bss` line sits in another unit's range), 2 `.data`, bx/ps2main (both a `.sdata` and an undotted `sdata` entry).
Rerun of the earlier undefined-reference units: the 8 interface-class inline units above, inline/loadscreens_245228
(`_$_13cGMCommonBase`), inline/ps2graphicsman_3950C0 (`_$_19tGarbageNodeVirtual`), inline/festaterewards_1DF9D8
(same placement, `.text` bytes differ).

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

- Compiled `.lit4` with no lit4 entry: placed (INFO) where retail's code finds the literals when those bytes are
  the same (gatecontrol, railslidecontrol and 3 more linked; render/plants and object/meshanimnode have lit4 entries
  since round 4). Left: the `all_in_one_*_stubs` units
  (no reference from a comparable function) and units blocked by other sections (ai/control/spincontrol's jump
  tables).
- Compiled `.lit4` not found near its entry (literal order or dedup differs): camera/script/scriptalgorithms, camera/trigger/triggeralgorithms, intersect/intersect_init.

### .rodata that doesn't fit the unit's range (~50 units left)

The 48 units above are fixed. What is left, by cause:
- **Jump tables not 16-aligned in retail after strings** (solved in round 5, "Absolute alignment" above: retail's
  tables are 16-aligned in absolute address, the objects start on 8): be/beintscore, be/beintbolt, be/bestate and
  scripter/bxscriptengine linked; be/beintbagt and be/beintecon are blocked by other bytes.
- **Jump table order**: util/menu's `input` table is first in retail's range (0x00486630), last in the compiled
  `.rodata`.
- **Header-inline literals inside the range** (not at its end, so no cut helps): mem/memprintf, object/debouncenode,
  intersect/worldsphtree, main/crowdman2d (`LightInst`), be/bedbprofile (`CircFIFOBuff` after a 3-word table).
- **Dead assert strings retail kept** (`n < this->size()` from gamelink.h, gamelink_real.cpp paths): util/bxmemcard,
  util/gamelink_real.
- **Vtables under `#pragma interface`**: camera/cameraalgorithms and camera/script/scriptalgorithms (see "Vtables in
  another unit's data"); wscript/wscriptmission and scripter/scriptobj have their vtables as INCLUDE_RODATA.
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

Same as .rodata for small data, ~10 units: fe/ferider, fe/festateeventselect, fe/festatememcard,
main/loadscreens, mem/memclass, mem/memlink, sound/banksys, sound/crowdsys, visualfx/lensfx. Also
static members defined in a different unit than retail's (`_10cLightGlow$m_Texture` is defined in
visualfx/visualeffectsman.cpp, retail has it among render's `.sdata`), and C++ definitions under `#ifdef SKIP_ASM`
whose retail bytes sit in an unnamed entry far from the unit's other data ("multiple definition" or "defined in
discarded section .sdata": render/ps2scratchpad, world/wscriptcache, bx/bxstring, wscript/wscriptman,
online/setupman, sharedfileio/llsharedfileio, the `kpLevel*` globals).

Also (round 4): fe/festatememcard: retail's `mProfileFile` (0x004A14B4) sits in the 8-byte slot of
festateeventselect's "Map", before `mInstance`/`mStage`, and the compiled unit's `.sdata` starts with ovstates.h's
`" "` (fe was built as unity units in retail, see the `" "` notes in fe/ovstates.h): a unity problem, not a
boundary. visualfx/renderstateman: its kWPR_* copies of worldpainterquery.h's statics (0x004A5560-0x004A55A0) are
set up by the static initialiser in visualfx/cheatfx_init (0x002F6B88), and the compiled unit adds its own
initialiser and `$I` stub (.text 0x2560 against 0x2410): visualfx looks like a unity build too. online/voipman:
retail has a second copy of the STL `lexicographical_compare` / `__lexicographical_compare_3way` instances in the
middle of the unit's `.text` (func_00267000, func_00267068, before func_002670C8); the compiled copies are
`.gnu.linkonce.t` sections, which can only go after the unit's `.text`.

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
  is declared in a `#pragma interface` header implemented elsewhere (wscript/wscriptmission 0xB0, scripter/scriptobj
  0x48, visualfx/opaquevirtual). The chase algorithms with their own unit are split out (round 4). Left in camera:
  - camera/cameraalgorithms (.rodata 0 against 0x298): retail's range holds, in this order, the vtables of
    cSimpleCamera, cManualCameraController, cChaseCameraController, cCameraController (camera.h / cameracontroller.h)
    and then cSplineCamAlgorithm, cRelativeChaseAlgorithm, cMatrixChaseAlgorithm, cManualChaseAlgorithm (this unit's
    own classes: moving them into a non-interface header would give those four). But not cScriptCameraController's
    or cCamera's, and none of the controllers' inline copies (`update__17cCameraController`, `_$_13cSimpleCamera`,
    ...), which retail has in racealgorithms' range. In this compiler `#pragma implementation` emits both the
    vtables and every inline of the header as `.gnu.linkonce`, and the first object loaded keeps them, so
    cameraalgorithms can't have implemented camera.h / cameracontroller.h; a class whose key method is in
    another unit gets no vtable here at all. No header arrangement found that gives exactly these eight; the
    declaration order they imply (cCameraController, cChaseCameraController, cManualCameraController,
    cSimpleCamera) doesn't match the current headers either;
  - camera/script/scriptalgorithms (.rodata 0 against 0x2a8): six vtables, the four script algorithms,
    cScriptAlgorithm, then a second cCameraAlgorithm-shaped one (`_$_16cCameraAlgorithm`, `__pure_virtual` slots;
    racealgorithms has `_vt$16cCameraAlgorithm` too), then the header-inline literal block. Two copies of one
    linkonce vtable can't come from GNU ld, so one of them is something else; not worked out;
  - camera/race/directionchasealgo and allspinchasealgo: everything fits now except `.text`: retail has an
    unreferenced empty function (`func_00177E28`, `func_00179730`) *between* the static initialiser and its `$I`
    stub; the compiled unit emits the C++ stand-in before the static initialiser (GCC writes the initialiser at
    the end of the file). Something GCC emits at end of file between those two; not the `$D` stub (that comes
    after `$I` and isn't empty);
- other sections of the unit: sound/scsndmgr (.text 0x348 with no range: its code is in a neighbour's range),
  scripter/scanimmgr (.rodata strings 0x55 with no range), sound/controller (same size, its code differs: order).

### Same placement, different bytes

camera/cameracontroller: every section fits and every reference resolves to the right data, but the string
literals of `createChaseAlgorithmBlend` come out in a different order: retail has "DEFAULT_3", "DEFAULT_2" and
"DEFAULT_4 Chase Camera Algorithm" right after "Spline Camera Algorithm", the compiled `.rodata` after "Relative
Chase Camera Algorithm" (where their case blocks are, in both). Moving those cases up in the source moves the code too.
