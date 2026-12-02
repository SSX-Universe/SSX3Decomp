#include "common.h"
#include "main/game.h"
#include "main/gamestate.h"
#include "main/ssxapp.h"
#include "ui/uistatestack.h"
#include "fe/felocale.h"
#include "bx/hashname.h"
#include "fe/ovstatenewrecord.h"
#include "network/gamecomm.h"
#include "be/belibrary.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "main/gamemodeman.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"
#include "ui/uithread.h"
#include <stdio.h>

INCLUDE_ASM("fe/ovstatenewrecord", onCreateScreen__22cOVState_HEAT_PREEVENT);

INCLUDE_ASM("fe/ovstatenewrecord", onGainFocus__22cOVState_HEAT_PREEVENTP8cUIState);
#ifdef SKIP_ASM
void cOVState_HEAT_PREEVENT::onGainFocus(cUIState* previous)
{
    cUIState::onGainFocus(previous);
    cBENewPlayerInterface* player =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));

    char name[0x20];
    sprintf(name, "rider%d", player->getHumanRider(false) + 1);
    triggerTextFade(name, "@TextPulseWhiteOrange");
    if (race->getGamePath() == 2) { // an eBEGamePath value
        sprintf(name, "rider%d", player->getHumanRider(true) + 1);
        triggerTextFade(name, "@TextPulseWhiteOrange");
    }

    if (cGameComm::instance) {
        cGameComm::instance->mOverlayTimeout = 1200;
    }
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", onLoseFocus__22cOVState_HEAT_PREEVENTP8cUIState);
#ifdef SKIP_ASM
void cOVState_HEAT_PREEVENT::onLoseFocus(cUIState* next)
{
    if (cGameComm::instance) {
        cGameComm::instance->mOverlayTimeout = -1;
    }
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", onUpdate__22cOVState_HEAT_PREEVENT);
#ifdef SKIP_ASM
void cOVState_HEAT_PREEVENT::onUpdate()
{
    cOVState::onUpdate();
    if (cGameComm::instance && cGameComm::instance->isOverlayTimeout()) {
        cGameComm::instance->mOverlayTimeout = -1;
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
    }
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", onCreateScreen__21cUnknownOVState472778);

INCLUDE_ASM("fe/ovstatenewrecord", onGainFocus__21cUnknownOVState472778P8cUIState);
#ifdef SKIP_ASM
void cUnknownOVState472778::onGainFocus(cUIState* previous)
{
    cUIState::onGainFocus(previous);
    cBENewRaceInterface* race =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));

    cGameModeMan* gameModeMan = SSXApp->getGameManager();
    triggerTextFade("p0rider", "@TextPulseWhiteOrange");
    if (gameModeMan->iHeatNum == 2) {
        triggerTextFade("p0dashes", "@TextPulseWhiteOrange");
    } else {
        triggerTextFade("p0run1", "@TextPulseWhiteOrange");
    }
    if (race->getGamePath() == 2) { // an eBEGamePath value
        triggerTextFade("p1rider", "@TextPulseWhiteOrange");
        triggerTextFade("p1dashes", "@TextPulseWhiteOrange");
    }

    cAudioInterface::bxAudio()->func_00294F78(14);
    cAudioInterface::bxAudio()->func_002A31C0();
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", onCreateScreen__21cUnknownOVState4726A0);

INCLUDE_ASM("fe/ovstatenewrecord", onGainTransition__21cUnknownOVState4726A0b);
#ifdef SKIP_ASM
bool cUnknownOVState4726A0::onGainTransition(bool gained)
{
    if (gained) {
        cBENewRaceInterface* race =
            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        int mode = race->getGameMode();
        if (mode == kGAMEMODE_BIGAIR || mode == kGAMEMODE_TIMETRIAL) {
            cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("screendata"));
            t3Vector pos;
            thing->getPosition(pos);
            thing->setPosition(t3Vector(pos.x + 130.0f, pos.y, pos.z));
        } else if (mode == kGAMEMODE_FREERIDE || mode == kGAMEMODE_TIMECHALLENGE) {
            cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("vsGroup"));
            t3Vector pos;
            thing->getPosition(pos);
            thing->setPosition(t3Vector(pos.x, pos.y + 40.0f, pos.z));

            thing = mpScreen->getObjectByHashName(GetHashValue32("objectives"));
            thing->getPosition(pos);
            thing->setPosition(t3Vector(pos.x, pos.y + 67.0f, pos.z));

            thing = mpScreen->getObjectByHashName(GetHashValue32("topScoreGroup"));
            thing->getPosition(pos);
            thing->setPosition(t3Vector(pos.x, pos.y - 48.0f, pos.z));
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", onGainFocus__21cUnknownOVState4726A0P8cUIState);
#ifdef SKIP_ASM
void cUnknownOVState4726A0::onGainFocus(cUIState* previous)
{
    cUIState::onGainFocus(previous);
    if (cGameComm::instance) {
        cGameComm::instance->mOverlayTimeout = 1200;
    }
    cAudioInterface::bxAudio()->func_00294F78(14);
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", onLoseFocus__21cUnknownOVState4726A0P8cUIState);
#ifdef SKIP_ASM
void cUnknownOVState4726A0::onLoseFocus(cUIState* next)
{
    if (cGameComm::instance) {
        cGameComm::instance->mOverlayTimeout = -1;
    }
    cAudioInterface::bxAudio()->func_002872A8();
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", onUpdate__21cUnknownOVState4726A0);
#ifdef SKIP_ASM
void cUnknownOVState4726A0::onUpdate()
{
    cOVState::onUpdate();
    if (cGameComm::instance && cGameComm::instance->isOverlayTimeout()) {
        cGameComm::instance->mOverlayTimeout = -1;
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
    }
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", func_001FD190__Fi);
#ifdef SKIP_ASM
// The localized name of a peak event (6-11; the enum isn't named yet). 0 for any other value.
unsigned short* func_001FD190(int event)
{
    switch (event) {
    case 6:
        return SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_EventPk1Race"));
    case 7:
        return SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_EventPk2Race"));
    case 8:
        return SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_EventAllPeakRace"));
    case 9:
        return SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_EventPk1Jam"));
    case 10:
        return SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_EventPk2Jam"));
    case 11:
        return SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_EventAllPeakJam"));
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", onCreateScreen__21cUnknownOVState4725C8);
#ifdef SKIP_ASM
void cUnknownOVState4725C8::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("68rival_pre"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
    }

    cUIScreen* background =
        getEngine()->addScreenByHashName(this, GetHashValue32("OV_darkblue"), 0);
    if (background) {
        background->playFrame(0, static_cast<cUIThread::tType>(0));
    }

    cOVState::onCreateScreen();
    cAudioInterface::bxAudio()->func_00294F78(14);
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", onGainTransition__21cUnknownOVState4725C8b);

INCLUDE_ASM("fe/ovstatenewrecord", onWidgetMenu__21cUnknownOVState4725C8P7cUIMenuUiUi);
#ifdef SKIP_ASM
int cUnknownOVState4725C8::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index)
{
    if (event == 6) {
        return 0x101;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/ovstatenewrecord", onWidgetEvent__21cUnknownOVState4725C8P8cUIThingUi);
#ifdef SKIP_ASM
// Event 5 closes the screen and the overlay.
void cUnknownOVState4725C8::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == 5) {
        cOVStateManager::mStatus = kOVSTATUS_PURGENORMAL;
        SSXApp->getGame()->getCurrentStateInstance()->overlayDone();
        cAudioInterface::bxAudio()->func_002872A8();
        getEngine()->getStateStack()->pop(1);
    }
}
#endif

