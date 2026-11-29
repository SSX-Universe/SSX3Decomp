#include "common.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/ridermetrix.h"
#include "be/beintnewrace.h"
#include "main/game.h"
#include "main/gamemodeman.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/cGMTimeHandler_riderCheckpointHit", riderCheckpointHit__14cGMTimeHandlerii);

#ifdef SKIP_ASM
// Locations 17-21 have split points. The two-step test is what retail needs (a single range test folds).
static inline bool isFrom17(int location) { return location >= 17; }
static inline bool isBefore22(int location) { return location < 22; }
static inline bool hasSplitPoints(int location)
{
    return isFrom17(location) && isBefore22(location);
}

bool cGMTimeHandler::riderCheckpointHit(int aiIndex, int checkpoint)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (hasSplitPoints(race->getLocationID())) {
        int splitTime = race->getPeakSplitTimePoints(static_cast<eBEGameEvent>(race->getGameEvent()),
                                                     mCurrentDifficulty, uiTrackProgress);
        int elapsed = SSXApp->getGame()->getAI()->getRaceTimeElapsed();
        if (splitTime != 0) {
            SSXApp->getGame()->getAI()->getRider(0)->getMetrix()->evSplitTime(elapsed - splitTime);
        }
        uiTrackProgress++;
    }
    return true;
}
#endif
