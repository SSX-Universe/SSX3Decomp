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

101 units own their `.rodata` (all of the plan except `ai/rider` and `be/beintbolt`, whose pieces contain
data nothing references, so their size came out short; they're plain `rodata` until those symbols get
`INCLUDE_RODATA` lines too). `.lit4`, `.data`, `.sbss` and `.bss` are still monolithic.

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

## Plans (`python3 scripts/split_data.py rodata --all`, `... lit4 --all`)

### .rodata

```
rodata: 151 units reference it, 103 in order, 103 named pieces
   0x00456900 -
   0x00456A30 ai/computer
   0x00456B10 ai/riderhandler
   0x00456B50 -
   0x00457820 ai/ridermetrix
   0x004578A8 ai/rider
   0x00457EA0 -
   0x00458360 ai/player
   0x00458458 -
   0x0045A0F0 be/beintnewrace
   0x0045A100 -
   0x0045A2E0 be/belibrary
   0x0045A408 -
   0x0045A418 be/beintbolt
   0x0045A628 -
   0x0045A638 be/be
   0x0045A648 -
   0x0045A6B0 be/beintoption
   0x0045A6D8 -
   0x0045A848 be/beintmission
   0x0045A858 -
   0x0045A990 be/beintreward
   0x0045A9D0 -
   0x0045B748 camera/camera
   0x0045B8B0 -
   0x0045C718 camera/script/scriptalgorithms
   0x0045C850 -
   0x0045CE00 fe/debugfe
   0x0045D530 -
   0x0045D600 fe/festatecharselect
   0x0045D698 -
   0x0045D6C0 fe/festatecharsetup
   0x0045D920 -
   0x0045DB80 fe/festatecredits
   0x0045DC50 -
   0x0045DD30 fe/festateoptions
   0x0045E0C0 -
   0x0045E398 fe/festateriderbio
   0x0045F7E0 -
   0x0045FA80 fe/festateruleselect
   0x0045FFD8 -
   0x004601F0 fe/fe
   0x00460210 -
   0x004603F0 fe/felocale
   0x00460400 -
   0x004607A8 fe/festatecharequip
   0x004609C0 fe/ferider
   0x00460B68 -
   0x004644A8 fe/fepopup
   0x004661B8 -
   0x00466BB8 fe/festaterewards
   0x00467738 -
   0x004677A8 fe/fememcard
   0x004679A0 -
   0x0046E9D8 fe/ovstatehiscorelist
   0x0046EA50 -
   0x004704B8 fe/ovstaterewardslist
   0x004704C8 -
   0x00471CD8 fe/ovstatetrophy
   0x00471CE8 -
   0x00479918 main/ssxapp
   0x0047B320 -
   0x0047B3A0 main/sectionman
   0x0047B538 -
   0x0047C078 main/inputsync
   0x0047C0A8 main/gamemode
   0x0047D008 main/gamerender
   0x0047D070 -
   0x00480258 movie/movieplayer
   0x00480300 -
   0x00480410 online/dnasman
   0x00480448 -
   0x00480610 online/lobbyman
   0x004813C0 -
   0x00481438 path/pathsys
   0x00481550 replay/playbackman
   0x004815A0 replay/replaycache
   0x004815F0 replay/frame
   0x00481730 replay/frameptr
   0x00481750 -
   0x004818F0 inseq/inseq
   0x00481A80 -
   0x00481F20 scripter/scriptobjcammgr
   0x00481F48 -
   0x00482060 scripter/scriptobjtransition
   0x004820B8 -
   0x00482418 scripter/scriptentity
   0x00482450 -
   0x00482988 sound/asyncsys
   0x00482998 -
   0x00482E60 sound/ssxSpeech
   0x00483108 sound/crowdsys
   0x00483870 -
   0x00483BA8 sound/monitor
   0x00483BE0 -
   0x00483C00 sound/soundsys
   0x00483C68 -
   0x00483CB8 worldpainter/worldpainterquery
   0x00485F98 worldpainter/quadtree
   0x00485FF0 -
   0x00486500 util/consoleconfig
   0x00486580 -
   0x00486630 util/menu
   0x00487480 -
   0x00487538 visualfx/avalanche
   0x00487588 visualfx/boardsparkfx
   0x004875C0 visualfx/crowdrender2d
   0x00487608 -
   0x00487918 visualfx/fxloader
   0x00487968 visualfx/boardwakefx
   0x00487998 -
   0x00488100 visualfx/transitionman
   0x004881D0 -
   0x00488BB8 visualfx/boardtrailfx
   0x00488CB0 -
   0x00489718 viewer/viewer
   0x00489750 -
   0x00489A30 wscript/wscriptmission
   0x00489AE0 -
   0x00489C70 animation/animmodel
   0x00489D50 -
   0x00489D60 animation/rideranimbase
   0x0048A4F0 -
   0x0048A5B0 animation/animsequencer
   0x0048A5D0 animation/mdfarchive
   0x0048A5E0 -
   0x0048D840 bx/blockman
   0x0048D850 -
   0x0048DA08 bx/memman
   0x0048DA18 bx/memblockman
   0x0048DA88 -
   0x0048DAF8 md5
   0x0048DB38 -
   0x0048DB50 bx/dlmall
   0x0048DB68 -
   0x0048DD00 input/inputmap
   0x0048DD40 input/inputparse
   0x0048E460 input/ps2pad
   0x0048E4F8 -
   0x0048E550 intersect/worldsphtree
   0x0048E650 -
   0x0048E768 object/crowdman3d
   0x0048E778 object/flexbridgenode
   0x0048E7C8 object/flexrailnode
   0x0048E850 -
   0x0048E860 object/animnode
   0x0048E880 -
   0x0048E890 object/floatingnode
   0x0048E8A8 object/instancenode
   0x0048E8D0 -
   0x0048E9C8 object/spring
   0x0048E9D8 object/movenode
   0x0048F6D8 -
   0x00492068 render/bxps2tex
   0x00492638 -
   0x00492E68 render/irradiance
   0x00492EA0 -
   0x00492EE0 render/lightman
   0x004936D8 -
   0x00493D60 ui/uianimation
   0x00493D80 ui/uiengine
   0x00493DC0 ui/uilistbox
   0x00493E00 -
   0x00493FE0 ui/uithing
   0x00494078 -
   0x00494088 ui/uitext
   0x004940A8 ui/uitextscroll
   0x004940C8 ui/uivector
   0x004941B8 -
   0x00494D58 world/world
   0x00494D90 world/streamman
   0x00494DC0 -
   0x00494DE8 world/worldcache
   0x00494E88 -
   0x00494EF0 world/worldview
   0x00494F50 -
   0x00494F70 world/chunkresolve
   0x00495150 -
   0x00495FC0 dirtysock/tags
   0x00496A58 -
```

