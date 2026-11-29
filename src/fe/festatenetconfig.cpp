#include "common.h"
#include "fe/festatenetconfig.h"
#include "online/lobbyman.h"
#include "online/sharedloginman.h"
#include "be/be.h"
#include "bx/appman.h"
#include "bx/memman.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uiscreen.h"
#include "ui/uistatestack.h"
#include "ui/uitext.h"
#include "ui/uithread.h"

#ifdef SKIP_ASM
extern int D_004A33CC;
extern char D_00440F68[];
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001ADE88);

INCLUDE_ASM("fe/festatenetconfig", func_001ADFB8);

INCLUDE_ASM("fe/festatenetconfig", func_001ADFE8);

INCLUDE_ASM("fe/festatenetconfig", func_001AE0E0);

INCLUDE_ASM("fe/festatenetconfig", func_001AE100);

INCLUDE_ASM("fe/festatenetconfig", func_001AE128);

INCLUDE_ASM("fe/festatenetconfig", func_001AE680);

INCLUDE_ASM("fe/festatenetconfig", func_001AE7A0);

INCLUDE_ASM("fe/festatenetconfig", func_001AEBF0);

INCLUDE_ASM("fe/festatenetconfig", func_001AEC60);

INCLUDE_ASM("fe/festatenetconfig", func_001AF098);

INCLUDE_ASM("fe/festatenetconfig", func_001AF208);

INCLUDE_ASM("fe/festatenetconfig", func_001AF3E0);

INCLUDE_ASM("fe/festatenetconfig", func_001AF428);

INCLUDE_ASM("fe/festatenetconfig", func_001AF470);

INCLUDE_ASM("fe/festatenetconfig", func_001AF568);

INCLUDE_ASM("fe/festatenetconfig", func_001AF688);

INCLUDE_ASM("fe/festatenetconfig", func_001AF728);

INCLUDE_ASM("fe/festatenetconfig", func_001AF930);

INCLUDE_ASM("fe/festatenetconfig", func_001AFA60);

INCLUDE_ASM("fe/festatenetconfig", func_001AFD88);

INCLUDE_ASM("fe/festatenetconfig", __30cFEStateChallengeReceivedPopupP9cUIEngineP8cUIStatePCc);
#ifdef SKIP_ASM
cFEStateChallengeReceivedPopup::cFEStateChallengeReceivedPopup(cUIEngine* engine, cUIState* parentState,
                                                               const char* name)
    : cUnknownFEStateNet(engine, parentState), mName(name)
{
    Unknown6D4 = 0;
    mHashName = 0x40;
    D_004A4E88 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001AFE68);

