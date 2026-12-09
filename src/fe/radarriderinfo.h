#ifndef FE_RADARRIDERINFO_H
#define FE_RADARRIDERINFO_H

#pragma interface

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


// Out-of-line copies in inline/radarriderinfo_21CB70 (#pragma implementation).

inline void tRadarRiderInfo::Reset()
{
    Unknown00 = 1;
    Unknown04 = 0;
    Unknown08 = 0;
    Unknown0C = 0;
    Unknown10 = 0;
    Unknown14 = 0;
}

#endif /* FE_RADARRIDERINFO_H */
