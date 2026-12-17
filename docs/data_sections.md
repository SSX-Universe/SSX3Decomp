# Data sections

Data started out in four monolithic segments in `config/ssx3_us.yaml`: `.data` (0x33DE00), `.rodata`
(0x357900, plus `gcc_except_table`) and `.lit4` (0x39C100), each one asm file under `asm/data/`. `.sbss` and
`.bss` aren't split at all. This page records what's known about splitting them per source file and how a unit takes
ownership of its data.

## What's known

- **Each source file's constants are contiguous and in link order**, the same order as its code in `.text`.
  `scripts/split_data.py rodata|lit4` finds each unit's range from the constants its functions load
  (ignoring constants shared by several units, and keeping each unit's biggest cluster) and keeps the
  units whose ranges are in `.text` order. Today 103 of 151 units fit for `.rodata` and 59 of 108 for
  `.lit4`; the plans are below. Units that don't fit are either genuinely interleaved or have too few
  references to place; their data stays in unnamed pieces.
- **The ranges are approximate at their ends.** A unit's piece runs from its lowest to just past its
  highest referenced constant, so unreferenced data next to it can land on the wrong side. Example:
  `util/menu`'s range contains `D_00487460`, which `util/bxps2memcard` uses.
- **`.lit4` holds more than floats**: short strings (`"%s%s"`, `"Alpha"`) are also there (gp-relative).

## Status

`scripts/matching_report.py` counts the bytes of `.data`, `.rodata`, `.lit4` and `.sdata` that a C/C++ segment
owns (the "Data" figure in the README graphic). Since 2026-12-06:

- **`.rodata`**: 219 units own their piece (114,608 of 280,448 bytes). The rest is in unnamed pieces: data used
  by several units, by one-function `_Unknown` units (they get a piece when they join a real file; rerun
  `split_data.py rodata --apply` after a placement pass), or by nothing.
- **`.data`, `.sdata`, `.lit4`**: cut into pieces named after their unit, but still plain asm segments
  (`[0x..., data, <unit>]`, no dot), so they don't count. A unit takes one over by defining the variables in
  its `.cpp` outside `SKIP_ASM` (with their initialisers, in address order) and changing the yaml entry to
  `.data`/`.sdata`. `.lit4` can't move until the unit's functions are linked from C++ instead of asm.
- **`.sbss` and `.bss`** aren't split.

`split_data.py` goes through every unnamed piece of the section. A unit gets a piece only where its biggest
cluster of own constants is, only if it owns none yet, and only if the piece lies between its neighbours'
pieces in `.text` order too. A piece whose unreferenced constants are missing links short: the addresses
after it shift (compare `D_` names with their addresses in `out/SLUS_207.72.map`), and the missing range needs
an `INCLUDE_RODATA` line added with `place_rodata.py <unit> --syms D_...` (ai/rider's `D_00457C78` was one).

## Variable names

"Variable names" in the graphic counts the globals the code refers to that have a real name in
`config/symbol_addrs.txt`. Name a global when you decompile a function that uses it:

- Look it up in the PSP build first: `C:\Ghidra\agent_export\SSXOnTour_PSP\data.jsonl` (address, name, type,
  size; class statics are `__0d<L>Class<L>member`) and `dwarf/psp_dwarf_globals.jsonl` (name and type). The PSP
  function of the same name (`scripts/psp_disasm.py`) shows which variable it loads at that point.
- `python3 scripts/psp_global_names.py` proposes names for globals that a PSP variable's users all refer to.
  Its proposals are leads; check the type and a use or two.
- `python3 scripts/rename_symbol.py --data 0xADDR <name> [--size 0xNN]` writes the entry. Class statics take
  the GCC 2.95 name (`_12cGameModeMan$instance`) and become `static` members in the header; other globals
  keep their plain name. Replace the `D_XXXXXXXX` externs in `src/` with the real declaration.

## How a unit owns its .rodata (splat rodata migration)

A data piece named after a code unit (`[0x..., .rodata, <unit>]`, with the dot) is that unit's own section.
Then:

1. constants used by exactly one function move into that function's `asm/nonmatchings/<unit>/<func>.s`
   (a `.section .rodata` block before the code), so `INCLUDE_ASM` emits them;
2. every other symbol in the piece needs an `INCLUDE_RODATA("<unit>", D_xxxxxxxx);` line, and the lines must
   put the whole section in **address order**: each goes just before the `INCLUDE_ASM` of the function (or
   the `INCLUDE_RODATA`) holding the next higher-addressed constant. splat generates the files they include.

`scripts/place_rodata.py <unit> --from-link <ninja log>` adds the lines for the symbols a failed link reports
as undefined, in the right places. Data that points at other data (pointer tables) only shows up as
undefined after the first round, so repeat configure/link/place until it links. Data nothing references
never shows up at all: compare each unit's `.rodata` size in `out/SLUS_207.72.map` with its piece and add the
missing symbols by hand (`--syms`). `scripts/verify_build.sh` must say IDENTICAL.

In the C++ build (`-DSKIP_ASM`) `INCLUDE_RODATA` is empty and the decompiled functions' own literals
provide the data, which is what objdiff compares. `INCLUDE_ASM` doesn't define the function label itself
(the `.s` file's `glabel` does), because a migrated `.s` switches to `.rodata` and back.

Rules for decompiling in these units: never move or delete `INCLUDE_RODATA` lines, and keep each function's
C++ directly below its `INCLUDE_ASM` line.

## How a unit owns its .data or .sdata

The unit defines every variable of its piece in the `.cpp`, with initialisers, in address order, **outside**
`SKIP_ASM` (above the first `INCLUDE_ASM`), and its yaml entry changes from `data`/`sdata` to `.data`/`.sdata`:

```cpp
cGame* cGameState::mpGame = 0;                 // main/gamemode's .sdata
cGameModeMan* cGameModeMan::instance = 0;
```

- GCC 2.95 keeps explicit `= 0` variables in `.data`/`.sdata`, so write the initialiser the piece shows.
- The retail sections are padded to 8 bytes. `configure.py` (`pad_owned_data`) adds that padding after every
  unit that owns its `.data`/`.sdata`, so don't define filler variables.
- An asm function that refers to the middle of an array uses a `D_` label there; give the array its
  `size:` in `symbol_addrs.txt` and delete the inner label, so the reference becomes `array + offset`.
- A piece can only move as a whole. It can't move while it holds string literals of functions still linked
  from asm (short strings land in `.sdata`), pointer tables to strings in an `INCLUDE_RODATA` piece, or data
  whose type isn't known yet. `const` data is in `.rodata`, so drop a `const` an old `extern` guessed.
- spimdisasm doesn't label gp-relative uses, so before moving a piece scan the asm for `N($gp)` accesses
  that land in its range (`$gp` is 0x004A30F0). A variable used only that way has no `D_` label but still
  belongs to whichever unit's functions use it, which can put a split point inside the piece.
- `.sdata` string literals of functions still linked from asm can be owned by defining them as global char
  arrays named after their `D_` labels (each is 8 bytes or less and lands 8-aligned, as retail's do), inside
  `#ifndef SKIP_ASM` like `INCLUDE_RODATA`: the C++ bodies keep their own literals, so the arrays go away with the
  asm at the end. Don't give them invented names. First used for ai/aistate (ruling of 2026-12-07).
  When typed words sit between the strings, keep address order with several such guarded blocks, each with
  the same comment.
  Some SKIP_ASM bodies load such a string by absolute address (`%hi/%lo`, not `$gp`) and so refer to it by its
  `D_` name through an unsized `extern char D_X[]` (fe/festaterewards). Retail's code says those strings were
  global char arrays in the original, not literals. At the final cleanup they must stay defined (unguarded), placed
  after their users or kept unsized where the users see them, so the loads stay absolute. Until then they stay
  in the guarded block.
- Literals in inline functions of included headers are emitted into every includer's `.sdata`, used or not
  (fe/ovstates.h's cOVState constructor puts `" "` there). Before owning a piece, check that retail's piece has
  such a literal where the build will put it. Drop an include only when the unit doesn't need it (fe/fereal); if
  retail's piece lacks the literal and the unit does need the header, leave the piece in asm and report it.
- int and enum arrays are aligned to 8, so a 4-byte gap after an array is alignment, not another variable.
- Check with `scripts/verify_build.sh`. If the build differs, look for where `D_` names stop matching their
  addresses in `out/SLUS_207.72.map`: that's the piece with the wrong size.

Done so far (2026-12-06): main/gamemode, intersect/tree, object/effectmodifier, path/pathsys, path/basepath,
render/particle, be/belibrary (kHighScoresDefault), be/beintscore, fe/feboltfilemanager,
animation/rideranimbase (AnimPlayAttr), online/sharedloginman (the callback table and the save icon, kept as
bytes in `sharedloginicon.inc`), main/sectionman, and be/belibrary's whole database block (0x0043D950 to
0x00440F00: sixteen tables, including the ones be/beintnewrace, be/beintecon and be/beintscore read),
ai/ridermetrix (special trick and monster trick tables), fe/fefullkeyboard, shape/cmn/shpdepth and
render/bxps2tex (its GS packet), visualfx/avalanche and render/screentint (their class statics in `.sdata`).
On 2026-12-07 replay/replay's `.data` moved (camSubset and instantReplayCams), and inseq/inseq's and
sound/monitor's `.sdata` pieces were cut at 0x3A4490 and 0x3A4780: the bytes after them are used by
cSSXScriptEngine's FILE_loadz pointers and by unplaced functions after sound/soundsys.
On 2026-12-09 fourteen pieces moved: the `.sdata` of be/beintscore, be/bedbbolt, fe/fememcard,
fe/ovstaterewardslist, path/pathsys, scripter/scriptdbobject (with `cBXScriptEngine::mpScriptEngine`, renamed
from mpInstance to its PSP name), _Unknown/func_001E1458 (the message centre's words), _Unknown/func_002AE4C0
(the speech system instance), _Unknown/func_002560B0, _Unknown/cOVStateHUD1P_renderTime and
_Unknown/cScreenKeyboard, and the `.data` of fe/feasyncfile, fe/felocale and
fe/festatecharequip. Pointers to strings inside a larger `.rodata` symbol are written as `D_xxxxxxxx + offset`
(path/pathsys, the speech system's config file name). Left for later: fe/festatecharsetup's tables (their
strings have no labels), fe/festateriderbio's `.sdata` (its last 24 bytes are fe/festateruleselect's
`D_004A1690`/`98`/`A0` mappings, so the split point needs moving first), main/sectionman's and main/memcard's
unlabelled tail words, and the pieces that start with a `0xFFFF0000, function` pointer-to-member constant
(sound/ssxSFX, sound/crowdsys and the _Unknown pieces after LobbyMan).

Two sources of names worth knowing: the retail game animation name table (`D_0048CFC0` in
animation/gameanimmap) gave every `tGameAnimDataID` its name, and the order of the PSP's `cBELibrary` tables in
`data.jsonl` identifies most of the PS2 ones. Next candidates, all
with declared variables and no strings: ai/control/prewindcontrol (needs tAIAnimID's enumerators),
sound/monitor, inseq/inseq. (be/beintecon has no piece of its own: its tables are in be/belibrary's block.)

On 2026-12-09 the `.data` of snd/cmn/sclcptch, realcore/system/cmn/realexit, crc and ssort moved. Library units
build with `-G0` only in the `-DSKIP_ASM` objects; the linked objects use `-G8`, so a library variable of 8 bytes
or less defined in C++ lands in `.sdata` and the link fails. snd/cmn/salloc and stagpat, realcore/system/ps2/threads
and realcore/system/cmn/systask wait for that.

What blocks the larger pieces (they need the types worked out, not tooling):

- **render/ps2graphicsman** (1,424): the eight `tDisplayMode` entries end at 0x0044B960; the 96 zero bytes after
  them and `D_0044B9C0` (16 bytes, used by `cPS2GraphicsMan::func_00382760`) have no type yet.
- **ai/control/prewindcontrol** (368): two `tAIAnimID` tables; the enum has 4 of its ~440 names.
- **Function-local statics** (wscript/wscriptfunc's (formerly viewer/viewer) ten argument type tables, the `sTypes` arrays of the wscript
  `Make*Func`/`Add*Func` builders, luno/lunovm's piece): the compiler emits them with their function, so they
  move only when that function is linked from C++.
- **Toggle statics in `.sdata`** (cRenderToggles, cBoardTrail, cScreenTint at 0x004A44D0; cSplashToggles at
  0x004A424C; cDepthFog, cDetailSystem, cLightGlow, cPowerUpFXToggles, cSnowfallToggles, cShadow, cTube,
  cPathArrow): every variable is named and typed (ints and floats), but the classes have no placed functions,
  so the file that defines each run isn't known. Class runs follow each other at 4-byte boundaries, so several
  classes share one file. Place their functions first (PSP source table), then the runs can move.
- **ai/ridermetrix**: the 1,096 bytes before its piece (`_Unknown/gGenTrickName`, 15 tables) are trick name
  pointer tables.
- Pointer tables to strings (fe/festaterewards, fe/ovstatepause, fe/festateruleselect, main/loadscreens...):
  their strings are `INCLUDE_RODATA` constants; they move when the unit's functions do.

On 2026-12-11 (h4, batch 1; proposals for every remaining piece are in
[reports/data_proposals.md](reports/data_proposals.md)): the `.data` of main/ssxapp (kTextureBigFileNames),
main/loadscreens (the picture name tables and an unreferenced int table) and fe/festateruleselect (its rule tables),
the `.sdata` of fe/festateoptions, online/dnasman and mem/memalloc, and the `.rodata` pieces of
camera/cameracontroller, ui/uiscreen, sound/sndplayopts, be/beintcharacter, be/beintsavefile, be/beintscore,
object/flagnode, render/bxps2deferman and animation/gameanimmap (its 10,720 bytes of animation names, 505
`INCLUDE_RODATA` lines). Two things learnt:

- **Define all owned data above the first `INCLUDE_ASM`.** GCC remembers the last section it switched to and
  doesn't know that an `INCLUDE_ASM` switched back to `.text`, so a `.sdata` variable defined after one (when the
  variable before it in the file was also `.sdata`) lands in `.text`.
- **A variable its users read by absolute address** (`%hi/%lo`, unaligned `lwl/lwr` for a `char[]`) was unsized
  where they were compiled. Keep the header's declaration unsized and define the variable inside `#ifndef SKIP_ASM`
  (online/dnasman's `kDNASAuthDecodeKey`), so the C++ build matches; at the final cleanup it has to move below its
  users.

On 2026-12-12, after the placement pass (every function in a real file), the Data figure went from 200,024 to
332,560 bytes:

- **Unity vtable blocks.** The ai, be, main, front end (both units), object and ui units were built as unity
  translation units (the `all_in_one_*` units and their `$I`/`$D` stubs), and each ends its `.rodata` with a block of
  vtables in reverse definition order, followed by some tables. Those blocks were the biggest unnamed pieces. Each
  now belongs to the unit that stands for its unity build where `.text` order allows: ai/ai, be/all_in_one_be,
  main/all_in_one_main, fe/all_in_one_fe, fe/all_in_one_fe2, object/rollermodifier and ui/uivector, with the tables
  after the last inline-copy piece in main/all_in_one_main_stubs and fe/all_in_one_fe2_stubs.
  inline/ovstates_21C640's two vtables joined fe/all_in_one_fe2's block. Inside a unity unit the split between files
  is ours, not retail's, so these owners are placeholders: the final cleanup has to rebuild the unity units anyway.
- **The other unnamed `.rodata` pieces** went to the unit whose functions use most of their labels, when that unit
  lies between the neighbouring owned pieces in `.text` order and owns no other piece; otherwise to the owned piece
  before them (owner by position, mostly inside the visualfx and camera unity units). The library pieces follow
  `split_data.py`'s plan. Left: the libc/dirtysock block at 0x00496A58 (mostly prebuilt-only) and ai/player's
  `jtbl_00457EA0` (56 bytes): ai/player's getControlCmd uses it, but its migrated copy would have to come before
  INCLUDE_RODATA lines that sit above that function.
- **ai/ridermetrix's trick name tables** are C++ with their strings: the compiler emits the long strings into
  `.rodata` and the short ones (8 bytes or less) and gStrTrickNameTolate into `.sdata` exactly where retail has them.
  `"Air"` stays the named array `D_004A0FD8` because ai/ai's `D_00459D70` points at it.
  The first INCLUDE_RODATA after literals needs the literals' 8-byte alignment: `align:8` on its symbol in
  `symbol_addrs.txt` makes splat emit `.align 3` (D_00457820).
- **`.data`**: kCareerMessageCategories (fe/messagecenter), kCRC16Table (fe/all_in_one_fe2_stubs), gAudioTables
  (sound/ssxSFX), the Shift-JIS tables (util/bxmemcard) and kCharSelectOrder (fe/festatecharselect). The 8 zero
  bytes after gAudioTables (AudioTable[4] on the PSP) stay a small asm piece: no 8-byte variable can be in `.data`.

Still blocked (2026-12-12 morning; see the afternoon pass below for what moved since): the 52 zero bytes after cTypeObjNode::ObjNodeCount (since moved: objnode owns ObjNodeCount and its 4 bytes of padding; the 48 bytes at 0x0044B050 are unread and stay asm), the wscript function-local statics, the unreferenced
`ic_X_Y` strings in `.sdata` before fe/festaterewards, `.lit4` and the library data blocks.

On 2026-12-12 (helper pass, afternoon) the Data figure went from 332,560 to 341,868 bytes:

- **Unblocked game pieces.** fe/ovstatelodge's `.data` (gLodgeState was `gLodgeOptionUnlocked + 28`: the PSP
  onCreateScreen clears `gLodgeOptionUnlocked[7]`, so the body now does that and the label is gone; the highlight
  prefix table points at its `INCLUDE_RODATA` strings by their `D_` names), main/gamerender's kFrustumCellBounds (a
  plain `float[2][4]`, cast to `const t4Vector*` for vu0Micro570Cell) and ai/control/prewindcontrol's two
  `tAIAnimID[9][kRSM_Num]` tables (every value has a name now; PSP shape `tAIAnimID (*)[5]`).
- **Library `.data` and `-G0`.** `configure.py` now passes `-G0` (only that flag of `UNIT_CFLAGS`) to the linked
  objects of the -G0 libraries too, so their small variables are defined in `.data` as retail has them. With that,
  snd/ps2/dtsencoder (its 5.7 KB of encoder tables), snd/cmn/ssys (sndlibauthor, Snd::pheap, Snd::outputmode),
  snd/cmn/sdefaultspeakers (the seven default layouts), snd/mix/sfxrevc, snd/extern/coda/cmn/eaxadecf (Snd::xafilterf)
  and snd/extern/coda/cmn/mtdecf (the MicroTalk tables) moved.
- **Unpadded library objects.** dtsencoder's `.data` ends at 0x0044DD3C, where snddrv's starts: those objects weren't
  padded to 8. `pad_owned_data` now pads a unit only when the next yaml entry starts on an 8-byte boundary.
- **sfxrevc's output cover table** (1,296 bytes at 0x0044E260, `signed char[6][6][6][6]`, named `D_0044E260` for now)
  is indexed `[layout - 1][outputs - 1]`, and retail folds the -1s into the address: its users load `sndoutputcover`,
  a label 252 bytes earlier inside snddrv's sndanglegains. The label stays (SNDMIXI_modlapifxadd matches against it);
  the table is defined in sfxrevc by position (between sdefaultspeakers' layouts and sndchannelmap).

Later the same afternoon (to 344,096): decoder/ps2/gethdr (the reference decoder's tables: `scan` as `[2][64]`, the
unreferenced colour conversion table `Inverse_Table_6_9` (store.c's name) and the temporal reference words;
the last 8 bytes stay asm, as they are Update_Temporal_Reference_Tacking_Data's function statics),
cWorldCache::m_SectionLoadPriority (world/worldcache), snd/cmn/stpparse, spantoaz, srandom (SNDIrandseedorig only:
the 88 zero bytes after it stay asm), shape/cmn/shpmemalloc and snd/cmn/ssysinit, ssysreal, sserver, smidi and
salloc (4-byte words at 4-byte steps), realcore printstr (PRINTchannellist), abortmsg, ps2/threads, systask,
file/cmn/hlsfile (sync_priority), PRINTdevicelist (in realcore/system/cmn/ssort with func_003E6428, its console
device), dirtysock/buddyapi, netconnps2 and dirtydnas, sharedfileio's handler tables, checksum/checksumcrc32, and
fe/fefullkeyboard's 64 unreferenced `ic_X_Y`/`bg_X_Y` strings (July 17 keeps a 64-pointer table of them next to
the keyboard's strings; retail dropped the table). Two things learnt:

- **Arrays are 8-aligned, so a one-element array can't stand in for a word at a 4-byte step.** `SHAPE_memallocalign`,
  `SHAPE_memfree` and `D_0044C474` were declared `[]` to keep them out of `$gp` small data; with the libraries
  at -G0 they are plain variables now (their users are unchanged in code).
- **Stale asm files.** splat doesn't delete `asm/data` files of pieces that were split, renamed or moved into C.
  `scripts/matching_report.py` now reads only the unnamed pieces the yaml lists (stale files made the Data total
  negative).

Left in asm from that block, and why:

- **snd/ps2/snddrv**: moved (manager, 2026-12-12 evening). Its `.data` starts at 0x0044DD38 with
  `snddtslfescale` (dtsencoder only reads it): from that 8-aligned start the arrays are 8-aligned, so the word at
  0x0044DD44 is padding and the end pads to 0x0044E180. `sndanglegains` is `short[512]` (`size:0x400`); the inner
  `sndoutputcover` label is gone, and the name moved to the real table at 0x0044E260 (was `D_0044E260`), which
  SNDMIXI_modlapifxadd indexes as `&sndoutputcover[layout - 1][outputs - 1][i][0]` (GCC folds the -1s, as retail).
  (2026-12-17: renamed `tablecopyto`, and sndchannelmap `mapchannel`, from FIFA 2005's sfxrevc.o.)
  The module path's `"host0:"` (0x00495828) is snddrv's first `.rodata`, not shpisclut's.
- **Blocked until functions link from C** (manager, 2026-12-12 evening). These are data GCC emits only while it
  compiles the function that owns them, so they can't move while that function links from asm:
  function-local statics (snd/cmn/stagpat's freekey, gethdr's Update_Temporal statics, the wscript statics, the zero
  bytes after srandom), `.lit4` literals, and the LobbyFunctor pointer-to-member constants in `.sdata` at
  0x004A2FB0-0x004A2FC8 (`{0, -1, &LobbyMan::onroomlistupdate}` and the next two: template arguments of each
  `LobbyFunctor::invoke` instantiation in inline/lobbyman_268890, likewise the pieces around it).
- **lib/path** (0x0044ED48-0x0044FF90): most of it is `.eh_frame` records (CIE/FDE: `0x10, 0, 0x78010001...`, listed
  by the crtstuff table at 0x0043CE00): EA PathFinder was built with exceptions, and we build with `-fno-exceptions`.
- **snd/cmn/stagpat's freekey** (and the byte/short/word after it): the PSP has freekey as a static of
  SNDBANKI_findfreekey, so it moves with that function.
- **realcore leftovers**: hlafile moved (manager, 2026-12-12 evening: D_00450C18 was gFileSysOpts + 8, the struct's
  tail cut off by the piece boundary; hlafile's .data is just `request`). filedev/cdvd moved too: filedev owns CDdevicename to the
  word after REAL_filedevice (single words, since an 8-byte array gets 8-byte alignment from the EE's 64-bit word;
  REAL_filedevice is one pointer, nothing reads a second), cdvd owns `cdoptions` (16 bytes: cdnamesize and UseDisc were its
  NameLength and MediaMode) to hashseed. Their strings ("cd:", "host0:", "") are their own .rodata, and
  pad_owned_data now pads C-owned .rodata to 8 too, so threads' strings start where retail has them. inittmr and timer moved too: nothing sits between them in text order, so inittmr owns
  tmrsub to bInTimerSubroutine (REALabortflag and REALabortmessage included; `ticks` is a single int) and timer the two
  words after timerlastelapsed. The 0x00450D78 piece (ten unread words, timerlinerate, DEBUG_break's flag) is the rest
  of realexit's .data.
- **dirtysock/rpc-e and lib/usbkbd**: moved (manager, 2026-12-12 evening). rpc-e's packets are `aligned(64)`
  RpcPacketT definitions. usbkbd's `_CharMap0` and `_CharMap2` labels were the shift tables' addresses biased by the
  first key code (`&_CharMapShiftIntl[code - 0x87]`, `&_CharMapShiftPunct[code - 0x2E]`, GCC folds the constant into
  the address); the real tables (_CharMap1[104], _CharMap3[11], the two shift tables, _CharKeys[16]) are all 8-aligned.
- **realcore filesys/filesysopts** (0x00450C08-0x00450C34): moved (manager, 2026-12-12 evening). filesys owns hostroot
  ("cd:", its first .rodata, which starts at 0x00495D20, not 0x00495D28) and the operation counter opcount;
  filesysopts owns gFileSysOpts.
- **lib/spch** (0x0044FF90-0x00450C08): Their order doesn't follow the text order (spchsamp's D_0044FFB0 comes before spchevnt's gEventDats),
  so they may all be one globals unit's. FIFA 2005's map (libspchz.a) shows that unit: `spchdata.o`, a
  data-only object with gCallbacks (0x14), gEventDats (0x40), gVoxEvents, gVoxInGame (0x40), gFilterSetting (0x20)
  and gExtVecs (0xC, named so in SSX too; D_0044FFB0 is gExtVecs + 8, D_0044FF9C/D_0044FFA0 are inside gCallbacks),
  then spchpick's and spchrand's (seedX, gRandArray) data. Still blocked: gEventChoice (an array, 0x500 in NASCAR)
  starts at 0x0045006C, and the game's GCC 2.95 gives every array, struct and union 8-byte alignment on the EE
  (mips DATA_ALIGNMENT, BITS_PER_WORD = 64), so it can't be placed there. The library was built with a compiler that
  aligns differently (like the unpadded library sections elsewhere); the same goes for gPlayChosen (0x00450664)
  and gNumSampleRequests (0x0045070C), descriptive labels that are probably inside other objects. 4-byte variables (gEventSearch, gVoxInGame...) sit in `.data` while the
  same files reach other small variables through `$gp`, so the library was -G8 and those variables were bigger
  than their labels say, or defined some other way; not known yet.

## The front end was built as unity translation units

Retail has exactly two copies of the `" "` that fe/ovstates.h's inline cOVState constructor copies (D_004A1390,
used by about 9 front-end units, and D_004A2088, used by about 44 overlay-side functions), and no unit that
includes ovstates.h has its own. Together with literals such as `"%d"` and `""` shared across fe units, this says
the fe files were compiled as at least two unity translation units, each emitting a header's literals once. Our
per-file build emits them once per includer, so the constructor is guarded with `SKIP_ASM` in the header
(ruling of 2026-12-07). The final cleanup has to rebuild those unity groups (or an equivalent) when the guards come
off.

A sweep of every object for header-emitted data (2026-12-07) found no other cross-unit case. One per-unit case:
movie/ps2/ps2videodriver.h's inline operator new/new[] passes "" to Alloc, and its only includer's retail piece
starts with that "" (D_004A2EA0), so the compiler emits it there: that unit's strings block starts at "VIDTEX"
(D_004A2EA8) and must not define D_004A2EA0. Retail has about 50 per-unit "bad_alloc" copies, so the code outside
fe was built file by file.

## Plans

`python3 scripts/split_data.py rodata --all` (or `lit4`, `data`, `sdata`) prints what it would still split.
