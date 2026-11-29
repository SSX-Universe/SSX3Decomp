#ifndef SOUND_MUSICSYS_H
#define SOUND_MUSICSYS_H

#include "common.h"

class cMusicSys;

// The object cMusicSys keeps at 0x408 (no known name).
struct tUnknownMusicStream {
    // Copies the system's delay settings into the stream (sound/musicsys).
    void func_002B2850(cMusicSys* sys);
    int func_002B2488(); // the stream's handle
};

// The music system: cSSXAudio's base at 0x118 (see docs/notes/musicsys.md). Only the members used by decompiled
// code are declared. Not in the PSP debug build.
class cMusicSys {
public:
    char* MUSIC_SongName(); // the name of the current song
    void MUSIC_SetDelay();
    int MUSIC_GetStreamHandle(); // -1 without a stream

    /* 0x000 */ char Unknown000[0x124];
    /* 0x124 */ char SongNames[65][11];
    /* 0x3F0 */ int CurrentSong;
    /* 0x3F4 */ char Unknown3F4[0x14];
    /* 0x408 */ tUnknownMusicStream* Unknown408;
};

#endif /* SOUND_MUSICSYS_H */
