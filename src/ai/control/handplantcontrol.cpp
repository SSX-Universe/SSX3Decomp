#include "common.h"
#include "replay/frameptr.h"
#include "ai/control/handplantcontrol.h"
#include "intersect/intersectinfo.h"
#include "object/spline3d.h"
#include "eamath.h"
#include "ai/rideranim.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("ai/control/handplantcontrol", gainFocus__17cHandplantControl13eControlState);
#ifdef SKIP_ASM
// D_00459FC8: the animation each handplant mode starts with, by handplant type. Placeholder struct name (no PSP
// struct for this table).
struct tUnknownHandplantAnim {
    /* 0x0 */ tAIAnimID Anim;
    /* 0x4 */ bool TurnRound; // playHandplantAnim turns the rider round first
};
extern const tUnknownHandplantAnim D_00459FC8[][2];

void cHandplantControl::gainFocus(eControlState prev)
{
    {
        cRider* rider = this;
        rider->AnimLean.Rate = 3.0f * (1.0f / 60.0f);
        rider->AnimLean.Terminus = 0.0f;
    }
    {
        cRider* rider = this;
        rider->Lean.Rate = 3.0f * (1.0f / 60.0f);
        rider->Lean.Terminus = 0.0f;
    }
    HandplantMode = kHM_Enter;
    cAudioInterface::bxAudio()->HandPlantSound(this);
    // The entry animation is stretched to take EnterSec.
    RiderAnim->FrameRateFactor =
        RiderAnim->getAIAnimDuration(D_00459FC8[HandplantMode][HandplantType].Anim) / EnterSec;
    playHandplantAnim(static_cast<eHandplantMode>(HandplantMode), HandplantType);
    RiderAnim->FrameRateFactor = 1.0f;
    CurBalance = 0.0f;
    RiderAnim->blendOutAll(kSEQR_Graft, 0.33f);
    RiderAnim->blendOutAll(kSEQR_GraftCycle, 0.33f);
}
#endif

INCLUDE_ASM("ai/control/handplantcontrol", init__17cHandplantControlfRC14tIntersectInfob);
#ifdef SKIP_ASM
void cHandplantControl::init(float enterSec, const tIntersectInfo& info, bool isToeside)
{
    EnterSec = enterSec;
    HandplantType = isToeside ? kHT_TS : kHT_HS;
    IsMissedHandplant = ~Velocity > 2222.2222f; // kph2cps(80) in the PSP build
    IsRailSpline = info.Spline != 0 && (info.Spline->m_iFlags & 1);
}
#endif

INCLUDE_ASM("ai/control/handplantcontrol", update__17cHandplantControlRC13tHandplantCmd);

INCLUDE_ASM("ai/control/handplantcontrol", loseFocus__17cHandplantControl13eControlState);
#ifdef SKIP_ASM
void cHandplantControl::loseFocus(eControlState next)
{
    HandplantMode = 0;
    cRider* rider = this;
    rider->HandplantBalance.Rate = 3.0f * (1.0f / 60.0f);
    rider->HandplantBalance.Terminus = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/handplantcontrol", playHandplantAnim__17cHandplantControl14eHandplantModeQ222cHandplantControlState14eHandplantType);
#ifdef SKIP_ASM
// 96.56% (same behaviour): see docs/problematic_functions.md.
void cHandplantControl::playHandplantAnim(eHandplantMode mode, cHandplantControlState::eHandplantType type)
{
    if (D_00459FC8[mode][type].TurnRound) {
        // Half a turn about the up axis.
        tquat orientation = tquat(0.0f, getUp()) * Orientation.Q;
        Orientation.Q = orientation;
        updateOrientationImplicit();
        RiderAnim->changeHeadingOffset(EA::Math::kPi);
    }
    RiderAnim->play(D_00459FC8[mode][type].Anim, false, -1.0f);
}
#endif

INCLUDE_ASM("ai/control/handplantcontrol", writeToReplayFrame__17cHandplantControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cHandplantControl::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cHandplantControlState*>(this)), sizeof(cHandplantControlState));
}
#endif

INCLUDE_ASM("ai/control/handplantcontrol", readFromReplayFrame__17cHandplantControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cHandplantControl::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cHandplantControlState*>(this)), sizeof(cHandplantControlState));
}
#endif
