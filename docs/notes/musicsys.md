# sound/musicsys: cMusicSys

The PSP build has no cMusicSys, so the PS2 unit (85 functions, all still `func_`) has to be named from the
prototypes. What is known so far:

## Class layout
- The July 17 prototype's linkonce vtables are `_vt$9cMusicSys`, `_vt$9cMusicSys$12cBankManager`,
  `_vt$9cMusicSys$9cSoundSys` and `_vt$9cSSXAudio$9cMusicSys`. So cSSXAudio derives from cMusicSys (a
  non-primary base), and cMusicSys has cBankManager and cSoundSys as (virtual) bases. cMusicSys's own vtable
  has a single slot, the destructor.
- In retail, the cMusicSys base sits at cSSXAudio+0x118: cFEStateRequestLine::getSongTitle/getSongArtist pass
  `bxAudio() + 0x118` as `this` to func_002B40F0/func_002B4120. Its first word is the virtual-base pointer
  to cBankManager, which is what `cSSXAudio::Unknown118` (`(*Unknown118)->BANK_...`) really is.
- cSSXAudio::SetMode calls cSoundSys::SetMode directly through that chain ([this+0x118], then [+0], then
  [+0x1D8]) and stores the mode at 0x62B0 when it returns SUCCESS. Declaring the hierarchy is the way to
  match it.

## Members (from the prototype asserts, offsets from retail)
- `mNumSongs`; `mBasePath[MUSIC_PATHLEN]`; `mSongConfigurations[]` (each has `mNumBankData < MUSIC_MAXLOOPFILES`).
- `mDisplaySongName[][MUSIC_TITLELEN]` at 0x934 and `mDisplaySongArtist[][MUSIC_ARTISTLEN]` at 0x2234 (both
  100-byte rows); `mDisplaySongAlbum[][MUSIC_ALBUMLEN]` after them.
- 0x3F0: the current song index. func_002B40F0(index) / func_002B4120(index) return the title / artist row of
  `index`, or of the current song when index < 0 (0 when there is none).

## Names from linkonce sections (inline in the header; short ones are ambiguous to place)
IsSongPlaying, SetShortcut(int), GetOnShortcut, MUSIC_SetDelay, MUSIC_GetCurrentSongNum, MUSIC_Current,
MUSIC_GetDefaultActiveMap, MUSIC_StoreDefaultActiveMap, MUSIC_GetNumActiveSongs, MUSIC_GetNumFESongs,
MUSIC_GetNumSongs, MUSIC_GetStreamHandle, MUSIC_SongName, MUSIC_LoopName (PS2 demo). The global is `gMusicSys`
(assert `gMusicSys->GetMPFFile() != NULL`).
