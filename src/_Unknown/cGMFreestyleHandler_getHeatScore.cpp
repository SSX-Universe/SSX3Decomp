#include "common.h"
#include "main/gamemodeman.h"

INCLUDE_ASM("_Unknown/cGMFreestyleHandler_getHeatScore", getHeatScore__19cGMFreestyleHandlerii);
#ifdef SKIP_ASM
// Heats that haven't been run yet score 0.
int cGMFreestyleHandler::getHeatScore(int aiIndex, int heat)
{
    if (D_004A2C70->iHeatNum < heat) {
        return 0;
    }
    return uiScore[heat][aiIndex];
}
#endif
