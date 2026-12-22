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
#include "ui/uisound.h"
#include "ui/uimenu.h"
#include "ui/uiinput.h"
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
#include "be/beintnewrace.h"
#include "be/beintstat.h"
#include "realmem.h"
#include "fe/festatelodgeriderdetail.h"
#include "fe/festatecharsetup.h"
#include "fe/fefullkeyboard.h"
#include "fe/ovstatepause.h"
#include "be/beintcharacter.h"
#include "be/beintecon.h"
#include "be/belibrary.h"
#include "fe/festatebuyattrib.h"
#include <stdio.h>
#include <string.h>
#include "fe/festatecharequip.h"
#include "vector.h"
#include "fe/festatecareerstats.h"
#include "ai/trickname.h"
#include "fe/ovstates.h"
#include "be/beintscore.h"

// Which lodge options are open (PSP name; bool[18] there, words here). onCreateScreen closes option 7.
int gLodgeOptionUnlocked[18] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
};
// The monster trick of each career highlight.
unsigned int kHighlightMonsterTricks[24] = {
    1, 3, 4, 5, 6, 7, 2, 8, 10, 12, 11, 19, 18, 22, 23, 9, 24, 20, 13, 15, 14, 17, 21, 16,
};
// The name prefix of each of the eight highlight categories.
#ifdef SKIP_ASM
char* kHighlightCategoryPrefixes[8] = {
    "kT_STATStayOnRail", "kT_STATHoldHandplt", "kT_STATStayInAir", "kT_STATKOPeopleRace", "kT_STATDoUberGrind",
    "kT_STATDoSupUber", "kT_STATGetPoints", "kT_CMNDoXCombo",
};
#else
// The asm build has the strings in this unit's INCLUDE_RODATA constants.
extern char D_0046F0B0[];
extern char D_0046F0C8[];
extern char D_0046F0E0[];
extern char D_0046F0F8[];
extern char D_0046F110[];
extern char D_0046F128[];
extern char D_0046F140[];
extern char D_0046F158[];
char* kHighlightCategoryPrefixes[8] = {
    D_0046F0B0, D_0046F0C8, D_0046F0E0, D_0046F0F8, D_0046F110, D_0046F128, D_0046F140, D_0046F158,
};
#endif

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2318[] = "28lodge";
char D_004A2320[] = "Buy_yes";
char D_004A2328[] = "Buy_no";
char D_004A2330[] = "hl left";
char D_004A2338[] = "lvl%d";
char D_004A2340[] = "%d.%d";
char D_004A2348[] = "cost%d";
char D_004A2350[] = "under%d";
char D_004A2358[] = "hll";
char D_004A2360[] = "hlr";
char D_004A2368[] = "high up";
char D_004A2370[] = "race up";
char D_004A2378[] = "free up";
char D_004A2380[] = "hl%d";
char D_004A2388[] = "%s%d";
char D_004A2390[] = "hlsec%d";
char D_004A2398[] = "%d / %d";
char D_004A23A0[] = "%s Race";
char D_004A23A8[] = "time%d";
char D_004A23B0[] = "%s Jam";
char D_004A23B8[] = "ko";
char D_004A23C0[] = "[%s]";
char D_004A23C8[] = "%d sec.";
char D_004A23D0[] = "ubers";
char D_004A23D8[] = "airtime";
#endif

