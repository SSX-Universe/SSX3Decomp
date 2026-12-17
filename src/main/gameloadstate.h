#ifndef MAIN_GAMELOADSTATE_H
#define MAIN_GAMELOADSTATE_H

#include "common.h"
#include "ui/uistate.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "main/ssxapp.h"
#include "fe/felocale.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "util/bxustr.h"
#include <string.h>

#pragma interface

// The quick-play event load screen. Only what decompiled code uses is declared (its base class isn't confirmed).
class cGameLoadScreen;

class cGameLoadState : public cUIState {
public:
    cGameLoadState(cUIEngine* engine) : cUIState(engine) { mpParentModule = 0; } // allocated by cGameLoadScreen::load
    virtual ~cGameLoadState();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    // A multiplayer match fills the 102MPMatch screen, the others 99QPEvent. Declared before the widget
    // functions, so their bodies aren't inlined into it.
    virtual void onWidgetCreate(cUIThing* widget)
    {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        bool multiplayer = race->getGamePath() == kGAMEPATH_MULTIPLAYER;

        if (!multiplayer) {
            widgetCreateQP(widget);
        } else {
            widgetCreateMultiP(widget);
        }
    }
    // July 17 names (inline; emitted in reverse order of declaration).
    void updateWidget(char userNum); // sets up a player's part of the screen (called for 0 and 1)
    void widgetCreateQP(cUIThing* widget);
    void widgetCreateMultiP(cUIThing* widget);

    /* 0x48 */ cGameLoadScreen* mpParentModule; // size 0x4C
};

// Its string literals would put a copy of them into .rodata of every file that includes this header, so the
// real build (which links every function from asm) only gets the declaration (docs/data_sections.md). The out-of-line copies are in inline/loadscreens_2453F0.
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uiicon.h"
#include "be/beintplayer.h"
#include "be/beintcharacter.h"
#include "be/beintstat.h"
#include "be/berules.h"
#include "main/loadscreens.h"
#include "ui/uiprogress.h"
#include "be/beintnetwork.h"
#include "network/commsystem.h"
#include <stdio.h>

inline cGameLoadState::~cGameLoadState() {}

// A multiplayer match and a quick-play event have screens of their own; both set up the two players.
inline void cGameLoadState::onCreateScreen()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
        mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("102MPMatch"), 0);
        if (mpScreen) {
            mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        }
    } else {
        mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("99QPEvent"), 0);
        if (mpScreen) {
            mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        }
    }
    updateWidget(0);
    updateWidget(1);
}

// Shows the load progress as a percentage, and on the first transition sets up both players.
inline bool cGameLoadState::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    if (firstTime) {
        updateWidget(0);
        updateWidget(1);
    }
    return false;
}

// The event's location text ("<peak name>-<location name>"), or shows the title of the event's game mode.
inline void cGameLoadState::widgetCreateMultiP(cUIThing* widget)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));

    if (widget->getHashName() == GetHashValue32("Location Text")) {
        unsigned short text[100];
        memset(text, 0, sizeof(text));
        const char* format = "%s-%S";
        switch (newRace->getLocationPeak()) {
        case kPEAK_1:
            sprintf(text, format, SSXApp->getFELocale()->getString("kT_Peak1name"), newRace->getLocationName());
            break;
        case kPEAK_2:
            sprintf(text, format, SSXApp->getFELocale()->getString("kT_Peak2name"), newRace->getLocationName());
            break;
        case kPEAK_3:
            sprintf(text, format, SSXApp->getFELocale()->getString("kT_Peak3name"), newRace->getLocationName());
            break;
        }
        static_cast<cUIText*>(widget)->setUnicodeString(text);
        return;
    }

    switch (newRace->getGameMode()) {
    case kGAMEMODE_RACE:
        if (widget->getHashName() == GetHashValue32("Title Multi Race")) {
            widget->setVisible(true);
        }
        break;
    case kGAMEMODE_SLOPESTYLE:
        if (widget->getHashName() == GetHashValue32("Title Multi SS")) {
            widget->setVisible(true);
        }
        break;
    case kGAMEMODE_BIGAIR:
        if (widget->getHashName() == GetHashValue32("Title Multi BA")) {
            widget->setVisible(true);
        }
        break;
    case kGAMEMODE_HALFPIPE:
        if (widget->getHashName() == GetHashValue32("Title Multi SP")) {
            widget->setVisible(true);
        }
        break;
    case kGAMEMODE_FREERIDE:
        if (widget->getHashName() == GetHashValue32("Title Multi Race")) {
            widget->setVisible(true);
        }
        break;
    case kGAMEMODE_TIMECHALLENGE:
        if (widget->getHashName() == GetHashValue32("Title Multi BC")) {
            widget->setVisible(true);
        }
        break;
    case kGAMEMODE_PNTSCHALLENGE:
        if (widget->getHashName() == GetHashValue32("Title Multi BC")) {
            widget->setVisible(true);
        }
        break;
    }
}

