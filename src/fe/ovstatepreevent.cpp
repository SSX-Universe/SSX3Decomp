#include "common.h"
#include "main/game.h"
#include "main/gamestate.h"
#include "main/ssxapp.h"
#include "ui/uistatestack.h"
#include "fe/felocale.h"
#include "bx/hashname.h"
#include "fe/ovstatepreevent.h"
#include "network/gamecomm.h"
#include "be/belibrary.h"
#include "be/beintnewrace.h"
#include "be/beintcharacter.h"
#include "be/beintscore.h"
#include "ai/ai.h"
#include "ui/uitext.h"
#include "util/bxustr.h"
#include "be/beintplayer.h"
#include "be/beintreward.h"
#include "main/gamemodeman.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"
#include "ui/uithread.h"
#include <stdio.h>

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A24F0[] = "%s (%s)";
char D_004A24F8[] = "topTime";
char D_004A2500[] = "bullet1";
char D_004A2508[] = "p0rider";
char D_004A2510[] = "p0run1";
char D_004A2518[] = "p1rider";
char D_004A2520[] = "name";
char D_004A2528[] = "obj1";
char D_004A2530[] = "obj2";
char D_004A2538[] = "bullet2";
char D_004A2540[] = "vs";
char D_004A2548[] = "vsGroup";
#endif

INCLUDE_ASM("fe/ovstatepreevent", onCreateScreen__22cOVState_HEAT_PREEVENT);
#ifdef SKIP_ASM
void cOVState_HEAT_PREEVENT::onCreateScreen()
{
    char name[0x20];
    unsigned short location[0x38];
    unsigned short line[0x68];
    char buf[0xD0];
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("40race_pre"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cUIScreen* background =
        getEngine()->addScreenByHashName(this, GetHashValue32("OV_darkblue"), 0);
    if (background) {
        background->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cOVTemplate_Simple::onCreateScreen();

    cBENewPlayerInterface* player =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBECharacterInterface* character =
        static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
    cBENewRaceInterface* race =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBEScoreInterface* score =
        static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    cGameModeMan* gameModeMan = SSXApp->getGameManager();
    int heat = gameModeMan->iHeatNum;
    int human0 = player->getHumanRider(false);
    int human1 = player->getHumanRider(true);

    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("track_event")));
    strcpy(location, race->getLocationName());
    unsigned short* caps = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_cmnRaceCaps"));
    sprintf(line, "%s - %s", location, caps);
    text->setUnicodeString(line);

    hideObjSafe("tab_qualifier");
    hideObjSafe("tab_semifinal");
    hideObjSafe("tab_final");
    if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
        switch (heat) {
        case 0:
        case 1:
            showObjSafe("tab_qualifier");
            break;
        case 2:
            showObjSafe("tab_semifinal");
            break;
        case 3:
            showObjSafe("tab_final");
            break;
        }
        hideObjSafe("title");
    } else {
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title")));
        if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) { // an eBEGamePath value
            text->setUnicodeStringByID(GetHashValue32("kT_CMNStateMultiPlay"));
        } else {
            text->setUnicodeStringByID(GetHashValue32("kT_CMNStateQuickPlay"));
        }
    }

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("objTextLine1")));
    if (heat == 1) {
        text->setUnicodeStringByID(GetHashValue32("kT_CMNRaceTop3SemiFinal"));
    } else if (heat == 2) {
        text->setUnicodeStringByID(GetHashValue32("kT_OVRRaceObjectives20"));
    } else {
        text->setUnicodeStringByID(GetHashValue32("kT_OVRRaceObjectives15"));
    }

    int numRiders = SSXApp->Game->AI->NumberOfRidersAllocated;
    for (int i = 0; i < 6; i++) {
        int chr = gameModeMan->iCharacters[i];
        int alt = gameModeMan->iCheatCharacters[i];
        sprintf(name, "rider%d", i + 1);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (i < numRiders) {
            if (race->getGamePath() == kGAMEPATH_MULTIPLAYER && i == human0) { // an eBEGamePath value
                sprintf(buf, "%s (%s)", character->getShortNameByCharacter(chr, alt), player->getUserName(i));
                text->setAsciiString(buf);
            } else if (race->getGamePath() == kGAMEPATH_MULTIPLAYER && i == human1) {
                sprintf(buf, "%s (%s)", character->getShortNameByCharacter(chr, alt), player->getUserName(i));
                text->setAsciiString(buf);
            } else {
                text->setAsciiString(character->getShortNameByCharacter(chr, alt));
            }
        } else {
            text->setVisible(false);
        }
    }

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("topTime")));
    text->setAsciiString(getTimeString(score->getCurrentHighScore(0)));
    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGOverlayPopup);
    cAudioInterface::bxAudio()->PlayPreEventSpeech();
}
#endif

