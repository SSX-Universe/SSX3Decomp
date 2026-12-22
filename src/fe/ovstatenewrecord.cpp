#include "common.h"
#include "fe/ovstates.h"
#include "fe/felocale.h"
#include "fe/ovstatemap.h"
#include "main/ssxapp.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintscore.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "util/bxustr.h"
#include <stdio.h>
#include "ui/uithing.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2408[] = "time";
char D_004A2410[] = "points";
char D_004A2418[] = "ngca";
char D_004A2420[] = "xba";
char D_004A2428[] = "name0%d";
char D_004A2430[] = "with0%d";
char D_004A2438[] = "time0%d";
char D_004A2440[] = "0%d";
#endif

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F510);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F520);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F530);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F540);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F550);

INCLUDE_ASM("fe/ovstatenewrecord", onCreateScreen__17cOVState_TOPTIMES);
#ifdef SKIP_ASM
// The track name with the event (or "Jam"), the column headings for times or points, and the five best
// results of the track.
void cOVState_TOPTIMES::onCreateScreen()
{
    mIsNextScreenPending = false;
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("61toptimes"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIScreen* background = getEngine()->addScreenByHashName(this, GetHashValue32("OV_darkblue"), 0);
    if (background) {
        background->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    bool isTime = true;
    cOVState::onCreateScreen();

    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    char name[64];
    char value[64];
    unsigned short title[104];
    unsigned short format[16];
    int event = newRace->getGameEvent();
    int mode = newRace->getGameMode();
    switch (event) {
    case kGAMEEVENT_TIME_PEAK1:
    case kGAMEEVENT_TIME_PEAK2:
    case kGAMEEVENT_TIME_PEAK3:
    case kGAMEEVENT_POINTS_PEAK1:
    case kGAMEEVENT_POINTS_PEAK2:
    case kGAMEEVENT_POINTS_PEAK3:
        strcpy(title, getPeakEventName(event));
        break;
    case kGAMEEVENT_RIVALPOINTS:
        strcpy(format, "%S - Jam");
        sprintf(title, format, newRace->getLocationName());
        break;
    default: {
        unsigned short* eventName = 0;
        switch (mode) {
        case kGAMEMODE_RACE:
        case kGAMEMODE_TIMECHALLENGE:
            eventName = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnRaceCaps"));
            break;
        case kGAMEMODE_SLOPESTYLE:
            eventName = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnSlopeCaps"));
            break;
        case kGAMEMODE_BIGAIR:
            eventName = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnBigAirCaps"));
            break;
        case kGAMEMODE_HALFPIPE:
            eventName = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnPipeCaps"));
            break;
        }
        strcpy(format, "%S - %s");
        sprintf(title, format, newRace->getLocationName(), eventName);
        break;
    }
    }
    static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("track_xxx")))->setUnicodeString(title);

    if (newRace->getGameMode() == kGAMEMODE_RACE || newRace->getGameMode() == kGAMEMODE_TIMECHALLENGE) {
        showObjSafe("time");
        hideObjSafe("points");
        showObjSafe("top5record");
        hideObjSafe("top5scores");
        showObjSafe("helptext01");
        hideObjSafe("helptext02");
    } else {
        hideObjSafe("time");
        showObjSafe("points");
        hideObjSafe("top5record");
        showObjSafe("top5scores");
        hideObjSafe("helptext01");
        showObjSafe("helptext02");
        isTime = false;
    }
    showObjSafe("ngca");
    showObjSafe("xba");
    showObjSafe("ps2x");
    if (cOVStateManager::mMiscData) {
        hideObjSafe("helptext01");
        hideObjSafe("helptext02");
    }

    for (int i = 1; i < 6; i++) {
        sprintf(name, "name0%d", i);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        text->setAsciiString(score->getCurrentHighScoreUserName(i - 1));
        sprintf(name, "with0%d", i);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        text->setAsciiString(score->getCurrentHighScoreCharName(i - 1));
        sprintf(name, "time0%d", i);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (isTime == true) {
            sprintf(value, getTimeString(score->getCurrentHighScore(i - 1)));
        } else {
            sprintf(value, "%d", score->getCurrentHighScore(i - 1));
        }
        text->setAsciiString(value);
    }
    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGOverlayPopup);
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", onWidgetCreate__17cOVState_TOPTIMESP8cUIThing);
#ifdef SKIP_ASM
// The continue button reads "Continue" or "Return" by the overlay manager's misc data; the save-records
// button gets misc data 1.
void cOVState_TOPTIMES::onWidgetCreate(cUIThing* pWidget)
{
    unsigned int name = pWidget->getHashName();
    if (name == GetHashValue32("continue")) {
        cUIText* text = static_cast<cUIText*>(pWidget);
        if (cOVStateManager::mMiscData == 0) {
            text->setUnicodeStringByID(GetHashValue32("kT_CMNContinue"));
        } else {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNReturn"));
        }
        pWidget->setMiscData(0);
    } else if (name == GetHashValue32("saverecords")) {
        pWidget->setMiscData(1);
    }
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", onGainFocus__17cOVState_TOPTIMESP8cUIState);
#ifdef SKIP_ASM
// Pulses the rows of the new high scores (the second player's too in a multiplayer game).
void cOVState_TOPTIMES::onGainFocus(cUIState* pPrevState)
{
    cUIState::onGainFocus(pPrevState);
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

INCLUDE_ASM("fe/ovstatenewrecord", onWidgetMenu__17cOVState_TOPTIMESP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_TOPTIMES::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    if (Event == cUIMenu::kONNEXT) {
        return defaultWidgetMenuResult();
    }
    return cUIThing::kDONOTHING;
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", onWidgetEvent__17cOVState_TOPTIMESP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_TOPTIMES::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget && Event == cUIState::kONNEXT) {
        handleNext(pWidget);
    }
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", handleNext__17cOVState_TOPTIMESP8cUIThing);
#ifdef SKIP_ASM
// Acts on the chosen button's misc data, once.
void cOVState_TOPTIMES::handleNext(cUIThing* pWidget)
{
    if (!mIsNextScreenPending) {
        switch (pWidget->getMiscData()) {
        case 0:
            mIsNextScreenPending = true;
            cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
            break;
        case 1:
            mIsNextScreenPending = true;
            cOVStateManager::triggerOverlay(kOVSTATE_SAVEOPTIONS); // value unnamed on the PS2
            break;
        }
    }
}
#endif

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F578);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F588);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F598);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F5A8);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F5B8);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F5D0);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F5E0);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F5F0);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F608);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F618);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F630);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F648);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F660);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F670);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F688);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F6A0);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F6B8);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F6D0);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F6E8);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F700);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F718);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F730);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F748);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F760);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F770);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F788);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F7A0);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F7B8);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F7C8);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F7D8);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F7E8);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F7F8);

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F808);

