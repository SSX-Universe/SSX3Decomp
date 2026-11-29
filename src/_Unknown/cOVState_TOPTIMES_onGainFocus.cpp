#include "common.h"
#include "fe/ovstates.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintscore.h"
#include <stdio.h>

INCLUDE_ASM("_Unknown/cOVState_TOPTIMES_onGainFocus", onGainFocus__17cOVState_TOPTIMESP8cUIState);
#ifdef SKIP_ASM
// Pulses the rows of the new high scores (the second player's too in a multiplayer game).
void cOVState_TOPTIMES::onGainFocus(cUIState* previous)
{
    cUIState::onGainFocus(previous);
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    char name[32];
    int index = score->mNewTrackHighScoreIndex[0];
    if (index >= 0) {
        index++;
        sprintf(name, "0%d", index);
        triggerTextFade(name, "@TextPulseWhiteOrange");
        sprintf(name, "name0%d", index);
        triggerTextFade(name, "@TextPulseWhiteOrange");
        sprintf(name, "with0%d", index);
        triggerTextFade(name, "@TextPulseWhiteOrange");
        sprintf(name, "time0%d", index);
        triggerTextFade(name, "@TextPulseWhiteOrange");
    }
    if (newRace->getGamePath() == kGAMEPATH_MULTIPLAYER) {
        int rank = score->mNewTrackHighScoreIndex[1];
        if (rank >= 0) {
            int index2 = rank + 1;
            sprintf(name, "0%d", index2);
            triggerTextFade(name, "@TextPulseWhiteOrange");
            sprintf(name, "name0%d", index2);
            triggerTextFade(name, "@TextPulseWhiteOrange");
            sprintf(name, "with0%d", index2);
            triggerTextFade(name, "@TextPulseWhiteOrange");
            sprintf(name, "time0%d", index2);
            triggerTextFade(name, "@TextPulseWhiteOrange");
        }
    }
}
#endif
