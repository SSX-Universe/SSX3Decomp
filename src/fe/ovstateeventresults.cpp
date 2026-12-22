#include "common.h"
#include <stdio.h>
#include "main/gamemodeman.h"
#include "fe/ovstateeventresults.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "be/beintnetwork.h"
#include "network/gamecomm.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "be/be.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"
#include "ui/uimenu.h"
#include "ui/uitext.h"
#include "ui/uiicon.h"
#include "bx/appman.h"
#include "ui/uitextscroll.h"
#include "be/beintscore.h"
#include "be/beintreward.h"
#include "be/beintcharacter.h"
#include "fe/ovstatemap.h"
#include "util/bxustr.h"
#include "fe/felocale.h"
#include "fe/ovstates.h"
#include "ui/uiinput.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2150[] = "total";
char D_004A2158[] = "heat1";
char D_004A2160[] = "DNF";
char D_004A2168[] = "- - -";
char D_004A2170[] = "rider%d";
char D_004A2178[] = "rank%d";
char D_004A2180[] = "gold";
char D_004A2188[] = "silver";
char D_004A2190[] = "bronze";
char D_004A2198[] = "place%d";
char D_004A21A0[] = "3D Ov";
char D_004A21A8[] = "place6";
char D_004A21B0[] = "title1";
#endif

extern const char* kOverlayOptionLabelNames[]; // the overlay option label names (see unnamed_symbols.md)

INCLUDE_ASM("fe/ovstateeventresults", onCreateScreen__23cOVState_HEAT_STANDINGS);
#ifdef SKIP_ASM
// Fills the heat standings: the track and event title, each rider's name with their heat 1, heat 2 and total
// scores (DNF for a human who gave up), the human's place help line, and the overlay menu options.
void cOVState_HEAT_STANDINGS::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("42freestyle_standings"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cUIScreen* background = getEngine()->addScreenByHashName(this, GetHashValue32("OV_darkblue"), 0);
    if (background) {
        background->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cOVState::onCreateScreen();

    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBECharacterInterface* characters =
        static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
    int gameMode = cBENewRaceInterface::newRace.cGameMode;
    cGameModeMan* modes = SSXApp->GameModeMan;
    int heat = modes->iHeatNum;

    unsigned short location[0x38];
    unsigned short title[0x68];

    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("track_event")));
    strcpy(location, race->getLocationName());
    unsigned short* event = 0;
    switch (gameMode) {
    case kGAMEMODE_SLOPESTYLE:
        event = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnSlopeCaps"));
        break;
    case kGAMEMODE_BIGAIR:
        event = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnBigAirCaps"));
        break;
    case kGAMEMODE_HALFPIPE:
        event = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnPipeCaps"));
        break;
    }
    sprintf(title, "%s - %s", location, event);
    text->setUnicodeString(title);

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title")));
    switch (heat) {
    case 1:
        text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNQFHeat1Stand"));
        hideObjSafe("total");
        break;
    case 2:
        text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNQFHeat2Stand"));
        break;
    }

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("heat1")));
    if (cBENewRaceInterface::newRace.cGamePath != kGAMEPATH_WORLDCIRCUIT) {
        text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNScoreColon"));
    }

    bool finalNext = false;
    if (heat == 1 && modes->iNextHeat == 3) {
        finalNext = true;
    }

    int human2;
    bool gaveUp = false;
    {
    // A block of its own: the options array below reuses these buffers' stack.
    char name[0x20];
    char score[0x10];
    char total[0x20];
    int human = players->getHumanRider(false);
    human2 = players->getHumanRider(true);
    for (int i = 1; i < modes->iNumberAI + 2; i++) {
        int rider = cGameModeMan::iCharRank[i - 1];
        sprintf(name, "rider_%d", i);
        bool dnf = false;
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (i - 1 == cGameModeMan::iRanking[human]) {
            if (cGameModeMan::bGiveUp[human]) {
                dnf = true;
            }
        } else if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER && i - 1 == cGameModeMan::iRanking[human2]) {
            if (cGameModeMan::bGiveUp[human2]) {
                dnf = true;
            }
        }
        text->setAsciiString(
            characters->getShortNameByCharacter(modes->iCharacters[rider], modes->iCheatCharacters[rider]));

        sprintf(name, "run_1.%d", i);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (dnf && heat == 1) {
            text->setAsciiString("DNF");
            gaveUp = true;
        } else {
            sprintf(score, "%d", modes->getHeatScore(rider, 0));
            text->setAsciiString(score);
        }

        sprintf(name, "run_2.%d", i);
        cUIText* run2 = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        sprintf(name, "total_%d", i);
        cUIText* totalText = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (heat == 2 || finalNext) {
            if (dnf) {
                run2->setAsciiString("DNF");
                gaveUp = true;
                totalText->setVisible(false);
            } else {
                sprintf(score, "%d", modes->getHeatScore(rider, 1));
                run2->setAsciiString(score);
                int sum = modes->getHeatScore(rider, 0) + modes->getHeatScore(rider, 1);
                sprintf(total, "%d", sum);
                totalText->setAsciiString(total);
                if (i - 1 == cGameModeMan::iRanking[human] && finalNext) {
                    run2->setAsciiString("- - -");
                }
            }
        } else {
            run2->setAsciiString("- - -");
            totalText->setVisible(false);
        }
    }

    int current = -1;
    for (int place = 1; place < 7; place++) {
        sprintf(name, "help_current0%d", place);
        int rank = cGameModeMan::iRanking[players->getHumanRider(false)];
        int medal = rank < 6 ? rank : 5;
        if (heat == 1 && medal + 1 == place && !gaveUp) {
            current = place;
            showObjSafe(name);
        } else {
            hideObjSafe(name);
        }
    }
    if (finalNext) {
        sprintf(name, "help_current0%d", current);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)))
            ->setUnicodeStringByID(GetHashValue32("kT_CMNHELPEarnedEnoughPoints"));
    }

    }

    int options[5] = { 1, 5, 6, 7, 8 };
    char option[0x10];
    hideObjSafe("help_advance");
    hideObjSafe("help_sorry");
    if (gaveUp) {
        options[0] = 2;
    } else if (heat == 2) {
        if (cGameModeMan::iRanking[players->getHumanRider(false)] < 3) {
            showObjSafe("help_advance");
        } else {
            showObjSafe("help_sorry");
            options[0] = heat;
        }
    }
    for (int i = 0; i < 5; i++) {
        sprintf(option, "overlayOpt%d", i);
        cUIText* thing = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(option)));
        if (thing) {
            if (i < 5) {
                thing->setUnicodeStringByID(GetHashValue32(kOverlayOptionLabelNames[options[i]]));
                if (i == 0 && options[0] == 1 && modes->iNextHeat == 3) {
                    thing->setUnicodeStringByID(GetHashValue32("kT_OVRCMNFinalRound"));
                }
                thing->setMiscData(options[i]);
            } else {
                thing->setVisible(false);
                thing->setStatic(true);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onUpdate__23cOVState_HEAT_STANDINGS);
#ifdef SKIP_ASM
void cOVState_HEAT_STANDINGS::onUpdate()
{
    cOVState::onUpdate();
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onGainFocus__23cOVState_HEAT_STANDINGSP8cUIState);
#ifdef SKIP_ASM
void cOVState_HEAT_STANDINGS::onGainFocus(cUIState* pPrevState)
{
    cUIState::onGainFocus(pPrevState);
    cGameModeMan* modes = SSXApp->GameModeMan;
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int heat = modes->iHeatNum;
    int medal = cGameModeMan::iRanking[players->getHumanRider(false)] + 1;
    if (medal >= 7) {
        medal = 6;
    }
    char name[0x20];
    sprintf(name, "rider_%d", medal);
    triggerTextFade(name, "@TextPulseWhiteOrange");
    sprintf(name, "run_%d.%d", heat, medal);
    triggerTextFade(name, "@TextPulseWhiteOrange");
    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGOverlayPopup);
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onInputBegin__23cOVState_HEAT_STANDINGSP8cUIInput);
#ifdef SKIP_ASM
// With the overlay menu on its third item, the pad that pressed becomes the replay's pad.
bool cOVState_HEAT_STANDINGS::onInputBegin(cUIInput* pInput)
{
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("overlayMenu")));
    if (menu && menu->mScrollItemCurrent == 2) {
        SSXApp->getGame()->getReplay()->setReplayPadNum(pInput->mPadNum);
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetMenu__23cOVState_HEAT_STANDINGSP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_HEAT_STANDINGS::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    if (Event == cUIMenu::kONNEXT) {
        return cUIThing::kDODEFAULT;
    }
    return cUIThing::kDONOTHING;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetEvent__23cOVState_HEAT_STANDINGSP8cUIThingUi);
