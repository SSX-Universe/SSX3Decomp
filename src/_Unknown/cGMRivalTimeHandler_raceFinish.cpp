#include "common.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/ridermetrix.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "main/game.h"
#include "main/gamemodeman.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/cGMRivalTimeHandler_raceFinish", raceFinish__19cGMRivalTimeHandleri);
#ifdef SKIP_ASM
// 1 for a rider who didn't finish.
extern int D_005366A8[10];
// A finisher's medal: 0, 1 or 2.
extern int D_00536730[10];

// Records the rider's time (360000 for a rider who didn't finish), then, once the race is over and a human has
// finished, sorts the times and decides whether the rider celebrates.
void cGMRivalTimeHandler::raceFinish(int aiIndex)
{
    if (!SSXApp->getGame()->getAI()->isRaceFinished() || !SSXApp->getGame()->getAI()->getRider(aiIndex)->isComputer()) {
        if (SSXApp->getGame()->getAI()->getRider(aiIndex)->DidNotFinish) {
            cGameModeMan::uiFinalScores[aiIndex] = 360000;
            D_005366A8[aiIndex] = 1;
        } else {
            cGameModeMan::uiFinalScores[aiIndex] = SSXApp->getGame()->getAI()->getRider(aiIndex)->FinishTick;
            D_005366A8[aiIndex] = 0;
        }
    }
    if (SSXApp->getGame()->getAI()->isRaceFinished() && SSXApp->getGame()->getAI()->getRider(aiIndex)->isHuman()) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (race->getGamePath() == 2) {
            D_004A2C70->sortTimes(10);
            D_004A2C70->bAreResultsLocked = true;
            int winner = 1;
            if (cGameModeMan::uiFinalScores[0] < cGameModeMan::uiFinalScores[1]) {
                winner = 0;
            }
            if (aiIndex != winner) {
                SSXApp->getGame()->getAI()->getRider(aiIndex)->Unknown100 = 0;
            }
        } else {
            for (int i = 0; i < D_004A2C70->iNumberAI + 1; i++) {
                if (!SSXApp->getGame()->getAI()->getRider(i)->isPastFinishLine()) {
                    cGameModeMan::uiFinalScores[i] = SSXApp->getGame()->getAI()->getRider(i)->estimateFinishTick();
                }
            }
            int human = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                            ->getHumanRider(false);
            D_004A2C70->bAreResultsLocked = true;
            D_004A2C70->sortTimes(10);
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
