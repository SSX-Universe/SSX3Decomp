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

INCLUDE_ASM("_Unknown/cOVState_TOPTIMES", onCreateScreen__17cOVState_TOPTIMES);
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
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        strcpy(title, func_001FD190(event));
        break;
    case 5:
        strcpy(format, "%S - Jam");
        sprintf(title, format, newRace->getLocationName());
        break;
    default: {
        unsigned short* eventName = 0;
        switch (mode) {
        case 0:
        case 5:
            eventName = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnRaceCaps"));
            break;
        case 1:
            eventName = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnSlopeCaps"));
            break;
        case 2:
            eventName = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnBigAirCaps"));
            break;
        case 3:
            eventName = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnPipeCaps"));
            break;
        }
        strcpy(format, "%S - %s");
        sprintf(title, format, newRace->getLocationName(), eventName);
        break;
    }
    }
    static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("track_xxx")))->setUnicodeString(title);

    if (newRace->getGameMode() == 0 || newRace->getGameMode() == 5) {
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
        text->setAsciiString(score->func_00155208(i - 1));
        sprintf(name, "with0%d", i);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        text->setAsciiString(score->func_00155190(i - 1));
        sprintf(name, "time0%d", i);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (isTime == true) {
            sprintf(value, func_0020A1A8(score->func_00155130(i - 1)));
        } else {
            sprintf(value, "%d", score->func_00155130(i - 1));
        }
        text->setAsciiString(value);
    }
    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGOverlayPopup);
}
#endif

INCLUDE_ASM("_Unknown/cOVState_TOPTIMES", onWidgetCreate__17cOVState_TOPTIMESP8cUIThing);
#ifdef SKIP_ASM
// The continue button reads "Continue" or "Return" by the overlay manager's misc data; the save-records
// button gets misc data 1.
void cOVState_TOPTIMES::onWidgetCreate(cUIThing* thing)
{
    unsigned int name = thing->getHashName();
    if (name == GetHashValue32("continue")) {
        cUIText* text = static_cast<cUIText*>(thing);
        if (cOVStateManager::mMiscData == 0) {
            text->setUnicodeStringByID(GetHashValue32("kT_CMNContinue"));
        } else {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNReturn"));
        }
        thing->setMiscData(0);
    } else if (name == GetHashValue32("saverecords")) {
        thing->setMiscData(1);
    }
}
#endif

INCLUDE_ASM("_Unknown/cOVState_TOPTIMES", onGainFocus__17cOVState_TOPTIMESP8cUIState);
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

INCLUDE_ASM("_Unknown/cOVState_TOPTIMES", onWidgetMenu__17cOVState_TOPTIMESP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_TOPTIMES::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value)
{
    if (event == cUIMenu::kONNEXT) {
        return defaultWidgetMenuResult();
    }
    return cUIThing::kDONOTHING;
}
#endif

INCLUDE_ASM("_Unknown/cOVState_TOPTIMES", onWidgetEvent__17cOVState_TOPTIMESP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_TOPTIMES::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == cUIState::kONNEXT) {
        handleNext(thing);
    }
}
#endif

INCLUDE_ASM("_Unknown/cOVState_TOPTIMES", handleNext__17cOVState_TOPTIMESP8cUIThing);
#ifdef SKIP_ASM
// Acts on the chosen button's misc data, once.
void cOVState_TOPTIMES::handleNext(cUIThing* thing)
{
    if (!mIsNextScreenPending) {
        switch (thing->getMiscData()) {
        case 0:
            mIsNextScreenPending = true;
            cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
            break;
        case 1:
            mIsNextScreenPending = true;
            cOVStateManager::triggerOverlay(static_cast<tOVStateEnum>(0x13)); // value unnamed on the PS2
            break;
        }
    }
}
#endif