#ifdef SKIP_ASM
// fe/ovstatepause's menu option, help and icon names (its gPauseOptionStrings, gPauseHelpStrings and gMenuItemIcons
// point at them). In retail they are literals of those tables, but the unity build put them here, between this
// unit's strings ("saverecords" sits among them) and in the small data after this unit's; ovstatepause links from
// C++, so its tables keep the retail names and the C++ build defines them here.
extern const char D_0046F598[] = "kT_OVRCMNReturn";
extern const char D_0046F5B8[] = "kT_OVRCMNRestartEvent";
extern const char D_0046F5D0[] = "kT_BTNOptions";
extern const char D_0046F5E0[] = "kT_TITLEAudio";
extern const char D_0046F5F0[] = "kT_OVRCMNQuitToMain";
extern const char D_0046F608[] = "kT_CMNGiveUp";
extern const char D_0046F618[] = "kT_OVRCMNRestartChal";
extern const char D_0046F630[] = "kT_OVRCMNQuitChal";
extern const char D_0046F648[] = "kT_OVRCMNQuitComp";
extern const char D_0046F660[] = "kT_MAPSession";
extern const char D_0046F670[] = "kT_TITLETransport";
extern const char D_0046F688[] = "kT_TITLEMessages";
extern const char D_0046F6A0[] = "kT_OVRHELPGetBoarding";
extern const char D_0046F6B8[] = "kT_OVRHELPRestartComp";
extern const char D_0046F6D0[] = "kT_OVRHELPOptions";
extern const char D_0046F6E8[] = "kT_OVRHELPChangeMusic";
extern const char D_0046F700[] = "kT_MAPHELPQuitGame";
extern const char D_0046F718[] = "kT_OVRHELPRestartChal";
extern const char D_0046F730[] = "kT_OVRHELPQuitChal";
extern const char D_0046F748[] = "kT_OVRHELPQuitComp";
extern const char D_0046F760[] = "kT_OVRHELPMAP";
extern const char D_0046F770[] = "kT_MAPHELPTransport";
extern const char D_0046F788[] = "kT_OVRHELPMessages";
extern const char D_0046F7A0[] = "kT_CMNQuitToOnline";
extern const char D_0046F7B8[] = "transporticon";
extern const char D_0046F7C8[] = "conticon";
extern const char D_0046F7D8[] = "rstarticon";
extern const char D_0046F7E8[] = "radioicon";
extern const char D_0046F7F8[] = "sessionicon";
extern const char D_0046F808[] = "messicon";
char D_004A2448[] = "Debug";
char D_004A2450[] = "opticon";
char D_004A2458[] = "hexicon";
char D_004A2460[] = "mapicon";
#endif

INCLUDE_RODATA("fe/ovstatenewrecord", D_0046F818);

