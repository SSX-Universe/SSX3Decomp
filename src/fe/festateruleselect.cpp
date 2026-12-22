#include "common.h"
#include "fe/fecustom.h"
#include "fe/festateruleselect.h"
#include "ui/uistate.h"
#include "ui/uithing.h"
#include "ui/uipair.h"
#include "ui/uitext.h"
#include "ui/uimenu.h"
#include "ui/uilistbox.h"
#include "bx/hashname.h"
#include "be/beintplayer.h"
#include "be/beintcharacter.h"
#include "be/be.h"
#include "be/berules.h"
#include "ui/uiscreen.h"
#include "fe/festatenethelppopup.h"
#include "online/sharedloginman.h"
#include "online/lobbyman.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uistatestack.h"
#include "ui/uithread.h"
#include "fe/festateoptions.h"
#include "fe/fepopup.h"
#include "fe/festatenetconfig.h"
#include "fe/festatenetcreate.h"
#include "bx/memman.h"
#include "realmem.h"
#include "ui/uitext.h"
#include "be/beintnewrace.h"
#include "online/setupman.h"
#include <string.h>

signed char kBigAirRuleRows[8] = { 0, 3, 4, 5, 7, 8, 11, 14 };
signed char kSuperpipeRuleRows[8] = { 0, 3, 4, 5, 7, 8, 11, 14 };
signed char kRivalPointsRuleRows[8] = { 0, 3, 4, 5, 7, 8, 11, 14 };
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A16A8[] = "0b";
char D_004A16B0[] = "0t";
char D_004A16B8[] = "90%";
char D_004A16C0[] = "80%";
char D_004A16C8[] = "70%";
char D_004A16D0[] = "60%";
char D_004A16D8[] = "10s";
char D_004A16E0[] = "5s";
char D_004A16E8[] = "3s";
char D_004A16F0[] = "-3s";
char D_004A16F8[] = "-5s";
char D_004A1700[] = "-10s";
char D_004A1708[] = "normal";
#endif
signed char kRaceBraggingOptions[8] = { 0, 1, 2, 3, 4, 5, 0, 0 };
signed char kSlopestyleBraggingOptions[8] = { 1, 2, 3, 4, 5, 6, 7, 0 };
signed char kBigAirBraggingOptions[8] = { 1, 2, 3, 4, 5, 6, 7, 0 };
signed char kSuperpipeBraggingOptions[8] = { 1, 2, 3, 4, 5, 6, 7, 0 };
signed char kRivalTimeBraggingOptions[8] = { 1, 2, 3, 4, 5, 0, 0, 0 };
signed char kRivalPointsBraggingOptions[8] = { 1, 2, 3, 4, 5, 6, 7, 0 };
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1740[] = "w11";
char D_004A1748[] = "w21";
char D_004A1750[] = "box1";
char D_004A1758[] = "15s";
char D_004A1760[] = "20s";
char D_004A1768[] = "3000";
char D_004A1770[] = "5000";
char D_004A1778[] = "10000";
char D_004A1780[] = "15000";
char D_004A1788[] = "11";
char D_004A1790[] = "wait 1";
char D_004A1798[] = "wait 2";
char D_004A17A0[] = "1Menu";
char D_004A17A8[] = "2Menu";
char D_004A17B0[] = "21";
#endif

// This unit's .data.
signed char kRuleListTypes[16] = { 0, 1, 4, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 };
#ifdef SKIP_ASM
const char* kRuleTitleStrings[16] = {
    "kT_CMNContinue", "kT_11SuperAI", "kT_11HeadStart", "kT_11StartEventFullBoost", "kT_OVRCMNUnlimBoost",
    "kT_11NoBoost", "kT_11KOBoostOnly", "kT_OVRCMNNoUberTrick", "kT_OVRCMNNoUberRail", "kT_11NoKnockdowns",
    "kT_11Multipliers", "kT_OVRCMNNoPtIcons", "kT_11PowerUps", "kT_OVRCMNNoCheckpoints", "kT_OVRCMNLeakAdren", 0,
};
const char* kRuleHelpStrings[16] = {
    "kT_OVRCMNContinueRules", "kT_11HELPSuperAI", "kT_11HELPAIHeadstart", "kT_11HELPStartFullBst",
    "kT_11HELPUnlimBoost", "kT_11HELPNoBoost", "kT_11HELPKOBstOnly", "kT_11HELPNoUberTrick", "kT_11HELPNoUberRail",
    "kT_11HELPNoKO", "kT_11HELPNoMult", "kT_11HELPNoPtIcon", "kT_11HELPNoPowerUp", "kT_11HELPNoCheckpoint",
    "kT_11HELPLeakAdren", 0,
};
#else
// The asm build has the strings in .rodata (an unplaced piece before this unit's own, and this unit's own).
extern char D_0045F7E0[]; extern char D_0045F7F0[]; extern char D_0045F800[]; extern char D_0045F810[];
extern char D_0045F830[]; extern char D_0045F848[]; extern char D_0045F858[]; extern char D_0045F870[];
extern char D_0045F888[]; extern char D_0045F8A0[]; extern char D_0045F8B8[]; extern char D_0045F8D0[];
extern char D_0045F8E8[]; extern char D_0045F8F8[]; extern char D_0045F910[];
extern char D_0045F928[]; extern char D_0045F940[]; extern char D_0045F958[]; extern char D_0045F970[];
extern char D_0045F988[]; extern char D_0045F9A0[]; extern char D_0045F9B8[]; extern char D_0045F9D0[];
extern char D_0045F9E8[]; extern char D_0045FA00[]; extern char D_0045FA10[]; extern char D_0045FA20[];
extern char D_0045FA38[]; extern char D_0045FA50[]; extern char D_0045FA68[];
extern char D_0045FBC8[]; extern char D_0045FBE0[]; extern char D_0045FBF8[]; extern char D_0045FC10[];
extern char D_0045FC28[]; extern char D_0045FC40[]; extern char D_0045FC58[]; extern char D_0045FC70[];
const char* kRuleTitleStrings[16] = {
    D_0045F7E0, D_0045F7F0, D_0045F800, D_0045F810, D_0045F830, D_0045F848, D_0045F858, D_0045F870,
    D_0045F888, D_0045F8A0, D_0045F8B8, D_0045F8D0, D_0045F8E8, D_0045F8F8, D_0045F910, 0,
};
const char* kRuleHelpStrings[16] = {
    D_0045F928, D_0045F940, D_0045F958, D_0045F970, D_0045F988, D_0045F9A0, D_0045F9B8, D_0045F9D0,
    D_0045F9E8, D_0045FA00, D_0045FA10, D_0045FA20, D_0045FA38, D_0045FA50, D_0045FA68, 0,
};
#endif
signed char kRaceRuleRows[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 14, 0, 0, 0, 0, 0 };
signed char kSlopestyleRuleRows[16] = { 0, 3, 4, 5, 7, 8, 10, 11, 13, 14, 0, 0, 0, 0, 0, 0 };
signed char kRivalTimeRuleRows[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 14, 0, 0, 0, 0, 0 };
int kRuleCompatibility[15] = {
    0xFFFF, 0x3FFF, 0x3FFF, 0x3FE7, 0x1FCB, 0x1FD3, 0x3EE7, 0x3FFF,
    0x3FFF, 0x3FDF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FE7,
};
#ifdef SKIP_ASM
const char* kBraggingRightsTitleStrings[8] = {
    "kT_OVRCMNGiveHeadStart", "kT_FEGiveFullBoost", "kT_OVRCMNGiveFastRec", "kT_OVRCMNTakeNoUber",
    "kT_OVRCMNTakeLeakAd", "kT_OVRCMNTakeBaseChar", "kT_OVRCMNTakeHalfPts", "kT_OVRCMNStartInHole",
};
#else
// The asm build has the strings in this unit's INCLUDE_RODATA constants.
const char* kBraggingRightsTitleStrings[8] = {
    D_0045FBC8, D_0045FBE0, D_0045FBF8, D_0045FC10, D_0045FC28, D_0045FC40, D_0045FC58, D_0045FC70,
};
#endif

