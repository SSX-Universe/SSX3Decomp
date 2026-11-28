#ifndef SOUND_MUSICSYS_H
#define SOUND_MUSICSYS_H

#include "common.h"

class cMusicSys;

// The object cMusicSys keeps at 0x408 (no known name).
struct tUnknownMusicStream {
    // Copies the system's delay settings into the stream (sound/musicsys).
    void func_002B2850(cMusicSys* sys);
};

// The music system. Only what decompiled code uses is declared.
class cMusicSys {
public:
    void MUSIC_SetDelay();

    /* 0x000 */ char Unknown000[0x408];
    /* 0x408 */ tUnknownMusicStream* Unknown408;
};

#endif /* SOUND_MUSICSYS_H */
