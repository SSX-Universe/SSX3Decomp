#ifndef CAMERA_CAMERATARGET_H
#define CAMERA_CAMERATARGET_H

#include "common.h"

class cRider;

// What a rider camera follows. Only the members used by decompiled code are declared.
class cRiderCameraTarget {
public:
    void setRider(cRider* rider) { Rider = rider; }
    cRider* getRider() { return Rider; }

    /* 0x00 */ char Unknown00[4]; // cCameraTarget base
    /* 0x04 */ cRider* Rider;
};

#endif /* CAMERA_CAMERATARGET_H */
