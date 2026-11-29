#include "common.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/ridermetrix.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "main/game.h"
#include "main/gamemodeman.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/cGMRivalPointHandler_raceFinish", raceFinish__20cGMRivalPointHandleri);
#ifdef SKIP_ASM
// 1 for a rider who didn't finish.
extern int D_005366A8[10];
// A finisher's medal: 0, 1 or 2.
extern int D_00536730[10];

void cGMRivalPointHandler::raceFinish(int aiIndex)
{
    if (SSXApp->getGame()->getAI()->getRider(aiIndex)->DidNotFinish) {
        cGameModeMan::uiFinalScores[aiIndex] = 0;
        D_005366A8[aiIndex] = 1;
    } else {
        tRiderStats totals = SSXApp->getGame()->getAI()->getRider(aiIndex)->getMetrix()->getTotals();
        D_005366A8[aiIndex] = 0;
        cGameModeMan::uiFinalScores[aiIndex] = totals.TotalPoints;
    }
    if (SSXApp->getGame()->getAI()->isRaceFinished()) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (race->getGamePath() == 2) {
            D_004A2C70->sortScores(2);
            D_004A2C70->bAreResultsLocked = true;
            int winner = 1;
            if (cGameModeMan::uiFinalScores[0] > cGameModeMan::uiFinalScores[1]) {
                winner = 0;
            }
            if (aiIndex != winner) {
                SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
            }
        } else {
            for (int i = 0; i < D_004A2C70->iNumberAI + 1; i++) {
                if (!SSXApp->getGame()->getAI()->getRider(i)->isPastFinishLine()) {
                    cGameModeMan::uiFinalScores[i] = SSXApp->getGame()->getAI()->getRider(i)->estimateFinishScore();
                }
            }
            int human = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                            ->getHumanRider(false);
            D_004A2C70->bAreResultsLocked = true;
            D_004A2C70->sortScores(2);
            if (D_00536730[human] == 0 && !SSXApp->getGame()->getAI()->getRider(aiIndex)->DidNotFinish) {
                SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 1;
                D_004A2C70->Unknown84 = 1;
                D_004A2C70->iRestoreHeat = D_004A2C70->iNextHeat;
                D_004A2C70->iNextHeat = 0;
            } else {
                SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
            }
        }
    }
}
#endif
