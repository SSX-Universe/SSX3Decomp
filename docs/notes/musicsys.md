# sound/musicsys: cMusicSys

The PSP build has no cMusicSys, so the PS2 unit (85 functions, most still `func_`) has to be named from the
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

## Members named from July 17 (2026-12-08)
The July 17 asserts read the same offsets as retail up to 0x420: `mBasePath` 0x104 (`strlen < MUSIC_PATHLEN`, 32),
`mNumSongs` 0x3E4 (the loader's counter), `mNumActiveSongs` 0x3E8 (asserted 0 when the 64-bit mask at 0x3F8 is
empty), `mSongConfigurations[]` 0x4, and `cSongConfiguration::mNumBankData` 0x40. 0x3EC counts the ADDTOFE songs
and is named `mNumFESongs` after the MUSIC_GetNumFESongs linkonce. The other cSongConfiguration members take
the music.inf key each one is read from (mBeatsPerMeasure, mDelayCount, mBPM, ...). The display rows sit at 0xA38
in July 17 (0x934 in retail), so the offsets past 0x420 differ.

## Names from linkonce sections (inline in the header; short ones are ambiguous to place)
IsSongPlaying, SetShortcut(int), GetOnShortcut, MUSIC_SetDelay, MUSIC_GetCurrentSongNum, MUSIC_Current,
MUSIC_GetDefaultActiveMap, MUSIC_StoreDefaultActiveMap, MUSIC_GetNumActiveSongs, MUSIC_GetNumFESongs,
MUSIC_GetNumSongs, MUSIC_GetStreamHandle, MUSIC_SongName, MUSIC_LoopName (PS2 demo). The global is `gMusicSys`
(assert `gMusicSys->GetMPFFile() != NULL`).

## Layout used by the decompiled code (src/sound/musicsys.h)
- cMusicSys: 0x0 virtual-base pointer; 0x4 `Songs[64]` (pointers to song configurations, indexed by the current
  song in func_002B4908); 0x124 `SongNames[64][11]`; 0x3E8 the number of played songs and 0x3F8 their 64-bit mask
  (func_002B3FE8); 0x408 the stream object; 0x420 `SongGroups[64][5]` and 0x920 `GroupPlayCounts[5]`; 0x934,
  0x2234, 0x3B34 the display title, artist and album rows (100 bytes each, 64 songs); 0x5438 an ASYNCFILE handle;
  0x5440 the vtable pointer. It calls its own vtable slots at +0x8 and +0x18.
- tUnknownMusicStream (the object at 0x408): its first word points to a song configuration; 0x90 of that is a
  tempo in beats per minute (func_002B2690 returns 60.0f / tempo * 1000.0f, a beat in ms).
- func_002B3A98 / func_002B4978 are matched but still free functions on a void* (declared in sound/ssxaudio.h);
  they look like cMusicSys members and can move into the class with a later edit there.
- Song configurations are cSongConfiguration (the July 17 prototype's _vt$18cSongConfiguration; retail vtable
  0x483980). The stream object is still tUnknownMusicStream; retail allocates it with the tag "SongInstance".
- The monitor callbacks are cMusicSys members converted to cController member pointers. The retail constants
  have a delta of 0x118 (cMusicSys inside cSSXAudio), so musicsys.cpp converts through tUnknownMusicOwner.
- gMusicSys is 0x4A37EC (the prototype asserts name it).
