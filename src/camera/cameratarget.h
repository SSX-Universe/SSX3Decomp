#ifndef CAMERA_CAMERATARGET_H
#define CAMERA_CAMERATARGET_H

#pragma interface

#include "common.h"
#include "vector.h"
#include "util/surfprop.h"

class cRider;

// What a camera follows. Names and virtual order from the PSP build.
class cCameraTarget {
public:
    virtual t4Vector getPosition() const;
    virtual t4Vector getRotation() const;
    virtual t4Vector getVelocity() const;
    virtual t4Vector getFront() const; // slot 4
    virtual t4Vector getSide() const;
    virtual t4Vector getUp() const;
    virtual float getLean() const;
    virtual t4Vector getNormal() const;
    virtual t4Vector getLastGroundNormal() const;
    virtual const t4Vector& getHandplantSplineTangent() const; // slot 10
    virtual const t4Vector& getHandplantTarget() const;
    virtual float getTotalAirTime() const; // slot 12
    virtual float getRemainingAirTime() const;
    virtual const t4Vector& getApexPos() const;
    virtual float getApexTime() const;
    virtual const t4Vector& getHalfPipeNormal() const; // slot 16
    virtual float getBoostWarp() const; // slot 17
    virtual float getCrouch() const;
    virtual bool isAirPredictorDone() const;
    virtual eSurfaceType getSurfaceType() const; // slot 20
    virtual float getVerticalJump() const;
    virtual bool didPop() const;
    virtual float getLandingAngle() const;
    virtual bool isRidingFlexRail() const; // slot 24
    virtual const t4Vector& getLandingNormal() const;
    virtual const t4Vector& getLandingVelocity() const;
    // vtable pointer at 0x0
};

// What a rider camera follows: answers each query from its rider. The overrides are defined in camera.cpp,
// whose data holds the vtable.
class cRiderCameraTarget : public cCameraTarget {
public:
    void setRider(cRider* rider) { Rider = rider; }
    cRider* getRider() { return Rider; }
    t4Vector getPosition() const;
    t4Vector getRotation() const;
    t4Vector getVelocity() const;
    t4Vector getFront() const;
    t4Vector getSide() const;
    t4Vector getUp() const;
    float getLean() const;
    t4Vector getNormal() const;
    t4Vector getLastGroundNormal() const;
    const t4Vector& getHandplantSplineTangent() const;
    const t4Vector& getHandplantTarget() const;
    float getTotalAirTime() const;
    float getRemainingAirTime() const;
    float getApexTime() const;
    const t4Vector& getApexPos() const;
    const t4Vector& getHalfPipeNormal() const;
    float getBoostWarp() const;
    float getCrouch() const;
    bool isAirPredictorDone() const;
    eSurfaceType getSurfaceType() const;
    float getVerticalJump() const;
    bool didPop() const;
    float getLandingAngle() const;
    bool isRidingFlexRail() const;
    const t4Vector& getLandingNormal() const;
    const t4Vector& getLandingVelocity() const;

    /* 0x04 */ cRider* Rider;
};

#endif /* CAMERA_CAMERATARGET_H */