INCLUDE_ASM("fe/ovstatepreevent", onGainFocus__22cOVState_HEAT_PREEVENTP8cUIState);
#ifdef SKIP_ASM
void cOVState_HEAT_PREEVENT::onGainFocus(cUIState* pPrevState)
{
    cUIState::onGainFocus(pPrevState);
    cBENewPlayerInterface* player =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));

    char name[0x20];
    sprintf(name, "rider%d", player->getHumanRider(false) + 1);
    triggerTextFade(name, "@TextPulseWhiteOrange");
    if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) { // an eBEGamePath value
        sprintf(name, "rider%d", player->getHumanRider(true) + 1);
        triggerTextFade(name, "@TextPulseWhiteOrange");
    }

    if (cGameComm::mGameComm) {
        cGameComm::mGameComm->mOverlayTimeout = 1200;
    }
}
#endif

INCLUDE_ASM("fe/ovstatepreevent", onLoseFocus__22cOVState_HEAT_PREEVENTP8cUIState);
#ifdef SKIP_ASM
void cOVState_HEAT_PREEVENT::onLoseFocus(cUIState* pPrevState)
{
    if (cGameComm::mGameComm) {
        cGameComm::mGameComm->mOverlayTimeout = -1;
    }
}
#endif

INCLUDE_ASM("fe/ovstatepreevent", onUpdate__22cOVState_HEAT_PREEVENT);
#ifdef SKIP_ASM
void cOVState_HEAT_PREEVENT::onUpdate()
{
    cOVState::onUpdate();
    if (cGameComm::mGameComm && cGameComm::mGameComm->isOverlayTimeout()) {
        cGameComm::mGameComm->mOverlayTimeout = -1;
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
    }
}
#endif

