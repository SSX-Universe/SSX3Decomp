#include "common.h"
#include "ai/control/resetcontrol.h"

INCLUDE_ASM("ai/control/resetcontrol", gainFocus__13cResetControl13eControlState);

INCLUDE_ASM("ai/control/resetcontrol", update__13cResetControlRC9tResetCmd);

INCLUDE_ASM("ai/control/resetcontrol", shouldTransition__13cResetControl);
#ifdef SKIP_ASM
bool cResetControl::shouldTransition()
{
    bool transition = false;
    if (isLocal() && ViewIndex >= 0) {
        transition = true;
    }
    return transition;
}
#endif

