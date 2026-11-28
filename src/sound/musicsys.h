#ifndef SOUND_MUSICSYS_H
#define SOUND_MUSICSYS_H

#include "common.h"

// The music system. Only the members used by decompiled code are declared. Not in the PSP debug build.
class cMusicSys {
public:
    char* MUSIC_SongName(); // the name of the current song

    /* 0x000 */ char Unknown000[0x124];
    /* 0x124 */ char SongNames[65][11];
    /* 0x3F0 */ int CurrentSong;
};

#endif /* SOUND_MUSICSYS_H */
