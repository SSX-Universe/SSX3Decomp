#ifndef CAMERA_CAMERATARGET_H
#define CAMERA_CAMERATARGET_H

#include "common.h"
#include "vector.h"

class cRider;

// What a camera follows. The virtual order is the PSP build's; only the slots used by decompiled code are
// named.
class cCameraTarget {
public:
    virtual t4Vector getPosition();
    virtual void unknownSlot2(); // getRotation in the PSP build
    virtual t4Vector getVelocity();
    virtual void unknownSlot4(); // getFront in the PSP build, and so on in its method order
    virtual void unknownSlot5(); // getSide
    virtual void unknownSlot6(); // getUp
    virtual void unknownSlot7(); // getLean
    virtual void unknownSlot8(); // getNormal
    virtual t4Vector getLastGroundNormal();
    virtual void unknownSlot10(); // getHandplantSplineTangent
    virtual void unknownSlot11(); // getHandplantTarget
    virtual void unknownSlot12(); // getTotalAirTime
    virtual void unknownSlot13(); // getRemainingAirTime
    virtual void unknownSlot14(); // getApexPos
    virtual void unknownSlot15(); // getApexTime
    virtual void unknownSlot16(); // getHalfPipeNormal
    virtual float getBoostWarp(); // slot 17
    // vtable pointer at 0x0
};

// What a rider camera follows. Only the members used by decompiled code are declared.
class cRiderCameraTarget : public cCameraTarget {
public:
    void setRider(cRider* rider) { Rider = rider; }
    cRider* getRider() { return Rider; }

    /* 0x04 */ cRider* Rider;
};

#endif /* CAMERA_CAMERATARGET_H */
