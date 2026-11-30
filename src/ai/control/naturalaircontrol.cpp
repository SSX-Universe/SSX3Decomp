#include "common.h"
#include "replay/frameptr.h"
#include "eamath.h"
#include "ai/control/naturalaircontrol.h"
#include "ai/rideranim.h"
#include "animation/animsequencer.h"

INCLUDE_ASM("ai/control/naturalaircontrol", gainFocus__18cNaturalAirControl13eControlState);
#ifdef SKIP_ASM
// Remembers how far and which way the stick was held on take-off, and eases the prewind away.
void cNaturalAirControl::gainFocus(eControlState prev)
{
    float lean = EA::Math::fAbs(Lean.Value);
    LimitMag = lean < Crouch.Value ? Crouch.Value : lean;
    LimitAng = EA::Math::fATan2(Crouch.Value, Lean.Value);
    IsPunchHeld = true;
    IsGrabHeld = true;
    InitGrabHeld = -1;
    PrewindSpin.RateSlide(0.0f, (1.0f / 60.0f) * 2.0f);
    PrewindFlip.RateSlide(0.0f, (1.0f / 60.0f) * 2.0f);
}
#endif

INCLUDE_ASM("ai/control/naturalaircontrol", update__18cNaturalAirControlRC14tNaturalAirCmd);

INCLUDE_ASM("ai/control/naturalaircontrol", loseFocus__18cNaturalAirControl13eControlState);
#ifdef SKIP_ASM
void cNaturalAirControl::loseFocus(eControlState next)
{
    if (next != CS_Cruise) {
        if (RiderAnim->getCurrentAnimCategory(kSEQR_Graft) == kANCAT_Block ||
            RiderAnim->getCurrentAnimCategory(kSEQR_Graft) == kANCAT_Punch) {
            RiderAnim->blendOutAll(kSEQR_GraftCycle, 0.1f);
            RiderAnim->getCurrentAnimSequence(kSEQR_Graft)->setTimeScale(1.0f);
        }
    }
}
#endif

INCLUDE_ASM("ai/control/naturalaircontrol", writeToReplayFrame__18cNaturalAirControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cNaturalAirControl::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cNaturalAirControlState*>(this)), sizeof(cNaturalAirControlState));
}
#endif

INCLUDE_ASM("ai/control/naturalaircontrol", readFromReplayFrame__18cNaturalAirControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cNaturalAirControl::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cNaturalAirControlState*>(this)), sizeof(cNaturalAirControlState));
}
#endif