INCLUDE_ASM("fe/ovstatepreevent", onCreateScreen__27cOVState_FREESTYLE_PREEVENT);
#ifdef SKIP_ASM
void cOVState_FREESTYLE_PREEVENT::onCreateScreen()
{
    unsigned short location[0x38];
    unsigned short line[0x68];
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("41freestyle_pre"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cUIScreen* background =
        getEngine()->addScreenByHashName(this, GetHashValue32("OV_darkblue"), 0);
    if (background) {
        background->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cOVTemplate_Simple::onCreateScreen();

    cBENewRaceInterface* race =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* player =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBECharacterInterface* character =
        static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
    cBEScoreInterface* score =
        static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    cGameModeMan* gameModeMan = SSXApp->getGameManager();
    int heat = gameModeMan->iHeatNum;

    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("track_event")));
    strcpy(location, race->getLocationName());
    unsigned short* caps = 0;
    switch (race->getGameMode()) {
    case kGAMEMODE_SLOPESTYLE:
        caps = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_cmnSlopeCaps"));
        break;
    case kGAMEMODE_BIGAIR:
        caps = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_cmnBigAirCaps"));
        break;
    case kGAMEMODE_HALFPIPE:
        caps = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_cmnPipeCaps"));
        break;
    }
    sprintf(line, "%s - %s", location, caps);
    text->setUnicodeString(line);

    cUIText* objective1 = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("objText1")));
    cUIText* objective2 = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("objText2")));
    if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
        if (heat == 1) {
            objective1->setUnicodeStringByID(GetHashValue32("kT_FSOBJ2HeatsQF"));
            objective2->setUnicodeStringByID(GetHashValue32("kT_FSOBJHeatsGrandTtl"));
        } else if (heat == 2) {
            unsigned short earn[800];
            int target = gameModeMan->getHeatScore(cGameModeMan::iCharRank[2], 0);
            target += gameModeMan->getHeatScore(cGameModeMan::iCharRank[2], 1);
            int needed = target - gameModeMan->getHeatScore(player->getHumanRider(false), 0);
            if (needed > 0) {
                unsigned short* format = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_FSOBJEarnXpts"));
                sprintf(earn, format, needed);
                objective1->setUnicodeString(earn);
            } else {
                objective1->setUnicodeStringByID(GetHashValue32("kT_CMNHELPEarnedEnoughPoints"));
            }
            objective2->setVisible(false);
            hideObjSafe("bullet1");
        } else {
            objective1->setUnicodeStringByID(GetHashValue32("kT_FSOBJFinalSolo"));
            objective2->setUnicodeStringByID(GetHashValue32("kT_OVRCMNPlaceTop3Medal"));
        }
    } else {
        objective1->setUnicodeStringByID(GetHashValue32("kT_OVRCMNPlaceTop3Medal"));
        if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) { // an eBEGamePath value
            objective2->setVisible(false);
        } else if (race->getGameMode() == kGAMEMODE_SLOPESTYLE) {
            objective2->setUnicodeStringByID(GetHashValue32("kT_OVRCMNCollPointAndMulti"));
        } else {
            objective2->setUnicodeStringByID(GetHashValue32("kT_OVRCMNCollPointIcons"));
        }
    }

    hideObjSafe("heat1_tab");
    hideObjSafe("heat2_tab");
    hideObjSafe("finalheat_tab");
    if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
        switch (heat) {
        case 0:
        case 1:
            showObjSafe("heat1_tab");
            break;
        case 2:
            showObjSafe("heat2_tab");
            break;
        case 3:
            showObjSafe("finalheat_tab");
            break;
        }
        hideObjSafe("title");
    } else {
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title")));
        if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) { // an eBEGamePath value
            text->setUnicodeStringByID(GetHashValue32("kT_CMNStateMultiPlay"));
        } else {
            text->setUnicodeStringByID(GetHashValue32("kT_CMNStateQuickPlay"));
        }
    }

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("heat1")));
    if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
        if (heat >= 3) {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNScoreColon"));
        } else {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNHeat1"));
        }
        if (heat == 1 || heat == 3) {
            hideObjSafe("column_secondrun");
            hideObjSafe("column_total");
        }
    } else {
        text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNScoreColon"));
        hideObjSafe("column_secondrun");
        hideObjSafe("column_total");
    }

    char name[0x20];
    char number[0x10];
    char totalName[0x20];
    char totalNumber[0x20];
    for (int i = 1, slot = 0; i < 4; i++, slot++) {
        int rider = cGameModeMan::iCharRank[slot];
        if (rider == player->getHumanRider(false)) {
            slot++;
            rider = cGameModeMan::iCharRank[slot];
        }

        sprintf(name, "rider_%d", i);
        cUIText* cell = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (cell) {
            cell->setAsciiString(character->getShortNameByCharacter(gameModeMan->iCharacters[rider],
                                                                   gameModeMan->iCheatCharacters[rider]));
        }

        sprintf(name, "run_1.%d", i);
        cell = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (cell) {
            sprintf(number, "%d", gameModeMan->getHeatScore(rider, heat == 3 ? 2 : 0));
            cell->setAsciiString(number);
        }

        sprintf(name, "run_2.%d", i);
        cell = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT && heat == 2) {
            sprintf(number, "%d", gameModeMan->getHeatScore(rider, 1));
            cell->setAsciiString(number);
            sprintf(totalName, "total_%d", i);
            cell = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(totalName)));
            int first = gameModeMan->getHeatScore(rider, 0);
            sprintf(totalNumber, "%d", first + gameModeMan->getHeatScore(rider, 1));
            cell->setAsciiString(totalNumber);
        } else {
            cell->setAsciiString("- - -");
        }
    }

    int human = player->getHumanRider(false);
    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("p0rider")));
    int charID = player->getRiderCharID(human);
    text->setAsciiString(character->getShortNameByCharacter(charID, player->getRiderCheatCharID(human)));

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("p0run1")));
    if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT && heat == 2) {
        int first = gameModeMan->getHeatScore(player->getHumanRider(false), 0);
        sprintf(name, "%d", first);
        text->setAsciiString(name);
    } else {
        text->setAsciiString("- - -");
    }

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("p1rider")));
    if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) { // an eBEGamePath value
        human = player->getHumanRider(true);
        charID = player->getRiderCharID(human);
        text->setAsciiString(character->getShortNameByCharacter(charID, player->getRiderCheatCharID(human)));
    } else {
        text->setVisible(false);
        hideObjSafe("p1dashes");
    }

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("topScore")));
    int best = score->getCurrentHighScore(0);
    sprintf(name, "%d", best);
    text->setAsciiString(name);
}
#endif

