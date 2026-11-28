#ifndef SOUND_CROWDSYS_H
#define SOUND_CROWDSYS_H

#include "common.h"

// Crowd intensity levels. No enumerator names are known.
enum eCrowdIntensity {};

// The data for one intensity level. Neither its name nor its members are known; the size is the stride in
// cCrowdSys::CROWD_GetData.
struct tUnknownCrowdData {
    char Unknown00[0x54];
};

// The crowd sound system. Only what decompiled code uses is declared.
class cCrowdSys {
public:
    tUnknownCrowdData* CROWD_GetData(eCrowdIntensity intensity);

    /* 0x00 */ char Unknown00[0x1C];
    /* 0x1C */ tUnknownCrowdData CrowdData[1]; // the number of levels is not known
};

#endif /* SOUND_CROWDSYS_H */
