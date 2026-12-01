#include "common.h"
#include "fe/ovstatehiscorelist.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uithing.h"
#include "ui/uistatestack.h"
#include "bx/hashname.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintscore.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_RODATA("fe/ovstatehiscorelist", D_0046E9D8);

INCLUDE_RODATA("fe/ovstatehiscorelist", D_0046E9E8);

INCLUDE_RODATA("fe/ovstatehiscorelist", D_0046E9F8);

INCLUDE_RODATA("fe/ovstatehiscorelist", D_0046EA08);

INCLUDE_RODATA("fe/ovstatehiscorelist", D_0046EA18);

INCLUDE_ASM("fe/ovstatehiscorelist", onCreateScreen__19cOVStateHiScoreList);
#ifdef SKIP_ASM
void cOVStateHiScoreList::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("hiscorelist"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
    }
    cOVState::onCreateScreen();
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    switch (newRace->getGameMode()) {
    case kGAMEMODE_RACE:
    case kGAMEMODE_FREERIDE:
        showObjSafe("helptext02");
        break;
    case kGAMEMODE_SLOPESTYLE:
    case kGAMEMODE_BIGAIR:
    case kGAMEMODE_TIMETRIAL:
    case kGAMEMODE_HALFPIPE:
    case kGAMEMODE_TIMECHALLENGE:
    default:
        hideObjSafe("helptext01");
        break;
    }
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    bool newHighScore = score->mNewTrackHighScoreIndex[0] >= 0 || score->mNewTrackHighScoreIndex[1] >= 0;
    if (!newHighScore) {
        hideObjSafe("helptxt01");
        hideObjSafe("helptxt02");
    }
    cAudioInterface::bxAudio()->func_00294F78(0xE);
}
#endif

INCLUDE_ASM("fe/ovstatehiscorelist", onWidgetEvent__19cOVStateHiScoreListP8cUIThingUi);
#ifdef SKIP_ASM
// Leaving the list: misc data 1 asks the front end for the next state; the stack gets whatever comes back.
void cOVStateHiScoreList::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget != 0 && event == 5) {
        cUIState* next = 0;
        if (widget->getMiscData() == 1) {
            next = getEngine()->getCustomInterface()->getNextState(this, 1);
        }
        getEngine()->getStateStack()->push(next);
    }
}
#endif

INCLUDE_ASM("fe/ovstatehiscorelist", func_001E91A8);

INCLUDE_ASM("fe/ovstatehiscorelist", func_001E91D0);

INCLUDE_ASM("fe/ovstatehiscorelist", func_001E91F8);

INCLUDE_ASM("fe/ovstatehiscorelist", func_001E9220);

INCLUDE_ASM("fe/ovstatehiscorelist", func_001E9290);