#ifdef SKIP_ASM
// Choosing an item hands its misc data to the overlay manager and moves on.
void cOVState_HEAT_STANDINGS::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget && Event == cUIState::kONNEXT) {
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
        cOVStateManager::mMiscData = pWidget->getMiscData();
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onCreateScreen__24cOVState_FINAL_STANDINGS);
#ifdef SKIP_ASM
void cOVState_FINAL_STANDINGS::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("43final_standings"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cUIScreen* background =
        getEngine()->addScreenByHashName(this, GetHashValue32("OV_darkblue"), 0);
    if (background) {
        background->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cOVState::onCreateScreen();
    doInit = 1;
}
#endif

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E340);
#ifdef SKIP_ASM
// The finish screens' hash name (fe/ovstateeventresults.h's inline constructors use it).
const char D_0046E340[] = "finishov";
#endif

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E360);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E378);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E388);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E398);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E3A8);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E3C0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E3D0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E3E8);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E400);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E418);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E428);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E438);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E448);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E458);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E468);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E488);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E4A0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E4B0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E4C0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E4D0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E4E8);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E500);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E510);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E520);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E538);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E548);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E558);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E568);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E588);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E5A8);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E5C0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E5D8);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E5F0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E608);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E618);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E628);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E638);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E648);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E660);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E670);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E688);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E6A0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E6B8);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E6D0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E6F0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E708);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E728);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E748);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E768);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E788);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E7A0);

INCLUDE_ASM("fe/ovstateeventresults", onGainTransition__24cOVState_FINAL_STANDINGSb);
#ifdef SKIP_ASM
extern int gPlatinumMedalShown; // 1 when a platinum medal is shown on the results screen