### .lit4

```
lit4: 108 units reference it, 59 in order, 59 named pieces
   0x0049B100 -
   0x0049B15C ai/dangerman
   0x0049B160 -
   0x0049B2C0 ai/computer
   0x0049B460 -
   0x0049B47C ai/airpredictor
   0x0049B490 -
   0x0049B588 ai/ridercontrol
   0x0049B59C -
   0x0049B5DC ai/ridermetrix
   0x0049B6F8 ai/rider
   0x0049B890 -
   0x0049BB8C ai/control/handplantcontrol
   0x0049BB90 -
   0x0049BD70 ai/control/spincontrol
   0x0049BDB4 -
   0x0049BE30 ai/motion/wipeoutmotion
   0x0049BE34 -
   0x0049BF18 ai/motion/airmotion
   0x0049BF1C -
   0x0049BFFC ai/motion/groundmotion
   0x0049C008 -
   0x0049C430 camera/camera
   0x0049C4A0 -
   0x0049CBD0 camera/script/scriptalgorithms
   0x0049CBF8 -
   0x0049D5D0 fe/debugfe
   0x0049D6C8 fe/festatecharselect
   0x0049D6D4 fe/festatecharsetup
   0x0049D6F0 -
   0x0049D738 fe/fe
   0x0049D740 fe/festatecharequip
   0x0049D780 -
   0x0049DF00 main/crowdman2d
   0x0049DF04 -
   0x0049DF9C main/gamemodehandler
   0x0049DFA4 -
   0x0049DFA8 main/memcard
   0x0049DFD4 -
   0x0049E344 movie/movieplayer
   0x0049E56C -
   0x0049E6A4 path/pathsys
   0x0049E6B8 -
   0x0049E8EC scripter/ssxscriptengine
   0x0049E954 -
   0x0049E964 scripter/scriptobjrider
   0x0049E968 scripter/scriptobjcammgr
   0x0049E96C -
   0x0049E970 scripter/scriptobjtransition
   0x0049E978 -
   0x0049EB7C sound/ssxSpeech
   0x0049EB90 -
   0x0049EBA8 sound/icepick/worldtriggermanager
   0x0049EBAC -
   0x0049EDF4 worldpainter/worldpainterquery
   0x0049EF88 -
   0x0049F0F0 util/menu
   0x0049F158 -
   0x0049F43C visualfx/boardsparkfx
   0x0049F45C -
   0x0049F4AC visualfx/boardwakefx
   0x0049F518 -
   0x0049F6D4 visualfx/transitionman
   0x0049F6D8 -
   0x0049F748 visualfx/cutscenetransitionman
   0x0049F74C -
   0x0049F778 visualfx/renderstateman
   0x0049F7B0 -
   0x0049F83C visualfx/worldlightman
   0x0049F858 -
   0x0049FD8C wscript/wscriptman
   0x0049FD94 -
   0x0049FEB4 animation/animmodel
   0x0049FEBC animation/rideranimbase
   0x0049FEC8 -
   0x0049FECC animation/animsequencer
   0x0049FED0 -
   0x004A01F4 bx/appman
   0x004A01FC -
   0x004A02E4 input/ps2pad
   0x004A02EC -
   0x004A0398 intersect/nash
   0x004A042C -
   0x004A059C object/effectmodifier
   0x004A05A8 -
   0x004A05BC object/flexrailnode
   0x004A05EC -
   0x004A4010 object/flagnode
   0x004A4014 -
   0x004A4020 object/objnode
   0x004A4024 -
   0x004A4040 object/railmannode
   0x004A404C -
   0x004A4060 render/bxps2tex
   0x004A406C -
   0x004A4344 render/ps2bezierman
   0x004A44E4 -
   0x004A46F8 render/font
   0x004A46FC -
   0x004A4770 ui/uiengine
   0x004A477C -
   0x004A4788 ui/uiscreen
   0x004A47A4 -
   0x004A47A8 ui/uitext
   0x004A47B4 -
   0x004A47D8 world/streamman
   0x004A47E4 -
   0x004A47E8 world/worldview
   0x004A480C -
   0x004A4810 world/wscriptcache
   0x004A4814 -
   0x004A4A70 dirtysock/tags
   0x004A4A94 -
```
