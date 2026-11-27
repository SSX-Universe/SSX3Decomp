#include "common.h"
#include "eamath.h"
#include "ai/control/naturalaircontrol.h"
#include "ai/rideranim.h"
#include "animation/animsequencer.h"

INCLUDE_ASM("ai/control/naturalaircontrol", gainFocus__18cNaturalAirControl13eControlState);
#ifdef SKIP_ASM
// Same behaviour, partial (96.34%): the two slider stores form their addresses differently. See
// docs/problematic_functions.md.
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