// Fills the final standings the first time the screen comes up: the track and event title, the results title for
// the game path, each rider's name with their time or score (DNF for a human who gave up), the help line, the medal
// and the overlay menu options (only the leave option in a network game).
bool cOVState_FINAL_STANDINGS::onGainTransition(bool)
{
    if (doInit != 0) {
        doInit = 0;
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        cBECharacterInterface* characters =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        cGameModeMan* modes = SSXApp->GameModeMan;
        int heat = modes->iHeatNum;
        int gameMode = cBENewRaceInterface::newRace.cGameMode;
        int gamePath = cBENewRaceInterface::newRace.cGamePath;
        if ((gameMode != kGAMEMODE_RACE && gamePath == kGAMEPATH_MULTIPLAYER)
            || (gameMode == kGAMEMODE_TIMECHALLENGE || gameMode == kGAMEMODE_PNTSCHALLENGE)) {
            cUIThing* data = mpScreen->getObjectByHashName(GetHashValue32("screenData"));
            data->setVisible(true);
            t3Vector pos = data->mPosition;
            t3Vector raised;
            raised.Vector.X = pos.Vector.X;
            raised.Vector.Y = 200.0f;
            raised.Vector.Z = pos.Vector.Z;
            data->mPosition = raised;
        }

        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("track_event")));
        unsigned short location[0x38];
        strcpy(location, race->getLocationName());
        unsigned short* event = 0;
        switch (cBENewRaceInterface::newRace.cGameMode) {
        case kGAMEMODE_RACE:
        case kGAMEMODE_TIMECHALLENGE:
            event = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnRaceCaps"));
            break;
        case kGAMEMODE_SLOPESTYLE:
            event = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnSlopeCaps"));
            break;
        case kGAMEMODE_BIGAIR:
            event = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnBigAirCaps"));
            break;
        case kGAMEMODE_HALFPIPE:
            event = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnPipeCaps"));
            break;
        }
        unsigned short title[0x68];
        const char* titleFormat = "%s - %s";
        if (gameMode == kGAMEMODE_PNTSCHALLENGE) {
            sprintf(title, "%s - Jam", location);
        } else {
            sprintf(title, titleFormat, location, event);
        }
        text->setUnicodeString(title);

        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title")));
        if (gamePath == kGAMEPATH_MULTIPLAYER) {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNMultiPlayResults"));
        } else if (gamePath == kGAMEPATH_SINGLEEVENT) {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNQuickPlayResults"));
        } else if (gameMode == kGAMEMODE_RACE) {
            switch (heat) {
            case 1:
                text->setUnicodeStringByID(GetHashValue32("kT_OVRQualifierResults"));
                break;
            case 2:
                text->setUnicodeStringByID(GetHashValue32("kT_OVRSemiFinalResults"));
                break;
            case 3:
                text->setUnicodeStringByID(GetHashValue32("kT_OVRFinalResults"));
                break;
            }
        } else if (gameMode == kGAMEMODE_TIMECHALLENGE || gameMode == kGAMEMODE_PNTSCHALLENGE) {
            text->setUnicodeStringByID(GetHashValue32("kT_TITLERivalChallenge"));
        } else {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRFinalResults"));
        }

        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("finalScoreTime")));
        if (gameMode == kGAMEMODE_RACE || gameMode == kGAMEMODE_TIMECHALLENGE) {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNTime"));
        } else {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNScore"));
        }

        int count = 6;
        if (gameMode == kGAMEMODE_TIMECHALLENGE || gameMode == kGAMEMODE_PNTSCHALLENGE) {
            count = 2;
        } else if (gameMode == kGAMEMODE_RACE) {
            count = SSXApp->Game->AI->NumberOfRidersAllocated;
        } else if (gamePath == kGAMEPATH_MULTIPLAYER) {
            count = 2;
        }
        int human = players->getHumanRider(false);
        int human2;
        bool gaveUp = false;
        human2 = players->getHumanRider(true);
        char name[0x30];
        // The points text, later the winner's name for the two-player line and the option names.
        union {
            char ascii[0x70];
            unsigned short wide[0x38];
        } text2;
        for (int i = 0; i < 6; i++) {
            int rider = modes->getRankedChar(i);
            if (i < count) {
                sprintf(name, "rider%d", i + 1);
                bool dnf = false;
                text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
                if (i == modes->getMedalRank(human)) {
                    if (modes->getDidNotFinish(human)) {
                        dnf = true;
                    }
                } else if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER
                           && i == modes->getMedalRank(human2)) {
                    if (modes->getDidNotFinish(human2)) {
                        dnf = true;
                    }
                }
                if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER
                    && i == modes->getMedalRank(human)) {
                    text->setAsciiString(players->getUserName(human));
                } else if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER
                           && i == modes->getMedalRank(human2)) {
                    text->setAsciiString(players->getUserName(human2));
                } else {
                    text->setAsciiString(characters->getShortNameByCharacter(modes->getAIRiderChar(rider),
                                                                             modes->getAIRiderCheatChar(rider)));
                }
                sprintf(name, "timePoints%d", i + 1);
                text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
                if (dnf) {
                    text->setAsciiString("DNF");
                    gaveUp = true;
                } else if (gameMode == kGAMEMODE_RACE || gameMode == kGAMEMODE_TIMECHALLENGE) {
                    text->setAsciiString(
                        getTimeString(static_cast<unsigned int>(modes->getScore(rider) * (1.0f / 60.0f))));
                } else {
                    unsigned int points = modes->getScore(rider);
                    sprintf(text2.ascii, "%d", points);
                    text->setAsciiString(text2.ascii);
                }
            } else {
                sprintf(name, "rider%d", i + 1);
                hideObjSafe(name);
                sprintf(name, "timePoints%d", i + 1);
                hideObjSafe(name);
                sprintf(name, "rank%d", i + 1);
                hideObjSafe(name);
            }
        }

        int options[5] = { 2, 5, 6, 7, 8 };
        bool tied = false;
        if (gamePath == kGAMEPATH_MULTIPLAYER && gameMode != kGAMEMODE_RACE && gameMode != kGAMEMODE_TIMECHALLENGE) {
            tied = cGameModeMan::uiFinalScores[human] == cGameModeMan::uiFinalScores[human2];
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("helptext")));
        if (gamePath != kGAMEPATH_MULTIPLAYER) {
            if (gameMode == kGAMEMODE_TIMECHALLENGE || gameMode == kGAMEMODE_PNTSCHALLENGE) {
                if (cGameModeMan::iRanking[human] == 0) {
                    text->setUnicodeStringByID(GetHashValue32("kT_HELPCongratWonChal"));
                } else {
                    text->setUnicodeStringByID(GetHashValue32("kT_OVRHELPSorryLose"));
                }
            } else if (gameMode == kGAMEMODE_RACE && heat < 3) {
                if (cGameModeMan::iRanking[human] < 3) {
                    options[0] = 1;
                    if (heat == 1) {
                        text->setUnicodeStringByID(GetHashValue32("kT_OVRCongratGoToSemi"));
                    } else {
                        text->setUnicodeStringByID(GetHashValue32("kT_OVRRaceObjectives7"));
                    }
                } else if (heat == 1) {
                    text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNSorryGetThirdSemi"));
                } else {
                    text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNSorryGetThird"));
                }
            } else if (gPlatinumMedalShown) {
                text->setUnicodeStringByID(GetHashValue32("kT_OVRCongratulationsPlatinum"));
            } else if (cGameModeMan::iRanking[human] == 0) {
                text->setUnicodeStringByID(GetHashValue32("kT_OVRCongratulationsGold"));
            } else if (cGameModeMan::iRanking[human] == 1) {
                text->setUnicodeStringByID(GetHashValue32("kT_OVRCongratulationsSilver"));
            } else if (cGameModeMan::iRanking[human] == 2) {
                text->setUnicodeStringByID(GetHashValue32("kT_OVRCongratulationsBronze"));
            } else {
                text->setUnicodeStringByID(GetHashValue32("kT_OVRHELPSorryLose"));
            }
            if (gamePath == kGAMEPATH_SINGLEEVENT) {
                options[0] = 3;
            }
        } else {
            options[0] = 3;
            if (SSXApp->Game->AI->NumberOfRidersAllocated != gamePath || tied) {
                text->setVisible(false);
            } else {
                if (cGameModeMan::iRanking[human] < cGameModeMan::iRanking[human2]) {
                    strcpy(text2.wide, players->getUserName(human));
                } else {
                    strcpy(text2.wide, players->getUserName(human2));
                }
                unsigned short message[200];
                unsigned short* format = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_OVRCMNCongratP1"));
                sprintf(message, format, text2.wide);
                text->setUnicodeStringWrap(message);
            }
        }
        if (gaveUp && gamePath != kGAMEPATH_MULTIPLAYER && gamePath != kGAMEPATH_SINGLEEVENT) {
            options[0] = 2;
        }

        bool showSecond = false;
        hideObjSafe("gold");
        hideObjSafe("silver");
        hideObjSafe("bronze");
        bool showFirst = true;
        if (cBENewRaceInterface::newRace.cGamePath != kGAMEPATH_MULTIPLAYER
            && (gameMode == kGAMEMODE_TIMECHALLENGE || gameMode == kGAMEMODE_PNTSCHALLENGE)
            && cGameModeMan::iRanking[human] != 0) {
            showFirst = false;
        }
        if (human2 != -1 && cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
            showSecond = true;
            if ((gameMode >= kGAMEMODE_SLOPESTYLE && gameMode <= kGAMEMODE_HALFPIPE)
                || gameMode == kGAMEMODE_TIMECHALLENGE || gameMode == kGAMEMODE_PNTSCHALLENGE) {
                if (cGameModeMan::iRanking[human] < cGameModeMan::iRanking[human2]) {
                    showSecond = false;
                } else {
                    showFirst = false;
                }
            }
        }
        if (tied) {
            showFirst = false;
            showSecond = false;
        }
        if (heat == 3 || gameMode == kGAMEMODE_TIMECHALLENGE || gameMode == kGAMEMODE_PNTSCHALLENGE) {
            if (showFirst) {
                if (cGameModeMan::iRanking[human] == 0) {
                    showObjSafe("gold");
                } else if (cGameModeMan::iRanking[human] == 1) {
                    showObjSafe("silver");
                } else if (cGameModeMan::iRanking[human] == 2) {
                    showObjSafe("bronze");
                }
                if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_WORLDCIRCUIT && gPlatinumMedalShown) {
                    static_cast<cUIIcon*>(mpScreen->getObjectByHashName(GetHashValue32("gold")))
                        ->setTextureByHashValue(GetHashValue32("platinum"));
                }
            }
            if (showSecond) {
                if (cGameModeMan::iRanking[human2] == 0) {
                    showObjSafe("gold");
                } else if (cGameModeMan::iRanking[human2] == 1) {
                    showObjSafe("silver");
                } else if (cGameModeMan::iRanking[human2] == 2) {
                    showObjSafe("bronze");
                }
            }
        }

        int networkOptions[1] = { 8 };
        for (int i = 0; i < 5; i++) {
            sprintf(text2.ascii, "overlayOpt%d", i);
            cUIText* option = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(text2.ascii)));
            if (option) {
                if (static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network))->getIsNetworkGame()) {
                    if (i < 1) {
                        option->setUnicodeStringByID(GetHashValue32(kOverlayOptionLabelNames[networkOptions[i]]));
                        option->setMiscData(networkOptions[i]);
                    } else {
                        option->setVisible(false);
                        option->setStatic(true);
                    }
                } else if (i < 5) {
                    option->setUnicodeStringByID(GetHashValue32(kOverlayOptionLabelNames[options[i]]));
                    if (i == 0 && options[0] == 1 && modes->iNextHeat == 3) {
                        option->setUnicodeStringByID(GetHashValue32("kT_OVRCMNFinalRound"));
                    }
                    option->setMiscData(options[i]);
                } else {
                    option->setVisible(false);
                    option->setStatic(true);
                }
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetCreate__24cOVState_FINAL_STANDINGSP8cUIThing);
#ifdef SKIP_ASM
// In a single event, the overlay menu starts on its second item.
void cOVState_FINAL_STANDINGS::onWidgetCreate(cUIThing* pWidget)
{
    if (pWidget->getHashName() == GetHashValue32("overlayMenu")) {
        if (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath() == kGAMEPATH_SINGLEEVENT) {
            static_cast<cUIMenu*>(pWidget)->setSelectedByIndex(1);
        }
    }
}
#endif

