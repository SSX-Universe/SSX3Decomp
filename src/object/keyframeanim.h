#ifndef OBJECT_KEYFRAMEANIM_H
#define OBJECT_KEYFRAMEANIM_H

#include "common.h"

struct tAnimRecord;

// The current values of one keyframed animation (names from the PSP build). Size 0x88; the retail vtable is
// at 0x00490AF0.
class cAnimFrame {
public:
    virtual ~cAnimFrame();

    /* 0x00 */ char Unknown00[0x40]; // cAnimFrameState base
    /* 0x40 */ const tAnimRecord* AnimRecord;
    /* 0x44 */ float Vals[16];
    // vtable pointer at 0x84
};

#endif /* OBJECT_KEYFRAMEANIM_H */
