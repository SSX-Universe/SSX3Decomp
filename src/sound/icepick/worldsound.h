#ifndef SOUND_ICEPICK_WORLDSOUND_H
#define SOUND_ICEPICK_WORLDSOUND_H

#include "common.h"
#include "vector.h"

// One audio volume record. The records vary in size by Type (0: 0x1C bytes, 1 and 2: 0x30, 3: 0x18).
// No PSP name; only the leading words are known.
struct tUnknownAudioVolume {
    /* 0x0 */ int Type;
    /* 0x4 */ int Unknown04; // the trigger number GetAudioVolumeTriggers returns
};

// The data tInstanceAudio points to: a header, NumUnknown00 words, then NumVolumes volume records. No PSP name.
struct tUnknownAudioVolumeData {
    /* 0x0 */ int NumUnknown00;
    /* 0x4 */ int NumVolumes;
    /* 0x8 */ char Unknown08[1]; // the words, then the volume records
};

// An instance record's audio (size 0x18 in the PSP build, whose member names are lost).
struct tInstanceAudio {
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ tUnknownAudioVolumeData* Unknown10;
    /* 0x14 */ char Unknown14[0x4];
};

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
    void GetAudioVolumeTriggers(tInstanceRecord* instance, int& trigger0, int& trigger1, int& trigger2, int& trigger3);

    /* 0x000 */ cAudioOverlapList m_OverlapLists[2];
};

#endif /* SOUND_ICEPICK_WORLDSOUND_H */