extern tARGB kChatSelectedLineColour; // the chat window's selected line colour

INCLUDE_ASM("fe/ovstateeventresults", onGainFocus__24cOVState_FINAL_STANDINGSP8cUIState);
#ifdef SKIP_ASM
// Fades in the rider and time rows (both riders in a split-screen race that is not one of the single-rider
// modes), then sets up the online chat window.
void cOVState_FINAL_STANDINGS::onGainFocus(cUIState* pPrevState)
{
    bool secondRider = false;
    cUIState::onGainFocus(pPrevState);
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBE::getBE()->getInterface(kInt_Newrace);
    int firstRider = 1;
    char mode = cBENewRaceInterface::newRace.cGameMode;
    if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
        secondRider = true;
        if (static_cast<unsigned int>(mode - 1) < 3 || mode == 5 || mode == 6) {
            firstRider = false;
            secondRider = false;
        }
    }
    char name[0x20];
    if (firstRider) {
        sprintf(name, "rider%d", cGameModeMan::iRanking[players->getHumanRider(false)] + 1);
        triggerTextFade(name, "@TextPulseWhiteOrange");
        sprintf(name, "timePoints%d", cGameModeMan::iRanking[players->getHumanRider(false)] + 1);
        triggerTextFade(name, "@TextPulseWhiteOrange");
    }
    if (secondRider) {
        sprintf(name, "rider%d", cGameModeMan::iRanking[players->getHumanRider(true)] + 1);
        triggerTextFade(name, "@TextPulseWhiteOrange");
        sprintf(name, "timePoints%d", cGameModeMan::iRanking[players->getHumanRider(true)] + 1);
        triggerTextFade(name, "@TextPulseWhiteOrange");
    }
    SSXApp->BE->getInterface(kInt_Network);
    if (cBENetworkInterface::networkOpt.bIsNetworkGame && cGameComm::mGameComm && cGameComm::mGameComm->mConnected) {
        cUIThing* group = mpScreen->getObjectByHashName(GetHashValue32("ChatGroup"));
        if (group) {
            group->setVisible(true);
        }
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("chatText")));
        if (text) {
            text->setUnicodeStringByID(GetHashValue32("kT_POPUP235Chat"));
        }
        cUIThing* helps = mpScreen->getObjectByHashName(GetHashValue32("helptexts"));
        if (helps) {
            helps->setVisible(true);
        }
        cUITextScroll* chat =
            static_cast<cUITextScroll*>(mpScreen->getObjectByHashName(GetHashValue32("textScrollChat")));
        chat->mAttrTextScroll.mMode = cUITextScroll::kChatWindow;
        chat->mSelectedColour = kChatSelectedLineColour;
        chat->setInputMap(1);
        chat->setVisible(false);
    }
    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGOverlayPopup);
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onLoseFocus__24cOVState_FINAL_STANDINGSP8cUIState);
#ifdef SKIP_ASM
void cOVState_FINAL_STANDINGS::onLoseFocus(cUIState*) {}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onUpdate__24cOVState_FINAL_STANDINGS);
#ifdef SKIP_ASM
// Online: hides the help text once chat arrives, and every 30 frames hides the chat box while disconnected.
// When the overlay timeout expires it moves on to the next overlay.
void cOVState_FINAL_STANDINGS::onUpdate()
{
    cOVState::onUpdate();
    if (cGameComm::mGameComm) {
        if (cGameComm::mGameComm->mConnected) {
            if (onUpdate_HandleIncomingChat()) {
                cUIThing* help = mpScreen->getObjectByHashName(GetHashValue32("helptext"));
                if (help) {
                    help->setVisible(false);
                }
                cUIThing* helps = mpScreen->getObjectByHashName(GetHashValue32("helptexts"));
                if (helps) {
                    helps->setVisible(false);
                }
            }
        }
        if (cAppMan::TheAppMan->TimerTick % 30 == 0 && !cGameComm::mGameComm->mConnected) {
            cUIThing* group = mpScreen->getObjectByHashName(GetHashValue32("ChatGroup"));
            if (group) {
                group->setVisible(false);
            }
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("chatText")));
            if (text) {
                text->setUnicodeStringByID(GetHashValue32("kT_POPUP235Chat"));
            }
        }
        if (cGameComm::mGameComm->isOverlayTimeout()) {
            cGameComm::mGameComm->mOverlayTimeout = -1;
            cOVStateManager::mMiscData = 8;
            cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onInputBegin__24cOVState_FINAL_STANDINGSP8cUIInput);