// The quick-play event screen: the location text ("<peak name>-<location name>"), the titles of the event's game
// mode and difficulty, the course's vertical drop and length, the rider's name and level and the map picture.
inline void cGameLoadState::widgetCreateQP(cUIThing* widget)
{
    // Per location, in feet.
    int courseLength[17] = {11155, 11450, 11024, 12664, 11647, 8071, 8150, 6664, 1499,
                            1447,  1681,  885,   1264,  1049,  10198, 11833, 9906};
    int verticalDrop[17] = {6946, 7755, 8316, 8910, 9438, 5115, 5610, 6105, 2805,
                            3465, 4224, 594,  825,  1023, 8910, 9405, 9966};
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    unsigned short text[100];
    unsigned short format[100];
    unsigned short format2[100];

    if (widget->getHashName() == GetHashValue32("Location")) {
        memset(text, 0, sizeof(text));
        const char* fmt = "%s-%S";
        switch (newRace->getLocationPeak()) {
        case kPEAK_1:
            sprintf(text, fmt, SSXApp->getFELocale()->getString("kT_Peak1name"), newRace->getLocationName());
            break;
        case kPEAK_2:
            sprintf(text, fmt, SSXApp->getFELocale()->getString("kT_Peak2name"), newRace->getLocationName());
            break;
        case kPEAK_3:
            sprintf(text, fmt, SSXApp->getFELocale()->getString("kT_Peak3name"), newRace->getLocationName());
            break;
        }
        static_cast<cUIText*>(widget)->setUnicodeString(text);
        return;
    }

    switch (newRace->getGameMode()) {
    case kGAMEMODE_RACE:
        if (widget->getHashName() == GetHashValue32("Title Quick Race")) {
            widget->setVisible(true);
            return;
        }
        break;
    case kGAMEMODE_SLOPESTYLE:
        if (widget->getHashName() == GetHashValue32("Title Quick SS")) {
            widget->setVisible(true);
            return;
        }
        break;
    case kGAMEMODE_BIGAIR:
        if (widget->getHashName() == GetHashValue32("Title Quick BA")) {
            widget->setVisible(true);
            return;
        }
        break;
    case kGAMEMODE_HALFPIPE:
        if (widget->getHashName() == GetHashValue32("Title Quick SP")) {
            widget->setVisible(true);
            return;
        }
        break;
    case kGAMEMODE_FREERIDE:
        if (widget->getHashName() == GetHashValue32("Title Quick Race")) {
            widget->setVisible(true);
            return;
        }
        break;
    case kGAMEMODE_TIMECHALLENGE:
        if (widget->getHashName() == GetHashValue32("Title Quick BC")) {
            widget->setVisible(true);
            return;
        }
        break;
    case kGAMEMODE_PNTSCHALLENGE:
        if (widget->getHashName() == GetHashValue32("Title Quick BC")) {
            widget->setVisible(true);
            return;
        }
        break;
    }

    switch (newRace->getGameMode()) {
    case kGAMEMODE_RACE:
        if (widget->getHashName() == GetHashValue32("et_race")) {
            widget->setVisible(true);
            return;
        }
        break;
    case kGAMEMODE_SLOPESTYLE:
        if (widget->getHashName() == GetHashValue32("et_SS")) {
            widget->setVisible(true);
            return;
        }
        break;
    case kGAMEMODE_BIGAIR:
        if (widget->getHashName() == GetHashValue32("et_BA")) {
            widget->setVisible(true);
            return;
        }
        break;
    case kGAMEMODE_HALFPIPE:
        if (widget->getHashName() == GetHashValue32("et_SP")) {
            widget->setVisible(true);
            return;
        }
        break;
    case kGAMEMODE_TIMECHALLENGE:
        if (widget->getHashName() == GetHashValue32("et_TChal")) {
            widget->setVisible(true);
            return;
        }
        break;
    case kGAMEMODE_PNTSCHALLENGE:
        if (widget->getHashName() == GetHashValue32("et_PChal")) {
            widget->setVisible(true);
            return;
        }
        break;
    case kGAMEMODE_NUM:
        break;
    }

    switch (newRace->getLocationDifficulty(newRace->getLocationID())) {
    case 0:
        if (widget->getHashName() == GetHashValue32("ec_beg")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 1:
        if (widget->getHashName() == GetHashValue32("ec_inter")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 2:
        if (widget->getHashName() == GetHashValue32("ec_expert")) {
            widget->setVisible(true);
            return;
        }
        break;
    }

    if (widget->getHashName() == GetHashValue32("vert drop percent")) {
        strcpy(format, SSXApp->getFELocale()->getString("kT_OVRCMNNumberOfFeet"));
        sprintf(text, format, verticalDrop[newRace->getLocationID()]);
        static_cast<cUIText*>(widget)->setUnicodeString(text);
    } else if (widget->getHashName() == GetHashValue32("cou leng percent")) {
        strcpy(format2, SSXApp->getFELocale()->getString("kT_OVRCMNNumberOfFeet"));
        sprintf(text, format2, courseLength[newRace->getLocationID()]);
        static_cast<cUIText*>(widget)->setUnicodeString(text);
    } else if (widget->getHashName() == GetHashValue32("rider name")) {
        cBENewPlayerInterface* player =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        cBECharacterInterface* character =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        static_cast<cUIText*>(widget)->setAsciiString(character->getShortName(player->getHumanRider(false)));
    } else if (widget->getHashName() == GetHashValue32("player rank num")) {
        cBENewPlayerInterface* player =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        cBEStatInterface* stat = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
        strcpy(format, SSXApp->getFELocale()->getString("kT_OVRCMNLevelNum"));
        int level = stat->getStatLevel(player->getHumanRider(false));
        if (cBERules::getLevel1Character(player->getHumanRider(false))) {
            level = 1;
        }
        sprintf(text, format, level);
        static_cast<cUIText*>(widget)->setUnicodeString(text);
    } else if (widget->getHashName() == GetHashValue32("map box")) {
        if (mpParentModule) {
            int texture = mpParentModule->mTexID[0];
            if (texture) {
                static_cast<cUIIcon*>(widget)->setTexture(texture);
            }
        }
    }
}

// A multiplayer match: one player's level and seven attribute bars, and the player's picture. An online
// opponent (or anyone in a ranked game) shows the network game's values instead of the local rider's.
inline void cGameLoadState::updateWidget(char userNum)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (newRace->getGamePath() != kGAMEPATH_MULTIPLAYER) {
        return;
    }

    char levelName[] = "100";  // "<player + 1>0<attribute>"
    char pictureName[] = "0";  // "<player>"
    char barName[] = "00pb";   // "<player><attribute>pb"
    int attributes[12]; // seven used; retail's frame has room for 12
    char text[0x20];
    unsigned short label[0x68];

    pictureName[0] = userNum + '0';
    levelName[0] = userNum + '1';

    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int rider = player->getHumanRider(userNum != 0);
    cBEStatInterface* stat = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    int level = stat->getStatLevel(player->getHumanRider(userNum != 0));
    if (cBERules::getLevel1Character(player->getHumanRider(userNum != 0))) {
        level = 1;
    }

    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
    if (cCommSystem::mCommSystem && (userNum == 1 || network->getIsRankedGame())) {
        if (network->getIsRankedGame()) {
            level = network->getRankedGameCharacterLevel();
            for (int i = 0; i < 7; i++) {
                attributes[i] = 40;
            }
        } else if (cBERules::getLevel1Character(rider)) {
            for (int i = 0; i < 7; i++) {
                attributes[i] = 5;
            }
        } else {
            level = network->getOverallOpponentLevel();
            const unsigned char* opponent = network->getOpponentAttributes();
            for (int i = 0; i < 7; i++) {
                attributes[i] = opponent[i];
            }
        }
    } else if (cBERules::getLevel1Character(rider)) {
        for (int i = 0; i < 7; i++) {
            attributes[i] = 5;
        }
    } else {
        attributes[0] = stat->getAccel(rider);
        attributes[1] = stat->getEdging(rider);
        attributes[2] = stat->getSpeed(rider);
        attributes[3] = stat->getSpin(rider);
        attributes[4] = stat->getStability(rider);
        attributes[5] = stat->getToughness(rider);
        attributes[6] = stat->getTrick(rider);
    }

    const char* format = "%d";
    cUIText* levelText;
    if (userNum == 0) {
        levelText = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("ranking00")));
    } else {
        levelText = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("ranking01")));
    }
    sprintf(text, format, level);
    if (levelText) {
        levelText->setAsciiString(text);
    }

    for (int i = 0; i < 7; i++) {
        levelName[2] = i + '0';
        cUIText* levelLabel = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(levelName)));
        barName[0] = userNum + '0';
        barName[1] = i + '0';
        cUIProgress* bar = static_cast<cUIProgress*>(mpScreen->getObjectByHashName(GetHashValue32(barName)));
        if (levelLabel && bar) {
            int value = attributes[i];
            int barLevel = value / 5;
            sprintf(label, SSXApp->getFELocale()->getString("kT_CMNLvNum"), barLevel);
            levelLabel->setVisible(true);
            levelLabel->setUnicodeString(label);
            bar->mNumValues = 55;
            bar->setValue(value);
        }
    }

    cUIIcon* picture = static_cast<cUIIcon*>(mpScreen->getObjectByHashName(GetHashValue32(pictureName)));
    if (mpParentModule && picture) {
        int texture = mpParentModule->mTexID[userNum];
        if (texture) {
            picture->setTexture(texture);
        }
    }
}
#endif

#endif /* MAIN_GAMELOADSTATE_H */