INCLUDE_RODATA("fe/festateruleselect", D_0045F7E0);

INCLUDE_RODATA("fe/festateruleselect", D_0045F7F0);

INCLUDE_RODATA("fe/festateruleselect", D_0045F800);

INCLUDE_RODATA("fe/festateruleselect", D_0045F810);

INCLUDE_RODATA("fe/festateruleselect", D_0045F830);

INCLUDE_RODATA("fe/festateruleselect", D_0045F848);

INCLUDE_RODATA("fe/festateruleselect", D_0045F858);

INCLUDE_RODATA("fe/festateruleselect", D_0045F870);

INCLUDE_RODATA("fe/festateruleselect", D_0045F888);

INCLUDE_RODATA("fe/festateruleselect", D_0045F8A0);

INCLUDE_RODATA("fe/festateruleselect", D_0045F8B8);

INCLUDE_RODATA("fe/festateruleselect", D_0045F8D0);

INCLUDE_RODATA("fe/festateruleselect", D_0045F8E8);

INCLUDE_RODATA("fe/festateruleselect", D_0045F8F8);

INCLUDE_RODATA("fe/festateruleselect", D_0045F910);

INCLUDE_RODATA("fe/festateruleselect", D_0045F928);

INCLUDE_RODATA("fe/festateruleselect", D_0045F940);

INCLUDE_RODATA("fe/festateruleselect", D_0045F958);

INCLUDE_RODATA("fe/festateruleselect", D_0045F970);

INCLUDE_RODATA("fe/festateruleselect", D_0045F988);

INCLUDE_RODATA("fe/festateruleselect", D_0045F9A0);

INCLUDE_RODATA("fe/festateruleselect", D_0045F9B8);

INCLUDE_RODATA("fe/festateruleselect", D_0045F9D0);

INCLUDE_RODATA("fe/festateruleselect", D_0045F9E8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FA00);

INCLUDE_RODATA("fe/festateruleselect", D_0045FA10);

INCLUDE_RODATA("fe/festateruleselect", D_0045FA20);

INCLUDE_RODATA("fe/festateruleselect", D_0045FA38);

INCLUDE_RODATA("fe/festateruleselect", D_0045FA50);

INCLUDE_RODATA("fe/festateruleselect", D_0045FA68);

INCLUDE_RODATA("fe/festateruleselect", D_0045FA80);

INCLUDE_RODATA("fe/festateruleselect", D_0045FA90);

INCLUDE_RODATA("fe/festateruleselect", D_0045FAA8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FAC0);

INCLUDE_RODATA("fe/festateruleselect", D_0045FAD8);

INCLUDE_ASM("fe/festateruleselect", __18cFEStateRuleSelectP9cUIEngine);
#ifdef SKIP_ASM
cFEStateRuleSelect::cFEStateRuleSelect(cUIEngine* engine)
    : cFEState(engine)
{
    mpGameEventMapping = 0;
    mUserNum = 0;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(0);
    mHashName = 0x14;
}
#endif

