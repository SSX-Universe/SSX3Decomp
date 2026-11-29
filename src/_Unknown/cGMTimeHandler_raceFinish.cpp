#include "common.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "be/beintnewrace.h"
#include "main/game.h"
#include "main/gamemodeman.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/cGMTimeHandler_raceFinish", raceFinish__14cGMTimeHandleri);
#ifdef SKIP_ASM
// 1 for a rider who didn't finish.
extern int D_005366A8[10];
// A finisher's medal: 0, 1 or 2.
extern int D_00536730[10];

void cGMTimeHandler::raceFinish(int aiIndex)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cGameModeMan::uiFinalScores[aiIndex] = SSXApp->getGame()->getAI()->getRider(aiIndex)->FinishTick;
    D_004A2C70->bAreResultsLocked = true;
    if (SSXApp->getGame()->getAI()->getRider(aiIndex)->DidNotFinish) {
        cGameModeMan::uiFinalScores[aiIndex] = 360000;
        SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
        D_004A2C70->iNextHeat = 1;
        D_005366A8[aiIndex] = 1;
    } else if (cGameModeMan::uiFinalScores[aiIndex] > uiTimeToBeat) {
        SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
        D_004A2C70->iNextHeat = 1;
        D_005366A8[aiIndex] = 0;
    } else {
        SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 1;
        D_004A2C70->Unknown84 = 1;
        unsigned int gold = race->getPeakGoal(static_cast<eBEGameEvent>(D_004A2C70->iCurrentGameEvent), 2) * 60;
        unsigned int silver = race->getPeakGoal(static_cast<eBEGameEvent>(D_004A2C70->iCurrentGameEvent), 1) * 60;
        if (cGameModeMan::uiFinalScores[aiIndex] <= gold) {
            D_00536730[aiIndex] = 0;
        } else if (cGameModeMan::uiFinalScores[aiIndex] <= silver) {
            D_00536730[aiIndex] = 1;
        } else {
            D_00536730[aiIndex] = 2;
        }
    }
}
#endif
