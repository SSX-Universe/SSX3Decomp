#ifndef SOUND_ICEPICK_WORLDSOUND_H
#define SOUND_ICEPICK_WORLDSOUND_H

#include "common.h"
#include "vector.h"

class tInstanceAudio;

// The zero vector (t4vect::Zero in the original; unnamed so far).
extern t4Vector D_004FF120;

// The audio instances overlapping a viewport. Size 0x120 (names from the PSP build).
class cAudioOverlapList {
public:
    cAudioOverlapList()
    {
        numoverlaps = 0;
        lastposition = D_004FF120;
    }

    /* 0x000 */ int numoverlaps;
    /* 0x004 */ tInstanceAudio* overlaps[64];
    /* 0x104 */ char Unknown104[0xC];
    /* 0x110 */ t4Vector lastposition;
};

// The world's audio emitters. On the PS2 the overlap lists start at offset 0 (the PSP build puts 0xF0 bytes of
// file names first). Only the members used by decompiled code are declared.
class cWorldSound {
public:
    cWorldSound(bool dynamicMode);

    /* 0x000 */ cAudioOverlapList m_OverlapLists[2];
};

#endif /* SOUND_ICEPICK_WORLDSOUND_H */
