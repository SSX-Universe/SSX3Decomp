#ifndef INTERSECT_WORLDRIDER_H
#define INTERSECT_WORLDRIDER_H

#include "common.h"
#include "intersect/worldinttypes.h"
#include "intersect/riderspheretree.h"

// A rider's collision spheres used as a world intersection shape (PSP names and layout). Size 0x320.
class cWorldRider : public cWorldIntersectType {
public:
    cWorldRider(cRiderSphereTree* tree, bool isLow);
    ~cWorldRider();

    /* 0x60 */ cRiderSphereTree* st;
    /* 0x64 */ cRiderSphereTree* origSt;
    /* 0x70 */ cRiderSphereTree localTree;
};

#endif /* INTERSECT_WORLDRIDER_H */
