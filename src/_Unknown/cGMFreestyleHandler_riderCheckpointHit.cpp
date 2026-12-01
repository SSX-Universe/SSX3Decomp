#include "common.h"
#include "ai/ai.h"
#include "main/game.h"
#include "main/gamemodeman.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/cGMFreestyleHandler_riderCheckpointHit", riderCheckpointHit__19cGMFreestyleHandlerii);
#ifdef SKIP_ASM
// In timed freestyle events a checkpoint adds checkpoint seconds to the time limit; false once the limit has
// run out. The PSP reads the AI tick first too (and asserts it is not negative).
bool cGMFreestyleHandler::riderCheckpointHit(int aiIndex, int checkpoint)
{
    cGameModeMan* gm = D_004A2C70;
    if (gm->iCurrentGameEvent == 1) {
        int tick = SSXApp->getGame()->getAI()->getAITick();
        gm->uiTimeLimit += checkpoint * 60;
        if (gm->uiTimeLimit < tick) {
            return false;
        }
        return true;
    }
    return true;
}
#endif