INCLUDE_ASM("fe/festateruleselect", setupMenu__18cFEStateRuleSelectSc);
#ifdef SKIP_ASM
void cFEStateRuleSelect::setupMenu(signed char first)
{
    char rowName[3] = "0b";
    char textName[3] = "0t";
    for (signed char i = 0; i < 11; i++) {
        cUIListBox* listBox = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32(rowName)));
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(textName)));
        if (listBox && text) {
            signed char index = i + first;
            if (index >= mcArraySize) {
                break;
            }
            int rule = mpGameEventMapping[index];
            int type = kRuleListTypes[rule];
            text->setUnicodeStringByID(GetHashValue32(kRuleTitleStrings[rule]));
            listBox->deleteAllEntries();
            listBox->setMiscData(rule);
            switch (type) {
            case 0:
                break;
            case 1:
                listBox->addEntryByStringID(GetHashValue32("kT_CMNOff"), reinterpret_cast<void*>(0));
                listBox->addEntryByStringID(GetHashValue32("kT_CMNOn"), reinterpret_cast<void*>(1));
                break;
            case 2:
                listBox->addEntryByStringID(GetHashValue32("kT_CMNONo"), reinterpret_cast<void*>(0));
                listBox->addEntryByStringID(GetHashValue32("kT_CMNYes"), reinterpret_cast<void*>(1));
                break;
            case 3:
                listBox->addEntryByStringID(GetHashValue32("kT_CMNOff"), reinterpret_cast<void*>(0));
                listBox->addEntryByAsciiString("90%", reinterpret_cast<void*>(90));
                listBox->addEntryByAsciiString("80%", reinterpret_cast<void*>(80));
                listBox->addEntryByAsciiString("70%", reinterpret_cast<void*>(70));
                listBox->addEntryByAsciiString("60%", reinterpret_cast<void*>(60));
                break;
            case 4:
                listBox->addEntryByAsciiString("10s", reinterpret_cast<void*>(10));
                listBox->addEntryByAsciiString("5s", reinterpret_cast<void*>(5));
                listBox->addEntryByAsciiString("3s", reinterpret_cast<void*>(3));
                listBox->addEntryByStringID(GetHashValue32("kT_CMNOff"), reinterpret_cast<void*>(0));
                listBox->addEntryByAsciiString("-3s", reinterpret_cast<void*>(-3));
                listBox->addEntryByAsciiString("-5s", reinterpret_cast<void*>(-5));
                listBox->addEntryByAsciiString("-10s", reinterpret_cast<void*>(-10));
                break;
            case 5:
                listBox->addEntryByAsciiString("0", reinterpret_cast<void*>(0));
                listBox->addEntryByAsciiString("1", reinterpret_cast<void*>(0));
                listBox->addEntryByAsciiString("2", reinterpret_cast<void*>(0));
                listBox->addEntryByAsciiString("3", reinterpret_cast<void*>(0));
                listBox->addEntryByAsciiString("4", reinterpret_cast<void*>(0));
                listBox->addEntryByAsciiString("5", reinterpret_cast<void*>(0));
                break;
            case 6:
                listBox->addEntryByStringID(GetHashValue32("kT_CMNSkillLevel1"), reinterpret_cast<void*>(0));
                listBox->addEntryByStringID(GetHashValue32("kT_CMNSkillLevel2"), reinterpret_cast<void*>(0));
                listBox->addEntryByStringID(GetHashValue32("kT_CMNSkillLevel3"), reinterpret_cast<void*>(0));
                break;
            }
            if (rule != 0) {
                unsigned char selected;
                listBox->getEntryByData(reinterpret_cast<void*>(getBEData(rule)), &selected);
                listBox->setCurrentEntryByIndex(selected);
            } else {
                listBox->setVisible(false);
            }
        }
        if (i < 9) {
            rowName[0]++;
            textName[0]++;
        } else {
            textName[0] = rowName[0] = i + 'X';
        }
    }
    int row = 0xFF;
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu")));
    if (menu) {
        row = menu->mScrollItemCurrent;
    }
    char label[32];
    if (mpGameEventMapping[row] == 0) {
        cUIThing* left = mpScreen->getObjectByHashName(GetHashValue32("arrw_left"));
        cUIThing* right = mpScreen->getObjectByHashName(GetHashValue32("arrw_right"));
        if (left) {
            left->setVisible(false);
        }
        if (right) {
            right->setVisible(false);
        }
        strcpy(label, "normal");
    } else {
        strcpy(label, "greyedout");
    }
    int frame = mpScreen->getFrameByLabel(GetHashValue32(label));
    if (frame != 0xFFFF) {
        mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
    }
    updateMenuColor();
}
#endif

INCLUDE_RODATA("fe/festateruleselect", D_0045FB10);

INCLUDE_RODATA("fe/festateruleselect", D_0045FB20);