INCLUDE_ASM("fe/festatenetconfig", updateSkip__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::updateSkip()
{
    if (!D_004A3328) {
        BuddyMan::func_00260F80();
    }
    if (!D_004A3328->func_00261460()) {
        D_004A3328->func_002613C8();
    }
    if (!D_004A3328) {
        D_004A3028->func_0025B800();
    }
    D_004A3328->func_00262768(1, 8, mName, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onUpdate__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::onUpdate()
{
    cUnknownFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B0150);

INCLUDE_ASM("fe/festatenetconfig", func_001B0538);

INCLUDE_ASM("fe/festatenetconfig", onPopupEvent__30cFEStateChallengeReceivedPopupP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::onPopupEvent(cUIState* state, unsigned int event)
{
    if (state->miMiscData == 0x835) {
        func_001B0628(state, event);
    } else {
        cUnknownFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B0628__30cFEStateChallengeReceivedPopupP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::func_001B0628(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        mpEngine->getStateStack()->func_0039F698();
    } else {
        cUnknownFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onGainTransition__30cFEStateChallengeReceivedPopupb);
#ifdef SKIP_ASM
bool cFEStateChallengeReceivedPopup::onGainTransition(bool gain)
{
    updateSkip();
    if (gain) {
        func_001B0850(cBE::getBE()->getInterface(kInt_Newrace), mpScreen);
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetMenu__30cFEStateChallengeReceivedPopupP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateChallengeReceivedPopup::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data)
{
    switch (event) {
    case 8:
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B0708);

INCLUDE_ASM("fe/festatenetconfig", func_001B0850__30cFEStateChallengeReceivedPopupP12cBEInterfaceP9cUIScreen);

INCLUDE_ASM("fe/festatenetconfig", func_001B0C08);

INCLUDE_ASM("fe/festatenetconfig", func_001B0D30);

INCLUDE_ASM("fe/festatenetconfig", func_001B0E10);

INCLUDE_ASM("fe/festatenetconfig", func_001B0F28__Fi);
#ifdef SKIP_ASM
int func_001B0F28(int c)
{
    for (int i = 0; i < 10; i++) {
        if (c == D_00440F68[i]) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", __29cFEStateOnlineCharacterSelectP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOnlineCharacterSelect::cFEStateOnlineCharacterSelect(cUIEngine* engine)
    : cUnknownFEStateNet(engine, 0)
{
    Unknown6DC = 1;
    mHashName = 0x41;
    Unknown6D8 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onCreateScreen__29cFEStateOnlineCharacterSelect);

INCLUDE_ASM("fe/festatenetconfig", onUpdate__29cFEStateOnlineCharacterSelect);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::onUpdate()
{
    cUnknownFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onGainTransition__29cFEStateOnlineCharacterSelectb);

INCLUDE_ASM("fe/festatenetconfig", onWidgetCreate__29cFEStateOnlineCharacterSelectP8cUIThing);

INCLUDE_ASM("fe/festatenetconfig", onWidgetEvent__29cFEStateOnlineCharacterSelectP8cUIThingUi);

INCLUDE_ASM("fe/festatenetconfig", func_001B14D8);

INCLUDE_ASM("fe/festatenetconfig", onInputBegin__29cFEStateOnlineCharacterSelectP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateOnlineCharacterSelect::onInputBegin(cUIInput* input)
{
    if (Unknown6DC != 0 || D_004A33CC == 0) {
        return !input->isPrevious();
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B15D8);

INCLUDE_ASM("fe/festatenetconfig", func_001B1760);

INCLUDE_ASM("fe/festatenetconfig", func_001B1808);

INCLUDE_ASM("fe/festatenetconfig", func_001B1A08);

INCLUDE_ASM("fe/festatenetconfig", func_001B1B10);

INCLUDE_ASM("fe/festatenetconfig", func_001B1B98);

INCLUDE_ASM("fe/festatenetconfig", onPopupEvent__29cFEStateOnlineCharacterSelectP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::onPopupEvent(cUIState* state, unsigned int event)
{
    switch (state->miMiscData) {
    case 0x838:
        func_001B1F18(state, event);
        break;
    case 0x835:
        func_001A94D8();
        break;
    default:
        cUnknownFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B1F18__29cFEStateOnlineCharacterSelectP8cUIStateUi);

INCLUDE_ASM("fe/festatenetconfig", __16cFEStateChatRoomP9cUIEngine);

INCLUDE_ASM("fe/festatenetconfig", _$_16cFEStateChatRoom);
#ifdef SKIP_ASM
cFEStateChatRoom::~cFEStateChatRoom()
{
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onCreateScreen__16cFEStateChatRoom);

INCLUDE_ASM("fe/festatenetconfig", updateSkip__16cFEStateChatRoom);
#ifdef SKIP_ASM
void cFEStateChatRoom::updateSkip()
{
    if (!D_004A3328) {
        BuddyMan::func_00260F80();
    }
    if (!D_004A3328->func_00261460()) {
        D_004A3328->func_002613C8();
    }
    if (!D_004A3328) {
        D_004A3028->func_0025B800();
    }
    BuddyMan* buddy = D_004A3328;
    buddy->func_00262768(1, 3, D_004A3028->func_0025DA90(), 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onUpdate__16cFEStateChatRoom);
#ifdef SKIP_ASM
void cFEStateChatRoom::onUpdate()
{
    if (TheAppMan->TimerTick % 10000 == 0) {
        func_001B3BF0();
    }
    cUnknownFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B2378__16cFEStateChatRoomi);

INCLUDE_ASM("fe/festatenetconfig", func_001B25E0);

INCLUDE_ASM("fe/festatenetconfig", func_001B27B0);

INCLUDE_ASM("fe/festatenetconfig", func_001B2CD0);

INCLUDE_ASM("fe/festatenetconfig", func_001B2DA0);

INCLUDE_ASM("fe/festatenetconfig", onWidgetCreate__16cFEStateChatRoomP8cUIThing);

INCLUDE_ASM("fe/festatenetconfig", onWidgetEvent__16cFEStateChatRoomP8cUIThingUi);

INCLUDE_ASM("fe/festatenetconfig", func_001B33D8);

INCLUDE_ASM("fe/festatenetconfig", onGainTransition__16cFEStateChatRoomb);

INCLUDE_ASM("fe/festatenetconfig", onGainFocus__16cFEStateChatRoomP8cUIState);
#ifdef SKIP_ASM
void cFEStateChatRoom::onGainFocus(cUIState* state)
{
    func_001B3BF0();
    cUnknownFEStateNet::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetMenu__16cFEStateChatRoomP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateChatRoom::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data)
{
    if (event == 4) {
        if (menu == Unknown6FC) {
            Unknown704 = data;
            func_001B2378(0);
            return defaultWidgetMenuResult();
        } else if (menu == Unknown700) {
            Unknown708 = data;
        }
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B35B0__16cFEStateChatRoomP8cUIStateUi);

INCLUDE_ASM("fe/festatenetconfig", func_001B3760__16cFEStateChatRoomP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B3760(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        mpEngine->getStateStack()->func_0039F600();
        func_001A8A40(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
    } else {
        cUnknownFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B37D8__16cFEStateChatRoomP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B37D8(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        mpEngine->getStateStack()->func_0039F600();
        func_001A8A40(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
    } else {
        cUnknownFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onPopupEvent__16cFEStateChatRoomP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChatRoom::onPopupEvent(cUIState* state, unsigned int event)
{
    switch (state->miMiscData) {
    case 0x80B:
        func_001B35B0(state, event);
        break;
    case 0x800:
        func_001B3760(state, event);
        break;
    case 0x801:
        func_001B37D8(state, event);
        break;
    default:
        cUnknownFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onInputBegin__16cFEStateChatRoomP8cUIInput);

INCLUDE_ASM("fe/festatenetconfig", func_001B3978);

INCLUDE_ASM("fe/festatenetconfig", func_001B3A30);

INCLUDE_ASM("fe/festatenetconfig", func_001B3BF0__16cFEStateChatRoom);

INCLUDE_ASM("fe/festatenetconfig", func_001B3D20);

INCLUDE_ASM("fe/festatenetconfig", func_001B3F78);

INCLUDE_ASM("fe/festatenetconfig", func_001B4018);

INCLUDE_ASM("fe/festatenetconfig", func_001B40D0);

INCLUDE_ASM("fe/festatenetconfig", func_001B4168);

INCLUDE_ASM("fe/festatenetconfig", func_001B4198);

INCLUDE_ASM("fe/festatenetconfig", func_001B41A8);

INCLUDE_ASM("fe/festatenetconfig", func_001B43A8);

INCLUDE_ASM("fe/festatenetconfig", func_001B4470);

INCLUDE_ASM("fe/festatenetconfig", func_001B45E8);

INCLUDE_ASM("fe/festatenetconfig", func_001B47C0);

INCLUDE_ASM("fe/festatenetconfig", func_001B4888);

INCLUDE_ASM("fe/festatenetconfig", func_001B4C00);

INCLUDE_ASM("fe/festatenetconfig", func_001B4C40);

INCLUDE_ASM("fe/festatenetconfig", func_001B4CD8);

INCLUDE_ASM("fe/festatenetconfig", func_001B4FA0);

INCLUDE_ASM("fe/festatenetconfig", func_001B5068);

INCLUDE_ASM("fe/festatenetconfig", func_001B5268);

INCLUDE_ASM("fe/festatenetconfig", func_001B52C8);

INCLUDE_ASM("fe/festatenetconfig", func_001B54B8);

INCLUDE_ASM("fe/festatenetconfig", func_001B55B0);

INCLUDE_ASM("fe/festatenetconfig", func_001B5740);

INCLUDE_ASM("fe/festatenetconfig", func_001B5830);

INCLUDE_ASM("fe/festatenetconfig", func_001B5A58);

INCLUDE_ASM("fe/festatenetconfig", func_001B5BD8);

INCLUDE_ASM("fe/festatenetconfig", func_001B5CF8);

INCLUDE_ASM("fe/festatenetconfig", func_001B5D58);

INCLUDE_ASM("fe/festatenetconfig", func_001B5E28);

INCLUDE_ASM("fe/festatenetconfig", onWidgetPair__17cFEStateNetConfigP7cUIPairUi);
#ifdef SKIP_ASM
int cFEStateNetConfig::onWidgetPair(cUIPair* pair, unsigned int event)
{
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetListBox__17cFEStateNetConfigP10cUIListBoxUi);
#ifdef SKIP_ASM
int cFEStateNetConfig::onWidgetListBox(cUIListBox* listBox, unsigned int event)
{
    if (event < 2 && Unknown6D4 <= 1) {
        return 0;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", confirmLoad__10cFEMemCard);

INCLUDE_ASM("fe/festatenetconfig", func_001B6288);

INCLUDE_ASM("fe/festatenetconfig", func_001B6368);

INCLUDE_ASM("fe/festatenetconfig", func_001B63E8);

INCLUDE_ASM("fe/festatenetconfig", onWidgetCreate__16cFEStateAuthDNASP8cUIThing);
#ifdef SKIP_ASM
// "TextAuth" shows the loading message until authentication starts; the other widgets start hidden.
void cFEStateAuthDNAS::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("TextCancel")) {
        mpTextCancel = widget;
        widget->setVisible(false);
    } else if (widget->getHashName() == GetHashValue32("TextAuth")) {
        mpTextAuth = static_cast<cUIText*>(widget);
        mpTextAuth->setUnicodeStringByID(GetHashValue32("kT_ovrcmnloading"));
    } else if (widget->getHashName() == GetHashValue32("XButton")) {
        mpXButton = widget;
        widget->setVisible(false);
    } else if (widget->getHashName() == GetHashValue32("submitrect")) {
        mpSubmitRect = widget;
        widget->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B66B8);

INCLUDE_ASM("fe/festatenetconfig", handleEvent__16cFEStateAuthDNASiPv);
#ifdef SKIP_ASM
int cFEStateAuthDNAS::handleEvent(int event, void* data)
{
    return mpParentState->handleEvent(event, data);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetEvent__16cFEStateAuthDNASP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateAuthDNAS::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (event != 0xD) {
        cUnknownFEStateNet::onWidgetEvent(widget, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B6798);

INCLUDE_ASM("fe/festatenetconfig", onWidgetMenu__16cFEStateAuthDNASP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateAuthDNAS::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data)
{
    switch (event) {
    case 8:
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", __21cFEStateAuthDNASErrorP9cUIEngineP8cUIStateiii);
#ifdef SKIP_ASM
cFEStateAuthDNASError::cFEStateAuthDNASError(cUIEngine* engine, cUIState* parentState, int arg0, int arg1, int arg2)
    : cUnknownFEStateNet(engine, parentState)
{
    Unknown6D0 = arg0;
    Unknown6D4 = arg1;
    Unknown6D8 = arg2;
    mHashName = 0x45;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", _$_21cFEStateAuthDNASError);
#ifdef SKIP_ASM
cFEStateAuthDNASError::~cFEStateAuthDNASError()
{
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onCreateScreen__21cFEStateAuthDNASError);
#ifdef SKIP_ASM
void cFEStateAuthDNASError::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("207DNASerror"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetCreate__21cFEStateAuthDNASErrorP8cUIThing);

INCLUDE_ASM("fe/festatenetconfig", onGainTransition__21cFEStateAuthDNASErrorb);

INCLUDE_ASM("fe/festatenetconfig", handleEvent__21cFEStateAuthDNASErroriPv);
#ifdef SKIP_ASM
int cFEStateAuthDNASError::handleEvent(int event, void* data)
{
    return mpParentState->handleEvent(event, data);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetEvent__21cFEStateAuthDNASErrorP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateAuthDNASError::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case 5:
    case 6:
        mpParentState->onPopupEvent(this, 0xF);
        break;
    case 7:
    case 8:
        break;
    default:
        cUnknownFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetMenu__21cFEStateAuthDNASErrorP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateAuthDNASError::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data)
{
    switch (event) {
    case 8:
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B6ED0);

INCLUDE_ASM("fe/festatenetconfig", func_001B7030);

INCLUDE_ASM("fe/festatenetconfig", onCreateScreen__24cUnknownFEStateNet4687D0);
#ifdef SKIP_ASM
void cUnknownFEStateNet4687D0::onCreateScreen()
{
    cUnknownFEStateNet46B6F8::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B70A8__24cUnknownFEStateNet4687D0);
#ifdef SKIP_ASM
void cUnknownFEStateNet4687D0::func_001B70A8()
{
    Unknown6E0[0] = 0;
    Unknown6F1[0] = 0;
    func_001B7778();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B70D0);

INCLUDE_ASM("fe/festatenetconfig", func_001B7650);

INCLUDE_ASM("fe/festatenetconfig", func_001B7778__24cUnknownFEStateNet4687D0);
#ifdef SKIP_ASM
void cUnknownFEStateNet4687D0::func_001B7778()
{
    func_00265F18(Unknown6E0);
    func_00265F68(Unknown6F1);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B77A8);

INCLUDE_ASM("fe/festatenetconfig", func_001B77C8);

INCLUDE_ASM("fe/festatenetconfig", func_001B7820);

INCLUDE_ASM("fe/festatenetconfig", func_001B78F0);

INCLUDE_ASM("fe/festatenetconfig", func_001B7938);

INCLUDE_ASM("fe/festatenetconfig", func_001B7A08);

INCLUDE_ASM("fe/festatenetconfig", func_001B7A50);

INCLUDE_ASM("fe/festatenetconfig", func_001B7A98);

INCLUDE_ASM("fe/festatenetconfig", func_001B7BC0);

INCLUDE_ASM("fe/festatenetconfig", func_001B7C28);

INCLUDE_ASM("fe/festatenetconfig", func_001B7C70);

INCLUDE_ASM("fe/festatenetconfig", func_001B7CB8);

