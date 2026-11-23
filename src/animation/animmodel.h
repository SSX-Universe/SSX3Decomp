#ifndef ANIMATION_ANIMMODEL_H
#define ANIMATION_ANIMMODEL_H

#include "common.h"
#include "vector.h"

// A bone's pose: position, then rotation (a quaternion, not declared yet). Size 0x20.
struct tPose {
    /* 0x00 */ t4Vector P;
    /* 0x10 */ t4Vector Q;
};

// An animated skeletal model. Same offsets as the PSP build so far. Only the members used by decompiled code
// are declared.
class cAnimModel {
public:
    tPose* getSkelPose() { return SkelPoses; }

    /* 0x00 */ char Unknown00[0x2C];
    /* 0x2C */ tPose* SkelPoses;
};

#endif /* ANIMATION_ANIMMODEL_H */
