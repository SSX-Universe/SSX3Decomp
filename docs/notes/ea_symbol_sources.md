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
  sstqreqi.o), 0x3B8010 -> 0x3B8700 -> 0x3C2EC8 (a byte value: highpass or drylevel), 0x3B8120 (passes the stream's
  realcore handle to 0x3E0B28; candidate SNDSTRM_setgreedylevel), 0x3B8AD8, 0x3B8CC8 and 0x3B8D30 (voice controls
  over 0x3C4318, 0x3C5068, 0x3C5128), 0x3B5540 (calls SNDSYSI_100hzserver: timerservice or variabletimerservice),
  0x3B5860 / 0x3B5880 (wrap 0x3C3380 / 0x3C33E0; FIFA's Snd::DefaultMutexLockFn / UnlockFn, a later namespace).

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
- **realcore, shape, memcard**: the FIFA map lists these object by object; not compared yet.
- **DirtySock / lobby** (about 120 unplaced functions at 0x3E6FC8-0x3F6C40): none of these tables has them. The
  PS2 NFL Street tables in the same repo (`irx_symbols.tsv`, `online_symbols.tsv`) are the IRX modules and the
  DNAS/SSL code only.
