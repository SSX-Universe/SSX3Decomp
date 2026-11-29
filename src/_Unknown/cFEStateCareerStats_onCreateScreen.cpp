#include "common.h"
#include "fe/festatecareerstats.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/cFEStateCareerStats_onCreateScreen", onCreateScreen__19cFEStateCareerStats);

#ifdef SKIP_ASM
void cFEStateCareerStats::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("35car_stat"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    mTopHighlightNumber = 0;
    mTopRaceEvent = 0;
    mTopFreestyleEvent = 0;
    mTotalRaceEvent = 0;
    mTotalOwnedRaceEvent = 0;
    mbitOpenedRace = 0;
    mbitOwnedRaceMedal = 0;
    mTotalFreestyleEvent = 0;
    mbitOwnedFSMedal = 0;
    mTotalOwnedFSEvent = 0;
    mbitOpenedFS = 0;
    mStatsState = 0;
    func_001F6F30();
    func_001F5A38();
    cAudioInterface::bxAudio()->func_0028F140(8);
}
#endif
