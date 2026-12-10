#ifndef FE_RADARRIDERINFO_H
#define FE_RADARRIDERINFO_H

#pragma interface

#include "common.h"

// One rider's entry in a HUD radar table (July 17 linkonce name tRadarRiderInfo::Reset). Size 0x18; the
// big static initialiser func_002127E8 resets an array of them. No member names are known.
struct tRadarRiderInfo {
    tRadarRiderInfo() { Reset(); } // retail's array constructor loop (func_002127E8) calls the out-of-line Reset
    void Reset();

    /* 0x00 */ int Unknown00; // 1 after Reset
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
};


class cTextureElement;

// A tracker icon (unnamed; the table D_004C8C58[11] is built by func_002127E8): func_0020EB50 looks the elements
// up from the hash names.
struct tUnknownRadarIcon {
    /* 0x0 */ unsigned int Unknown00; // hash name
    /* 0x4 */ float Unknown04;        // width
    /* 0x8 */ float Unknown08;        // height
    /* 0xC */ cTextureElement* Unknown0C;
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