INCLUDE_ASM("fe/ovstatepreevent", onGainFocus__27cOVState_FREESTYLE_PREEVENTP8cUIState);
#ifdef SKIP_ASM
void cOVState_FREESTYLE_PREEVENT::onGainFocus(cUIState* previous)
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
    if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) { // an eBEGamePath value
        triggerTextFade("p1rider", "@TextPulseWhiteOrange");
        triggerTextFade("p1dashes", "@TextPulseWhiteOrange");
    }

    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGOverlayPopup);
    cAudioInterface::bxAudio()->PlayPreEventSpeech();
}
#endif

INCLUDE_ASM("fe/ovstatepreevent", onCreateScreen__32cOVState_MULTIFREESTYLE_PREEVENT);
#ifdef SKIP_ASM
void cOVState_MULTIFREESTYLE_PREEVENT::onCreateScreen()
{
    unsigned short location[0x38];
    unsigned short line[0x68];
    char riderName[0x20];
    unsigned short versus[0x130];
    char number[0x20];
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("50multifs_pre"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cUIScreen* background =
        getEngine()->addScreenByHashName(this, GetHashValue32("OV_darkblue"), 0);
    if (background) {
        background->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cOVState::onCreateScreen();

    cBENewPlayerInterface* player =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBECharacterInterface* character =
        static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
    cBEScoreInterface* score =
        static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    int event = race->getGameEvent();
    int mode = race->getGameMode();

    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title1")));
    text->setUnicodeStringByID(GetHashValue32("kT_CMNStateMultiPlay"));

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title2")));
    strcpy(location, race->getLocationName());
    unsigned short* caps = 0;
    switch (race->getGameMode()) {
    case kGAMEMODE_TIMECHALLENGE:
        caps = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_cmnRaceCaps"));
        break;
    case kGAMEMODE_SLOPESTYLE:
        caps = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_cmnSlopeCaps"));
        break;
    case kGAMEMODE_BIGAIR:
        caps = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_cmnBigAirCaps"));
        break;
    case kGAMEMODE_HALFPIPE:
        caps = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_cmnPipeCaps"));
        break;
    }
    const char* format = "%s - %s";
    if (mode == kGAMEMODE_PNTSCHALLENGE) {
        sprintf(line, "%s - Jam", location);
    } else {
        sprintf(line, format, location, caps);
    }
    text->setUnicodeString(line);

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("name")));
    if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) { // an eBEGamePath value
        text->setAsciiString(player->getUserName(0));
    } else {
        text->setAsciiString(character->getShortName(player->getHumanRider(false)));
    }

    cUIText* objective = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("obj1")));
    if (mode >= 1 && mode <= 3) {
        showObjSafe("obj2");
        showObjSafe("bullet2");
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("obj2")));
        if (mode == kGAMEMODE_SLOPESTYLE) {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNCollPointAndMulti"));
        } else {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNCollPointIcons"));
        }
    } else {
        hideObjSafe("obj2");
        hideObjSafe("bullet2");
    }

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title1")));
    text->setUnicodeStringByID(GetHashValue32("kT_CMNStateMultiPlay"));

    if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) { // an eBEGamePath value
        strcpy(riderName, player->getUserName(1));
    } else {
        strcpy(riderName, character->getShortName(player->getHumanRider(true)));
    }
    unsigned short* versusFormat = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_OVRCMNVs"));
    sprintf(versus, versusFormat, riderName);
    static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("vs")))->setUnicodeString(versus);

    if (mode == kGAMEMODE_BIGAIR || mode == kGAMEMODE_HALFPIPE) {
        hideObjSafe("screendata1");
    } else if (mode == kGAMEMODE_TIMECHALLENGE || mode == kGAMEMODE_PNTSCHALLENGE) {
        hideObjSafe("screendata");
        hideObjSafe("screendata1");
    }

    if (event == kGAMEEVENT_RIVALTIME) {
        objective->setUnicodeStringByID(GetHashValue32("kT_HELPFirstToBottom"));
    } else {
        objective->setUnicodeStringByID(GetHashValue32("kT_OVRCMNBeatOppMaxTrick"));
    }

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("topScoreLabel")));
    if (event == kGAMEEVENT_RIVALTIME || event == kGAMEEVENT_RACE) {
        text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNRecordTime"));
        int best = score->getCurrentHighScore(0);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("topScore")));
        text->setAsciiString(getTimeString(best));
    } else {
        text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNRecordScore"));
        int best = score->getCurrentHighScore(0);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("topScore")));
        sprintf(number, "%d", best);
        text->setAsciiString(number);
    }
}
#endif

