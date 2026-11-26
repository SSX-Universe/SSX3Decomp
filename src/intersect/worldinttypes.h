#ifndef INTERSECT_WORLDINTTYPES_H
#define INTERSECT_WORLDINTTYPES_H

#include "common.h"

enum tIntPrecision {
    kIntPrecision_Low = 0,
    kIntPrecision_Med = 1,
    kIntPrecision_High = 2,
};

// The base of a world object's intersection shape (names from the PSP build). Size 0x60. Only the members
// used by decompiled code are declared.
class cWorldIntersectType {
public:
    /* 0x00 */ tIntPrecision mPrecision;
    /* 0x04 */ bool isTransformed;
    /* 0x08 */ char Unknown08[0x58];
};

#endif /* INTERSECT_WORLDINTTYPES_H */
