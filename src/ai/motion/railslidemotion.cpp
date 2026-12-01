#include "common.h"
#include "replay/frameptr.h"
#include "eamath.h"
#include "ai/motion/railslidemotion.h"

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
// 98.11%, see docs/problematic_functions.md: retail keeps the angle in $f12.
void cRailslideMotion::setCrookedAngle(const t4Vector& railNorm)
{
    t4Vector upNorm = getRailUpNorm(railNorm);
    t4Vector sideNorm = upNorm % railNorm;
    CrookedSlideAngle = EA::Math::fATan2(getFront() * sideNorm, getFront() * railNorm);
    float limit = deg2rad(45.0f);
    float clamped = -limit;
    if (clamped <= CrookedSlideAngle) {
        clamped = CrookedSlideAngle <? limit;
    }
    CrookedSlideAngle = clamped;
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

INCLUDE_ASM("ai/motion/railslidemotion", checkTerrainCollisions__16cRailslideMotion);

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
