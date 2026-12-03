#include "common.h"
#include "replay/frameptr.h"
#include "eamath.h"
#include "ai/motion/railslidemotion.h"
#include "ai/riderhandler.h"
#include "intersect/riderspheretree.h"
#include "intersect/worldinttypes.h"
#include "intersect/worldrider.h"
#include "intersect/overlaplist.h"
#include "intersect/intersectinfo.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("ai/motion/railslidemotion", gainFocus__16cRailslideMotion12eMotionState);
#ifdef SKIP_ASM
void cRailslideMotion::gainFocus(eMotionState prev)
{
    doLeanPoseAdjust(Orientation);
    updateOrientationImplicit();
    // Retail reloads the cRider pointer once per slider; a local per reset reproduces that.
    {
        cRider* rider = this;
        rider->Lean.Terminus = 0.0f;
        rider->Lean.Value = 0.0f;
        rider->Lean.Rate = 0.0f;
    }
    {
        cRider* rider = this;
        rider->TiltBwd.Terminus = 0.0f;
        rider->TiltBwd.Value = 0.0f;
        rider->TiltBwd.Rate = 0.0f;
    }
    {
        cRider* rider = this;
        rider->HandplantTilt.Terminus = 0.0f;
        rider->HandplantTilt.Value = 0.0f;
        rider->HandplantTilt.Rate = 0.0f;
    }
    RailLeanAngle = 0.0f;
    RailTime = 0.0f;
    RailOffCenter = 0.0f;
    SpinAngVel = 0.0f;
    {
        cRider* rider = this;
        rider->RailBoardTolScale.Terminus = 0.0f;
        rider->RailBoardTolScale.Rate = 3.0f * (1.0f / 60.0f);
    }
    ForceNaturalAir = false;
    CrookedSlideAngle = 0.0f;
    PrevPos = Orientation.P;
    StuckSec = 0.0f;
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", setCrookedAngle__16cRailslideMotionRC8t4Vector);
#ifdef SKIP_ASM
void cRailslideMotion::setCrookedAngle(const t4Vector& railNorm)
{
    t4Vector upNorm = getRailUpNorm(railNorm);
    t4Vector sideNorm = upNorm % railNorm;
    CrookedSlideAngle = EA::Math::fATan2(getFront() * sideNorm, getFront() * railNorm);
    CrookedSlideAngle = bracket(-deg2rad(45.0f), CrookedSlideAngle, deg2rad(45.0f));
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", step__16cRailslideMotion);

INCLUDE_ASM("ai/motion/railslidemotion", getRailUpNorm__16cRailslideMotionRC8t4Vector);
#ifdef SKIP_ASM
// 97.34%, see docs/problematic_functions.md: the vector subtract loads ZAxis differently.
t4Vector cRailslideMotion::getRailUpNorm(const t4Vector& railNorm)
{
    float sinLean;
    float cosLean;
    EA::Math::fSinCos(RailLeanAngle, sinLean, cosLean);

    t4Vector upNorm;
    bool isSteep = EA::Math::fAbs(railNorm.z) > 0.92f;
    if (!isSteep) {
        upNorm = !(t4Vector::ZAxis - railNorm * railNorm.z);
        if (upNorm * getUp() < 0.0f) {
            upNorm *= -1.0f;
        }
    } else {
        t4Vector sideNorm = !(getUp() % railNorm);
        t4Vector perpNorm = railNorm % sideNorm;
        upNorm = perpNorm * cosLean - sideNorm * sinLean;
    }
    return upNorm;
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", resolve__16cRailslideMotion);
#ifdef SKIP_ASM
// Collides the rider on the rail with the world, then lifts off if a natural air was forced and holds the speed
// under TerminalVelocity.
void cRailslideMotion::resolve()
{
    updateBoundBox(0);
    if (ForceNaturalAir) {
        RailBalance.RateSlide(0.0f, (1.0f / 60.0f) * 2.0f);
        applyJumpPop(-1.0f);
    }
    // The spheres that collide during each uber grind (the PSP build also has a table for skis).
    const unsigned int uberGrindMasks[4] = {0x141, 0x16, 2, 2};
    if (getControlState() == CS_UberGrind) {
        SphereTree->SetSphereMask(uberGrindMasks[RiderHandler->getCurrentGrind()]);
    } else {
        SphereTree->SetSphereMask(0x16);
    }
    checkObjectCollisions(0);
    SphereTree->SetSphereMask(3);
    checkTerrainCollisions();
    SphereTree->ClearSphereMask();
    checkOpponentCollisions();
    if (ForceNaturalAir && getMotionState() == MS_Railslide) {
        setMotionState(MS_Air);
        gSSXAudio->Lift(this);
    }
    float speed = ~Velocity;
    if (TerminalVelocity < speed) {
        Velocity *= TerminalVelocity / speed;
    }
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", checkTerrainCollisions__16cRailslideMotion);
#ifdef SKIP_ASM
// 98.51%, see docs/problematic_functions.md.
// Pushes the rider on the rail out of terrain it runs into, sliding along the ground rather than off it, and bounces
// its velocity off the terrain. A rider held in place for half a second is sent along its front at 40 km/h.
void cRailslideMotion::checkTerrainCollisions()
{
    if (getControlState() == CS_Reset) {
        return;
    }
    tIntersectInfo info;
    cWorldRider test(SphereTree, !isHuman());
    float depth = OverlapList->terrainIntersect(test, info, WallHint);
    if (depth < 0.0f) {
        return;
    }
    float ground = GroundNormal * info.Inorm;
    if (ground < -0.9999f) {
        return;
    }
    if (ground < 0.0f) {
        info.Inorm = !(info.Inorm - GroundNormal * ground);
    }
    t4Vector push = info.Inorm * 1.1f * depth;
    moveFromCollision(push);
    updateOrientationImplicit();
    t4Vector moved = PrevPos - Orientation.P;
    PrevPos = Orientation.P;
    if (2.0f < ~moved) {
        StuckSec = 0.0f;
    } else {
        StuckSec += 1.0f / 60.0f;
        if (0.5f < StuckSec) {
            const t4Vector& front = getFront();
            float stuckSpeed = 1111.1111f; // kph2cps(40) in the PSP build
            float into = front * info.Inorm;
            if (into < -0.999f) {
                Velocity = front * stuckSpeed;
            } else {
                t4Vector normal = info.Inorm * into;
                t4Vector dir = !(front - normal);
                Velocity = dir * stuckSpeed;
            }
        }
    }
    float speed = info.Inorm * -1.0f * Velocity;
    if (speed < 0.0f) {
        return;
    }
    t4Vector direct = !Velocity;
    float half = speed * 0.5f;
    float bounce = half < 27.777779f ? 27.777779f : half; // kph2cps(1) in the PSP build
    Velocity += info.Inorm * (speed + bounce);
    tCollideInfo collide;
    collide.Pos = info.Ipos;
    collide.Direct = direct;
    collide.Reflect = info.Inorm;
    collide.Vel = bounce;
    reactToCollision(collide, static_cast<eSurfaceType>(info.Stype));
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", loseFocus__16cRailslideMotion12eMotionState);
#ifdef SKIP_ASM
void cRailslideMotion::loseFocus(eMotionState next)
{
    {
        cRider* rider = this;
        float value = -0.25f;
        rider->RailBoardTolScale.Terminus = value;
        rider->RailBoardTolScale.Value = value;
        rider->RailBoardTolScale.Rate = 0.0f;
    }
    {
        cRider* rider = this;
        rider->RailBoardTolScale.Terminus = 1.0f;
        rider->RailBoardTolScale.Rate = 2.0f * (1.0f / 60.0f);
    }
    RidingFlexRail = false;
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", writeToReplayFrame__16cRailslideMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cRailslideMotion::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cRailslideMotionState*>(this)), sizeof(cRailslideMotionState));
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", readFromReplayFrame__16cRailslideMotionP15cReplayFramePtr);
#ifdef SKIP_ASM
void cRailslideMotion::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailslideMotionState*>(this)), sizeof(cRailslideMotionState));
}
#endif
