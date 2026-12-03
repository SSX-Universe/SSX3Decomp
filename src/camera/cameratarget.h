#ifndef CAMERA_CAMERATARGET_H
#define CAMERA_CAMERATARGET_H

#pragma interface

#include "common.h"
#include "vector.h"
#include "util/surfprop.h"

class cRider;

// What a camera follows. The virtual order is the PSP build's; only the slots used by decompiled code are
// named.
class cCameraTarget {
public:
    virtual t4Vector getPosition();
    virtual void unknownSlot2(); // getRotation in the PSP build
    virtual t4Vector getVelocity();
    virtual t4Vector getFront(); // slot 4; the following slots are in the PSP method order too
    virtual void unknownSlot5(); // getSide
    virtual void unknownSlot6(); // getUp
    virtual void unknownSlot7(); // getLean
    virtual void unknownSlot8(); // getNormal
    virtual t4Vector getLastGroundNormal();
    virtual const t4Vector& getHandplantSplineTangent(); // slot 10 (PSP name)
    virtual void unknownSlot11(); // getHandplantTarget
    virtual float getTotalAirTime(); // slot 12 (PSP name)
    virtual void unknownSlot13(); // getRemainingAirTime
    virtual void unknownSlot14(); // getApexPos
    virtual void unknownSlot15(); // getApexTime
    virtual const t4Vector& getHalfPipeNormal(); // slot 16 (PSP name)
    virtual float getBoostWarp(); // slot 17
    virtual float getCrouch();
    virtual bool isAirPredictorDone();
    virtual eSurfaceType getSurfaceType(); // slot 20
    virtual float getVerticalJump();
    virtual bool didPop();
    virtual float getLandingAngle();
    virtual bool isRidingFlexRail(); // slot 24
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