#ifdef SKIP_ASM
// As the heat standings, plus: in a connected network game the left shoulder button opens overlay 0x28.
bool cOVState_FINAL_STANDINGS::onInputBegin(cUIInput* pInput)
{
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("overlayMenu")));
    if (menu && menu->mScrollItemCurrent == 2) {
        SSXApp->getGame()->getReplay()->setReplayPadNum(pInput->mPadNum);
    }
    if (static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network))->getIsNetworkGame() &&
        cGameComm::mGameComm && cGameComm::mGameComm->mConnected && pInput->isLShift1()) {
        cOVStateManager::triggerOverlay(kOVSTATE_Unknown473248);
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetMenu__24cOVState_FINAL_STANDINGSP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_FINAL_STANDINGS::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    if (Event == cUIMenu::kONNEXT) {
        return cUIThing::kDODEFAULT;
    }
    return cUIThing::kDONOTHING;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetEvent__24cOVState_FINAL_STANDINGSP8cUIThingUi);
#ifdef SKIP_ASM
// Choosing an item hands its misc data to the overlay manager and moves on.
void cOVState_FINAL_STANDINGS::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget && Event == cUIState::kONNEXT) {
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
        cOVStateManager::mMiscData = pWidget->getMiscData();
    }
}
#endif

extern int gPlatinumMedalShown; // 1 when a platinum medal is shown on the results screen