INCLUDE_ASM("fe/ovstatepreevent", onGainTransition__32cOVState_MULTIFREESTYLE_PREEVENTb);
#ifdef SKIP_ASM
bool cOVState_MULTIFREESTYLE_PREEVENT::onGainTransition(bool gained)
{
    if (gained) {
        cBENewRaceInterface* race =
            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        int mode = race->getGameMode();
        if (mode == kGAMEMODE_BIGAIR || mode == kGAMEMODE_HALFPIPE) {
            cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("screendata"));
            t3Vector pos;
            thing->getPosition(pos);
            thing->setPosition(t3Vector(pos.Vector.X + 130.0f, pos.Vector.Y, pos.Vector.Z));
        } else if (mode == kGAMEMODE_TIMECHALLENGE || mode == kGAMEMODE_PNTSCHALLENGE) {
            cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("vsGroup"));
            t3Vector pos;
            thing->getPosition(pos);
            thing->setPosition(t3Vector(pos.Vector.X, pos.Vector.Y + 40.0f, pos.Vector.Z));

            thing = mpScreen->getObjectByHashName(GetHashValue32("objectives"));
            thing->getPosition(pos);
            thing->setPosition(t3Vector(pos.Vector.X, pos.Vector.Y + 67.0f, pos.Vector.Z));

            thing = mpScreen->getObjectByHashName(GetHashValue32("topScoreGroup"));
            thing->getPosition(pos);
            thing->setPosition(t3Vector(pos.Vector.X, pos.Vector.Y - 48.0f, pos.Vector.Z));
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatepreevent", onGainFocus__32cOVState_MULTIFREESTYLE_PREEVENTP8cUIState);
#ifdef SKIP_ASM
void cOVState_MULTIFREESTYLE_PREEVENT::onGainFocus(cUIState* previous)
{
    cUIState::onGainFocus(previous);
    if (cGameComm::mGameComm) {
        cGameComm::mGameComm->mOverlayTimeout = 1200;
    }
    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGOverlayPopup);
}
#endif

