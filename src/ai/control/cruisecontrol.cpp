#include "common.h"
#include "ai/control/cruisecontrol.h"
#include "ai/rideranim.h"
#include "animation/animsequencer.h"

INCLUDE_ASM("ai/control/cruisecontrol", gainFocus__14cCruiseControl13eControlState);
#ifdef SKIP_ASM
void cCruiseControl::gainFocus(eControlState prev)
{
    ProximityActionDelay = 0.0f;
    JumpHeldSec = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", update__14cCruiseControlRC10tCruiseCmd);

INCLUDE_ASM("ai/control/cruisecontrol", loseFocus__14cCruiseControl13eControlState);
#ifdef SKIP_ASM
void cCruiseControl::loseFocus(eControlState next)
{
    if (next != CS_NaturalAir) {
        if (RiderAnim->getCurrentAnimCategory(kSEQR_Graft) == kANCAT_Block ||
            RiderAnim->getCurrentAnimCategory(kSEQR_Graft) == kANCAT_Punch) {
            RiderAnim->blendOutAll(kSEQR_GraftCycle, 0.1f);
            RiderAnim->getCurrentAnimSequence(kSEQR_Graft)->setTimeScale(1.0f);
        }
    }
}
#endif

INCLUDE_ASM("ai/control/cruisecontrol", checkAirMotion__14cCruiseControl);
#ifdef SKIP_ASM
bool cCruiseControl::checkAirMotion()
{
    if (getMotionState() == MS_Air) {
        setControlState(CS_NaturalAir);
        return true;
    }
    return false;
}
#endif

