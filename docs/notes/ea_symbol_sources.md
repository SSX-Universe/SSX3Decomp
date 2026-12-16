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

## SND software effect globals (snd/mix/sfxrevc, applied 2026-12-17)

From FIFA 2005's GC map (`sfxrevc.o`, ~/ssx3-manager-tools/earefs/fifa_z.map) and the MOH Frontline decomp
(kyleckroeger/moh-frontline-decomp, src/ea/sfxrevc.c and smix_restorefx2.c, whose names agree with FIFA's wherever
both have one). Each was matched by use in the same functions (SNDMIXI_initfx, MIX_initreverb = MOH's
SNDMIXI_initfx2, SNDMIXI_restorefx2), and SSX 3 has them in FIFA's relative layout:

| SSX 3 address | Was | Now | Evidence |
|---|---|---|---|
| 0x00515D40 | sndfxdesc | `pheaderinfo` | FIFA bss +0x00; initfx sets it to &filehead; restorefx2 reads its count |
| 0x00515D44 | sndfxnodes | `pfilterlist` | FIFA +0x04; the filters, restored and freed in restorefx2 |
| 0x00515D48 | sndfxoutputs | `phead` | FIFA +0x08; 7-entry alloc in initfx, six entries cleared then freed |
| 0x00515D4C | sndfxwork | `plisthead` | FIFA +0x0C; initfx `plisthead = modlist` |
| 0x00515D50 | sndfxtables | `pconhead` | FIFA +0x10; initfx `pconhead = conlist` |
| 0x00515D54 | sndfxcount | `lastoutputchannels` | FIFA +0x14; `lastoutputchannels = validstructoutputs` in initfx2 |
| 0x00515D58 | sndfxlayout | `validstructoutputs` | FIFA +0x18; the chosen channel layout |
| 0x00515D80 | sndfxsend | `sndfx` | FIFA +0x1C (GC's is 0x784 bytes, ours 0x1804); the send buffer |
| 0x005175C0 | sndfxheader | `filehead` | FIFA 0x38 bytes; the copied header |
| 0x005175C8 | sndfxheaderdata | (removed) | filehead + 8, now `filehead.Counts[...]` |
| 0x005175F8 | sndfxbufa | `modlist` | FIFA right after filehead; set in initfx2 |
| 0x005175FC | sndfxbufb | `conlist` | FIFA next; set in initfx2 |
| 0x0044E260 | sndoutputcover | `tablecopyto` | FIFA .data, 0x510 bytes = [6][6][6][6], first in the file |
| 0x0044E770 | sndchannelmap | `mapchannel` | FIFA .data 0xD8 = [6][6][6]; MOH's mapchannel |
| 0x0044E848 | sndfxtypesize | `filtersizetable` | FIFA/MOH; state size by filter type |
| 0x0044E870 | sndfxrecordsize | `filtermodsizetable` | FIFA/MOH; module record size by type |
| 0x0044E898 | sndfxinited | `SNDMIXfxv2inited` | FIFA/MOH; the init flag |

The local typedef tFxHeader is now `MIXFXFILTHEADER` (TW07 PS3 sfxrevc.cpp's MIX_initreverb local
`MIXFXFILTHEADER* pMixFxFiltHeader`). Still descriptive: `sndfxnumrecords` (0x00517600, FIFA has an unnamed 4-byte
static at the same place after conlist; TW07 keeps the count per bus) and the tFxSend type. With these names
SNDMIXI_restorefx2 matched (its `%hi` register order follows the names' GCSE hash).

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

## SND core, second pass (applied 2026-12-07)

Sources: the PSP debug map's `libsndd.a` objects (SSX On Tour, SND 9.06: every function with its object file),
FIFA 2005's `libsndgcz.a` map, and the NASCAR 2005 / MoH European Assault / GoldenEye symbol tables (statics
included). Each name below is in at least one of them, lies between the same named neighbours as there, and
was checked against what the function calls and who calls it.

| Address | Name | Object | Check |
|---|---|---|---|
| 0x3B5440 | SNDSYS_inited | ssysinit (FIFA, after SNDSYS_restore) | returns the system's inited byte |
| 0x3B5450-0x3B5478 | SNDREAL_systemtask, SNDREAL_abortmsg, SNDSYS_vectortoreal | ssysreal (FIFA, this order) | vectortoreal stores abortmsg as the abort vector, gives systemtask to SYNCTASK_add and SNDREAL_exithandler to REAL_addexit; systemtask calls SNDSYS_service |
| 0x3B54E0, 0x3B5540 | SNDSYSI_variabletimerservice, SNDSYSI_timerservice | sserver (PSP: this order, before SNDSYSI_100hzserver) | the first walks the client list when the counter changed (same as the PSP code); the second takes a rate and calls SNDSYSI_100hzserver until it has caught up |
| 0x3B5860, 0x3B5880 | Snd::DefaultMutexLockFn, DefaultMutexUnlockFn | sserver (FIFA, NASCAR, PSP: between 100hzserver and entercritical) | call SNDI_mutexlock / SNDI_mutexunlock |
| 0x3B5B20 | SNDmemlimits | NASCAR | SNDPLATFORM_memlimits inside the critical section; cPS2SoundManager::SetSoundMemLoadLimits calls it |
| 0x3B5BA0-0x3B5E98 | SNDMEMI_constrain, init, restore, allocz, free | smemman (this order) | SNDSYSI_init calls init, SNDSYS_restore calls restore, allocz calls constrain; the PSP's SNDPKTPLAY_stop frees with SNDMEMI_free where ours calls 0x3B5E98 |
| 0x3B5F98 | SNDBANKI_userdatacallback | sbadd, before SNDbankadd | calls each user-data client for each of a patch's entries |
| 0x3B6670 | SNDBANK_patchinfo | NASCAR | SNDBANKI_valid, SNDBANKI_getppatch, SNDI_patchtohdr |
| 0x3B6820 | SNDBANK_play | sbplay | SNDBANKI_valid, getppatch, playpatch (the PSP's calls) |
| 0x3B7DE8, 0x3B7E10 | SNDSTRM_queuerequestid, SNDSTRM_queuemem | sstqreqi (FIFA); NASCAR | SNDSTRMI_queue with type 2 and an id, and with type 1 and a pointer plus offset (queuefile is type 0) |
| 0x3B8AD8 | SNDtimeremaining | stimerem | SNDVOICEI_get, SNDPLATFORM_getcurframe, iSNDpatchkey (the PSP's calls) |
| 0x3B8DE8-0x3B98C0 | SNDI_midiupdatefade, midiseqover, midiparsenoteon, midiparsenoteoff, midiparsecontrol, midiparsepitchbend, midiprocesstick, midiserver, SNDmidiinit, SNDmidirestore, SNDmidistopall | smidi (NASCAR: the same eleven between SNDI_midigetseqindex and SNDseqstop) | noteon plays a patch, control sets volume and 3D position, processtick calls the five parsers, midiserver calls updatefade and processtick, init / restore add and remove the 100 Hz client (cMidiSys's constructor and destructor call them) |
| 0x3BA078-0x3BA550 | SNDVOICEI_isreserved, alloc, free | salloc, before SNDVOICEI_get | alloc calls isreserved and SNDstop |
| 0x3BA7B0 | iSNDcalcvol | slib | works a voice's volume out; SNDvol, SNDmastervol and the 100 Hz server call it |
| 0x3BAAC0 | SNDI_parsetimbre | stpparse | (void**, header) as SNDbankremove calls it |
| 0x3BB0C8, 0x3BB140 | SNDBANKI_findfreekey, SNDBANKI_playtimbre | stagpat, before SNDBANKI_playpatch | playtimbre calls SNDVOICEI_alloc, iSNDcalcpitch, SNDI_calcfxlevel, iSNDcalcvol |
| 0x3BB820 | SNDI_patchtohdr | spat2hdr (FIFA) | SNDSTRMI_parseheader and SNDBANK_patchinfo call it |
| 0x3BC000-0x3BC530 | SNDI_equalpower, precalcaztospkrvol, aztospkrvol, freespkrtable | satospkr (this order) | equalpower takes three ints (FIFA's signature); SNDSYSI_init calls precalc, SNDSYS_restore calls freespkrtable |
| 0x3BC570 | SNDI_pantoazimuth | spantoaz | table lookup; the MIDI control parser calls it |
| 0x3BC588, 0x3BC5C8 | SNDI_randomseed, iSNDrandom | srandom | SNDSYSI_init seeds with the options' randomseed |
| 0x3BC6B8 | SNDpitchbend | MoH, GoldenEye | iSNDcalcpitch and SNDPLATFORM_setpitch; the MIDI pitch-bend parser calls it |
| 0x3BC770, 0x3BC840 | SNDI_sin, SNDI_cos | SNDI_sin, SNDI_cos | Taylor series with 1/6 first (sine) and 1/2 first (cosine) |
| 0x3BC910 | SNDREAL_exithandler | sexithndl | the function SNDSYS_vectortoreal gives REAL_addexit |
| 0x3C6018-0x3C60E0 | iSNDserveraddclient, iSNDserverremoveclient, SNDSYS_service | ssysserv (this order) | SNDSTRMI_create adds and SNDSTRM_destroy removes a client; service calls each client |
| 0x3C6500, 0x3C6540 | SNDBANKI_alloc, SNDBANKI_getppatch | sballoc (this order) | SNDbankadd calls alloc |
| 0x3C6580-0x3C7080 | SNDPKTPLAYI_gethighchannel, SNDPKTPLAY_start, submit, submitspace, framesoutstanding, purge, destroy, SNDPKTPLAYI_get, freeframes, flushcallbackdata | spktplay (FIFA's order) | SNDPKTPLAY_stop calls flushcallbackdata, purge and SNDMEMI_free as on the PSP; destroy calls SNDPLATFORM_packetplaydestroy |
| 0x3C72A0 | randrange | srrange | scales iSNDrandom by its argument |
| 0x3C72F8, 0x3C7388 | SNDI_getb, SNDI_gettag | sgetdata, sgettag | gettag calls getb; parsetimbre and patchtohdr call gettag |
| platform | SNDPLATFORM_getvoicerange (0x3C0C18), init (0x3C1B80), restore (0x3C2268), iSNDserve (0x3C2438), setvol (0x3C2A50), set3dpos (0x3C38E0), SNDI_mutexalloc / free / lock / unlock (0x3C3300-0x3C33E0), playtimbre (0x3C3EE0), getcurframe (0x3C4318), memlimits (0x3C4E50), packetplaydestroy (0x3CE1A8), packetplay (0x3CE1B0) | snddrv | by caller: SNDSYSI_init / SNDSYS_restore, the 100 Hz server, SNDvol, SND3dpos, SNDBANKI_playtimbre, SNDtimeremaining, SNDmemlimits, SNDPKTPLAY_start / destroy |

Files: the named functions went into units named after their objects where they lie together (ssysreal,
susercb, smemman, sbplay, sstqreqi, stimerem, salloc, slib, sclcptch, spatkey, stpparse, stagpat, satospkr,
spantoaz, srandom, SNDI_sin, SNDI_cos, sexithndl, ssysserv, sballoc, srrange, sgetdata, sgettag) or onto the
unit they lie against (ssysinit, sserver, sbadd, spktplay). The platform functions (snddrv) stay unplaced: the
PS2 driver's file layout isn't in any table.

Candidates not applied:

- 0x3C6380 / 0x3C64A8 are `iSNDmulu64` / `iSNDdivu64` (FIFA smath64: a 32x32 product and its division); the
  header's 64-bit type has to become `SINT64` first for the mangled name.
- 0x3B5F60 (returns 0 unless inited, else a platform value) may be `SNDMEM_gethighwater`; 0x3B8700 / 0x3B8010
  may be `SNDCTRL_drylevel` / `SNDSTRM_drylevel` and 0x3C2EC8 `SNDPLATFORM_setdrylevel`; 0x3C3250
  `SNDPLATFORM_highpass`; 0x3C4B70 / 0x3C4D78 `SNDPLATFORM_memalloc` / `memfree`; 0x3CE378
  `SNDPKTPLAYI_voicetopackethandle`; 0x3B8218-0x3B84E0 the `seffect` functions. Each needs its asm read.
- 0x3C19A8 is the driver thread (calls the two timer services); the tables' `SNDDRV_*` names are the GameCube
  and PSP drivers', so the PS2 driver's statics stay unnamed.
- 0x3C52F8-0x3C5FD0 are the Snd::System front end over SNDSYS_getopts / setopts (2026-12-11): names, enums and
  parameter names from the PSP DWARF, member order and the namespace from the NASCAR / GoldenEye tables (include/sndsystem.h).
  The 8-byte stubs 0x3C5AA0-0x3C5AB8 and 0x3C5BF0 are left unnamed (SetCompatibilityLevel, SetSse and SetSndInitsAram are
  candidates, order not proven).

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


0x3E6240 is `MEMSYS_validaddress` (FIFA 2005's `librealsystemz.a` `validadr.cpp.obj`, in the same cluster as
our MEM_crc16, MEM_clear, MEM_move and SORT_shell). It tests the PS2 address ranges and memvalid calls it. It
replaces `_CheatParseHex`, from the false lobbycheat size match. The asm at 0x2E7240 is now three units,
realcore/system/cmn/validadr, crc and ssort (FIFA 2005's object names).

## DirtySock buddy API (2026-12-07)

Burnout 3's symbol table has `libdirtysock.a buddyapi.o`. SSX 3's copy is the run 0x3EFE20-0x3F2220, between
lobbyutf8's neighbours and cryptmd5, now the unit `dirtysock/buddyapi`. Named by order, size and the arguments
BuddyMan passes: `_BuddyApiProd`, `_BuddyApiPrintfCode`, `_BuddyApiDebug`, `_BuddyApiTransact`, and the public
`BuddyApiCreate`, `Destroy`, `Config`, `Connect`, `Disconnect` (sends 'DISC'), `Flush` (empties the roster),
`Roster`, `RosterList`, `Add`, `Del`, `Find`, `PresInit`, `PresSame`, `PresDiff`, `PresSend`, `Send`, `Recv`,
`Update`. Five more by order and behaviour: `_BuddyApiTruncUsername` (cuts at '@' and '/'), `_BuddyApiRecv`
(the 'RECV' handler), `_BuddyApiPresRecv` (the 'PGET' handler), `_BuddyApiPresSend` (sends 'PSET') and
`_BuddyApiSetCallback` (fills a request slot). Three are still unnamed (see docs/unnamed_symbols.md): SSX 3's
2003 copy has fewer functions than Burnout 3's, so place alone doesn't settle them. The three functions before the unit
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
- Applied with the unit's decompilation (2026-12-07): `cSetupMan::mSetupMan` (was D_004A33CC).
- Not applied yet: LobbyMan's `state` member (our Unknown00) and its values, named in asserts as awaiting_game,
  awaiting_quickmatch, requesting_quickmatch, ready, creating_account, editing_account, requesting_lost_account,
  requesting_lost_password, authenticating, selecting_persona, creating_persona, deleting_persona,
  selecting_room, creating_room, reporting_abuse, retrieving_news, retrieving_rank_list, finding_player (each
  value has to be mapped through the function that asserts it); `disconnected`, `numpersonas`, `max_personas`,
  `getnumrooms()`, `idx`, `NewsChannel`, `kConfigNews`, `nNewsChannels`; BuddyMan's `state` (idle, connecting).
  No assert names a file between lobbyman.cpp and setupman.cpp, so BuddyMan and the connection managers are
  taken to be in lobbyman.cpp.

## RCMP movie library (applied 2026-12-08)

The RCMP asm segment (0x3ADDC0-0x3B11E8) was carved into 84 `_UnknownLib` units. Names applied from the NASCAR 2005
symbol table, each checked against the PS2 body:

- `RCMP::rcmp_sys` (was `D_00509430`): the library system object; memory callbacks at 0x0-0x8, vtable at 0xC.
- `RCMP_SYSTEM::RCMP_SYSTEM()` 0x3B0410 (sets the RCMP_SYSTEM vtable at 0xC).
- `DECODER::DECODER(const CODEC_IDATA*)` 0x3B0430 (default-constructs the CODEC_IDATA at 0x4, then copies the
  argument into it) and `DECODER::~DECODER()` 0x3B04A0 (calls FreeChosenCodec, frees through rcmp_sys).
- `DECODER::ChooseCodec(CODEC*, CHUNK*)` 0x3B04F8, `FreeChosenCodec()` 0x3B0538 (deleting-dtor call on the codec
  at 0x14), `GetChunk()` 0x3B06B0 (returns the cached chunk at 0x0, or calls the CODEC_IDATA get-chunk callback),
  `ReleaseChunk(CHUNK*)` 0x3B06F8 (calls the release callback).
- `CODEC_IDATA::CODEC_IDATA()` 0x3B0738, `CODEC_IDATA(STREAMER*, get-chunk fn, release fn, unsigned)` 0x3B0758,
  `CHUNK::CHUNK()` 0x3B0720.

Still unnamed: 0x3B0580 and 0x3B05C0 forward to the chosen codec's virtuals at +0x20 (returns a pointer) and +0x28
(returns a float); they are probably `GetFrame(unsigned)` and `GetCurrentFrameNumber()`, but NASCAR's order differs, so
they wait for evidence. 0x3B0600 is a larger DECODER method that gets a chunk when no codec is chosen. July 17's
linkonce names (`AV_MS_TIMER::Update`, `VIDEO_DRIVER::CompleteDraw`, the DECODER and PS2_SONY_CODEC_INTERNAL operator
new/delete overloads) are the other source for this library.
