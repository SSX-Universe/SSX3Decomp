# Symbol tables of other EA games (for naming the EA libraries)

No SSX build has symbols for the EA libraries, but other EA games that link the same libraries do. These are
official EA names (from the games' own symbol tables, linker maps or DWARF), so they may be applied when a function
is matched by its place in the file, its arguments and what it does. A name that is only another decomp's guess
goes in a comment instead.

| Source | Where | Covers |
|---|---|---|
| NASCAR 2005 (GC) symbol table | `mitsevox/nflstreet2`, `references/NASCAR 2005/DOL-GN4E-USA/symbols/symbols.tsv` (+ `compile_units.tsv`) | Every function with statics, in address order; `gcc2_compiled.` marks each object. SND (about 330 names), SPCH, RCMP/MAD codecs, Apt, Csis |
| FIFA Soccer 2005 (GC) linker map | same repo, `references/FIFA Soccer 2005/DOL-GF5E-USA/symbols/fifa_z.map` | Each library object and its functions: libsndgcz, libspchz, librealshapez, librealmemcardz, librealsystemz, librealfilez, librealmemz, librealstdz, librcmpz, libaptz, libanimlibz |
| NFS Most Wanted DWARF | `dbalatoni13/nfsmw`, `src/Speed/Indep/Libs/` | Headers with parameter names and struct fields |
| NFL Street 2 (GC) decomp | `mitsevox/nflstreet2`, `src/engine/s*.c` | Decompiled SND and SPCH source to compare code against; `config/GN7E69-rev0/evidence.tsv` says where each of its names comes from |
| Burnout 3 (PS2) debug symbols | `u0rhs/burnout3-retail-decomp`, `research/E_B3DEBUG_symbols.csv` | DirtySock (already used) |
| C&C Generals source | `electronicarts/CnC_Generals_Zero_Hour` | EAC codecs only (HUFF, used). No SND or SPCH |

## Used so far

- **SPCH** (speech, `.hdr` banks): done, see `speech_hdr.md`.
- **SND streams** (2026-12-06). `snd/cmn/sst` now starts at 0x3B68B8 and its functions carry NASCAR 2005's
  `sst.o` names: the order (startstream, calcdatarate, destroyall, getstreamptr, removerequest, releasecallback,
  framescallback, parseheader, parsedata, parsechunk, isheld, service, numcreated, create, queue, SNDSTRM_create,
  SNDSTRM_destroy, SNDSTRM_queuefile, SNDSTRM_purge) is the same in both, and callees and sizes agree (parsechunk is
  120 bytes in both and calls parseheader and parsedata; destroyall calls SNDSTRM_destroy). Our SNDSTRMI_create takes
  more arguments than NASCAR's, so the names are applied unmangled. One-function files, named by both tables:
  `sstgetrp` (SNDSTRMI_getrequestptr), `sststat` (SNDSTRM_status), `sstcrtap` (SNDSTRM_createtap), `sstvol`
  (SNDSTRM_vol; NASCAR's SNDSTRM_setvol is a different, later function), `sstautov` (SNDSTRM_autovol), `sstgetpv`
  (SNDSTRM_getprogvol) and `sgetpvol` (SNDCTRL_getprogvol: both 2005 tables have this name; no older one is known).
  Second batch, each by what it does: `ssthold` SNDSTRM_modifyhold (cStreamInstance::ReleaseHold calls it with 0),
  `ssttmul` SNDSTRM_timemult (cStreamInstance::TimeMult) and `stimemul` SNDCTRL_timemult with SNDPLATFORM_timemult
  under it, `sstlowp` SNDSTRM_lowpass / `slowpass` SNDCTRL_lowpass / SNDPLATFORM_lowpass (the platform function
  builds a filter only when the cutoff is below half the sample rate and removes it otherwise, so 0xFFFF = off),
  `sstfxlev` SNDSTRM_fxlevel / `sfxlevel` SNDfxlevel / SNDPLATFORM_setfxlevel / `scalcfx` SNDI_calcfxlevel (the
  three-argument handle, bus, level chain), and `sstopall` SNDstopall (SNDstop under the critical section, between
  sstop and sover).
  Still unnamed there: 0x3B7DE8 and 0x3B7E10 (both call SNDSTRMI_queue; one is probably SNDSTRM_queuerequestid,
  sstqreqi.o), 0x3B8010 -> 0x3B8700 -> 0x3C2EC8 (a byte value: highpass or drylevel), 0x3B8AD8, 0x3B8CC8 and 0x3B8D30 (voice controls
  over 0x3C4318, 0x3C5068, 0x3C5128), 0x3B5540 (calls SNDSYSI_100hzserver: timerservice or variabletimerservice),
  0x3B5860 / 0x3B5880 (wrap 0x3C3380 / 0x3C33E0; FIFA's Snd::DefaultMutexLockFn / UnlockFn, a later namespace).

- **realcore** (2026-12-06), from FIFA 2005's `librealfilez` / `librealsystemz` objects, NASCAR 2005's stream
  object and the PSP line table:
  - `file/cmn/stream`: STREAM_setfilter, setpriority, setgreedylevel, setgreedystate, taphandle, queuemem,
    gettable, state and buffersize. Both 2005 tables have the functions in our order (overhead, create, setfilter,
    destroy, [setpriority,] setgreedylevel, setgreedystate, taphandle, queuefile, queuemem, cancelrequest, kill,
    get, release, gettable, state, isendofstream, buffersize) and each does what its name says. The file now runs
    to 0x3E1700: the four functions after isendofstream call the file's static `validatehandle`. Unnamed in it:
    0x3E0C58 (tap number), 0x3E15B8 (buffer usage), 0x3E15E8, 0x3E16B0 (a request's state).
  - `snd/cmn/sstsetgl`: SNDSTRM_setgreedylevel (calls STREAM_setgreedylevel on the stream's realcore handle;
    FIFA's object name).
  - `file/cmn/hlsfile` now runs 0x3E1700-0x3E1F48: FILE_exists, FILE_size and FILE_loadbigheader (FIFA's hlsfile
    object; sizes agree: 0x24/0x28, 0x40, 0x44/0x40). Unnamed in it: the two atoms, the no-abort forms of size and
    loadbigheader (0x3E17D8, 0x3E1F08), and a load-several-files group (0x3E1C00-0x3E1D68) that lies between
    FILE_loadatz and the big-header atom.
  - `system/cmn/realexit`: REAL_removeexit. `system/cmn/timer` now starts at TIMER_gettick, with
    TIMER_elapsedticks and four unnamed timeout functions before TIMER_waitticks (they lie between functions both
    FIFA and the PSP put in timer). New `system/ps2/inittmr`: TIMER_init, TIMER_restore and the interrupt handler
    `tmrint` (PSP's static name).
  - `system/ps2/threads` now runs 0x3E5018-0x3E5698: THREAD_init, createparam, destroy, setpriority, testexit
    (FIFA only) and waitexit. Unnamed in it: 0x3E5068 (undoes init), 0x3E5098 (createparam with a null
    parameter), 0x3E5268 (calls destroy), 0x3E5288 (empty), 0x3E5290 (iWakeupThread), 0x3E5498 (a thread's
    current priority), 0x3E5678 (ExitDeleteThread).
  - Not signals: 0x3E5F48-0x3E5FF0 before abortmsg are print channel/device functions (PRINTchannellist,
    PRINTdevicelist). 0x3E5A10 after systask runs the sync tasks for a number of ticks.

## How to do a library naming and split pass

This is part of the normal naming and split process for library code (the game code uses the PSP map and the
July 17 sections instead):

1. List the unnamed functions of one library area in address order with their sizes and callees, and beside
   them the object's functions from the FIFA map (sort them by address: the map lists them out of order), the
   NASCAR table and the PSP line table (`psp_function_srcfiles.tsv`).
2. Anchor on the functions that already have names. Between two anchors the order is the same in every build;
   our 2003 libraries have extra functions the 2005 ones dropped and lack some they added, so never name by
   count or position alone.
3. For each candidate read the asm and check that it does what the name says, takes the right arguments and
   calls the right functions (the SDK calls are the quickest check: AddIntcHandler for TIMER_init,
   ReferThreadStatus for THREAD_testexit). Sizes in the GameCube tables are a hint only.
4. Apply the name only when an official table has it and the function agrees. A name that only follows a
   pattern (the `z` form of a FILE_ call, the `i` form of a wrapper) or comes from another decomp stays a
   comment on the unnamed function.
5. Files: a function goes into a unit when the official table puts the name in that object and it lies
   against the unit, when it lies between two functions of the unit, or when it calls one of the unit's static
   functions. Use `scripts/merge_unknown.py <unit> <start> <end> --apply` with `--prepend` / `--append`, or no
   flag for a new unit named after the object. Libraries that aren't part of the game tree go under `src/lib/`.
6. `python3 scripts/sort_symbols.py`, `python3 configure.py -a && ninja`, `cmp` the executable, then the full
   verify. Write what was applied, with the evidence, in this file, and list what is still unnamed.

## What a first pass found for the rest (2026-12-06)

- **SND.** Our SND is 8.03 for the PS2; NASCAR's and FIFA's are newer GameCube builds with a software mixer
  (`SFILTER_*`) and AEMS (`SNDAEMSI_*`), which we don't have. 277 of our 688 named library functions already carry
  the same names. Names we lack that should exist in 8.03: the statics of `sst` (`SNDSTRMI_startstream`,
  `calcdatarate`, `destroyall`, `removerequest`, `releasecallback`, `framescallback`, `parseheader`, `parsedata`,
  `parsechunk`, `isheld`, `service`, `numcreated`, `create`, `queue`), `salloc` (`SNDVOICEI_isreserved`, `alloc`,
  `free`), `spktplay` (`SNDPKTPLAYI_get`, `flushcallbackdata`, `freeframes`, `gethighchannel`, `SNDPKTPLAY_*`),
  `sserver` (`SNDSYSI_variabletimerservice`), `stagpat` (`SNDBANKI_findfreekey`, `playtimbre`), `sbadd`
  (`SNDBANKI_userdatacallback`), `sclcptch` (`sndcents`) and the `SNDPLATFORM_*` API (`timemult`, `setvol`,
  `set3dpos`, `lowpass`, `highpass`, `setdrylevel`, `getcurframe`, `memalloc`, `download`, `memfree`, `init`,
  `restore`, `packetplay`, `outputlatency`, ...). The `SNDDRV_*` names are the GameCube driver's.
- Link order and function counts don't line up between the GameCube builds and ours, so nothing can be named by
  position alone: each function has to be compared with the NFL Street 2 decomp's source or by what it calls.
  Automatic alignment found only two candidates (0x3B5860 / 0x3B5880 as the default mutex lock / unlock functions
  after sserver), not yet checked.
- **shape, memcard, the rest of realcore** (filedev, queue, mem, std): the FIFA map lists these object by
  object; not compared yet.
- **DirtySock / lobby** (about 120 unplaced functions at 0x3E6FC8-0x3F6C40): none of these tables has them. The
  PS2 NFL Street tables in the same repo (`irx_symbols.tsv`, `online_symbols.tsv`) are the IRX modules and the
  DNAS/SSL code only.

## Memory library (applied 2026-12-07)

SSX 3 keeps this library in its own tree (`source/mem/`; the prototypes have an assert in `mem/memstd.cpp`), so
its files stay under `src/mem/`. Names from FIFA 2005's `librealmemz.a` objects, in the same order as ours:

| Address | Name | FIFA object | Check |
|---|---|---|---|
| 0x251998 | MEMCLASS_remove | memclass.o, after MEMCLASS_create | destroys the class mutex, clears the class and its table slot |
| 0x251A80 | MEMCLASS_getfree | memclass.o | first empty slot of the class table |
| 0x251AC0, 0x251B50 | MEM_largestunused, MEM_totalunused | memunused.o (this order) | walk a class's free list for the largest block / the sum |
| 0x2523A0 | MEM_validate | memvalid.o; PSP mem/memvalid.cpp, between MEM_initadr and MEM_free | returns true, as on the PSP |
| 0x252648 | MEM_size | memstd.o | the size word of a block header |
| 0x253100 to 0x253368 | FREE_find, FREE_findlargest, FREE_gettotalfree, FREE_add, FREE_remove | memlist.o (this order, with these signatures) | free list search, sum, insert and unlink |

Files: the project's known mem file names now hold the functions that fit them and lie in this order: memclass
(to 0x251AC0), memcontain, memfind, memlink, memprint, memprintf, memvalid, memstd (0x252648 to 0x2526B8),
resize. MEM_largestunused/totalunused and the FREE_ functions have no known PS2 file (FIFA's memunused and
memlist aren't in the known file list; the PSP has FREE_add in mem/cmn/memlist.h), so they stay unplaced.
What is still unnamed is listed in docs/unnamed_symbols.md ("mem: realcore memory library leftovers").
Still not compared: shape, memcard, filedev, queue, locale, font, graph.


## DirtySock buddy API (2026-12-07)

Burnout 3's symbol table has `libdirtysock.a buddyapi.o`. SSX 3's copy is the run 0x3EFE20-0x3F2220, between
lobbyutf8's neighbours and cryptmd5, now the unit `dirtysock/buddyapi`. Named by order, size and the arguments
BuddyMan passes: `_BuddyApiProd`, `_BuddyApiPrintfCode`, `_BuddyApiDebug`, `_BuddyApiTransact`, and the public
`BuddyApiCreate`, `Destroy`, `Config`, `Connect`, `Disconnect` (sends 'DISC'), `Flush` (empties the roster),
`Roster`, `RosterList`, `Add`, `Del`, `Find`, `PresInit`, `PresSame`, `PresDiff`, `PresSend`, `Send`, `Recv`,
`Update`. Eight functions are still unnamed (see docs/unnamed_symbols.md): SSX 3's 2003 copy has fewer
functions than Burnout 3's, so place alone doesn't settle them. The three functions before the unit
(0x3EFC68-0x3EFD30, MD5-based) belong to another object.

## DirtySock lobby API (2026-12-07)

Burnout 3's `lobbyapi.o` matches the run 0x3E76A8-0x3EAE68 (between protoping and tags), now the unit
`dirtysock/lobbyapi` (35 functions). 23 are named: `_LobbyApiPrintfCode` (vsprintf),
`_LobbyApiEnqueueRequestCallback`, `_LobbyApiDequeueRequestCallback`, `_LobbyApiDequeuePingRequest`,
`_LobbyApiClearQueue`, `_LobbyApiPopul`, `LobbyApiCreate` (ProtoAriesCreate, ProtoPingCreate), `Disconnect`,
`Destroy`, `Connect` (ProtoAriesListen), `ListAlloc`, `ListCallback`, `ListFree`, `ListAdd`, `ListDel`,
`ListFindByName`, `RequestCB`, `CancelCB`, `Ping` (ProtoPingRequestServer), `Debug`, `RoomDefault`,
`RoomEntry`, `Update`. Twelve are still unnamed (docs/unnamed_symbols.md): the 2003 copy's function set differs
from Burnout 3's around the callbacks and the list lookups.

## July 17 assert names for the online managers (2026-12-07)

The July 17 prototype's assert strings around `d:/ssx/code/source/online/lobbyman.cpp`, `setupman.cpp` and
`sharedloginman.cpp` (file offsets 0x3AEC98-0x3AF9C8 of `disc_july17/SLUS_207.72`) give these names:

- Applied: the instances `LobbyMan::mLobbyMan` (was D_004A3028), `BuddyMan::mBuddyMan` (D_004A3328) and
  `SharedLoginMan` (D_004A33D0), from "!mLobbyMan", "!mBuddyMan" and "!SharedLoginMan"; the class
  `cSharedLoginMan` (was tUnknownLoginState; retail's allocation tag); the unit `online/setupman`
  (0x264030-0x265880, from the "cSetupMan" allocation in its first function to sharedloginman).
- Not applied yet: `cSetupMan::mSetupMan` (D_004A33CC, still an int in the fe files) and its member functions;
  LobbyMan's `state` member (our Unknown00) and its values, named in asserts as awaiting_game,
  awaiting_quickmatch, requesting_quickmatch, ready, creating_account, editing_account, requesting_lost_account,
  requesting_lost_password, authenticating, selecting_persona, creating_persona, deleting_persona,
  selecting_room, creating_room, reporting_abuse, retrieving_news, retrieving_rank_list, finding_player (each
  value has to be mapped through the function that asserts it); `disconnected`, `numpersonas`, `max_personas`,
  `getnumrooms()`, `idx`, `NewsChannel`, `kConfigNews`, `nNewsChannels`; BuddyMan's `state` (idle, connecting).
  No assert names a file between lobbyman.cpp and setupman.cpp, so BuddyMan and the connection managers are
  taken to be in lobbyman.cpp.
