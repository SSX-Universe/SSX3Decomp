#include "common.h"
#include "ai/motion/railslidemotion.h"

INCLUDE_ASM("ai/motion/railslidemotion", gainFocus__16cRailslideMotion12eMotionState);
#ifdef SKIP_ASM
void cRailslideMotion::gainFocus(eMotionState prev)
{
    Rider->doLeanPoseAdjust(Rider->Orientation);
    Rider->updateOrientationImplicit();
    // Retail reads Rider once per slider; a local per reset reproduces that.
    {
        cRider* rider = Rider;
        rider->Lean.Terminus = 0.0f;
        rider->Lean.Value = 0.0f;
        rider->Lean.Rate = 0.0f;
    }
    {
        cRider* rider = Rider;
        rider->TiltBwd.Terminus = 0.0f;
        rider->TiltBwd.Value = 0.0f;
        rider->TiltBwd.Rate = 0.0f;
    }
    {
        cRider* rider = Rider;
        rider->HandplantTilt.Terminus = 0.0f;
        rider->HandplantTilt.Value = 0.0f;
        rider->HandplantTilt.Rate = 0.0f;
    }
    RailLeanAngle = 0.0f;
    RailTime = 0.0f;
    RailOffCenter = 0.0f;
    Rider->SpinAngVel = 0.0f;
    {
        cRider* rider = Rider;
        rider->RailBoardTolScale.Terminus = 0.0f;
        rider->RailBoardTolScale.Rate = 3.0f * (1.0f / 60.0f);
    }
    ForceNaturalAir = false;
    CrookedSlideAngle = 0.0f;
    PrevPos = Rider->Orientation.P;
    StuckSec = 0.0f;
}
#endif