INCLUDE_ASM("fe/ovstateeventresults", onCreateScreen__22cOVState_RACE_FINISHOV);
#ifdef SKIP_ASM
// The results screen after a heat: the time, the place (1-6), the medal and the new record flag.
void cOVState_RACE_FINISHOV::onCreateScreen()
{
    cUIScreen* screen = getEngine()->addScreenByHashName(this, GetHashValue32("finishov"), 0);
    mpScreen = screen;
    if (screen) {
        screen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
    mTimeOpen = 0;

    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu0000")));
    if (menu) {
        menu->mDisableDirSound = true;
    }
    cGameModeMan* modes = SSXApp->GameModeMan;
    cBE::getBE()->getInterface(kInt_Newrace);
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    cBERewardInterface* rewards = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    int human = players->getHumanRider(false);
    int heat = modes->iHeatNum;
    int medal = cGameModeMan::iRanking[human];
    hideObjSafe("firstrun");
    hideObjSafe("secondrun");
    hideObjSafe("thirdrun");
    hideObjSafe("finalrun");

    cUIThing* widget = mpScreen->getObjectByHashName(GetHashValue32("pointstotal"));
    static_cast<cUIText*>(widget)->setAsciiString(
        getTimeString(static_cast<unsigned int>(cGameModeMan::uiFinalScores[human] * (1.0f / 60.0f))));
    char name[0x20];
    for (int place = 1; place < 7; place++) {
        sprintf(name, "place%d", place);
        widget = mpScreen->getObjectByHashName(GetHashValue32(name));
        widget->setVisible(false);
        if (place == medal + 1) {
            widget->setVisible(true);
        }
    }

    if (rewards->mLastEventMedal == kMEDAL_PLATINUM && (heat == 3 || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_RIVALTIME)) {
        gPlatinumMedalShown = 1;
        showObjSafe("platinum");
    } else {
        gPlatinumMedalShown = 0;
        hideObjSafe("platinum");
    }
    if (rewards->mLastEventMedal == kMEDAL_GOLD && (heat == 3 || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_RIVALTIME)) {
        showObjSafe("gold");
    } else {
        hideObjSafe("gold");
    }
    if (rewards->mLastEventMedal == kMEDAL_SILVER && (heat == 3 || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_RIVALTIME)) {
        showObjSafe("silver");
    } else {
        hideObjSafe("silver");
    }
    if (rewards->mLastEventMedal == kMEDAL_BRONZE && (heat == 3 || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_RIVALTIME)) {
        showObjSafe("bronze");
    } else {
        hideObjSafe("bronze");
    }

    widget = mpScreen->getObjectByHashName(GetHashValue32("new_record"));
    bool newRecord = false;
    if (score->mNewTrackHighScoreIndex[0] >= 0 || score->mNewTrackHighScoreIndex[1] >= 0) {
        newRecord = true;
    }
    if (newRecord) {
        widget->setVisible(true);
    } else {
        widget->setVisible(false);
    }

    cRider* rider = SSXApp->getGame()->getAI()->getRider(human);
    if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER
        || rider->DidNotFinish
        || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_TIME_PEAK1 || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_TIME_PEAK2
        || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_TIME_PEAK3) {
        hideObjSafe("screendata");
        hideObjSafe("3D Ov");
    } else {
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGOverlayPopup);
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onUpdate__22cOVState_RACE_FINISHOV);
#ifdef SKIP_ASM
// Waits 3 seconds (1 if the human rider did not finish) before moving on.
void cOVState_RACE_FINISHOV::onUpdate()
{
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    float delay = 3.0f;
    int human = players->getHumanRider(false);
    if (SSXApp->getGame()->getAI()->getRider(human)->DidNotFinish) {
        delay = 1.0f;
    }
    cOVState::onUpdate();
    mTimeOpen += 1.0f / 60.0f;
    if (Unknown0A0 && mTimeOpen >= delay) {
        SSXApp->getGame()->UI->getStateStack()->purgeNormalStates();
        SSXApp->getGame()->doNextState();
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetEvent__22cOVState_RACE_FINISHOVP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_RACE_FINISHOV::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == cUIState::kONNEXT && Unknown0A0) {
        cGame* game = SSXApp->getGame();
        game->UI->getStateStack()->purgeNormalStates();
        game->doNextState();
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetMenu__22cOVState_RACE_FINISHOVP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_RACE_FINISHOV::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index)
{
    if (event == cUIMenu::kONNEXT && Unknown0A0) {
        return defaultWidgetMenuResult();
    }
    return cUIThing::kDONOTHING;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", handleEvent__22cOVState_RACE_FINISHOViPv);
#ifdef SKIP_ASM
int cOVState_RACE_FINISHOV::handleEvent(int event, void* data)
{
    int result;

    switch (event) {
    case 0:
        Unknown0A0 = 0;
        result = 0;
        break;
    case 1:
        Unknown0A0 = 1;
        result = 0;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
#endif

extern int gPlatinumMedalShown; // 1 when a platinum medal is shown on the results screen

INCLUDE_ASM("fe/ovstateeventresults", onCreateScreen__29cOVState_BASSSP_QUAL_FINISHOV);
#ifdef SKIP_ASM
// The results screen after a heat in the multi-heat modes: the run label, place (1-6), the medal, the total
// points and the new record flag.
void cOVState_BASSSP_QUAL_FINISHOV::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("finishov"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
    mTimeOpen = 0;

    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu0000")));
    if (menu) {
        menu->mDisableDirSound = true;
    }
    cBE::getBE()->getInterface(kInt_Newrace);
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    cBERewardInterface* rewards = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    cGameModeMan* modes = SSXApp->GameModeMan;
    int mode = cBENewRaceInterface::newRace.cGameMode;
    hideObjSafe("firstrun");
    hideObjSafe("secondrun");
    hideObjSafe("thirdrun");
    hideObjSafe("finalrun");
    int heat = modes->iHeatNum;
    if (mode != 6) {
        switch (heat) {
        case 0:
        case 1:
            showObjSafe("firstrun");
            break;
        case 2:
            showObjSafe("secondrun");
            break;
        case 3:
            showObjSafe("finalrun");
            break;
        }
    }

    int human = players->getHumanRider(false);
    int medal = cGameModeMan::iRanking[human];
    if (rewards->mLastEventMedal == kMEDAL_PLATINUM && (heat == 3 || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_RIVALTIME
                                          || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_RIVALPOINTS)) {
        gPlatinumMedalShown = 1;
        showObjSafe("platinum");
    } else {
        gPlatinumMedalShown = 0;
        hideObjSafe("platinum");
    }
    if (rewards->mLastEventMedal == kMEDAL_GOLD && (heat == 3 || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_RIVALPOINTS)) {
        showObjSafe("gold");
    } else {
        hideObjSafe("gold");
    }
    if (rewards->mLastEventMedal == kMEDAL_SILVER && (heat == 3 || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_RIVALPOINTS)) {
        showObjSafe("silver");
    } else {
        hideObjSafe("silver");
    }
    if (rewards->mLastEventMedal == kMEDAL_BRONZE && (heat == 3 || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_RIVALPOINTS)) {
        showObjSafe("bronze");
    } else {
        hideObjSafe("bronze");
    }

    char name[0x20];
    cUIThing* thing;
    for (int place = 1; place < 7; place++) {
        sprintf(name, "place%d", place);
        thing = mpScreen->getObjectByHashName(GetHashValue32(name));
        thing->setVisible(false);
        if (place == medal + 1) {
            thing->setVisible(true);
        }
    }
    if (static_cast<unsigned int>(medal) >= 6) {
        showObjSafe("place6");
    }

    thing = mpScreen->getObjectByHashName(GetHashValue32("pointstotal"));
    unsigned short format[0x68];
    unsigned short text[0x68];
    strcpy(format, SSXApp->FELocale->getString("kT_OVRCMNPointstotal"));
    sprintf(text, format, cGameModeMan::uiFinalScores[human]);
    static_cast<cUIText*>(thing)->setUnicodeString(text);

    thing = mpScreen->getObjectByHashName(GetHashValue32("new_record"));
    bool isRecord = score->mNewTrackHighScoreIndex[0] >= 0 || score->mNewTrackHighScoreIndex[1] >= 0;
    if (isRecord) {
        thing->setVisible(true);
    } else {
        thing->setVisible(false);
    }

    cRider* rider = SSXApp->getGame()->getAI()->getRider(human);
    if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER
        || rider->DidNotFinish
        || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_POINTS_PEAK1 || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_POINTS_PEAK2
        || cBENewRaceInterface::newRace.cGameEvent == kGAMEEVENT_POINTS_PEAK3 || (heat == 1 && modes->iNextHeat == 3)) {
        hideObjSafe("screendata");
        hideObjSafe("3D Ov");
    }
    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGOverlayPopup);
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onUpdate__29cOVState_BASSSP_QUAL_FINISHOV);
#ifdef SKIP_ASM
// Waits 3 seconds (1 if the human rider did not finish) before moving on.
void cOVState_BASSSP_QUAL_FINISHOV::onUpdate()
{
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    float delay = 3.0f;
    int human = players->getHumanRider(false);
    if (SSXApp->getGame()->getAI()->getRider(human)->DidNotFinish) {
        delay = 1.0f;
    }
    cOVState::onUpdate();
    mTimeOpen += 1.0f / 60.0f;
    if (Unknown0A0 && mTimeOpen >= delay) {
        SSXApp->getGame()->UI->getStateStack()->purgeNormalStates();
        SSXApp->getGame()->doNextState();
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetEvent__29cOVState_BASSSP_QUAL_FINISHOVP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_BASSSP_QUAL_FINISHOV::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == cUIState::kONNEXT && Unknown0A0) {
        cGame* game = SSXApp->getGame();
        game->UI->getStateStack()->purgeNormalStates();
        game->doNextState();
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetMenu__29cOVState_BASSSP_QUAL_FINISHOVP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_BASSSP_QUAL_FINISHOV::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index)
{
    if (event == cUIMenu::kONNEXT && Unknown0A0) {
        return defaultWidgetMenuResult();
    }
    return cUIThing::kDONOTHING;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", handleEvent__29cOVState_BASSSP_QUAL_FINISHOViPv);
#ifdef SKIP_ASM
int cOVState_BASSSP_QUAL_FINISHOV::handleEvent(int event, void* data)
{
    int result;

    switch (event) {
    case 0:
        Unknown0A0 = 0;
        result = 0;
        break;
    case 1:
        Unknown0A0 = 1;
        result = 0;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
#endif


INCLUDE_ASM("fe/ovstateeventresults", onCreateScreen__30cOVState_PEAKCHALLENGE_RESULTS);
#ifdef SKIP_ASM
// A rider's finishing place; going through a call keeps the four place tests apart.
static inline int finishPlace(int rider)
{
    return cGameModeMan::iRanking[rider];
}

// The peak challenge results: the target and the rider's time or score, the verdict text and the option buttons.
// One cUIText* for the title and the help text: set once, the help pointer's copy out of v0 would be scheduled
// straight after its lookup and free v0 for the place test.
void cOVState_PEAKCHALLENGE_RESULTS::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("70peakchal_results"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIScreen* background = getEngine()->addScreenByHashName(this, GetHashValue32("OV_darkblue"), 0);
    if (background) {
        background->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();

    cBE::getBE()->getInterface(kInt_Newrace);
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int event = cBENewRaceInterface::newRace.cGameEvent;
    cGameModeMan* modes = SSXApp->GameModeMan;
    int human = players->getHumanRider(false);

    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title1")));
    text->setUnicodeStringByID(GetHashValue32("kT_TITLERivalChallenge"));
    cUIText* title2 = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title2")));
    if (event < 12) {
        if (event >= 6) {
            title2->setUnicodeString(getPeakEventName(event));
        }
    }
    cUIText* targetLabel =
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("label_target_timescore")));
    cUIText* target = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("target_timescore")));
    cUIText* label = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("label_timescore")));
    cUIText* result = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("timescore")));
    int kind = event - 6;
    if (static_cast<unsigned int>(kind) < 3) {
        targetLabel->setUnicodeStringByID(GetHashValue32("kT_OVRCMNTimeToBeatColon"));
        label->setUnicodeStringByID(GetHashValue32("kT_OVRCMNYourTimeColon"));
        target->setAsciiString(getTimeString(static_cast<unsigned int>(modes->uiTimeLimit * (1.0f / 60.0f))));
        if (cGameModeMan::bDidNotFinish[0]) {
            result->setAsciiString("DNF");
        } else {
            result->setAsciiString(
                getTimeString(static_cast<unsigned int>(cGameModeMan::uiFinalScores[0] * (1.0f / 60.0f))));
        }
    } else {
        targetLabel->setUnicodeStringByID(GetHashValue32("kT_OVRCMNScoreToBeatColon"));
        label->setUnicodeStringByID(GetHashValue32("kT_CMNYourScore"));
        char buffer[0x20];
        sprintf(buffer, "%d", modes->uiPointTarget);
        target->setAsciiString(buffer);
        if (cGameModeMan::bDidNotFinish[0]) {
            result->setAsciiString("DNF");
        } else {
            sprintf(buffer, "%d", cGameModeMan::uiFinalScores[0]);
            result->setAsciiString(buffer);
        }
    }

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("helptext")));
    // Places 0-3 are wins.
    if (finishPlace(human) == 0 || finishPlace(human) == 1 || finishPlace(human) == 2 || finishPlace(human) == 3) {
        text->setUnicodeStringByID(GetHashValue32("kT_HELPCongratWonChal"));
    } else if (static_cast<unsigned int>(event - 6) < 3) {
        text->setUnicodeStringByID(GetHashValue32("kT_HELPSorryBeatTime"));
    } else {
        text->setUnicodeStringByID(GetHashValue32("kT_HELPSorryBeatScore"));
    }
    if (cGameModeMan::bGiveUp[human]) {
        text->setVisible(false);
    }

    const char** names = kOverlayOptionLabelNames;
    int rows[3] = {2, 5, 8};
    for (int i = 0; i < 5; i++) {
        char name[0x20];
        sprintf(name, "overlayOpt%d", i);
        cUIText* option = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (option) {
            if (i < 3) {
                option->setUnicodeStringByID(GetHashValue32(names[rows[i]]));
                option->mMiscData = rows[i];
            } else {
                option->setVisible(false);
                option->setStatic(true);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onUpdate__30cOVState_PEAKCHALLENGE_RESULTS);
#ifdef SKIP_ASM
void cOVState_PEAKCHALLENGE_RESULTS::onUpdate()
{
    cOVState::onUpdate();
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onInputBegin__30cOVState_PEAKCHALLENGE_RESULTSP8cUIInput);
#ifdef SKIP_ASM
bool cOVState_PEAKCHALLENGE_RESULTS::onInputBegin(cUIInput* input)
{
    return false;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetMenu__30cOVState_PEAKCHALLENGE_RESULTSP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_PEAKCHALLENGE_RESULTS::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index)
{
    if (event == cUIMenu::kONNEXT) {
        return cUIThing::kDODEFAULT;
    }
    return cUIThing::kDONOTHING;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetEvent__30cOVState_PEAKCHALLENGE_RESULTSP8cUIThingUi);
#ifdef SKIP_ASM
// Choosing an item hands its misc data to the overlay manager and moves on.
void cOVState_PEAKCHALLENGE_RESULTS::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == cUIState::kONNEXT) {
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
        cOVStateManager::mMiscData = thing->getMiscData();
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onGainFocus__30cOVState_PEAKCHALLENGE_RESULTSP8cUIState);
#ifdef SKIP_ASM
void cOVState_PEAKCHALLENGE_RESULTS::onGainFocus(cUIState* previous)
{
    cUIState::onGainFocus(previous);
    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGOverlayPopup);
}
#endif

