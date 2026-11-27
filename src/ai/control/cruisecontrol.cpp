#include "common.h"
#include "ai/control/cruisecontrol.h"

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

INCLUDE_ASM("ai/control/cruisecontrol", func_00131CC0__14cCruiseControl);
#ifdef SKIP_ASM
bool cCruiseControl::func_00131CC0()
{
    if (getMotionState() == MS_Air) {
        setControlState(CS_NaturalAir);
        return true;
    }
    return false;
}
#endif

