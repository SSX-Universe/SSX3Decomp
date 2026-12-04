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
