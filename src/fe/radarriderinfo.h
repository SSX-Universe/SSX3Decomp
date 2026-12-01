#ifndef FE_RADARRIDERINFO_H
#define FE_RADARRIDERINFO_H

#include "common.h"

// One rider's entry in a HUD radar table (July 17 linkonce name tRadarRiderInfo::Reset). Size 0x18; the
// big static initialiser func_002127E8 resets an array of them. No member names are known.
struct tRadarRiderInfo {
    void Reset();

    /* 0x00 */ int Unknown00; // 1 after Reset
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
};

#endif /* FE_RADARRIDERINFO_H */
