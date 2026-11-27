#include "common.h"
#include "ai/control/naturalaircontrol.h"
#include "ai/rideranim.h"
#include "animation/animsequencer.h"

INCLUDE_ASM("ai/control/naturalaircontrol", gainFocus__18cNaturalAirControl13eControlState);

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

