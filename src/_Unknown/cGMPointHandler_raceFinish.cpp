#include "common.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/ridermetrix.h"
#include "be/beintnewrace.h"
#include "main/game.h"
#include "main/gamemodeman.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/cGMPointHandler_raceFinish", raceFinish__15cGMPointHandleri);
#ifdef SKIP_ASM
// 1 for a rider who didn't finish.
extern int D_005366A8[10];
// A finisher's medal: 0, 1 or 2.
extern int D_00536730[10];

void cGMPointHandler::raceFinish(int aiIndex)
{
    tRiderStats totals = SSXApp->getGame()->getAI()->getRider(aiIndex)->getMetrix()->getTotals();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (SSXApp->getGame()->getAI()->getRider(aiIndex)->DidNotFinish) {
        cGameModeMan::uiFinalScores[aiIndex] = 0;
        D_004A2C70->iNextHeat = 1;
        SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
        D_005366A8[aiIndex] = 1;
    } else if (totals.TotalPoints < static_cast<int>(D_004A2C70->uiPointTarget)) {
        SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
        cGameModeMan::uiFinalScores[aiIndex] = totals.TotalPoints;
        D_004A2C70->iNextHeat = 1;
        D_005366A8[aiIndex] = 0;
    } else {
        int gold = race->getPeakGoal(static_cast<eBEGameEvent>(D_004A2C70->iCurrentGameEvent), 2) * 100;
        int silver = race->getPeakGoal(static_cast<eBEGameEvent>(D_004A2C70->iCurrentGameEvent), 1) * 100;
        SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 1;
        cGameModeMan::uiFinalScores[aiIndex] = totals.TotalPoints;
        D_004A2C70->Unknown84 = 1;
        if (totals.TotalPoints >= gold) {
            D_00536730[aiIndex] = 0;
        } else if (totals.TotalPoints >= silver) {
            D_00536730[aiIndex] = 1;
        } else {
            D_00536730[aiIndex] = 2;
        }
    }
    D_004A2C70->bAreResultsLocked = true;
}
#endif
