# DirtySock function names

SSX 3 links EA's DirtySock networking library (C). Its function names come from **Burnout 3's PS2 debug
build symbol table**: GitHub `u0rhs/burnout3-retail-decomp`, `research/E_B3DEBUG_symbols.csv`. That table
lists every function of `libdirtysock.a` (2004, a year newer than SSX 3's) with its size and the object it
belongs to, in link order.

**Method (2026-11-27):** each Burnout 3 object's functions were aligned with SSX 3's functions by order and
size, with Burnout 3's sizes rounded up to 8 (SSX 3's sizes run to the next function, so they include the
alignment padding). A function was named when its size matches exactly, or when it sits in order between
two exact matches (one or two functions). The matched objects lie together between 0x3E6000 and 0x3FF000,
in roughly Burnout 3's library order.

Named: protoping, lobbytagfield (`dirtysock/tags`), the displist object (`DispList*`),
lobbyhasher, lobbyutf8, cryptmd5, cryptssc2, protoname, netconn (part), dirtylibps2 (part), rpc (part),
protoaries.

**Withdrawn (2026-12-07):** the lobbycheat match (0x3E6240-0x3E6428, three functions by size alone) was
false. Those functions are the memory library's address check (`MEMSYS_validaddress`), `MEM_crc16` and
`SORT_shell`, now realcore/system/cmn/validadr, crc and ssort; see docs/notes/ea_symbol_sources.md.

**Left unnamed** (the sizes don't settle it; SSX 3's DirtySock is an older version):
- rpc: `_RpcCall`, `RpcDone`, `RpcCall` (0x3F4528-0x3F4D68 doesn't line up).
- dirtynet: not placed. Its size-only match at 0x3FE268 was wrong: those four functions are Sony's libdma
  (`sceDmaGetEnv` and others), proven by an exact code match (see docs/notes/sony_sdk_names.md). Size-only
  matches of only a few functions are not enough.
- lobbytagfield: `_ParseNumber`, `_EncodeBinary7`, `_DecodeBinary7` (0x3EAE68, 0x3EB190 don't match).
- displist: SSX 3 has one function (0x3EE480, 0xD0) where Burnout 3 has `DispListDelByIndex` and
  `DispListDel`.
- Not placed at all: lobbyapi, buddyapi, hlbudapi, lobbycommon, lobbynames, dirtyaddr,
  and the object listed as `/68`. These need more than sizes (strings, call patterns).

A newer DirtySDK (Dead Space 2's 8.5.1.7) renamed some functions (e.g. `_TagFieldSetupAppend`), so the
Burnout 3 names are the ones to use for SSX 3.

**Placed (2026-12-11, splits):** three more objects, each by size, order and behaviour (Burnout 3's csv lines):
- `dirtysock/lobbylib` 0x3EF088: LobbyTime (8 bytes, returns 0) and LobbyZone (the console's time zone from the RTC),
  lines 8177 and 8179.
- `dirtysock/lobbysort` 0x3EF210: LobbyMSort, 0x3F0 bytes (Burnout 3: 0x3EC), line 8202.
- `dirtysock/lobbycheat` 0x3EFC68: `_CheatParseHex` (0x70, same size), `_CheatParseRange` (0x58, same size) and
  `CheatCalcResponse` (0xF0; Burnout 3 0x100), lines 8118-8121. They parse "lo:hi" hex ranges and MD5 the memory
  they name for the lobby server's check (LobbyMan's CPAT reply), unlike the withdrawn size-only match above.
  Also confirmed there: NetPrintfCode is dirtylibps2.o's last function (line 7981) and ProtoAriesTick protoaries-e.o's
  (line 8038).

## The game's LobbyMan / BuddyMan callbacks (from the July 17 prototype)

The July 17 prototype has no DirtySock strings, but its `.gnu.linkonce.t.invoke__...` section names give
the callback thunks that `LobbyMan` and `BuddyMan` (src/online/lobbyman.cpp) register with DirtySock's
LobbyApi and BuddyApi. Each thunk's template name carries the method it calls (`onchatmsg__8LobbyManP12LobbyApiMsgT`
and so on). The thunks are identical apart from that call, so they were paired with retail's by order:
the prototype's thunks run in the reverse order of retail's, and the methods they call keep the same order
in both builds (only onroomselected and onroomlistupdate swapped). The direct code matches for
onroomlistupdate and onBuddyAdd agree. Named: 26 LobbyMan and 6 BuddyMan methods and their 32 thunks.
Retail has three more lobby callbacks the prototype doesn't (0x25F8A0, 0x25FC20, 0x260C68); they stay
unnamed.