INCLUDE_ASM("fe/festateruleselect", onCreateScreen__18cFEStateRuleSelect);
#ifdef SKIP_ASM
void cFEStateRuleSelect::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("11my_rules"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    int numRules = 0;
    mpGameEventMapping = 0;
    switch (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGameEvent()) {
    case kGAMEEVENT_RACE:
        numRules = 11;
        mpGameEventMapping = kRaceRuleRows;
        break;
    case kGAMEEVENT_SLOPESTYLE:
        numRules = 10;
        mpGameEventMapping = kSlopestyleRuleRows;
        break;
    case kGAMEEVENT_BIGAIR:
        numRules = 8;
        mpGameEventMapping = kBigAirRuleRows;
        break;
    case kGAMEEVENT_SUPERPIPE:
        numRules = 8;
        mpGameEventMapping = kSuperpipeRuleRows;
        break;
    case kGAMEEVENT_RIVALTIME:
        numRules = 11;
        mpGameEventMapping = kRivalTimeRuleRows;
        break;
    case kGAMEEVENT_RIVALPOINTS:
        numRules = 8;
        mpGameEventMapping = kRivalPointsRuleRows;
        break;
    }
    for (int rule = 0; rule < 15; rule++) {
        mcRuleConflictRefTable[rule] = 0;
    }
    mcArraySize = numRules;
    MEM_fill(&cBERules::mRules, 0, sizeof(cBERules::mRules));
    setupMenu(0);
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu")));
    if (menu) {
        menu->setWrap(true);
        menu->setScrollableMenu(numRules);
        menu->setSelectedByIndex(0);
        cUIText* help = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("rule help")));
        int first = mpGameEventMapping[0];
        if (help) {
            help->setUnicodeStringByID(GetHashValue32(kRuleHelpStrings[first]));
        }
    }
    char rowName[3] = "0b";
    char labelName[2] = "0";
    for (signed char i = 0; i < 11; i++) {
        mpScreen->getObjectByHashName(GetHashValue32(rowName))->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
        cUIThing* label = mpScreen->getObjectByHashName(GetHashValue32(labelName));
        if (i >= numRules) {
            label->setVisible(false);
            label->setStatic(true);
        }
        if (i < 9) {
            labelName[0]++;
            rowName[0]++;
        } else {
            rowName[0] = labelName[0] = i + 'X';
        }
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", onGainFocus__18cFEStateRuleSelectP8cUIState);
#ifdef SKIP_ASM
void cFEStateRuleSelect::onGainFocus(cUIState* state)
{
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festateruleselect", onWidgetEvent__18cFEStateRuleSelectP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateRuleSelect::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget) {
        switch (event) {
        case cUIState::kONNEXT: {
            cUIPair* pair = static_cast<cUIPair*>(widget);
            if (pair->mpWidget->getMiscData() == 0) {
                cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
                if (next) {
                    getEngine()->getStateStack()->push(next);
                }
            }
            break;
        }
        case cUIState::kONPREV: {
            cUIState* previous = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
            if (previous) {
                getEngine()->getStateStack()->push(previous);
            }
            MEM_fill(&cBERules::mRules, 0, sizeof(cBERules::mRules));
            break;
        }
        case cUIState::kONCHANGE: {
            cUIListBox* listBox = static_cast<cUIListBox*>(widget);
            int rule = listBox->getMiscData();
            updateBE(rule, reinterpret_cast<int>(listBox->getCurrentEntryData()));
            checkConflictForMenu(listBox);
            break;
        }
        case cUIState::kONOPTION: {
            cFEStateOptions* options = new ("FEOptions", 0x100, 0) cFEStateOptions(getEngine(), true);
            options->setMode(cUIState::kPENDINGNEXT);
            getEngine()->getStateStack()->pushSpecial(options, false, false);
            break;
        }
        }
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", onWidgetPair__18cFEStateRuleSelectP7cUIPairUi);
#ifdef SKIP_ASM
int cFEStateRuleSelect::onWidgetPair(cUIPair* pair, unsigned int message)
{
    return pair->getHashName() == GetHashValue32("0") ? cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND : cUIThing::kDEFAULTFRAMEJUMP;
}
#endif

INCLUDE_ASM("fe/festateruleselect", onWidgetMenu__18cFEStateRuleSelectP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateRuleSelect::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    switch (event) {
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    case cUIMenu::kISHIGHLIGHTABLE: {
        bool changed = false;
        int rule = mpGameEventMapping[item];
        cUIThing* left = mpScreen->getObjectByHashName(GetHashValue32("arrw_left"));
        cUIThing* right = mpScreen->getObjectByHashName(GetHashValue32("arrw_right"));
        bool enabled = mcRuleConflictRefTable[rule] <= 0;
        cUIText* help = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("rule help")));
        char label[32];
        if (enabled && help) {
            help->setUnicodeStringByID(GetHashValue32(kRuleHelpStrings[rule]));
        }
        if (rule != 0) {
            if (enabled) {
                if (left) {
                    left->setVisible(true);
                }
                if (right) {
                    right->setVisible(true);
                }
                changed = true;
                strcpy(label, "greyedout");
            }
        } else {
            if (left) {
                left->setVisible(false);
            }
            if (right) {
                right->setVisible(false);
            }
            changed = true;
            strcpy(label, "normal");
        }
        if (changed) {
            int frame = mpScreen->getFrameByLabel(GetHashValue32(label));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        }
        return enabled;
    }
    case cUIMenu::kSCROLLUPDATE:
        setupMenu(static_cast<signed char>(item));
        break;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festateruleselect", updateBE__18cFEStateRuleSelectii);
#ifdef SKIP_ASM
void cFEStateRuleSelect::updateBE(int rule, int value)
{
    switch (rule) {
    case 4:
        cBERules::mRules.MyRules.UnlimitedBoost = value;
        break;
    case 3:
        cBERules::mRules.Bragging[0].StartFullBoost = value;
        break;
    case 5:
        cBERules::mRules.MyRules.NoBoost = value;
        break;
    case 14:
        cBERules::mRules.Bragging[0].LooseAdrenalin = value;
        break;
    case 7:
        cBERules::mRules.Bragging[0].NoUberTricks = value;
        break;
    case 8:
        cBERules::mRules.MyRules.NoUberRails = value;
        break;
    case 1:
        cBERules::mRules.MyRules.UnknownBits2 = value;
        break;
    case 2:
        cBERules::mRules.MyRules.AIHeadStartSecs = value;
        break;
    case 6:
        cBERules::mRules.MyRules.KOBoostOnly = value;
        break;
    case 9:
        cBERules::mRules.MyRules.NoKnockdowns = value;
        break;
    case 10:
        cBERules::mRules.MyRules.UnknownBit6 = value;
        break;
    case 11:
        cBERules::mRules.MyRules.UnknownBit7 = value;
        break;
    case 12:
        cBERules::mRules.MyRules.UnknownBit8 = value;
        break;
    case 13:
        cBERules::mRules.MyRules.NoCheckPoints = value;
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", getBEData__18cFEStateRuleSelecti);
#ifdef SKIP_ASM
int cFEStateRuleSelect::getBEData(int rule)
{
    switch (rule) {
    case 4:
        return cBERules::getUnlimitedBoost();
    case 3:
        return cBERules::mRules.Bragging[0].StartFullBoost;
    case 5:
        return cBERules::getNoBoost();
    case 14:
        return cBERules::mRules.Bragging[0].LooseAdrenalin;
    case 7:
        return cBERules::mRules.Bragging[0].NoUberTricks;
    case 8:
        return cBERules::getNoUberRails();
    case 1:
        return cBERules::getUnknownBit2();
    case 2:
        return cBERules::mRules.MyRules.AIHeadStartSecs;
    case 6:
        return cBERules::getKOBoostOnly();
    case 9:
        return cBERules::getNoKnockdowns();
    case 10:
        return cBERules::getUnknownBit6();
    case 11:
        return cBERules::getUnknownBit7();
    case 12:
        return cBERules::getUnknownBit8();
    case 13:
        return cBERules::getNoCheckPoints();
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festateruleselect", checkConflictForMenu__18cFEStateRuleSelectP10cUIListBox);
#ifdef SKIP_ASM
void cFEStateRuleSelect::checkConflictForMenu(cUIListBox* listBox)
{
    int allowed = kRuleCompatibility[listBox->getMiscData()] << 1;
    if (listBox->getCurrentEntryData() == 0) {
        for (int i = 1; i < 15; i++) {
            int bit = 1 << i;
            if (!(bit & allowed)) {
                if (--mcRuleConflictRefTable[i] <= 0) {
                    mcRuleConflictRefTable[i] = 0;
                }
            }
        }
    } else {
        for (int i = 1; i < 15; i++) {
            int bit = 1 << i;
            if (!(bit & allowed)) {
                mcRuleConflictRefTable[i]++;
                updateBE(i, 0);
            }
        }
    }
    updateMenuColor();
}
#endif

INCLUDE_ASM("fe/festateruleselect", updateMenuColor__18cFEStateRuleSelect);
#ifdef SKIP_ASM
void cFEStateRuleSelect::updateMenuColor()
{
    char listName[3] = "0b";
    char textName[3] = "0t";
    signed char count = mcArraySize > 11 ? 11 : mcArraySize;
    for (signed char i = 0; i < count; i++) {
        cUIListBox* listBox = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32(listName)));
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(textName)));
        if (listBox && text) {
            if (mcRuleConflictRefTable[listBox->getMiscData()] > 0) {
                text->setUseStaticColour(true);
                text->mStaticColour = gStaticColour;
                text->setStatic(true);
                listBox->setUseStaticColour(true);
                listBox->mStaticColour = gStaticColour;
                listBox->setStatic(true);
            } else {
                text->setUseStaticColour(false);
                text->setStatic(false);
                listBox->setUseStaticColour(false);
                listBox->setStatic(false);
            }
        }
        if (i < 9) {
            listName[0]++;
            textName[0]++;
        } else {
            textName[0] = listName[0] = i + 'X';
        }
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", __19cBraggingRightsMenu);
#ifdef SKIP_ASM
cBraggingRightsMenu::cBraggingRightsMenu()
{
    for (int i = 0; i < 8; i++) {
        mpListBox[i] = 0;
    }
    mpPlayerMenu = 0;
    mcItemEnableFlag = 0;
    mbConfirmed = false;
    mpGroup = 0;
}
#endif

INCLUDE_ASM("fe/festateruleselect", setConfirmed__19cBraggingRightsMenub);
#ifdef SKIP_ASM
void cBraggingRightsMenu::setConfirmed(bool confirmed)
{
    mbConfirmed = confirmed;
    for (int i = 0; i < 8; i++) {
        if (mpListBox[i]) {
            mpListBox[i]->setStatic(confirmed);
        }
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", setMenuItemColor__19cBraggingRightsMenu);
#ifdef SKIP_ASM
// No source name. Only a named return value from an inline reproduces how retail builds each colour in the call.
static inline tARGB makeColour(float a, float r, float g, float b) return colour
{
    colour.set(a, r, g, b);
}

void cBraggingRightsMenu::setMenuItemColor()
{
    if (mpPlayerMenu) {
        int selected = static_cast<signed char>(mpPlayerMenu->mScrollItemCurrent);
        for (int i = 0; i < 8; i++) {
            if (mpListBox[i] && isItemEnable(i)) {
                if (i == selected) {
                    mpListBox[i]->setColour(makeColour(1.0f, 1.0f, 1.0f, 1.0f));
                } else if (mpListBox[i]->getCurrentEntryData()) {
                    mpListBox[i]->setColour(makeColour(1.0f, 151.0f * (1.0f / 255.0f), 11.0f * (1.0f / 255.0f), 0.0f));
                } else {
                    mpListBox[i]->setColour(makeColour(1.0f, 37.0f * (1.0f / 255.0f), 7.0f * (1.0f / 255.0f), 5.0f * (1.0f / 255.0f)));
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", findListBoxP__19cBraggingRightsMenuP10cUIListBox);
#ifdef SKIP_ASM
int cBraggingRightsMenu::findListBoxP(cUIListBox* listBox)
{
    for (int i = 0; i < 8; i++) {
        if (mpListBox[i] == listBox) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festateruleselect", isItemEnable__19cBraggingRightsMenui);
#ifdef SKIP_ASM
bool cBraggingRightsMenu::isItemEnable(int item)
{
    return (mcItemEnableFlag & static_cast<signed char>(1 << item)) != 0;
}
#endif

INCLUDE_ASM("fe/festateruleselect", setEnableFlag__19cBraggingRightsMenui);
#ifdef SKIP_ASM
void cBraggingRightsMenu::setEnableFlag(int flag)
{
    mcItemEnableFlag = flag;
}
#endif

INCLUDE_ASM("fe/festateruleselect", setEnableItem__19cBraggingRightsMenuP9cUIScreen);
#ifdef SKIP_ASM
void cBraggingRightsMenu::setEnableItem(cUIScreen* screen)
{
    char arrowLeftName[] = "0arrw_left";
    char arrowRightName[] = "0arrw_right";
    char arrowLeft1Name[] = "0arrw_left1";
    char arrowRight1Name[] = "0arrw_right1";
    char player1Name[] = "w11";
    char player2Name[] = "w21";
    char rowName[] = "1";
    char boxName[] = "box1";
    for (int i = 0; i < 8; i++) {
        if ((mcItemEnableFlag >> i) & 1) {
            continue;
        }
        if (mpListBox[i]) {
            mpListBox[i]->setStatic(true);
            mpListBox[i]->setVisible(false);
            arrowLeftName[0] = '0' + i;
            arrowRightName[0] = '0' + i;
            arrowLeft1Name[0] = '0' + i;
            arrowRight1Name[0] = '0' + i;
            rowName[0] = '1' + i;
            boxName[3] = '1' + i;
            player1Name[2] = '1' + i;
            player2Name[2] = '1' + i;
            cUIThing* object;
            object = screen->getObjectByHashName(GetHashValue32(arrowLeftName));
            if (object) {
                object->setVisible(false);
            }
            object = screen->getObjectByHashName(GetHashValue32(arrowRightName));
            if (object) {
                object->setVisible(false);
            }
            object = screen->getObjectByHashName(GetHashValue32(arrowLeft1Name));
            if (object) {
                object->setVisible(false);
            }
            object = screen->getObjectByHashName(GetHashValue32(arrowRight1Name));
            if (object) {
                object->setVisible(false);
            }
            object = screen->getObjectByHashName(GetHashValue32(rowName));
            if (object) {
                object->setVisible(false);
            }
            object = screen->getObjectByHashName(GetHashValue32(boxName));
            if (object) {
                object->setVisible(false);
            }
            object = screen->getObjectByHashName(GetHashValue32(player1Name));
            if (object) {
                object->setVisible(false);
            }
            object = screen->getObjectByHashName(GetHashValue32(player2Name));
            if (object) {
                object->setVisible(false);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", __22cFEStateBraggingRightsP9cUIEngine);
#ifdef SKIP_ASM
cFEStateBraggingRights::cFEStateBraggingRights(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    setHashName(0x14);
    mpGameEventMapping = 0;
}
#endif

INCLUDE_RODATA("fe/festateruleselect", D_0045FBC8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FBE0);

INCLUDE_RODATA("fe/festateruleselect", D_0045FBF8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC10);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC28);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC40);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC58);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC70);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC88);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC98);

INCLUDE_RODATA("fe/festateruleselect", D_0045FCA8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FCB8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FCC8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FCD8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FCE8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FCF8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD08);

INCLUDE_ASM("fe/festateruleselect", onCreateScreen__22cFEStateBraggingRights);
#ifdef SKIP_ASM
void cFEStateBraggingRights::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("65bragrights"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    bool firstTime = mAttrState.mFirstTime;
    if (firstTime) {
        mMenuCtrl[0].setConfirmed(false);
        mMenuCtrl[1].setConfirmed(false);
    }
    int numOptions = 0;
    int gameEvent = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGameEvent();
    int enable = 0;
    switch (gameEvent) {
    case kGAMEEVENT_RACE:
        numOptions = 6;
        mpGameEventMapping = kRaceBraggingOptions;
        break;
    case kGAMEEVENT_SLOPESTYLE:
        numOptions = 7;
        mpGameEventMapping = kSlopestyleBraggingOptions;
        break;
    case kGAMEEVENT_BIGAIR:
        numOptions = 7;
        mpGameEventMapping = kBigAirBraggingOptions;
        break;
    case kGAMEEVENT_SUPERPIPE:
        numOptions = 7;
        mpGameEventMapping = kSuperpipeBraggingOptions;
        break;
    case kGAMEEVENT_RIVALTIME:
        numOptions = 5;
        mpGameEventMapping = kRivalTimeBraggingOptions;
        break;
    case kGAMEEVENT_RIVALPOINTS:
        numOptions = 7;
        mpGameEventMapping = kRivalPointsBraggingOptions;
        break;
    }
    for (int bit = 0; bit < numOptions; bit++) {
        enable |= 1 << bit;
    }
    mMenuCtrl[0].setEnableFlag(enable);
    mMenuCtrl[1].setEnableFlag(enable);
    mMenuCtrl[0].setEnableItem(mpScreen);
    mMenuCtrl[1].setEnableItem(mpScreen);
    char name[2] = "1";
    for (int row = 0; row < numOptions; row++) {
        name[0] = row + '1';
        cUIText* title = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (title) {
            title->setUnicodeStringByID(GetHashValue32(kBraggingRightsTitleStrings[mpGameEventMapping[row]]));
        }
        for (int player = 0; player < 2; player++) {
            unsigned char index = 0;
            int option = mpGameEventMapping[row];
            cUIListBox* listBox = mMenuCtrl[player].getListBoxP(row);
            switch (option) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                listBox->addEntryByStringID(GetHashValue32("kT_CMNNo"), reinterpret_cast<void*>(0));
                listBox->addEntryByStringID(GetHashValue32("kT_CMNYes"), reinterpret_cast<void*>(1));
                listBox->getEntryByData(reinterpret_cast<void*>(getBEData(player, mpGameEventMapping[row])), &index);
                listBox->setCurrentEntryByIndex(index);
                break;
            case 0:
                listBox->addEntryByStringID(GetHashValue32("kT_CMNOff"), reinterpret_cast<void*>(0));
                listBox->addEntryByAsciiString("5s", reinterpret_cast<void*>(5));
                listBox->addEntryByAsciiString("10s", reinterpret_cast<void*>(10));
                listBox->addEntryByAsciiString("15s", reinterpret_cast<void*>(15));
                listBox->addEntryByAsciiString("20s", reinterpret_cast<void*>(20));
                listBox->getEntryByData(reinterpret_cast<void*>(getBEData(player, mpGameEventMapping[row])), &index);
                listBox->setCurrentEntryByIndex(index);
                break;
            case 7:
                listBox->addEntryByStringID(GetHashValue32("kT_CMNOff"), reinterpret_cast<void*>(0));
                listBox->addEntryByAsciiString("3000", reinterpret_cast<void*>(3000));
                listBox->addEntryByAsciiString("5000", reinterpret_cast<void*>(5000));
                listBox->addEntryByAsciiString("10000", reinterpret_cast<void*>(10000));
                listBox->addEntryByAsciiString("15000", reinterpret_cast<void*>(15000));
                listBox->getEntryByData(reinterpret_cast<void*>(getBEData(player, mpGameEventMapping[row])), &index);
                listBox->setCurrentEntryByIndex(index);
                break;
            }
        }
    }
    cUIThing* group = mpScreen->getObjectByHashName(GetHashValue32("ongroup"));
    if (group) {
        bool online = gFEPath == 1;
        if (online) {
            group->setVisible(true);
            cUIThing* object = mpScreen->getObjectByHashName(GetHashValue32("x_continue2"));
            if (object) {
                object->setVisible(false);
            }
            object = mpScreen->getObjectByHashName(GetHashValue32("nml_player2"));
            if (object) {
                object->setVisible(false);
            }
        } else {
            group->setVisible(false);
        }
    }
    bool online = gFEPath == 1;
    if (online) {
        cUIThing* object = mpScreen->getObjectByHashName(GetHashValue32("fegroup"));
        if (object) {
            object->setVisible(false);
        }
        object = mpScreen->getObjectByHashName(GetHashValue32("x nml_player2"));
        if (object) {
            object->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", onGainTransition__22cFEStateBraggingRightsb);
#ifdef SKIP_ASM
bool cFEStateBraggingRights::onGainTransition(bool gained)
{
    return false;
}
#endif

INCLUDE_ASM("fe/festateruleselect", onRender2D__22cFEStateBraggingRights);
#ifdef SKIP_ASM
void cFEStateBraggingRights::onRender2D()
{
    cUIState::onRender2D();
}
#endif

INCLUDE_ASM("fe/festateruleselect", onUpdate__22cFEStateBraggingRights);
#ifdef SKIP_ASM
void cFEStateBraggingRights::onUpdate()
{
    bool online = gFEPath == 1;
    int numPlayers = online ? 1 : 2;
    cUIInput* input = getEngine()->mpInput;
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    for (int i = 0; i < numPlayers; i++) {
        int player;
        int ctrl;
        bool isOnline = gFEPath == 1;
        if (isOnline) {
            ctrl = static_cast<signed char>(players->getPlayerCtrlID(0));
            player = 0;
        } else {
            ctrl = static_cast<signed char>(players->getPlayerCtrlID(i));
            player = i;
        }
        input->setPadNum(ctrl);
        if (input->keyPressed() && !mMenuCtrl[player].isConfirmed()) {
            mMenuCtrl[player].getMenuP()->onInput(input);
        } else if (input->isPrevious() && mMenuCtrl[player].isConfirmed()) {
            char label[5] = "11";
            mMenuCtrl[player].setConfirmed(false);
            mMenuCtrl[player].setEnableItem(mpScreen);
            if (player != 0) {
                label[0] = '2';
            }
            mMenuCtrl[player].getMenuP()->setSelectedByIndex(0);
            int frame = mpScreen->getFrameByLabel(GetHashValue32(label));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
            bool wasOnline = gFEPath == 1;
            if (wasOnline) {
                cSetupMan::mSetupMan->sendUnready();
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", onGainFocus__22cFEStateBraggingRightsP8cUIState);
#ifdef SKIP_ASM
void cFEStateBraggingRights::onGainFocus(cUIState* state)
{
    bool online = gFEPath == 1;
    if (online) {
        cFEStateNet::onGainFocus(state);
    } else {
        cUIState::onGainFocus(state);
        if (mMenuCtrl[0].isConfirmed() && !mMenuCtrl[1].isConfirmed()) {
            int frame = mpScreen->getFrameByLabel(GetHashValue32("wait 1"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        } else if (!mMenuCtrl[0].isConfirmed() && mMenuCtrl[1].isConfirmed()) {
            int frame = mpScreen->getFrameByLabel(GetHashValue32("wait 2"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        }
        mMenuCtrl[0].setMenuItemColor();
        mMenuCtrl[1].setMenuItemColor();
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", onWidgetCreate__22cFEStateBraggingRightsP8cUIThing);
#ifdef SKIP_ASM
// Takes the two players' widgets. The list boxes are named by two digits: the player, then the row.
void cFEStateBraggingRights::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("1Menu")) {
        cUIMenu* menu = static_cast<cUIMenu*>(widget);
        mMenuCtrl[0].mpPlayerMenu = 0;
        menu->setFocus(true);
        mMenuCtrl[0].mpPlayerMenu = menu;
        menu->mAttr.mOrientation = 1;
        menu->mCreateThread = 1;
    } else if (widget->getHashName() == GetHashValue32("2Menu")) {
        cUIMenu* menu = static_cast<cUIMenu*>(widget);
        mMenuCtrl[1].mpPlayerMenu = 0;
        menu->setFocus(true);
        mMenuCtrl[1].mpPlayerMenu = menu;
        menu->mAttr.mOrientation = 1;
        menu->mCreateThread = 1;
    } else if (widget->getHashName() == GetHashValue32("Player1 title") ||
               widget->getHashName() == GetHashValue32("Player1 name")) {
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        cBECharacterInterface* characters =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        static_cast<cUIText*>(widget)->setAsciiString(characters->getShortName(players->getHumanRider(false)));
    } else if (widget->getHashName() == GetHashValue32("Player2 title") ||
               widget->getHashName() == GetHashValue32("Player2 name")) {
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        cBECharacterInterface* characters =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        static_cast<cUIText*>(widget)->setAsciiString(characters->getShortName(players->getHumanRider(true)));
    } else if (widget->getHashName() == GetHashValue32("player1 info")) {
        mMenuCtrl[0].mpGroup = static_cast<cUIGroup*>(widget);
    } else if (widget->getHashName() == GetHashValue32("player2 info")) {
        mMenuCtrl[1].mpGroup = static_cast<cUIGroup*>(widget);
    } else {
        char name[3];
        name[2] = '\0';
        for (int player = 0; player < 2; player++) {
            cBraggingRightsMenu& menuCtrl = mMenuCtrl[player];
            for (int row = 0; row < 8; row++) {
                name[0] = '1' + player;
                name[1] = '1' + row;
                unsigned int hash = GetHashValue32(name);
                if (widget->getHashName() == hash) {
                    cUIListBox* listBox = static_cast<cUIListBox*>(widget);
                    menuCtrl.mpListBox[row] = listBox;
                    listBox->setMiscData(player);
                    listBox->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
                    listBox->setUseStaticColour(true);
                }
            }
        }
    }
}
#endif

INCLUDE_RODATA("fe/festateruleselect", D_0045FD38);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD48);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD58);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD68);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD78);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD88);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD98);

INCLUDE_ASM("fe/festateruleselect", onWidgetEvent__22cFEStateBraggingRightsP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateBraggingRights::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    int player;
    switch (event) {
    case cUIState::kONNEXT: {
        cUIListBox* listBox = static_cast<cUIListBox*>(widget);
        int i = 0;
        do {
            if (mMenuCtrl[i].findListBoxP(listBox) != -1) {
                bool online = gFEPath == 1;
                if (online && i == 0) {
                    cSetupMan::mSetupMan->sendReady();
                }
                mMenuCtrl[i].setConfirmed(true);
                updateConfirmedState();
                break;
            }
            i++;
        } while (i < 2);
        bool online = gFEPath == 1;
        if (!online && mMenuCtrl[0].mbConfirmed && mMenuCtrl[1].mbConfirmed) {
            cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
            if (next) {
                getEngine()->getStateStack()->push(next);
            }
        }
        break;
    }
    case cUIState::kONPREV: {
        bool online = gFEPath == 1;
        if (online) {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_2Option);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNCancelChallenge"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
            popup->info.miMiscData = 0x838;
            popup->info.setDefaultOption(1);
            showPopup(popup);
        } else {
            cUIState* previous = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
            if (previous) {
                getEngine()->getStateStack()->push(previous);
            }
            MEM_fill(&cBERules::mRules, 0, sizeof(cBERules::mRules));
        }
        break;
    }
    case cUIState::kONGAINFOCUS:
    case cUIState::kONLOSEFOCUS:
        player = widget->getMiscData();
        mMenuCtrl[player].setMenuItemColor();
        break;
    case cUIState::kONOPTION: {
        bool online = gFEPath == 1;
        if (online) {
            cFEStateNet::onWidgetEvent(widget, event);
        }
        break;
    }
    case cUIState::kONCHANGE: {
        cUIListBox* listBox = static_cast<cUIListBox*>(widget);
        bool online = gFEPath == 1;
        if (online) {
            cSetupMan* setup = cSetupMan::mSetupMan;
            int row = mMenuCtrl[0].findListBoxP(listBox);
            setup->setSetting(row, reinterpret_cast<int>(listBox->getCurrentEntryData()));
        } else {
            player = widget->getMiscData();
            int row = mMenuCtrl[player].findListBoxP(listBox);
            int option = mpGameEventMapping[row];
            if (option != -1) {
                updateBE(player, option, reinterpret_cast<int>(listBox->getCurrentEntryData()));
            }
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", setupHelp__22cFEStateBraggingRightsP8cUIState);
#ifdef SKIP_ASM
void cFEStateBraggingRights::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(4);
    help->muiScreenName = GetHashValue32("kT_HELP65BraggingRights");
    help->setDescription(0, GetHashValue32("kT_HELP65BraggingRightsMessage"));
    help->setDescription(1, GetHashValue32("kT_HELP65BraggingRightsMessage2"));
    help->setOption(0, GetHashValue32("kT_HELPCmnToggleHighlight"), cFEStateNetHelpPopup::eHelpObjectType_HArrows);
    help->setOption(1, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(2, GetHashValue32("kT_HELP65Confirm"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(3, GetHashValue32("kT_HELP65Cancel"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
}
#endif

INCLUDE_RODATA("fe/festateruleselect", D_0045FDE8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FE00);

INCLUDE_RODATA("fe/festateruleselect", D_0045FE20);

INCLUDE_RODATA("fe/festateruleselect", D_0045FE40);

INCLUDE_RODATA("fe/festateruleselect", D_0045FE60);

INCLUDE_RODATA("fe/festateruleselect", D_0045FE80);

INCLUDE_RODATA("fe/festateruleselect", D_0045FE98);

INCLUDE_ASM("fe/festateruleselect", onWidgetMenu__22cFEStateBraggingRightsP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateBraggingRights::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    cBraggingRightsMenu* menuCtrl;
    bool first = false;
    if (mMenuCtrl[0].mpPlayerMenu == menu) {
        menuCtrl = &mMenuCtrl[0];
        first = true;
    } else {
        menuCtrl = &mMenuCtrl[1];
        if (mMenuCtrl[1].mpPlayerMenu != menu) {
            menuCtrl = 0;
        }
    }
    switch (event) {
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    case cUIMenu::kSCROLLCHANGE: {
        bool online = gFEPath == 1;
        if (online && first) {
            cSetupMan::mSetupMan->selectRow(menu->mScrollItemCurrent);
        }
        menuCtrl->setMenuItemColor();
        return cUIThing::kDODEFAULT;
    }
    case cUIMenu::kONNEXT:
        if (!mMenuCtrl[0].mbConfirmed || !mMenuCtrl[1].mbConfirmed) {
            return cUIThing::kDEFAULTSOUND;
        }
        return cUIThing::kDODEFAULT;
    case cUIMenu::kONPREVIOUS: {
        bool online = gFEPath == 1;
        if (online) {
            return cUIThing::kDONOTHING;
        }
    }
    default:
        return cUIThing::kDODEFAULT;
    }
}
#endif

#ifdef SKIP_ASM
// The other player's index. Only an inline reproduces retail's code here.
static inline int otherPlayer(int player)
{
    return player == 0;
}
#endif

INCLUDE_ASM("fe/festateruleselect", updateBE__22cFEStateBraggingRightsiii);
#ifdef SKIP_ASM
void cFEStateBraggingRights::updateBE(int player, int option, int value)
{
    switch (option) {
    case 0:
        cBERules::mRules.Bragging[otherPlayer(player)].HeadStartSecs = value;
        break;
    case 1:
        cBERules::mRules.Bragging[otherPlayer(player)].StartFullBoost = value;
        break;
    case 2:
        cBERules::mRules.Bragging[otherPlayer(player)].FastRecovery = value;
        break;
    case 3:
        cBERules::mRules.Bragging[player].NoUberTricks = value;
        break;
    case 4:
        cBERules::mRules.Bragging[player].LooseAdrenalin = value;
        break;
    case 5:
        cBERules::mRules.Bragging[player].Level1Character = value;
        break;
    case 6:
        cBERules::mRules.Bragging[player].HalfPoints = value;
        break;
    case 7:
        cBERules::mRules.Bragging[otherPlayer(player)].StartingPoints = value;
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", getBEData__22cFEStateBraggingRightsii);
#ifdef SKIP_ASM
int cFEStateBraggingRights::getBEData(int player, int option)
{
    switch (option) {
    case 0:
        return cBERules::mRules.Bragging[otherPlayer(player)].HeadStartSecs;
    case 1:
        return cBERules::mRules.Bragging[otherPlayer(player)].StartFullBoost;
    case 2:
        return cBERules::mRules.Bragging[otherPlayer(player)].FastRecovery;
    case 3:
        return cBERules::mRules.Bragging[player].NoUberTricks;
    case 4:
        return cBERules::mRules.Bragging[player].LooseAdrenalin;
    case 5:
        return cBERules::mRules.Bragging[player].Level1Character;
    case 6:
        return cBERules::mRules.Bragging[player].HalfPoints;
    case 7:
        return cBERules::mRules.Bragging[otherPlayer(player)].StartingPoints;
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festateruleselect", updateConfirmedState__22cFEStateBraggingRights);
#ifdef SKIP_ASM
void cFEStateBraggingRights::updateConfirmedState()
{
    if (mMenuCtrl[0].isConfirmed() && !mMenuCtrl[1].isConfirmed()) {
        int frame = mpScreen->getFrameByLabel(GetHashValue32("wait 1"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
    } else if (!mMenuCtrl[0].isConfirmed() && mMenuCtrl[1].isConfirmed()) {
        int frame = mpScreen->getFrameByLabel(GetHashValue32("wait 2"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", handleEvent__22cFEStateBraggingRightsiPv);
#ifdef SKIP_ASM
int cFEStateBraggingRights::handleEvent(int event, void* data)
{
    bool online = gFEPath == 1;
    if (online) {
        return cFEStateNet::handleEvent(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festateruleselect", onPopupEvent__22cFEStateBraggingRightsP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateBraggingRights::onPopupEvent(cUIState* state, unsigned int event)
{
    bool online = gFEPath == 1;
    if (online) {
        if (state->miMiscData == 0x838) {
            onOnlineAbortPopupEvent(state, event);
        } else {
            cFEStateNet::onPopupEvent(state, event);
        }
    }
}
#endif

INCLUDE_RODATA("fe/festateruleselect", D_0045FF10);

INCLUDE_RODATA("fe/festateruleselect", D_0045FF28);

INCLUDE_ASM("fe/festateruleselect", onNetEvent__22cFEStateBraggingRightsiPv);
#ifdef SKIP_ASM
int cFEStateBraggingRights::onNetEvent(int event, void* data)
{
    tBraggingEvent* message = static_cast<tBraggingEvent*>(data);
    switch (event) {
    case 0xFB:
        mMenuCtrl[message->mPlayer].mpPlayerMenu->setSelectedByIndex(message->mRow);
        break;
    case 0xFC: {
        cUIListBox* listBox = mMenuCtrl[message->mPlayer].getListBoxP(message->mRow);
        unsigned char index;
        if (listBox->getEntryByData(message->mData, &index)) {
            listBox->setCurrentEntryByIndex(index);
            int row = mMenuCtrl[message->mPlayer].findListBoxP(listBox);
            int option = mpGameEventMapping[row];
            if (option != -1) {
                int player = message->mPlayer;
                updateBE(player, option, reinterpret_cast<int>(listBox->getCurrentEntryData()));
            }
        }
        break;
    }
    case 0xFD:
        mMenuCtrl[message->mPlayer].setConfirmed(true);
        updateConfirmedState();
        break;
    case 0xEE:
    case 0xF1:
    case 0xF8:
    case 0xFA:
    case 0x112:
    case 0x113:
        showChallengeEndedPopup(event);
        break;
    case 0x10C:
        if (LobbyMan::mLobbyMan->getCurrentRoomName()) {
            gotoState(new ("cFEStateChatRoom", 0, 0) cFEStateChatRoom(getEngine()));
        } else {
            gotoState(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(getEngine()));
        }
        break;
    case 0xFE:
        mMenuCtrl[message->mPlayer].setConfirmed(false);
        mMenuCtrl[message->mPlayer].setEnableItem(mpScreen);
        mMenuCtrl[message->mPlayer].mpPlayerMenu->setSelectedByIndex(0);
        if (message->mPlayer == 0) {
            int frame = mpScreen->getFrameByLabel(GetHashValue32("11"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        } else {
            int frame = mpScreen->getFrameByLabel(GetHashValue32("21"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        }
        break;
    default:
        return cFEStateNet::onNetEvent(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festateruleselect", onOnlineAbortPopupEvent__22cFEStateBraggingRightsP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateBraggingRights::onOnlineAbortPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        if (cSetupMan::mSetupMan != 0) {
            cSetupMan::mSetupMan->abort(0xF9);
        }
        onChallengeError();
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

