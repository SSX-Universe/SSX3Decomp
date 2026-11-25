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

    void setScale(float lengthScale, float widthScale);

    /* 0x000 */ char Unknown000[0x2C];
    /* 0x02C */ tPose* SkelPoses;
    /* 0x030 */ char Unknown030[0x110];
    /* 0x140 */ t4Vector ScaleVect;
};

#endif /* ANIMATION_ANIMMODEL_H */
