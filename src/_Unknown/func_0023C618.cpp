#include "common.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/beintnewrace.h"
#include "main/gamemodeman.h"

INCLUDE_ASM("_Unknown/func_0023C618", init__15cGMDebugHandler);
#ifdef SKIP_ASM
// Starts a single heat event against newRace.iNumberAI riders in a random line-up: the human rider keeps its own
// character and the others come from a shuffled 0-9 list that skips it (devvy: cGMDebugHandler_init).
void cGMDebugHandler::init()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cGameModeHandler::pManager->iHeatNum = 1;
    cGameModeHandler::pManager->bIsLastHeat = true;
    cGameModeHandler::pManager->iNumberAI = cBENewRaceInterface::newRace.iNumberAI;
    cGameModeHandler::pManager->iSimAI = 0;
    int human = players->getHumanRider(false);
    int character = players->getRiderCharID(human);
    int line[10];
    for (int i = 0; i < 10; i++) {
        line[i] = i;
    }
    func_0023C770(line, 10);
    int j = 0;
    int* next = line;
    for (; j < 10; j++) {
        if (j != human) {
            int charId = *next;
            if (charId == character) {
                next++;
                charId = *next;
            }
            cGameModeHandler::pManager->iCharacters[j] = charId;
            next++;
        } else {
            cGameModeHandler::pManager->iCharacters[j] = character;
        }
    }
    cleanRiderRanksPoints();
    cGameModeHandler::pManager->iNextLocation = -1;
    cGameModeHandler::pManager->iNextHeat = 1;
    cGameModeHandler::pManager->uiTimeLimit = 0;
    cGameModeHandler::pManager->uiPointTarget = 0;
    cGameModeHandler::pManager->bIsEventDone = false;
    cGameModeHandler::pManager->Unknown84 = 0;
    cGameModeHandler::pManager->bIsTimedEvent = false;
    cGameModeHandler::pManager->bHasPointTarget = false;
    cGameModeHandler::pManager->Unknown90 = 0;
    cGameModeHandler::pManager->iRestoreHeat = 1;
    cGameModeHandler::pManager->Unknown94 = 0;
}
#endif
