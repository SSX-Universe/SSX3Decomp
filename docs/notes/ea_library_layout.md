# EA library layout (src/snd, src/realcore, src/_UnknownLib)

The EA libraries linked after the game code (0x003AEDC0 to about 0x003FB300) came from EA's shared packages, not
from the SSX 3 tree. July 17 lists only a few of their files (netgame/netgamelink.c, netgame/netgameutil.c,
comm/*.c, dirtysock/netconn.c), so the other paths come from the SSX On Tour (PSP) debug build.

## File paths

The PSP prx still has each library file's source path, e.g.
`Z:/main/game/packages/realcore/1.06.00/source/file/cmn/hlafile.cpp` and
`Z:/main/game/packages/snd/9.06.03-psp/source/library/cmn/sserver.c`. The map lists each object's functions
(`librealfiled.a(hlafile.cpp.obj)`). Units follow this rule, like shape/cmn (realgraph's `source/shape/cmn`):

| Package | src path | Example |
|---|---|---|
| realcore (file, std, system, codec, mem) | `realcore/<path after source/>` | `realcore/file/cmn/hlafile` |
| snd | `snd/<path after source/library/>` | `snd/cmn/sserver` |
| dirtysock | the July 17 path if it has one, else `dirtysock/<object>` | `netgame/netgamelink`, `dirtysock/netconn` |

A PSP-only directory (`psp/`, `netconnpsp.o`, `dirtylibpsp.o`) becomes the PS2 one (`ps2/`, `netconnps2`,
`dirtylibps2`, Burnout 3's object name).

## How the splits were made

Each file starts at its first named function and ends after its last named function (an anchor is a PS2
function whose name occurs in exactly one PSP object). Unnamed functions before the first anchor, or after the
last one, stay as one-function `_UnknownLib` units until something places them. Join them to the file with
`scripts/merge_unknown.py --append` or `--prepend` once their names are known.

realcore and snd were compiled as C++ (realcore's files are .cpp on the PSP; snd's internals such as
`SNDPKTPLAYI_overhead__Fi` are mangled even where the file is .c), so all their units are `.cpp`. Their public API
has C linkage, declared `extern "C"` in the include headers (include/snd.h, include/ustr.h, ...); internal
functions are declared outside the extern "C" block. DirtySock is real C and stays `.c`.

A function-pointer parameter declared inside extern "C" has C-linkage type, so a C++ definition spelling the
same pointer type again becomes a mangled overload (check_func says MISSING). Give such types a typedef in the
header (e.g. snd.h's SNDSERVERCLIENT) and use it in the definition.

## Caveats

Prefer July 17 over the PSP build. July 17 links almost the same library versions as retail (SND V8.03.02;
retail has V8.03.03), while the PSP build has SND 9.06 and realcore 1.06. July 17's libraries have no asserts
or symbols, but its `.gnu.linkonce.t` sections name the C++ codec classes' inline functions
(PS2_SONY_CODEC_INTERNAL, RCMP::DECODER, RCMP::CODEC).

The PS2 libraries are older than the PSP ones (SND 9.06 on the PSP). Function order inside an object often
differs and some functions were added or removed. Naming by position alone gave wrong names (netgamelink's
order differs), so check each name against the asm: its callees, the arguments the game passes, tags such as
NetGameLinkSend's `'gmlk'`/`'send'`.

## Object-name collisions

configure.py names objdiff objects by basename (obj/target/<stem>.o), so two units can't share a basename.
realcore's `system/cmn/exit.cpp` (REAL_restore, REAL_exit) collides with `sce/libkernl/exit` and stays as
`_UnknownLib` units until configure.py takes full paths.

## SharedFileIO and SharedLogin (Burnout 3 symbols)

Burnout 3's PS2 build has full symbols for EA's `libSharedFileIO.a` and `libSharedLogin.a` (C, unmangled, uses
`$gp`, so no `-G0`). SSX 3 links an older build of both: the functions are in the same order, and each is the
same size or slightly smaller.

| PS2 range | B3 object | Unit |
|---|---|---|
| 0x3F6C50-0x3F8258 | libSharedLogin.a `/21` (`_SLoginStaticDataStartup` .. `SLoginFileSizeExpectedGet`) | `sharedlogin/sharedlogin` |
| 0x3F8258 | libSharedLogin.a `/0` (`LLSLoginSystemDataSetup`, 0x2F8 in both) | `sharedlogin/llsharedlogin` |
| 0x3F8550-0x3FA708 | libSharedFileIO.a `/0` (`SFIOGetFirstDevice` .. `SFIOGetReservedSize`) | `sharedfileio/sharedfileio` |
| 0x3FA708-0x3FB318 | libSharedFileIO.a `/20` (`llSFIO*`) | `sharedfileio/llsharedfileio` |
| 0x3FB318-0x3FB5F8 | libChecksum.a `/0` (`_ChecksumCRC32_*`) | `checksum/checksumcrc32` |
| 0x3FB5F8-0x3FB810 | libCrypt.a `CryptXOR.c.obj` | `crypt/cryptxor` |
| 0x3FB810-0x3FCFD8 | libTagFile.a `TagFile.c.obj` | `tagfile/tagfile` |

The B3 archives keep long member names in their `//` table, so only offsets survive. An offset is the length
of the names before it plus two (`/` and a newline). SharedFileIO's `/20` means its first object's name has 18
characters, which fits `SharedFileIO.c.obj`. SharedLogin's `/21` means 19 characters, which fits
`llSharedLogin.c.obj`. The other file names (`llsharedfileio`, `checksumcrc32`) are guesses in the same style.
0x3FCFD8-0x3FD908 (about 15 functions) after TagFile matches nothing in B3.

The globals have no B3 symbols; their names are ours: `_SFIOState` and `_SFIOCallbacks` (0x4A4BD8/0x4A4BDC),
`_SLoginStaticStarted` and `_SLoginDynamicData` (0x4A4BC0/0x4A4BC4). The callback struct's offsets (include/
sharedfileio.h) follow B3's `CB3SFIOCallbacks` members in reverse address order, starting at +4: the
Recover functions call +0x14 (UnMount), +0x1C (Close) and +0x38 (Flush).

The save libraries allocate through two C functions the game supplies, `TibExtMemAlloc(context, size, alignment)`
and `TibExtMemFree(context, memory, size, alignment)` (online/sharedloginman; Burnout 3 has the same pair in
B3SharedLoginExtPS2.cpp, and SSX 3 passes the name "TibExtMemAlloc" as its allocation tag). They have C linkage
because the libraries call them by their plain names, so include/sharedlogin.h declares them inside its
extern "C" block and the C++ definitions take that linkage.

## Sony SDK names from Burnout 3

Burnout 3's symbols also cover the Sony libraries. 144 unnamed functions in the SDK asm segments (0x3FD900 onward)
took their names where at least 8 functions in a row have the same sizes (within 4 bytes) in both games, and
every already-named function in the run agrees: libcdvd, LIBMPEG (mpeg.o, mpc.o, csc.o), Libkernl (filestub.o,
sifrpc.o, intr.o), libg and libm. Shorter runs (4-5, e.g. liblgcodec, deci2) were left alone as likely
coincidences.

## DirtyDnas and DirtyElf (0x3FCFD8-0x3FD908)

The DNAS authentication code is loaded as an ELF overlay. `dirtysock/dirtyelf` (0x3FD1D8-0x3FD810) is DirtySock's
ELF loader: `_DirtyElfValidateHeader` checks the `\x7FELF` magic, the section helpers index the 0x28-byte section
headers, `_DirtyElfRelocateSection` applies R_MIPS_32/26/HI16/LO16 relocations, and `DirtyElfParse`/
`DirtyElfRelocate`/`DirtyElfGetSymbolAddrByName` follow Burnout 3's libdirtyelf in order and size. The types are in
include/dirtyelf.h.

`dirtysock/dirtydnas` (0x3FCFD8-0x3FD1D8) has Burnout 3's libdirtydnas API. `DirtyDnasInit(data, size)` parses the
overlay, relocates it and looks up its `DirtyDnasRelInit`, `DirtyDnasRelUpdt` and `DirtyDnasRelExit` entry points
(kept in `_DirtyDnasRelInit`/`Updt`/`Exit`). `DirtyDnasStart`, `DirtyDnasUpdate` and `DirtyDnasStop` call them, and
`DirtyDnasExecute` runs the three in a loop with a callback. During relocation, symbol addresses that fall inside the
overlay's `_reloctable` symbol are replaced from `_dnasimports` (0x3FD810, 0xF8 bytes of game addresses in .text right
after dirtyelf; Burnout 3 puts its `_dnasimports` at the start of dirtydnas.o). Splat disassembles the table as a
handwritten function, so it still sits at the end of the dirtyelf split.