void func_001E8FC0(cOVState* state);
INCLUDE_ASM("fe/ovstateeventresults", onCreateScreen__30cOVState_MULTIPLAYER_STANDINGS);
#ifdef SKIP_ASM
void cOVState_MULTIPLAYER_STANDINGS::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("109MultiplayerStandings"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cUIScreen* background =
        getEngine()->addScreenByHashName(this, GetHashValue32("OV_darkblue"), 0);
    if (background) {
        background->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    func_001E8FC0(this);
    cOVState::onCreateScreen();
    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGOverlayPopup);
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", func_001E8FC0__FP8cOVState);
#ifdef SKIP_ASM
void func_001E8FC0(cOVState* state) {}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetEvent__30cOVState_MULTIPLAYER_STANDINGSP8cUIThingUi);
#ifdef SKIP_ASM
// Choosing an item hands its misc data to the overlay manager and moves on.
void cOVState_MULTIPLAYER_STANDINGS::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == cUIState::kONNEXT) {
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
        cOVStateManager::mMiscData = thing->getMiscData();
    }
}
#endif

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E7C8);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E7D8);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E7E8);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E7F8);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E808);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E818);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E828);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E838);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E848);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E858);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E868);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E878);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E888);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E898);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E8B0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E8C8);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E8E0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E8F8);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E908);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E918);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E938);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E950);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E970);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E980);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E998);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E9B0);

INCLUDE_RODATA("fe/ovstateeventresults", D_0046E9C0);

