#include "common.h"
#include "_Unknown/cGameLoadState.h"
#include "main/loadscreens.h"
#include "fe/feloadhintstate.h"
#include "fe/festateload.h"
#include "fe/feloadstateinlodge.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "bx/appman.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "ui/uiicon.h"
#include "util/bxustr.h"
#include <stdio.h>

// The game and front end loading screens' states: cGameLoadState, cGameLoadStateOutLodge, cGameLoadStateConquer,
// cFELoadHintState, cFELoadState and cFELoadStateInLodge.
INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", _$_14cGameLoadState);
#ifdef SKIP_ASM
cGameLoadState::~cGameLoadState() {}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onCreateScreen__14cGameLoadState);
#ifdef SKIP_ASM
// A multiplayer match and a quick-play event have screens of their own; both set up the two players.
void cGameLoadState::onCreateScreen()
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
    func_00246CF8(0);
    func_00246CF8(1);
}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onGainTransition__14cGameLoadStateb);
#ifdef SKIP_ASM
// Shows the load progress as a percentage, and on the first transition sets up both players.
bool cGameLoadState::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    if (firstTime) {
        func_00246CF8(0);
        func_00246CF8(1);
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onWidgetCreate__14cGameLoadStateP8cUIThing);
#ifdef SKIP_ASM
// A multiplayer match fills the 102MPMatch screen, the others 99QPEvent.
void cGameLoadState::onWidgetCreate(cUIThing* widget)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    bool multiplayer = race->getGamePath() == kGAMEPATH_MULTIPLAYER;

    if (!multiplayer) {
        func_002464E8(widget);
    } else {
        widgetCreateQP(widget);
    }
}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", _$_22cGameLoadStateOutLodge);
#ifdef SKIP_ASM
cGameLoadStateOutLodge::~cGameLoadStateOutLodge() {}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onCreateScreen__22cGameLoadStateOutLodge);
#ifdef SKIP_ASM
void cGameLoadStateOutLodge::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("118loadoutlodge"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onWidgetCreate__22cGameLoadStateOutLodgeP8cUIThing);
#ifdef SKIP_ASM
void cGameLoadStateOutLodge::onWidgetCreate(cUIThing* widget) {}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onGainTransition__22cGameLoadStateOutLodgeb);
#ifdef SKIP_ASM
// Shows the load progress as a percentage.
bool cGameLoadStateOutLodge::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", _$_21cGameLoadStateConquer);
#ifdef SKIP_ASM
cGameLoadStateConquer::~cGameLoadStateConquer() {}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onCreateScreen__21cGameLoadStateConquer);
#ifdef SKIP_ASM
// Shows the controller layout of the first player's mapping (0 is the default, otherwise pro).
void cGameLoadStateConquer::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("110ctrl_load"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    const char* defaultCtrl = "CtrlPS2_default";
    const char* proCtrl = "CtrlPS2_pro";
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int mapping = players->getControllerMapping(0);
    cUIThing* thing;
    thing = mpScreen->getObjectByHashName(GetHashValue32(defaultCtrl));
    if (thing) {
        thing->setVisible(mapping == 0);
    }
    thing = mpScreen->getObjectByHashName(GetHashValue32("default text"));
    if (thing) {
        thing->setVisible(mapping == 0);
    }
    thing = mpScreen->getObjectByHashName(GetHashValue32(proCtrl));
    if (thing) {
        thing->setVisible(mapping != 0);
    }
    thing = mpScreen->getObjectByHashName(GetHashValue32("pro text"));
    if (thing) {
        thing->setVisible(mapping != 0);
    }
}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onWidgetCreate__21cGameLoadStateConquerP8cUIThing);
#ifdef SKIP_ASM
void cGameLoadStateConquer::onWidgetCreate(cUIThing* widget) {}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onGainTransition__21cGameLoadStateConquerb);
#ifdef SKIP_ASM
// Shows the load progress as a percentage.
bool cGameLoadStateConquer::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", _$_16cFELoadHintState);
#ifdef SKIP_ASM
cFELoadHintState::~cFELoadHintState() {}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onCreateScreen__16cFELoadHintState);
#ifdef SKIP_ASM
void cFELoadHintState::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("101QPMPHints"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    // Each load shows the next hint. The strings are numbered from 1.
    static char hintIndex;
    int hint = hintIndex + 1;
    if (hint == 12) {
        hintIndex++;
        hint = hintIndex + 1;
    }
    char title[0x40];
    char body[0x40];
    sprintf(title, "kT_FEHINTTitle%d", hint);
    sprintf(body, "kT_FEHINTDES%d", hint);
    hintIndex = (hintIndex + 1) % 15;

    cUIText* titleText = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("hint title")));
    if (titleText) {
        titleText->setUnicodeStringByID(GetHashValue32(title));
    }
    cUIText* bodyText = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("hint body")));
    if (bodyText) {
        bodyText->setUnicodeStringByID(GetHashValue32(body));
    }
    cUIIcon* bitmap = static_cast<cUIIcon*>(mpScreen->getObjectByHashName(GetHashValue32("Bitmap0000")));
    if (bitmap && mpParentModule && mpParentModule->mTexID[0]) {
        bitmap->setTexture(mpParentModule->mTexID[0]);
    }
}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onGainTransition__16cFELoadHintStateb);
#ifdef SKIP_ASM
// Shows the load progress as a percentage.
bool cFELoadHintState::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onWidgetCreate__16cFELoadHintStateP8cUIThing);
#ifdef SKIP_ASM
void cFELoadHintState::onWidgetCreate(cUIThing* widget) {}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", _$_12cFELoadState);
#ifdef SKIP_ASM
cFELoadState::~cFELoadState() {}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onCreateScreen__12cFELoadState);
#ifdef SKIP_ASM
// Multiplayer loads two players at once on its own screen.
void cFELoadState::onCreateScreen()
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
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onGainTransition__12cFELoadStateb);
#ifdef SKIP_ASM
// Shows the load progress as a percentage.
bool cFELoadState::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onWidgetCreate__12cFELoadStateP8cUIThing);
#ifdef SKIP_ASM
void cFELoadState::onWidgetCreate(cUIThing* thing)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGamePath() != kGAMEPATH_MULTIPLAYER) {
        widgetCreateQP(thing);
    }
}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", _$_19cFELoadStateInLodge);
#ifdef SKIP_ASM
cFELoadStateInLodge::~cFELoadStateInLodge() {}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onCreateScreen__19cFELoadStateInLodge);
#ifdef SKIP_ASM
void cFELoadStateInLodge::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("117loadinlodge"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onWidgetCreate__19cFELoadStateInLodgeP8cUIThing);
#ifdef SKIP_ASM
void cFELoadStateInLodge::onWidgetCreate(cUIThing* widget) {}
#endif

INCLUDE_ASM("_Unknown/cGameLoadState_2453F0", onGainTransition__19cFELoadStateInLodgeb);
#ifdef SKIP_ASM
// Shows the load progress as a percentage.
bool cFELoadStateInLodge::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    return false;
}
#endif
