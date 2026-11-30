#ifndef BE_BEPROFILELIB_H
#define BE_BEPROFILELIB_H

#include "common.h"

// One of a character's equipped items (no source name). Size 0x4.
struct tUnknownProfileItem {
    /* 0x0 */ short mId;
    /* 0x2 */ short Unknown02;
};

// A character's career record (the name comes from func_0019FBE0's mangled signature); only what decompiled
// code uses is declared.
class cBEProfileLib {
public:
    /* 0x000 */ char Unknown000[0x288];
    /* 0x288 */ short* Unknown288; // for each item category, an index into mItems, or below 0
    /* 0x28C */ int mNumItems;
    /* 0x290 */ tUnknownProfileItem mItems[1];
};

#endif /* BE_BEPROFILELIB_H */
