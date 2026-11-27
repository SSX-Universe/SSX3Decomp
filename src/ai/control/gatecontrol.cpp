#include "common.h"
#include "ai/control/gatecontrol.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"
#include "ai/rideranim.h"

INCLUDE_ASM("ai/control/gatecontrol", gainFocus__12cGateControl13eControlState);

INCLUDE_ASM("ai/control/gatecontrol", update__12cGateControlRC8tGateCmd);

INCLUDE_ASM("ai/control/gatecontrol", isLaunchAllowed__12cGateControl);
#ifdef SKIP_ASM
bool cGateControl::isLaunchAllowed()
{
    cAI* ai = SSXApp->getGame()->getAI();
    bool allowed = false;
    if (ai->getAIState() == AIS_Race) {
        allowed = ai->getRaceTimeElapsed() >= getLaunchDelaySecs();
    }
    return allowed;
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", isForceLaunch__12cGateControl);
#ifdef SKIP_ASM
bool cGateControl::isForceLaunch()
{
    if (SSXApp->getGame()->getAI()->getAIState() == AIS_Race) {
        return true;
    }
    if (PostFinishSec >= 0.0f) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", doSit__12cGateControlRC8tGateCmd);
#ifdef SKIP_ASM
void cGateControl::doSit(const tGateCmd& cmd)
{
    if (cmd.getAnticipate() > 0.0f) {
        RiderAnim->play((tAIAnimID)2, false, -1.0f);
        GateState = GS_GetupFromSit;
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", func_0012C130);

INCLUDE_ASM("ai/control/gatecontrol", func_0012C230);

INCLUDE_ASM("ai/control/gatecontrol", func_0012C408);

