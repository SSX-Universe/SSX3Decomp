#include "common.h"
#include "fe/ovstatelodge.h"
#include "ui/uistatestack.h"
#include "fe/fereal.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uithing.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "fe/festatelodge.h"
#include "be/beintplayer.h"
#include "be/be.h"
#include "ui/uitext.h"
#include "bx/memman.h"
#include "fe/fecustom.h"
#include "fe/felocale.h"
#include "fe/fepopup.h"
#include "fe/festateprofile.h"
#include "be/beintreward.h"
#include "fe/festatelodgeriderdetail.h"
#include "fe/ovstatepause.h"
#include "be/beintcharacter.h"
#include "be/beintecon.h"
#include "be/belibrary.h"
#include "fe/festatebuyattrib.h"
#include <stdio.h>
#include "fe/festatecharequip.h"
#include "vector.h"
#include "fe/festatecareerstats.h"

INCLUDE_ASM("fe/ovstatelodge", __13cFEStateLodgeP9cUIEngine);
#ifdef SKIP_ASM
// The lodge belongs to player 0: their controller becomes the state's (and the front end's) control mask.
cFEStateLodge::cFEStateLodge(cUIEngine* engine)
    : cFEState(engine)
{
    mHashName = 0x27;
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int ctrl = players->getPlayerCtrlID(0);
    mUserNum = 0;
    cFECustom* custom = static_cast<cFECustom*>(getEngine()->getCustomInterface());
    if (custom != 0) {
        unsigned char mask = 1 << ctrl;
        custom->setPlayerCtrlMask(0, mask);
        mCtrlBits = mask;
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onCreateScreen__13cFEStateLodge);
#ifdef SKIP_ASM
// Cleared when the lodge opens (unnamed; see docs/unnamed_symbols.md).
extern int D_00441B14[]; // unsized: it is not in small data

void cFEStateLodge::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("28lodge"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    mCheatCharID = players->getPlayerCheatCharID(mUserNum);
    D_00441B14[0] = 0;
    cAudioInterface::bxAudio()->func_0028F140(1);

    bToNextState = false;
    mPathToSaveProfile = 0x12;
    mbIsYesOrNo = false;
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetCreate__13cFEStateLodgeP8cUIThing);
#ifdef SKIP_ASM
// Numbers the lodge menu's options and titles the screen after the last hub's peak.
void cFEStateLodge::onWidgetCreate(cUIThing* widget)
{
    unsigned int hash = widget->getHashName();
    if (hash == GetHashValue32("option_0")) {
        widget->setMiscData(0);
    } else if (hash == GetHashValue32("option_1")) {
        widget->setMiscData(1);
    } else if (hash == GetHashValue32("option_2")) {
        widget->setMiscData(2);
    } else if (hash == GetHashValue32("option_3")) {
        widget->setMiscData(3);
    } else if (hash == GetHashValue32("option_4")) {
        widget->setMiscData(4);
    } else if (hash == GetHashValue32("option_5")) {
        widget->setMiscData(5);
    } else if (hash == GetHashValue32("option_5b")) {
        widget->setMiscData(8);
    } else if (hash == GetHashValue32("option_6")) {
        widget->setMiscData(6);
    } else if (hash == GetHashValue32("option_7")) {
        widget->setMiscData(7);
        widget->setStatic(true);
        widget->setVisible(false);
    } else if (hash == GetHashValue32("title_lodge")) {
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        cUIText* text = static_cast<cUIText*>(widget);
        switch (players->getLastHub(0)) {
        case 0x11:
        case 0x12:
            text->setUnicodeStringByID(GetHashValue32("kT_TITLELodgePeak1"));
            break;
        case 0x13:
        case 0x14:
            text->setUnicodeStringByID(GetHashValue32("kT_TITLELodgePeak2"));
            break;
        default:
            text->setUnicodeStringByID(GetHashValue32("kT_TITLELodgePeak3"));
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetEvent__13cFEStateLodgeP8cUIThingUi);
#ifdef SKIP_ASM
// Non-zero for the lodge menu entries that do something, by the widget's data.
extern int D_00441AF8[];

// Saving and quitting ask for confirmation, the profile entry loads one, and the rest move to the state the
// front end gives.
void cFEStateLodge::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case 5: {
        if (D_00441AF8[widget->getMiscData()] == 0) {
            break;
        }
        cBE::getBE()->getInterface(kInt_Option);
        if (widget->getMiscData() == 0 && !bToNextState) {
            unsigned short* message = SSXApp->getFELocale()->getString("kT_CMNSaveProgress");
            cFEPopupConfirm* popup = new ("cFEPopupConfirm", 0x100, 0)
                cFEPopupConfirm(getEngine(), this, message, false, false, 0, false, false);
            mPathToSaveProfile = 0x10;
            getEngine()->getStateStack()->pushPopup(popup);
            break;
        }
        unsigned int action = widget->getMiscData();
        if (action == 6 && !bToNextState) {
            unsigned short* message = SSXApp->getFELocale()->getString("kT_OVRCMNQuitTitlePrompt");
            cFEPopupConfirm* popup = new ("cFEPopupConfirm", 0x100, 0)
                cFEPopupConfirm(getEngine(), this, message, false, false, 0, false, false);
            mPathToSaveProfile = action;
            getEngine()->getStateStack()->pushPopup(popup);
        } else if (action == 8) {
            static_cast<cFECustom*>(getEngine()->getCustomInterface())->Unknown0C = 0x27;
            cFEStateProfileLoad* load = new ("cFEStateProfileLoad", 0, 0)
                cFEStateProfileLoad(getEngine(), 3, 1 << mCurrentCtrl);
            getEngine()->getStateStack()->push(load);
        } else {
            int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
            if (next != 0) {
                getEngine()->getStateStack()->push(next);
            }
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetMenu__13cFEStateLodgeP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Events 7-9 give 0x100.
int cFEStateLodge::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    switch (event) {
    case 7:
    case 8:
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onPopupEvent__13cFEStateLodgeP8cUIStateUi);
#ifdef SKIP_ASM
// Answers to the save and quit prompts: mPathToSaveProfile is the prompt that is up.
void cFEStateLodge::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 15:
        mbIsYesOrNo = true;
        if (mPathToSaveProfile == 6 || mPathToSaveProfile == 0x10 || mPathToSaveProfile == 0x11) {
            getEngine()->getStateStack()->pop(1);
        }
        break;
    case 16:
        mbIsYesOrNo = false;
        getEngine()->getStateStack()->pop(1);
        switch (mPathToSaveProfile) {
        case 0x10:
            bToNextState = true;
            onWidgetEvent(mpScreen->getObjectByHashName(GetHashValue32("option_0")), 5);
            break;
        case 0x11: {
            bToNextState = true;
            int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            cUIState* next = getEngine()->getCustomInterface()->getNextState(this, 6);
            if (next != 0) {
                getEngine()->getStateStack()->pushCheck(next);
            }
            break;
        }
        }
        break;
    case 22:
        if (popup->getHashName() != 0) {
            break;
        }
        if (!mbIsYesOrNo) {
            break;
        }
        switch (mPathToSaveProfile) {
        case 0x10: {
            cFEStateProfileLoad* load = new ("cFEStateProfileLoad", 0x100, 0)
                cFEStateProfileLoad(getEngine(), 3, mCtrlBits);
            load->mTypeOfQuit = 1;
            load->setMode(1);
            getEngine()->getStateStack()->pushSpecial(load, false, true);
            break;
        }
        case 0x11: {
            cFEStateProfileLoad* load = new ("cFEStateProfileLoad", 0x100, 0)
                cFEStateProfileLoad(getEngine(), 3, mCtrlBits);
            load->mTypeOfQuit = 2;
            load->setMode(1);
            getEngine()->getStateStack()->pushSpecial(load, false, true);
            break;
        }
        case 6: {
            unsigned short* message = SSXApp->getFELocale()->getString("kT_CMNSaveBeforeQuit");
            cFEPopupConfirm* confirm = new ("cFEPopupConfirm", 0x100, 0)
                cFEPopupConfirm(getEngine(), this, message, false, false, 0, false, false);
            mPathToSaveProfile = 0x11;
            getEngine()->getStateStack()->pushPopup(confirm);
            break;
        }
        }
        break;
    case 21:
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", __24cFEStateLodgeRiderDetailP9cUIEngine);
#ifdef SKIP_ASM
cFEStateLodgeRiderDetail::cFEStateLodgeRiderDetail(cUIEngine* engine)
    : cFEState(engine)
{
    mHashName = 0x28;
    mUserNum = 0;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(0);
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onCreateScreen__24cFEStateLodgeRiderDetail);
#ifdef SKIP_ASM
void cFEStateLodgeRiderDetail::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("155rider_details_conquer"), 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    mbCheatCharEnable = true;
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int character = player->getPlayerCharID(mUserNum);
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    if (reward->getNumOwnedCheatChars(mUserNum, character) == 0) {
        mbCheatCharEnable = false;
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onPopupEvent__24cFEStateLodgeRiderDetailP8cUIStateUi);

INCLUDE_ASM("fe/ovstatelodge", onWidgetCreate__24cFEStateLodgeRiderDetailP8cUIThing);
#ifdef SKIP_ASM
// Tags the seven menu options and writes the current rider's name.
void cFEStateLodgeRiderDetail::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("Option_1")) {
        widget->setMiscData(9);
    } else if (hashName == GetHashValue32("Option_2")) {
        widget->setMiscData(0xA);
    } else if (hashName == GetHashValue32("Option_3")) {
        widget->setMiscData(0xB);
    } else if (hashName == GetHashValue32("Option_4")) {
        widget->setMiscData(0xC);
    } else if (hashName == GetHashValue32("Option_5")) {
        widget->setMiscData(0xD);
    } else if (hashName == GetHashValue32("Option_6")) {
        widget->setMiscData(0xE);
    } else if (hashName == GetHashValue32("Option_7")) {
        widget->setMiscData(0xF);
    } else if (hashName == GetHashValue32("rider name")) {
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        signed char character = players->getRiderCharID(players->getHumanRider(false));
        cBECharacterInterface* characters =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        static_cast<cUIText*>(widget)->setAsciiString(characters->func_0014EEC8(character, 0));
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onPreRender2D__24cFEStateLodgeRiderDetail);
#ifdef SKIP_ASM
// Without the cheat characters, the third option's text is greyed out.
void cFEStateLodgeRiderDetail::onPreRender2D()
{
    if (!mbCheatCharEnable) {
        cUIThing* option = mpScreen->getObjectByHashName(GetHashValue32("Option_3"));
        if (option) {
            DisableTextWidget(option);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetMenu__24cFEStateLodgeRiderDetailP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Events 8 and 9 give 0x100.
int cFEStateLodgeRiderDetail::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    switch (event) {
    case 8:
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetEvent__24cFEStateLodgeRiderDetailP8cUIThingUi);

INCLUDE_ASM("fe/ovstatelodge", func_001F4728);

INCLUDE_ASM("fe/ovstatelodge", onCreateScreen__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
void cFEStateBuyAttrib::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("33buyattribs"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    mBank = econ->getMoney(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)));
    UnknownA8 = 0;
    mTotalCost = 0;
    updateTotalCost();
    updateLevels();
    updateCostPerLevel();
    updateExperienceDisplay();
    updateBank();
    cAudioInterface::bxAudio()->func_0028F140(3);
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetCreate__17cFEStateBuyAttribP8cUIThing);
#ifdef SKIP_ASM
void cFEStateBuyAttrib::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("BuyAttributesPrompt")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_OVRCMNBuyAttributesColon"));
    } else if (widget->getHashName() == GetHashValue32("AttribMenu")) {
        mpAttribMenu = widget;
    } else if (widget->getHashName() == GetHashValue32("Buy_yes")) {
        widget->setMiscData(0);
    } else if (widget->getHashName() == GetHashValue32("Buy_no")) {
        widget->setMiscData(1);
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onGainTransition__17cFEStateBuyAttribb);
#ifdef SKIP_ASM
bool cFEStateBuyAttrib::onGainTransition(bool firstTime)
{
    if (firstTime) {
        updateExperienceDisplay();
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onGainFocus__17cFEStateBuyAttribP8cUIState);
#ifdef SKIP_ASM
void cFEStateBuyAttrib::onGainFocus(cUIState* previous)
{
    cFEState::onGainFocus(previous);
    mpAttribMenu->setFocus(true);
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetMenu__17cFEStateBuyAttribP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Events 8 and 9 give 0x100.
int cFEStateBuyAttrib::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    switch (event) {
    case 8:
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onPopupEvent__17cFEStateBuyAttribP8cUIStateUi);
#ifdef SKIP_ASM
// The purchase popup was accepted.
void cFEStateBuyAttrib::onPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0x16 && static_cast<cUIStateBuyPopup*>(popup)->mAccept) {
        func_001F5300();
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetEvent__17cFEStateBuyAttribP8cUIThingUi);

INCLUDE_ASM("fe/ovstatelodge", onInputAlways__17cFEStateBuyAttribP8cUIInput);

INCLUDE_ASM("fe/ovstatelodge", updateLevels__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
// Each attribute is shown as a level and tenths: five experience points make a level.
void cFEStateBuyAttrib::updateLevels()
{
    for (int i = 0; i < 7; i++) {
        int level = mExperience[i] / 5;
        if (level > mExperienceLevel[i]) {
            mExperienceLevel[i] = level;
        }
        int points = mExperience[i] - level * 5;
        char name[32];
        sprintf(name, "lvl%d", i);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (text) {
            char value[16];
            sprintf(value, "%d.%d", level, points * 2);
            text->setAsciiString(value);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", updateCostPerLevel__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
// The price of each attribute next level; nothing past level ten.
void cFEStateBuyAttrib::updateCostPerLevel()
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    for (int i = 0; i < 7; i++) {
        char name[32];
        sprintf(name, "cost%d", i);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (text) {
            text->setAsciiString(getDollarString(econ->getAttribCost(mExperienceLevel[i] - 1)));
            if (mExperienceLevel[i] > 10) {
                text->setVisible(false);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", updateExperienceDisplay__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
// Draws each attribute's experience bar and the bar with the bought experience added.
void cFEStateBuyAttrib::updateExperienceDisplay()
{
    for (int i = 0; i < 7; i++) {
        char name[32];
        sprintf(name, "Vector%d", i);
        cUIThing* bar = mpScreen->getObjectByHashName(GetHashValue32(name));
        if (bar) {
            t3Vector size;
            size.y = 12.0f;
            size.z = 0.0f;
            size.x = mExperience[i] * (370.0f / 110.0f);
            bar->setSize(size);
            bar->setVisible(true);
        }
        sprintf(name, "under%d", i);
        cUIThing* potential = mpScreen->getObjectByHashName(GetHashValue32(name));
        if (potential) {
            t3Vector size;
            size.y = 12.0f;
            size.z = 0.0f;
            size.x = (mPotentialExperience[i] + mExperience[i]) * (370.0f / 110.0f);
            potential->setSize(size);
            potential->setVisible(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", updateTotalCost__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
// Shows the total cost in the screen's "AttributeCost" text.
void cFEStateBuyAttrib::updateTotalCost()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("AttributeCost")));
    if (text != 0) {
        text->setAsciiString(getDollarString(mTotalCost));
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", updateBank__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
// Shows the money in the bank in the screen's "CurrentMoney" text.
void cFEStateBuyAttrib::updateBank()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("CurrentMoney")));
    if (text != 0) {
        text->setAsciiString(getDollarString(mBank));
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", func_001F5300__17cFEStateBuyAttrib);

INCLUDE_ASM("fe/ovstatelodge", func_001F54A8__Fv);
#ifdef SKIP_ASM
void func_001F54A8() {}
#endif

INCLUDE_ASM("fe/ovstatelodge", __19cFEStateCareerStatsP9cUIEngine);
#ifdef SKIP_ASM
cFEStateCareerStats::cFEStateCareerStats(cUIEngine* engine)
    : cFEState(engine)
{
    mHashName = 0x2A;
    mUserNum = 0;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(0);
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onCreateScreen__19cFEStateCareerStats);

#ifdef SKIP_ASM
void cFEStateCareerStats::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("35car_stat"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    mTopHighlightNumber = 0;
    mTopRaceEvent = 0;
    mTopFreestyleEvent = 0;
    mTotalRaceEvent = 0;
    mTotalOwnedRaceEvent = 0;
    mbitOpenedRace = 0;
    mbitOwnedRaceMedal = 0;
    mTotalFreestyleEvent = 0;
    mbitOwnedFSMedal = 0;
    mTotalOwnedFSEvent = 0;
    mbitOpenedFS = 0;
    mStatsState = 0;
    func_001F6F30();
    func_001F5A38();
    cAudioInterface::bxAudio()->func_0028F140(8);
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onGainTransition__19cFEStateCareerStatsb);
#ifdef SKIP_ASM
bool cFEStateCareerStats::onGainTransition(bool firstTime)
{
    if (firstTime) {
        setupHighlightsList();
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onGainFocus__19cFEStateCareerStatsP8cUIState);
#ifdef SKIP_ASM
void cFEStateCareerStats::onGainFocus(cUIState* previous)
{
    cFEState::onGainFocus(previous);
    setupMenuFocus(mStatsState);
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetMenu__19cFEStateCareerStatsP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Events 6, 8 and 9 give 0x100.
int cFEStateCareerStats::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    switch (event) {
    case 6:
    case 8:
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetEvent__19cFEStateCareerStatsP8cUIThingUi);
#ifdef SKIP_ASM
// Backing out (6) asks the front end for the previous state by the widget's misc data.
void cFEStateCareerStats::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget) {
        switch (event) {
        case 5:
            break;
        case 6: {
            cUIState* next = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
            if (next) {
                getEngine()->getStateStack()->push(next);
            }
            break;
        }
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", cFEStateCareerStats_onInputBegin);

INCLUDE_ASM("fe/ovstatelodge", func_001F5A38__19cFEStateCareerStats);

INCLUDE_ASM("fe/ovstatelodge", setupMenuFocus__19cFEStateCareerStatsi);
#ifdef SKIP_ASM
void cFEStateCareerStats::setupMenuFocus(int statsState)
{
    mStatsState = statsState;

    cUIThing* highlightsMenu = mpScreen->getObjectByHashName(GetHashValue32("highlightsMenu"));
    if (highlightsMenu) {
        highlightsMenu->setFocus(false);
    }

    cUIThing* racesMenu = mpScreen->getObjectByHashName(GetHashValue32("race_platinumdummyMenu"));
    if (racesMenu) {
        racesMenu->setFocus(false);
    }

    cUIThing* freestyleMenu = mpScreen->getObjectByHashName(GetHashValue32("fs_platinumdummyMenu"));
    if (freestyleMenu) {
        freestyleMenu->setFocus(false);
    }

    cUIThing* ridersBestMenu = mpScreen->getObjectByHashName(GetHashValue32("ridersbestDummyMenu"));
    if (ridersBestMenu) {
        ridersBestMenu->setFocus(false);
    }

    switch (mStatsState) {
    case 0:
        highlightsMenu->setFocus(true);
        setupHighlightsList();
        break;
    case 1:
        racesMenu->setFocus(true);
        func_001F60E0();
        break;
    case 2:
        freestyleMenu->setFocus(true);
        func_001F6490();
        break;
    case 3:
        ridersBestMenu->setFocus(true);
        setupRidersBest();
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", setupHighlightsList__19cFEStateCareerStats);

INCLUDE_ASM("fe/ovstatelodge", func_001F60E0__19cFEStateCareerStats);

INCLUDE_ASM("fe/ovstatelodge", func_001F6490__19cFEStateCareerStats);

INCLUDE_ASM("fe/ovstatelodge", func_001F6840__19cFEStateCareerStatsPCcT1);
#ifdef SKIP_ASM
void cFEStateCareerStats::func_001F6840(const char* name, const char* text)
{
    cUIText* widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
    if (widget) {
        widget->setAsciiString(text);
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", setupRidersBest__19cFEStateCareerStats);

INCLUDE_ASM("fe/ovstatelodge", func_001F6EE0__19cFEStateCareerStatsUiii);
#ifdef SKIP_ASM
int cFEStateCareerStats::func_001F6EE0(unsigned int bits, int n, int count)
{
    int found = -1;
    for (int i = 0; i < count; i++) {
        if (bits & (1 << i)) {
            found++;
            if (found == n) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/ovstatelodge", func_001F6F30__19cFEStateCareerStats);

INCLUDE_ASM("fe/ovstatelodge", onCreateScreen__19cOVState_ENTERLODGE);
#ifdef SKIP_ASM
void cOVState_ENTERLODGE::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("98enterlodge"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVStateManager::addPDATemplate();
    cOVState::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onGainFocus__19cOVState_ENTERLODGEP8cUIState);
#ifdef SKIP_ASM
void cOVState_ENTERLODGE::onGainFocus(cUIState* pPrevState)
{
    cUIThing* pThing = mpScreen->getObjectByHashName(GetHashValue32("yes"));
    if (pThing) {
        pThing->setMiscData(0);
    }
    pThing = mpScreen->getObjectByHashName(GetHashValue32("no"));
    if (pThing) {
        pThing->setMiscData(1);
    }
    cUIState::onGainFocus(pPrevState);
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onDestroyScreen__19cOVState_ENTERLODGE);
#ifdef SKIP_ASM
void cOVState_ENTERLODGE::onDestroyScreen()
{
    mRestoreCutSceneMode = false;
    cOVState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetMenu__19cOVState_ENTERLODGEP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_ENTERLODGE::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    int result = 0x101;
    if (Event < 10) {
        if (Event < 8) {
            result = 0x101;
        } else {
            return 0x100;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetEvent__19cOVState_ENTERLODGEP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_ENTERLODGE::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case 5:
        SSXApp->getGame()->getCurrentStateInstance()->overlayDone();
        switch (widget->getMiscData()) {
        case 0:
            cRealFE::setStartState(0x27);
            SSXApp->getGame()->exit(false);
            break;
        case 1:
            mRemovePDA = true;
            getEngine()->getStateStack()->pop(1);
            break;
        }
        break;
    case 6:
        mRemovePDA = true;
        SSXApp->getGame()->getCurrentStateInstance()->overlayDone();
        getEngine()->getStateStack()->pop(1);
        break;
    }
}
#endif

