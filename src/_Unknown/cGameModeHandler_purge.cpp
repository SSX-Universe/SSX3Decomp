#include "common.h"
#include "main/gamemodeman.h"
#include "string.h"

INCLUDE_ASM("_Unknown/cGameModeHandler_purge", purge__16cGameModeHandler);
#ifdef SKIP_ASM
// Resets the game mode manager's event state.
void cGameModeHandler::purge()
{
    cGameModeMan* manager = D_004A2C70;
    manager->Unknown84 = 1;
    manager->iCurrModeHandler = -1;
    manager->iLocation = -1;
    manager->iNextLocation = -1;
    manager->iCurrentGameEvent = -1;
    manager->bIsLastHeat = false;
    manager->iHeatNum = 0;
    manager->iNextHeat = 0;
    manager->iRestoreHeat = 0;
    manager->iNumberAI = 0;
    manager->iSimAI = 0;
    manager->uiTimeLimit = 0;
    manager->uiPointTarget = 0;
    manager->bIsEventDone = false;
    manager->bIsTimedEvent = false;
    manager->bHasPointTarget = false;
    manager->Unknown90 = 0;
    manager->Unknown94 = 0;
    memset(manager->iCharacters, 0, sizeof(manager->iCharacters));
    memset(D_004A2C70->iCheatCharacters, 0, sizeof(D_004A2C70->iCheatCharacters));
    unknownSlot5();
}
#endif
