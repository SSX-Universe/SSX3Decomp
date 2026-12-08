//Known file in project
#ifndef FE_FESTATELOAD_H
#define FE_FESTATELOAD_H

#pragma interface

#include "common.h"
#include "ui/uistate.h"

// The front end loading screen state (the class is not in the PSP build). Only what decompiled code uses is
// declared.
class cFELoadScreen;

class cFELoadState : public cUIState {
public:
    cFELoadState(cUIEngine* engine) : cUIState(engine) { mpParentModule = 0; } // allocated by cFELoadScreen::load
    virtual ~cFELoadState();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual void onWidgetCreate(cUIThing* thing);
    void InitwidgetMultiP(char player); // July 17 names
    void widgetCreateQP(cUIThing* thing); // used outside multiplayer

    /* 0x48 */ cFELoadScreen* mpParentModule; // size 0x4C
};

// The bodies have string literals, which would put a copy of them into .rodata of every file that includes this
// header, so the real build (which links every function from asm) only gets the declarations
// (docs/data_sections.md). The out-of-line copies are in inline/loadscreens_2453F0.
#ifdef SKIP_ASM
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "be/beintcharacter.h"
#include "be/beintstat.h"
#include "be/beintscore.h"
#include "main/ssxapp.h"
#include "fe/felocale.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "bx/appman.h"
#include "util/bxustr.h"
#include <stdio.h>

inline cFELoadState::~cFELoadState() {}

// Multiplayer loads two players at once on its own screen.
inline void cFELoadState::onCreateScreen()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
        mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("103MPStat"), 0);
        if (mpScreen) {
            mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
            InitwidgetMultiP(0);
            InitwidgetMultiP(1);
        }
    } else {
        mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("100QPStat"), 0);
        if (mpScreen) {
            mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        }
    }
}

// Shows the load progress as a percentage.
inline bool cFELoadState::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    return false;
}

inline void cFELoadState::onWidgetCreate(cUIThing* thing)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGamePath() != kGAMEPATH_MULTIPLAYER) {
        widgetCreateQP(thing);
    }
}

// Fills in one of the results texts (by the widget's name) for the first human rider's last event.
inline void cFELoadState::widgetCreateQP(cUIThing* thing)
{
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBECharacterInterface* character = static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
    cBEStatInterface* stat = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    tLastEventRiderStats* stats = score->getPlayerLastCompletedEventStats(player->getHumanRider(false));
    unsigned short text[24];
    unsigned short format[32];

    if (thing->getHashName() == GetHashValue32("results_rider")) {
        strcpy(text, character->getShortName(player->getHumanRider(false)));
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_ranking")) {
        strcpy(format, SSXApp->getFELocale()->getString("kT_OVRCMNLevelNum"));
        sprintf(text, format, stat->getStatLevel(player->getHumanRider(false)));
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_knockdown")) {
        strcpy(format, "%d");
        sprintf(text, format, stats->ridingStats.NumFrags);
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_wipeouts")) {
        strcpy(format, "%d");
        sprintf(text, format, stats->ridingStats.NumWipeouts);
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_ubertricks")) {
        strcpy(format, "%d");
        sprintf(text, format, stats->ridingStats.NumUberTricks);
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_ubergrinds")) {
        strcpy(format, "%d");
        sprintf(text, format, stats->ridingStats.NumUberGrindTricks);
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_handplants")) {
        strcpy(format, "%d");
        sprintf(text, format, stats->ridingStats.NumHandplants);
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_grabtime")) {
        int seconds = static_cast<int>(stats->ridingStats.GrabTime);
        int minutes = seconds / 60;
        seconds %= 60;
        char timeFormat[32];
        // Copied in line, as retail does; a plain strcpy is emitted as a call here.
        __builtin_strcpy(timeFormat, "%02.0f:%02.0f");
        char time[32];
        sprintf(time, timeFormat, static_cast<float>(minutes), static_cast<float>(seconds));
        static_cast<cUIText*>(thing)->setAsciiString(time);
    } else if (thing->getHashName() == GetHashValue32("results_best combo")) {
        strcpy(format, "%d");
        sprintf(text, format, stats->ridingStats.LongestCombo);
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    }
}
#endif

#endif /* FE_FESTATELOAD_H */
