#ifndef _UNKNOWN_CGAMELOADSTATE_H
#define _UNKNOWN_CGAMELOADSTATE_H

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
        case 0:
            sprintf(text, format, SSXApp->getFELocale()->getString("kT_Peak1name"), newRace->getLocationName());
            break;
        case 1:
            sprintf(text, format, SSXApp->getFELocale()->getString("kT_Peak2name"), newRace->getLocationName());
            break;
        case 2:
            sprintf(text, format, SSXApp->getFELocale()->getString("kT_Peak3name"), newRace->getLocationName());
            break;
        }
        static_cast<cUIText*>(widget)->setUnicodeString(text);
        return;
    }

    switch (newRace->getGameMode()) {
    case 0:
        if (widget->getHashName() == GetHashValue32("Title Multi Race")) {
            widget->setVisible(true);
        }
        break;
    case 1:
        if (widget->getHashName() == GetHashValue32("Title Multi SS")) {
            widget->setVisible(true);
        }
        break;
    case 2:
        if (widget->getHashName() == GetHashValue32("Title Multi BA")) {
            widget->setVisible(true);
        }
        break;
    case 3:
        if (widget->getHashName() == GetHashValue32("Title Multi SP")) {
            widget->setVisible(true);
        }
        break;
    case 4:
        if (widget->getHashName() == GetHashValue32("Title Multi Race")) {
            widget->setVisible(true);
        }
        break;
    case 5:
        if (widget->getHashName() == GetHashValue32("Title Multi BC")) {
            widget->setVisible(true);
        }
        break;
    case 6:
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
        case 0:
            sprintf(text, fmt, SSXApp->getFELocale()->getString("kT_Peak1name"), newRace->getLocationName());
            break;
        case 1:
            sprintf(text, fmt, SSXApp->getFELocale()->getString("kT_Peak2name"), newRace->getLocationName());
            break;
        case 2:
            sprintf(text, fmt, SSXApp->getFELocale()->getString("kT_Peak3name"), newRace->getLocationName());
            break;
        }
        static_cast<cUIText*>(widget)->setUnicodeString(text);
        return;
    }

    switch (newRace->getGameMode()) {
    case 0:
        if (widget->getHashName() == GetHashValue32("Title Quick Race")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 1:
        if (widget->getHashName() == GetHashValue32("Title Quick SS")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 2:
        if (widget->getHashName() == GetHashValue32("Title Quick BA")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 3:
        if (widget->getHashName() == GetHashValue32("Title Quick SP")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 4:
        if (widget->getHashName() == GetHashValue32("Title Quick Race")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 5:
        if (widget->getHashName() == GetHashValue32("Title Quick BC")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 6:
        if (widget->getHashName() == GetHashValue32("Title Quick BC")) {
            widget->setVisible(true);
            return;
        }
        break;
    }

    switch (newRace->getGameMode()) {
    case 0:
        if (widget->getHashName() == GetHashValue32("et_race")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 1:
        if (widget->getHashName() == GetHashValue32("et_SS")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 2:
        if (widget->getHashName() == GetHashValue32("et_BA")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 3:
        if (widget->getHashName() == GetHashValue32("et_SP")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 5:
        if (widget->getHashName() == GetHashValue32("et_TChal")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 6:
        if (widget->getHashName() == GetHashValue32("et_PChal")) {
            widget->setVisible(true);
            return;
        }
        break;
    case 7:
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
#endif

#endif /* _UNKNOWN_CGAMELOADSTATE_H */
