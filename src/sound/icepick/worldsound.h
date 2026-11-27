#ifndef SOUND_ICEPICK_WORLDSOUND_H
#define SOUND_ICEPICK_WORLDSOUND_H

#include "common.h"
#include "vector.h"

class tInstanceAudio;

// The audio instances overlapping a viewport. Size 0x120 (names from the PSP build).
class cAudioOverlapList {
public:
    cAudioOverlapList()
    {
        numoverlaps = 0;
        lastposition = t4Vector::Zero;
    }

    /* 0x000 */ int numoverlaps;
    /* 0x004 */ tInstanceAudio* overlaps[64];
    /* 0x104 */ char Unknown104[0xC];
    /* 0x110 */ t4Vector lastposition;
};

// The world's audio emitters. On the PS2 the overlap lists start at offset 0 (the PSP build puts 0xF0 bytes of
// file names first). Only the members used by decompiled code are declared.
struct tInstanceRecord;

class cWorldSound {
public:
    cWorldSound(bool dynamicMode);
    void GetAudioVolumeTriggers(tInstanceRecord* instance, int& a, int& b, int& c, int& d);

    /* 0x000 */ cAudioOverlapList m_OverlapLists[2];
};

#endif /* SOUND_ICEPICK_WORLDSOUND_H */