INCLUDE_ASM("fe/ovstatelodge", __13cFEStateLodgeP9cUIEngine);
#ifdef SKIP_ASM
// The lodge belongs to player 0: their controller becomes the state's (and the front end's) control mask.
cFEStateLodge::cFEStateLodge(cUIEngine* pEngine)
    : cFEState(pEngine)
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
void cFEStateLodge::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("28lodge"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    mCheatCharID = players->getPlayerCheatCharID(mUserNum);
    gLodgeOptionUnlocked[7] = 0;
    cAudioInterface::bxAudio()->SetFrontEndMusicState(1);

    bToNextState = false;
    mPathToSaveProfile = 0x12;
    mbIsYesOrNo = false;
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetCreate__13cFEStateLodgeP8cUIThing);
#ifdef SKIP_ASM
// Numbers the lodge menu's options and titles the screen after the last hub's peak.
void cFEStateLodge::onWidgetCreate(cUIThing* pWidget)
{
    unsigned int hash = pWidget->getHashName();
    if (hash == GetHashValue32("option_0")) {
        pWidget->setMiscData(0);
    } else if (hash == GetHashValue32("option_1")) {
        pWidget->setMiscData(1);
    } else if (hash == GetHashValue32("option_2")) {
        pWidget->setMiscData(2);
    } else if (hash == GetHashValue32("option_3")) {
        pWidget->setMiscData(3);
    } else if (hash == GetHashValue32("option_4")) {
        pWidget->setMiscData(4);
    } else if (hash == GetHashValue32("option_5")) {
        pWidget->setMiscData(5);
    } else if (hash == GetHashValue32("option_5b")) {
        pWidget->setMiscData(8);
    } else if (hash == GetHashValue32("option_6")) {
        pWidget->setMiscData(6);
    } else if (hash == GetHashValue32("option_7")) {
        pWidget->setMiscData(7);
        pWidget->setStatic(true);
        pWidget->setVisible(false);
    } else if (hash == GetHashValue32("title_lodge")) {
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        cUIText* text = static_cast<cUIText*>(pWidget);
        switch (players->getLastHub(0)) {
        case kLOCATION_HUB_A:
        case kLOCATION_HUB_B:
            text->setUnicodeStringByID(GetHashValue32("kT_TITLELodgePeak1"));
            break;
        case kLOCATION_HUB_C:
        case kLOCATION_HUB_D:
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

// Saving and quitting ask for confirmation, the profile entry loads one, and the rest move to the state the
// front end gives.
void cFEStateLodge::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget == 0) {
        return;
    }
    switch (Event) {
    case cUIState::kONNEXT: {
        if (gLodgeOptionUnlocked[pWidget->getMiscData()] == 0) {
            break;
        }
        cBE::getBE()->getInterface(kInt_Option);
        if (pWidget->getMiscData() == 0 && !bToNextState) {
            unsigned short* message = SSXApp->getFELocale()->getString("kT_CMNSaveProgress");
            cFEPopupConfirm* popup = new ("cFEPopupConfirm", 0x100, 0)
                cFEPopupConfirm(getEngine(), this, message, false, false, 0, false, false);
            mPathToSaveProfile = 0x10;
            getEngine()->getStateStack()->pushPopup(popup);
            break;
        }
        unsigned int action = pWidget->getMiscData();
        if (action == 6 && !bToNextState) {
            unsigned short* message = SSXApp->getFELocale()->getString("kT_OVRCMNQuitTitlePrompt");
            cFEPopupConfirm* popup = new ("cFEPopupConfirm", 0x100, 0)
                cFEPopupConfirm(getEngine(), this, message, false, false, 0, false, false);
            mPathToSaveProfile = action;
            getEngine()->getStateStack()->pushPopup(popup);
        } else if (action == 8) {
            static_cast<cFECustom*>(getEngine()->getCustomInterface())->mProfileLaunchScreen = 0x27;
            cFEStateProfileLoad* load = new ("cFEStateProfileLoad", 0, 0)
                cFEStateProfileLoad(getEngine(), 3, 1 << mCurrentCtrl);
            getEngine()->getStateStack()->push(load);
        } else {
            int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            cUIState* next = getEngine()->getCustomInterface()->getNextState(this, pWidget->getMiscData());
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
int cFEStateLodge::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    switch (Event) {
    case cUIMenu::kONPREVIOUS:
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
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
            onWidgetEvent(mpScreen->getObjectByHashName(GetHashValue32("option_0")), cUIState::kONNEXT);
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
            load->setMode(cUIState::kPENDINGNEXT);
            getEngine()->getStateStack()->pushSpecial(load, false, true);
            break;
        }
        case 0x11: {
            cFEStateProfileLoad* load = new ("cFEStateProfileLoad", 0x100, 0)
                cFEStateProfileLoad(getEngine(), 3, mCtrlBits);
            load->mTypeOfQuit = 2;
            load->setMode(cUIState::kPENDINGNEXT);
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
#ifdef SKIP_ASM
// Stores the cheat character picked in the cheat popup, or the name typed into the keyboard popup.
void cFEStateLodgeRiderDetail::onPopupEvent(cUIState* popup, unsigned int event)
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    if (event == 0x16) {
        if (popup->getHashName() == GetHashValue32("131cheat_char")) {
            cFEStateCheatCharSelect* select = static_cast<cFEStateCheatCharSelect*>(popup);
            bool done = select->mDone;
            int cheatCharID = select->mCheatCharID;
            if (done) {
                cBENewPlayerInterface* current =
                    static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
                current->setPlayerCheatCharID(mUserNum, cheatCharID);
                current->submit();
            }
        } else if (popup->getHashName() == 0) {
            cKeyboardPopup* keyboard = static_cast<cKeyboardPopup*>(popup);
            if (keyboard->mbAcceptText) {
                char* name = keyboard->mszEditString;
                if (strlen(name)) {
                    players->setPlayerName(mUserNum, name);
                    players->submit();
                }
            }
        }
    }
}
#endif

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
        static_cast<cUIText*>(widget)->setAsciiString(characters->getShortNameByCharacter(character, 0));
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
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetEvent__24cFEStateLodgeRiderDetailP8cUIThingUi);
#ifdef SKIP_ASM
// Option 14 renames the rider on a keyboard (eight characters, no space or punctuation), option 11 opens the cheat
// character select when the profile owns any for this character; the other entries play TransitionOut and move on.
void cFEStateLodgeRiderDetail::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT: {
        if (gLodgeOptionUnlocked[widget->getMiscData()] == 0) {
            break;
        }
        unsigned int option = widget->getMiscData();
        if (option == 14) {
            cKeyboardPopup* keyboard = new ("cKeyboardPopup", 0x100, 0) cKeyboardPopup(getEngine(), this, false, mCtrlBits);
            keyboard->mUserNum = 0;
            keyboard->miCurrentKey = 0x37;
            keyboard->setMaxCharacters(8);
            keyboard->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
            keyboard->mbDisableForFirst = true;
            keyboard->setDisableShiftNumbers(true);
            keyboard->setIncludeKey(eKeyboard_TILDA, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_OPEN, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_CLOSE, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_SEMI, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_EQUALS, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_MINUS, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_COMA, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_PERIOD, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_FORWARDSLASH, false, eKeyStateType_Both);
            getEngine()->getStateStack()->pushPopup(keyboard);
            keyboard->setInputText(static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                                       ->getPlayerName(mUserNum));
        } else if (option == 11) {
            int charID = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                             ->getPlayerCharID(mUserNum);
            if (static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))
                    ->getNumOwnedCheatChars(mUserNum, charID) > 0) {
                cFEStateCheatCharSelect* cheats = new ("cFEStateCheatCharSelect", 0, 0)
                    cFEStateCheatCharSelect(getEngine(), this, mUserNum, charID);
                getEngine()->getStateStack()->pushPopup(cheats);
            }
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
    case cUIState::kONPREV: {
        cUIState* previous = getEngine()->getCustomInterface()->getPrevState(this, 0);
        if (previous != 0) {
            getEngine()->getStateStack()->push(previous);
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", __17cFEStateBuyAttribP9cUIEngine);
#ifdef SKIP_ASM
// The attribute each of the seven levels is read from: ACCEL, EDGING, SPEED, SPIN, STAB, TOUGH, TRICK (alphabetical).
extern const int kBuyAttribStats[kATTRIB_NUM]; // descriptive name

cFEStateBuyAttrib::cFEStateBuyAttrib(cUIEngine* engine) : cFEState(engine)
{
    setHashName(0x29);
    mUserNum = 0;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(0);
    cBEStatInterface* stats = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    MEM_fill(mPotentialExperience, 0, sizeof(mPotentialExperience));
    for (int i = 0; i < kATTRIB_NUM; i++) {
        mExperience[i] = stats->getStatFromProfile(0, kBuyAttribStats[i]);
        mExperienceLevel[i] = static_cast<char>(stats->getStatFromProfile(0, kBuyAttribStats[i]) / 5);
    }
}
#endif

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
    mBuyPrompt = 0;
    mTotalCost = 0;
    updateTotalCost();
    updateLevels();
    updateCostPerLevel();
    updateExperienceDisplay();
    updateBank();
    cAudioInterface::bxAudio()->SetFrontEndMusicState(3);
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
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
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
        buyExperience();
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetEvent__17cFEStateBuyAttribP8cUIThingUi);
#ifdef SKIP_ASM
// The silent default sound interface, used when the engine has none.
extern cUISoundInterface gUISoundNull;

static inline void playEngineSound(cUIEngine* engine, int sound)
{
    cUISoundInterface* interface = engine->mpSound;
    if (!interface) {
        interface = &gUISoundNull;
    }
    if (interface) {
        interface->playSound(sound);
    }
}

// Select opens the purchase popup when there is something to buy and the bank covers it (else sound 4); back
// closes the prompt or goes to the previous state.
void cFEStateBuyAttrib::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT:
        if (mBank >= mTotalCost && mTotalCost > 0) {
            cUIStateBuyPopup* popup = new ("UITRICKBUY", 0x100, 0) cUIStateBuyPopup(getEngine(), this, mUserNum);
            popup->initBuyAttributes(0, mTotalCost, mBank);
            getEngine()->getStateStack()->pushPopup(popup);
        } else {
            playEngineSound(getEngine(), 4);
        }
        break;
    case cUIState::kONPREV:
        if (mBuyPrompt != 0) {
            mBuyPrompt = 0;
            hideObjSafe("PopupGroup");
            mpAttribMenu->setFocus(true);
        } else {
            cUIState* previous = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
            if (previous != 0) {
                int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
                getEngine()->getStateStack()->push(previous);
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onInputAlways__17cFEStateBuyAttribP8cUIInput);
#ifdef SKIP_ASM
// Left takes a level off the highlighted attribute and right adds one (each level of the attribute asks for
// the experience of its next level); sound 4 for a step that can't be done, sound 1 and the arrow's frame for
// one that can.
void cFEStateBuyAttrib::onInputAlways(cUIInput* input)
{
    bool changed = false;
    cUIState::onInputAlways(input);
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    int attrib = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("AttribMenu")))->mScrollItemCurrent;
    if (mBuyPrompt == 0) {
        if (input->isLeft()) {
            changed = true;
            if (mPotentialExperience[attrib] > 0) {
                mPotentialExperience[attrib]--;
                mTotalCost -= econ->getAttribCost(mExperienceLevel[attrib] - 1);
                updateTotalCost();
                unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("hl left"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
                playEngineSound(getEngine(), 1);
            } else {
                playEngineSound(getEngine(), 4);
            }
        } else if (input->isRight()) {
            changed = true;
            int cost = econ->getAttribCost(mExperienceLevel[attrib] - 1) + mTotalCost;
            int level = mExperienceLevel[attrib];
            if (level < 11 && mBank >= cost) {
                if (mExperience[attrib] + mPotentialExperience[attrib] < (level + 1) * 5) {
                    mPotentialExperience[attrib]++;
                    mTotalCost += econ->getAttribCost(mExperienceLevel[attrib] - 1);
                    updateTotalCost();
                    unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("hl right"));
                    if (frame != 0xFFFF) {
                        mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                    }
                    playEngineSound(getEngine(), 1);
                }
            } else {
                playEngineSound(getEngine(), 4);
            }
        }
    }
    if (changed) {
        updateExperienceDisplay();
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", updateLevels__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
// Each attribute is shown as a level and tenths: five experience points make a level.
void cFEStateBuyAttrib::updateLevels()
{
    for (int i = 0; i < kATTRIB_NUM; i++) {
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
    for (int i = 0; i < kATTRIB_NUM; i++) {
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
    for (int i = 0; i < kATTRIB_NUM; i++) {
        char name[32];
        sprintf(name, "Vector%d", i);
        cUIThing* bar = mpScreen->getObjectByHashName(GetHashValue32(name));
        if (bar) {
            t3Vector size;
            size.Vector.Y = 12.0f;
            size.Vector.Z = 0.0f;
            size.Vector.X = mExperience[i] * (370.0f / 110.0f);
            bar->setSize(size);
            bar->setVisible(true);
        }
        sprintf(name, "under%d", i);
        cUIThing* potential = mpScreen->getObjectByHashName(GetHashValue32(name));
        if (potential) {
            t3Vector size;
            size.Vector.Y = 12.0f;
            size.Vector.Z = 0.0f;
            size.Vector.X = (mPotentialExperience[i] + mExperience[i]) * (370.0f / 110.0f);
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

INCLUDE_ASM("fe/ovstatelodge", buyExperience__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
// Pays for the chosen levels (PSP buyExperience, going by the PSP onPopupEvent that calls it).
void cFEStateBuyAttrib::buyExperience()
{
    mBank -= mTotalCost;
    mTotalCost = 0;
    updateTotalCost();
    mBuyPrompt = 0;
    hideObjSafe("PopupGroup");
    mpAttribMenu->setFocus(true);
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    for (int i = 0; i < kATTRIB_NUM; i++) {
        for (int level = 0; level < mPotentialExperience[i]; level++) {
            econ->buyAttribute(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)), kBuyAttribStats[i]);
        }
    }
    econ->submit();
    for (int i = 0; i < kATTRIB_NUM; i++) {
        mExperience[i] += mPotentialExperience[i];
        mPotentialExperience[i] = 0;
    }
    updateLevels();
    updateCostPerLevel();
    updateExperienceDisplay();
    updateBank();
}
#endif

INCLUDE_ASM("fe/ovstatelodge", promptBuyExperience__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
// Empty in retail (PSP name; it sits at the same place in the PSP build's DWARF order).
void cFEStateBuyAttrib::promptBuyExperience() {}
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
    initTotalEventMedal();
    setupLayout();
    cAudioInterface::bxAudio()->SetFrontEndMusicState(8);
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
    case cUIMenu::kONNEXT:
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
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
        case cUIState::kONNEXT:
            break;
        case cUIState::kONPREV: {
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

INCLUDE_ASM("fe/ovstatelodge", onInputBegin__19cFEStateCareerStatsP8cUIInput);
#ifdef SKIP_ASM
// Left and right switch the page (races, freestyle, ...), up and down scroll the list of the current page by one
// entry. Sound 1 for a page change, 2 for a scroll and 4 when the list is at its end.
bool cFEStateCareerStats::onInputBegin(cUIInput* input)
{
    int sound = 0;
    bool handled = false;
    if (input->isLeft()) {
        unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("hll"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
        sound = 1;
        handled = true;
        mStatsState--;
        if (mStatsState < 0) {
            mStatsState = 3;
        }
    } else if (input->isRight()) {
        unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("hlr"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
        sound = 1;
        handled = true;
        mStatsState++;
        if (mStatsState >= 4) {
            mStatsState = 0;
        }
    }
    if (handled) {
        setupMenuFocus(mStatsState);
        setupLayout();
    }
    if (mStatsState == 0) {
        if (input->isUp()) {
            if (mTopHighlightNumber > 0) {
                mTopHighlightNumber--;
                setupHighlightsList();
                handled = true;
                unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("high up"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
                sound = 2;
            } else {
                sound = 4;
            }
        } else if (input->isDown()) {
            if (mTopHighlightNumber + 3 < 0x18) {
                mTopHighlightNumber++;
                setupHighlightsList();
                handled = true;
                unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("high down"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
                sound = 2;
            } else {
                sound = 4;
            }
        }
    } else if (mStatsState == 1) {
        if (input->isUp()) {
            if (mTopRaceEvent > 0) {
                mTopRaceEvent--;
                setupRacePlatinumMedalsList();
                handled = true;
                unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("race up"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
                sound = 2;
            } else {
                sound = 4;
            }
        } else if (input->isDown()) {
            if (mTopRaceEvent + 5 < mTotalRaceEvent) {
                mTopRaceEvent++;
                handled = true;
                setupRacePlatinumMedalsList();
                unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("race down"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
                sound = 2;
            } else {
                sound = 4;
            }
        }
    } else if (mStatsState == 2) {
        if (input->isUp()) {
            if (mTopFreestyleEvent > 0) {
                mTopFreestyleEvent--;
                setupFSPlatinumMedalsList();
                handled = true;
                unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("free up"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
                sound = 2;
            } else {
                sound = 4;
            }
        } else if (input->isDown()) {
            if (mTopFreestyleEvent + 5 < mTotalFreestyleEvent) {
                mTopFreestyleEvent++;
                handled = true;
                setupFSPlatinumMedalsList();
                unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("free down"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
                sound = 2;
            } else {
                sound = 4;
            }
        }
    }
    playEngineSound(getEngine(), sound);
    return handled;
}
#endif

INCLUDE_ASM("fe/ovstatelodge", setupLayout__19cFEStateCareerStats);
#ifdef SKIP_ASM
// Shows the title graphic of the current page (the two dashes only on the race and freestyle pages).
void cFEStateCareerStats::setupLayout()
{
    hideObjSafe("highlights");
    hideObjSafe("race_platinum");
    hideObjSafe("freestyle_platinum");
    hideObjSafe("ridersbest");
    bool dashes = true;
    switch (mStatsState) {
    case 0:
        showObjSafe("highlights");
        dashes = false;
        break;
    case 1:
        showObjSafe("race_platinum");
        break;
    case 2:
        showObjSafe("freestyle_platinum");
        break;
    case 3:
        showObjSafe("ridersbest");
        dashes = false;
        break;
    }
    cUIThing* horizontal = mpScreen->getObjectByHashName(GetHashValue32("horizontal dash"));
    if (horizontal) {
        horizontal->setVisible(dashes);
    }
    cUIThing* vertical = mpScreen->getObjectByHashName(GetHashValue32("vertical dash"));
    if (vertical) {
        vertical->setVisible(dashes);
    }
}
#endif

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
        setupRacePlatinumMedalsList();
        break;
    case 2:
        freestyleMenu->setFocus(true);
        setupFSPlatinumMedalsList();
        break;
    case 3:
        ridersBestMenu->setFocus(true);
        setupRidersBest();
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", setupHighlightsList__19cFEStateCareerStats);
#ifdef SKIP_ASM
// Fills the three visible rows of the highlights list from the scroll position (3 tiers in each of 8 categories).
void cFEStateCareerStats::setupHighlightsList()
{
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    if (mTopHighlightNumber > 0) {
        showObjSafe("HL_arrowup");
    } else {
        hideObjSafe("HL_arrowup");
    }
    if (mTopHighlightNumber + 3 < 24) {
        showObjSafe("HL_arrowdown");
    } else {
        hideObjSafe("HL_arrowdown");
    }
    char name[32];
    union {
        char buf[32];
        tTrickNameDef trick;
    } scratch;
    char onName[32];
    char offName[32];
    char trickText[112];
    char text[112];
    for (int i = 0; i < 3; i++) {
        int highlight = i + mTopHighlightNumber;
        int category = highlight / 3;
        int tier = highlight % 3;
        bool reached = false;
        sprintf(name, "hl%d", i + 1);
        cUIText* title = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (title) {
            sprintf(scratch.buf, "%s%d", kHighlightCategoryPrefixes[category], tier + 1);
            title->setUnicodeStringByID(GetHashValue32(scratch.buf));
            sprintf(onName, "checkmark%d", i + 1);
            sprintf(offName, "checkbox%d", i + 1);
            if (tier < score->getCurrentHighlightLevel(category)) {
                showObjSafe(onName);
                reached = true;
                hideObjSafe(offName);
            } else {
                hideObjSafe(onName);
                showObjSafe(offName);
            }
        }
        sprintf(name, "hlsec%d", i + 1);
        cUIText* trickLine = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (trickLine) {
            MEM_fill(&scratch.trick, 0, sizeof(scratch.trick));
            scratch.trick.monster = kHighlightMonsterTricks[highlight];
            gGenTrickName(trickText, &scratch.trick, 100);
            sprintf(text, "%s Monster Trick", trickText);
            trickLine->setAsciiString(text);
        }
        sprintf(name, "hlsec%da", i + 1);
        cUIText* requirement = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (requirement) {
            if (reached) {
                gGenMonsterTrickReqName(scratch.buf, kHighlightMonsterTricks[highlight], 100);
                requirement->setAsciiString(scratch.buf);
            } else {
                requirement->setUnicodeStringByID(GetHashValue32("kT_FEUnlockMonsterTrick"));
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", setupRacePlatinumMedalsList__19cFEStateCareerStats);
#ifdef SKIP_ASM
extern const int kCareerRaceLocations[8]; // descriptive name
extern const int kCareerRacePeaks[8]; // descriptive name

// Fills the five visible rows of the races platinum-medal list from the scroll position.
void cFEStateCareerStats::setupRacePlatinumMedalsList()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (mTopRaceEvent > 0) {
        showObjSafe("race_arrowup");
    } else {
        hideObjSafe("race_arrowup");
    }
    if (mTopRaceEvent + 5 < mTotalRaceEvent) {
        showObjSafe("race_arrowdown");
    } else {
        hideObjSafe("race_arrowdown");
    }
    char count[32];
    cUIText* widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("race_medals")));
    sprintf(count, "%d / %d", mTotalOwnedRaceEvent, mTotalRaceEvent);
    widget->setAsciiString(count);
    for (int i = 0; i < 5; i++) {
        int event = i + mTopRaceEvent;
        if (event < mTotalRaceEvent) {
            char peakName[32];
            char peakNumber[16];
            char trackName[32];
            char text[32];
            char medalName[80];
            sprintf(peakName, "race_peakNum%d", i);
            widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(peakName)));
            sprintf(peakNumber, "%d", kCareerRacePeaks[event] + 1);
            widget->setAsciiString(peakNumber);
            sprintf(trackName, "race_track%d", i);
            widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(trackName)));
            int goal;
            if (event % 3 == 0) {
                sprintf(text, "%s Race", race->getLocationName(kCareerRaceLocations[event]));
                goal = race->getPlatinumGoal(static_cast<eBELocationID>(kCareerRaceLocations[event]), static_cast<eBEEventGoal>(4));
                widget->setAsciiString(text);
            } else {
                goal = race->getPlatinumGoal(static_cast<eBELocationID>(kCareerRaceLocations[event]), static_cast<eBEEventGoal>(0));
                widget->setAsciiString(race->getLocationName(kCareerRaceLocations[event]));
            }
            sprintf(text, "time%d", i);
            widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(text)));
            widget->setAsciiString(getTimeString(goal));
            sprintf(medalName, "race_medal%d", i);
            if (mbitOwnedRaceMedal & (1 << event)) {
                showObjSafe(medalName);
            } else {
                hideObjSafe(medalName);
            }
        } else {
            char peakName[32];
            char trackName[32];
            char timeName[32];
            char medalName[32];
            sprintf(peakName, "race_peakNum%d", i);
            hideObjSafe(peakName);
            sprintf(trackName, "race_track%d", i);
            hideObjSafe(trackName);
            sprintf(timeName, "time%d", i);
            hideObjSafe(timeName);
            sprintf(medalName, "race_medal%d", i);
            hideObjSafe(medalName);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", setupFSPlatinumMedalsList__19cFEStateCareerStats);
#ifdef SKIP_ASM
extern const int kCareerFreestyleLocations[12]; // descriptive name

// Fills the five visible rows of the freestyle platinum-medal list from the scroll position.
void cFEStateCareerStats::setupFSPlatinumMedalsList()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (mTopFreestyleEvent > 0) {
        showObjSafe("fs_arrowup");
    } else {
        hideObjSafe("fs_arrowup");
    }
    if (mTopFreestyleEvent + 5 < mTotalFreestyleEvent) {
        showObjSafe("fs_arrowdown");
    } else {
        hideObjSafe("fs_arrowdown");
    }
    char count[32];
    cUIText* medals = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("fs_medals")));
    sprintf(count, "%d / %d", mTotalOwnedFSEvent, mTotalFreestyleEvent);
    medals->setAsciiString(count);
    cUIText* widget;
    for (int i = 0; i < 5; i++) {
        int event = i + mTopFreestyleEvent;
        if (event < mTotalFreestyleEvent) {
            int heat = event / 4;
            char peakName[32];
            char peakNumber[16];
            char trackName[32];
            char text[16];
            char pointsName[32];
            char medalName[64];
            sprintf(peakName, "fs_peakNum%d", i);
            widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(peakName)));
            sprintf(peakNumber, "%d", heat + 1);
            widget->setAsciiString(peakNumber);
            sprintf(trackName, "fs_track%d", i);
            widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(trackName)));
            int goal;
            if (event % 4 == 0) {
                sprintf(text, "%s Jam", race->getLocationName(kCareerFreestyleLocations[event]));
                widget->setAsciiString(text);
                goal = race->getPlatinumGoal(static_cast<eBELocationID>(kCareerFreestyleLocations[event]), static_cast<eBEEventGoal>(5));
            } else {
                widget->setAsciiString(race->getLocationName(kCareerFreestyleLocations[event]));
                goal = race->getPlatinumGoal(static_cast<eBELocationID>(kCareerFreestyleLocations[event]),
                    static_cast<eBEEventGoal>(race->getLocationPeakSlot(kCareerFreestyleLocations[event])));
            }
            sprintf(text, "%d", goal);
            sprintf(pointsName, "fs_points%d", i);
            widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(pointsName)));
            widget->setAsciiString(text);
            sprintf(medalName, "fs_medal%d", i);
            if (mbitOwnedFSMedal & (1 << event)) {
                showObjSafe(medalName);
            } else {
                hideObjSafe(medalName);
            }
        } else {
            char peakName[32];
            char trackName[32];
            char pointsName[32];
            char medalName[32];
            sprintf(peakName, "fs_peakNum%d", i);
            hideObjSafe(peakName);
            sprintf(trackName, "fs_track%d", i);
            hideObjSafe(trackName);
            sprintf(pointsName, "fs_points%d", i);
            hideObjSafe(pointsName);
            sprintf(medalName, "fs_medal%d", i);
            hideObjSafe(medalName);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", setTextSafe__19cFEStateCareerStatsPCcT1);
#ifdef SKIP_ASM
void cFEStateCareerStats::setTextSafe(const char* name, const char* text)
{
    cUIText* widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
    if (widget) {
        widget->setAsciiString(text);
    }
}
#endif

INCLUDE_ASM("fe/ovstatelodge", setupRidersBest__19cFEStateCareerStats);
#ifdef SKIP_ASM
// Fills the rider's best page: the career bests of player 0's character, each with the location it was set at.
void cFEStateCareerStats::setupRidersBest()
{
    char text[112];
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    tRiderBest best = *score->getPlayerBestStats(0, cBELibrary::getCharacterID(0));
    int value;
    int location;

    value = best.Best[0].Value;
    location = best.Best[0].Location;
    if (value > 0) {
        sprintf(text, "%d", value);
        setTextSafe("ko", text);
        sprintf(text, "[%s]", race->getLocationName(location));
        setTextSafe("ko_event", text);
    } else {
        setTextSafe("ko", "-");
        setTextSafe("ko_event", "- - -");
    }

    value = best.Best[5].Value;
    location = best.Best[5].Location;
    if (value > 0) {
        sprintf(text, "%d sec.", value);
        setTextSafe("handplants", text);
        sprintf(text, "[%s]", race->getLocationName(location));
        setTextSafe("handplants_event", text);
    } else {
        setTextSafe("handplants", "-");
        setTextSafe("handplants_event", "- - -");
    }

    value = best.Best[1].Value;
    location = best.Best[1].Location;
    if (value > 0) {
        sprintf(text, "%d", value);
        setTextSafe("ubers", text);
        sprintf(text, "[%s]", race->getLocationName(location));
        setTextSafe("ubers_event", text);
    } else {
        setTextSafe("ubers", "-");
        setTextSafe("ubers_event", "- - -");
    }

    value = best.Best[2].Value;
    location = best.Best[2].Location;
    if (value > 0) {
        sprintf(text, "%d", value);
        setTextSafe("superubers", text);
        sprintf(text, "[%s]", race->getLocationName(location));
        setTextSafe("superubers_event", text);
    } else {
        setTextSafe("superubers", "-");
        setTextSafe("superubers_event", "- - -");
    }

    value = best.Best[3].Value;
    location = best.Best[3].Location;
    if (value > 0) {
        sprintf(text, "%d", value);
        setTextSafe("ubergrinds", text);
        sprintf(text, "[%s]", race->getLocationName(location));
        setTextSafe("ubergrinds_event", text);
    } else {
        setTextSafe("ubergrinds", "-");
        setTextSafe("ubergrinds_event", "- - -");
    }

    value = best.Best[6].Value;
    location = best.Best[6].Location;
    if (value > 0) {
        sprintf(text, "%0.1f m.", value * 0.01f);
        setTextSafe("longrail", text);
        sprintf(text, "[%s]", race->getLocationName(location));
        setTextSafe("longrail_event", text);
    } else {
        setTextSafe("longrail", "-");
        setTextSafe("longrail_event", "- - -");
    }

    value = best.Best[7].Value;
    location = best.Best[7].Location;
    if (value > 0) {
        sprintf(text, "%d sec.", value);
        setTextSafe("airtime", text);
        sprintf(text, "[%s]", race->getLocationName(location));
        setTextSafe("airtime_event", text);
    } else {
        setTextSafe("airtime", "-");
        setTextSafe("airtime_event", "- - -");
    }

    // The label's text widget is not null-checked.
    cUIText* label = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("favoriteEvent_label")));
    label->setUnicodeStringByID(GetHashValue32("kT_ovrcmnBestCombo"));
    if (best.Best[4].Value > 0) {
        sprintf(text, "%d", best.Best[4].Value);
    } else {
        strcpy(text, "-");
    }
    setTextSafe("favoriteEvent", text);
}
#endif

INCLUDE_ASM("fe/ovstatelodge", getOwnedMedalByith__19cFEStateCareerStatsUiii);
#ifdef SKIP_ASM
int cFEStateCareerStats::getOwnedMedalByith(unsigned int bits, int n, int count)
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

INCLUDE_ASM("fe/ovstatelodge", initTotalEventMedal__19cFEStateCareerStats);
#ifdef SKIP_ASM
// Stat ids (as the rodata tables hold them) of the race and freestyle events whose medals the page counts.

// Counts the races and freestyle events of the profile's rider and which of them already have a medal.
void cFEStateCareerStats::initTotalEventMedal()
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    char character = players->getRiderCharID(players->getHumanRider(false));
    if (!reward->isPeakLocked(players->getHumanRider(false), kPEAK_1)) {
        mTotalRaceEvent += 3;
        mTotalFreestyleEvent += 4;
    }
    if (!reward->isPeakLocked(players->getHumanRider(false), kPEAK_2)) {
        mTotalRaceEvent += 3;
        mTotalFreestyleEvent += 4;
    }
    if (!reward->isPeakLocked(players->getHumanRider(false), kPEAK_3)) {
        mTotalRaceEvent += 2;
        mTotalFreestyleEvent += 4;
    }
    for (int i = 0; i < 8; i++) {
        int event = 0;
        if (i % 3 == 0) {
            event = 4;
        }
        if (static_cast<char>(reward->getTrackMedal(0, character, event, kCareerRaceLocations[i])) == 0) {
            mbitOwnedRaceMedal |= 1 << i;
            mTotalOwnedRaceEvent++;
        }
    }
    for (int i = 0; i < 12; i++) {
        int event;
        if ((i & 3) == 0) {
            event = 5;
        } else {
            event = newRace->getLocationPeakSlot(kCareerFreestyleLocations[i]);
        }
        if (static_cast<char>(reward->getTrackMedal(0, character, event, kCareerFreestyleLocations[i])) == 0) {
            mbitOwnedFSMedal |= 1 << i;
            mTotalOwnedFSEvent++;
        }
    }
}
#endif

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
            return cUIThing::kDEFAULTFRAMEJUMP;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("fe/ovstatelodge", onWidgetEvent__19cOVState_ENTERLODGEP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_ENTERLODGE::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget == 0) {
        return;
    }
    switch (Event) {
    case cUIState::kONNEXT:
        SSXApp->getGame()->getCurrentStateInstance()->overlayDone();
        switch (pWidget->getMiscData()) {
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
    case cUIState::kONPREV:
        mRemovePDA = true;
        SSXApp->getGame()->getCurrentStateInstance()->overlayDone();
        getEngine()->getStateStack()->pop(1);
        break;
    }
}
#endif

INCLUDE_RODATA("fe/ovstatelodge", D_0046EDC0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EDD0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EDE0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EDF0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EE00);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EE10);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EE20);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EE30);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EE40);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EE50);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EE60);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EE78);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EE90);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EEA8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EEC0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EED0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EEF0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EF08);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EF20);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EF40);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EF50);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EF60);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EF70);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EF80);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EF90);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EFA0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EFB0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EFC0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EFD0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EFE0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046EFF8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F008);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F020);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F040);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F050);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F060);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F070);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F080);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F090);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F0A0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F0B0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F0C8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F0E0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F0F8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F110);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F128);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F140);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F158);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F168);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F178);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F188);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F198);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F1A8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F1B8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F1C8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F1E0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F1F0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F200);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F210);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F220);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F238);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F250);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F268);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F278);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F288);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F298);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F2A8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F2C0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F2D0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F2E8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F2F8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F308);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F318);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F328);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F338);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F348);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F358);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F368);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F378);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F388);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F398);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F3A8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F3B8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F3C8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F3D8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F3F0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F400);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F410);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F428);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F438);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F450);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F460);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F470);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F480);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F490);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F4A8);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F4C0);

INCLUDE_RODATA("fe/ovstatelodge", D_0046F4D0);

