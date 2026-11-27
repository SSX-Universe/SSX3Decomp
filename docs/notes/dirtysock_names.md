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

Named: lobbycheat, protoping, lobbytagfield (`dirtysock/tags`), the displist object (`DispList*`),
lobbyhasher, lobbyutf8, cryptmd5, cryptssc2, protoname, netconn (part), dirtylibps2 (part), rpc (part),
protoaries, dirtynet (part).

**Left unnamed** (the sizes don't settle it; SSX 3's DirtySock is an older version):
- rpc: `_RpcCall`, `RpcDone`, `RpcCall` (0x3F4528-0x3F4D68 doesn't line up).
- dirtynet: `SocketNtohl`, `SocketInAddrGetText` (an extra SSX 3 function between 0x3FE2B8 and 0x3FE410).
- lobbytagfield: `_ParseNumber`, `_EncodeBinary7`, `_DecodeBinary7` (0x3EAE68, 0x3EB190 don't match).
- displist: SSX 3 has one function (0x3EE480, 0xD0) where Burnout 3 has `DispListDelByIndex` and
  `DispListDel`.
- Not placed at all: lobbyapi, buddyapi, hlbudapi, lobbycommon, lobbylib, lobbynames, lobbysort, dirtyaddr,
  and the object listed as `/68`. These need more than sizes (strings, call patterns).

A newer DirtySDK (Dead Space 2's 8.5.1.7) renamed some functions (e.g. `_TagFieldSetupAppend`), so the
Burnout 3 names are the ones to use for SSX 3.