INCLUDE_ASM("fe/ovstatepreevent", onLoseFocus__32cOVState_MULTIFREESTYLE_PREEVENTP8cUIState);
#ifdef SKIP_ASM
void cOVState_MULTIFREESTYLE_PREEVENT::onLoseFocus(cUIState* next)
{
    if (cGameComm::mGameComm) {
        cGameComm::mGameComm->mOverlayTimeout = -1;
    }
    cAudioInterface::bxAudio()->StartChallengeMusic();
}
#endif

INCLUDE_ASM("fe/ovstatepreevent", onUpdate__32cOVState_MULTIFREESTYLE_PREEVENT);
#ifdef SKIP_ASM
void cOVState_MULTIFREESTYLE_PREEVENT::onUpdate()
{
    cOVState::onUpdate();
    if (cGameComm::mGameComm && cGameComm::mGameComm->isOverlayTimeout()) {
        cGameComm::mGameComm->mOverlayTimeout = -1;
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
    }
}
#endif

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FBC8);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FBD8);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FBE8);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FBF8);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FC08);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FC20);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FC38);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FC48);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FC60);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FC78);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FC90);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FCA0);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FCB0);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FCC0);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FCD8);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FCF0);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FD08);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FD20);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FD38);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FD58);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FD70);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FD80);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FD90);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FDA0);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FDB0);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FDC8);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FDD8);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FDE8);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FDF8);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FE08);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FE18);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FE28);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FE38);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FE50);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FE70);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FE80);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FE98);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FEB0);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FEC0);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FED0);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FEE0);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FEF0);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FF08);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FF18);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FF28);

INCLUDE_ASM("fe/ovstatepreevent", getPeakEventName__Fi);
#ifdef SKIP_ASM
// The localized name of a peak event (6-11; the enum isn't named yet). 0 for any other value.
unsigned short* getPeakEventName(int event)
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

INCLUDE_ASM("fe/ovstatepreevent", onCreateScreen__23cOVState_RIVAL_PREEVENT);
#ifdef SKIP_ASM
void cOVState_RIVAL_PREEVENT::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("68rival_pre"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cUIScreen* background =
        getEngine()->addScreenByHashName(this, GetHashValue32("OV_darkblue"), 0);
    if (background) {
        background->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cOVState::onCreateScreen();
    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGOverlayPopup);
}
#endif

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FF58);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FF68);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FF80);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FF98);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FFB0);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FFD0);

INCLUDE_RODATA("fe/ovstatepreevent", D_0046FFE0);

INCLUDE_RODATA("fe/ovstatepreevent", D_00470000);

INCLUDE_RODATA("fe/ovstatepreevent", D_00470018);

INCLUDE_RODATA("fe/ovstatepreevent", D_00470030);

INCLUDE_RODATA("fe/ovstatepreevent", D_00470048);

INCLUDE_RODATA("fe/ovstatepreevent", D_00470068);

#ifdef VERSION_EU200 // v2.00's RIVAL_PREEVENT onGainTransition adds "kT_HELPMakeWayDnMtn"
INCLUDE_RODATA("fe/ovstatepreevent", D_EU200_0046FD40);
#endif

INCLUDE_RODATA("fe/ovstatepreevent", D_00470080);

INCLUDE_RODATA("fe/ovstatepreevent", D_00470098);

INCLUDE_ASM("fe/ovstatepreevent", onGainTransition__23cOVState_RIVAL_PREEVENTb);
#ifdef SKIP_ASM
// Fills the rival challenge texts on the first transition: the player's name, the title and challenge line, and
// the objectives and target for the event (4 and 5 the rival races, 6-8 the timed peaks, 9-11 the scored peaks).
bool cOVState_RIVAL_PREEVENT::onGainTransition(bool gained)
{
    unsigned short out[304];
    unsigned short format[0x18];
    unsigned short title[0x18];
    unsigned short name[0x20];
    unsigned short line[400];
    unsigned short number[0x20];
    unsigned short text[304];
    if (gained) {
        cBENewPlayerInterface* player =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        cBECharacterInterface* character =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
        cGameModeMan* gameMode = SSXApp->getGameManager();
        int event = race->getGameEvent();
        cUIText* thing = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("name")));
        thing->setAsciiString(character->getShortName(player->getHumanRider(false)));
        thing = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title2")));
        switch (event) {
        case kGAMEEVENT_RIVALTIME:
            strcpy(title, race->getLocationName());
            strcpy(format, "%s - %s");
            sprintf(out, format, title, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_cmnRaceCaps")));
            thing->setUnicodeString(out);
            break;
        case kGAMEEVENT_RIVALPOINTS:
            strcpy(title, race->getLocationName());
            strcpy(format, "%s - Jam");
            sprintf(out, format, title);
            thing->setUnicodeString(out);
            break;
        case kGAMEEVENT_TIME_PEAK1:
        case kGAMEEVENT_TIME_PEAK2:
        case kGAMEEVENT_TIME_PEAK3:
        case kGAMEEVENT_POINTS_PEAK1:
        case kGAMEEVENT_POINTS_PEAK2:
        case kGAMEEVENT_POINTS_PEAK3:
            thing->setUnicodeString(getPeakEventName(event));
            break;
        }
        cUIText* objective1 = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("obj1")));
        cUIText* objective2 = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("obj2")));
        thing = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title1")));
        thing->setUnicodeStringByID(GetHashValue32("kT_TITLERivalChallenge"));
        strcpy(name, character->getShortNameByCharacter(race->getRival(), 0));
        unsigned short* lineFormat;
        if (event >= kGAMEEVENT_RIVALTIME && event <= kGAMEEVENT_RIVALPOINTS) {
            lineFormat = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_OVRCMNChallengeBy"));
        } else if (event >= kGAMEEVENT_TIME_PEAK1 && event <= kGAMEEVENT_TIME_PEAK3) {
            lineFormat = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_HELPChalPeakRace"));
        } else {
            lineFormat = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_HELPChalPeakJam"));
        }
        sprintf(line, lineFormat, name);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("name")))->setUnicodeStringWrap(line);
        switch (event) {
        case kGAMEEVENT_RIVALTIME:
            objective1->setUnicodeStringByID(GetHashValue32("kT_HELPFirstToBottom"));
            objective2->setUnicodeStringByID(GetHashValue32("kT_HELPBeatChallengePeakRace"));
            if (race->getGamePath() == kGAMEPATH_SINGLEEVENT ||
                (race->getLocationID() == kLOCATION_ABC1 &&
                 !player->isEventLocked(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)),
                                        kGAMEEVENT_TIME_PEAK1)) ||
                (race->getLocationID() == kLOCATION_DBC2 &&
                 !player->isEventLocked(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)),
                                        kGAMEEVENT_TIME_PEAK2)) ||
                (race->getLocationID() == kLOCATION_EBC3 &&
                 !player->isEventLocked(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)),
                                        kGAMEEVENT_TIME_PEAK3))) {
                hideObjSafe("obj2");
                hideObjSafe("bullet2");
            }
            hideObjSafe("timescoretobeat");
            break;
        case kGAMEEVENT_RIVALPOINTS:
            objective1->setUnicodeStringByID(GetHashValue32("kT_HELPGetToBottomPoints"));
            objective2->setUnicodeStringByID(GetHashValue32("kT_HELPBeatChallPeakJam"));
            if (race->getGamePath() == kGAMEPATH_SINGLEEVENT ||
                (race->getLocationID() == kLOCATION_ABC1 &&
                 !player->isEventLocked(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)),
                                        kGAMEEVENT_POINTS_PEAK1)) ||
                (race->getLocationID() == kLOCATION_DBC2 &&
                 !player->isEventLocked(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)),
                                        kGAMEEVENT_POINTS_PEAK2)) ||
                (race->getLocationID() == kLOCATION_EBC3 &&
                 !player->isEventLocked(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)),
                                        kGAMEEVENT_POINTS_PEAK3))) {
                hideObjSafe("obj2");
                hideObjSafe("bullet2");
            }
            hideObjSafe("timescoretobeat");
            break;
        case kGAMEEVENT_TIME_PEAK1:
        case kGAMEEVENT_TIME_PEAK2:
        case kGAMEEVENT_TIME_PEAK3: {
            thing = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("timescoretobeat")));
            int seconds = gameMode->getTimeLimitSec();
            strcpy(number, getTimeString(seconds));
            unsigned short* label = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_OVRCMNTimeToBeatColon"));
            strcpy(title, "%s %s");
            sprintf(text, title, label, number);
            thing->setUnicodeStringWrap(text);
            objective1->setUnicodeStringByID(GetHashValue32("kT_HELPRaceToBottom"));
            if (event == kGAMEEVENT_TIME_PEAK3 || (event == kGAMEEVENT_TIME_PEAK2 && !reward->isPeakLocked(0, kPEAK_3)) ||
                (event == kGAMEEVENT_TIME_PEAK1 && !reward->isPeakLocked(0, kPEAK_2))) {
                objective2->setUnicodeStringByID(GetHashValue32("kT_HELPBeatPostedTime"));
            } else {
                objective2->setUnicodeStringByID(GetHashValue32("kT_HELPBeatPostedTimePass"));
            }
            break;
        }
        case kGAMEEVENT_POINTS_PEAK1:
        case kGAMEEVENT_POINTS_PEAK2:
        case kGAMEEVENT_POINTS_PEAK3: {
            int target = gameMode->uiPointTarget;
            unsigned short* label = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_OVRCMNScoreToBeatColon"));
            strcpy(title, "%s %d");
            sprintf(number, title, label, target);
            static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("timescoretobeat")))
                ->setUnicodeStringWrap(number);
            objective1->setUnicodeStringByID(GetHashValue32("kT_HELPMakeWayDnSlope"));
            if (event == kGAMEEVENT_POINTS_PEAK3 || (event == kGAMEEVENT_POINTS_PEAK2 && !reward->isPeakLocked(0, kPEAK_3)) ||
                (event == kGAMEEVENT_POINTS_PEAK1 && !reward->isPeakLocked(0, kPEAK_2))) {
                objective2->setUnicodeStringByID(GetHashValue32("kT_HELPBeatPostedScore"));
            } else {
                objective2->setUnicodeStringByID(GetHashValue32("kT_HELPBeatPostedScorePass"));
            }
            break;
        }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatepreevent", onWidgetMenu__23cOVState_RIVAL_PREEVENTP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_RIVAL_PREEVENT::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index)
{
    if (event == cUIMenu::kONNEXT) {
        return cUIThing::kDODEFAULT;
    }
    return cUIThing::kDONOTHING;
}
#endif

INCLUDE_ASM("fe/ovstatepreevent", onWidgetEvent__23cOVState_RIVAL_PREEVENTP8cUIThingUi);
#ifdef SKIP_ASM
// Event 5 closes the screen and the overlay.
void cOVState_RIVAL_PREEVENT::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == cUIState::kONNEXT) {
        cOVStateManager::mStatus = kOVSTATUS_PURGENORMAL;
        SSXApp->getGame()->getCurrentStateInstance()->overlayDone();
        cAudioInterface::bxAudio()->StartChallengeMusic();
        getEngine()->getStateStack()->pop(1);
    }
}
#endif

