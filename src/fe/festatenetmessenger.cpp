#include "common.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "fe/festatenetbase.h"
#include "online/lobbyman.h"
#include "fe/festatenetcreate.h"
#include "fe/festatenethelppopup.h"
#include "ui/uistatestack.h"
#include "fe/festatenetconfig.h"
#include "fe/fepopup.h"
#include "bx/memman.h"
#include "fe/festatenetaccount.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/berules.h"
#include "realmem.h"
#include "fe/fefullkeyboard.h"
#include "ui/uitext.h"
#include "ui/uimenu.h"
#include "ui/uilistbox.h"
#include "ui/uitextscroll.h"
#include "util/bxustr.h"
#include "ui/uithing.h"
#include "argb.h"
#include "ui/uiinput.h"
#include "main/ssxapp.h"
#include <stdio.h>
#include <string.h>
#include "fe/felocale.h"
#include "render/font.h"
#include "dirtysock/lobbyutf8.h"
#include "dirtysock/tags.h"
#include "bx/appman.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

extern int D_004A1A70;
extern int D_004A4E8C; // unnamed; set to 4 before the challenge popup opens

// The data of event 0x102 (no source name).
struct tUnknownNetErrorReply {
    /* 0x0 */ char Unknown00[0x8];
    /* 0x8 */ unsigned int Unknown08; // a four-character code
};

// What the lobby sends back for a new persona (no source name).
struct tUnknownPersonaReply {
    /* 0x0 */ int Unknown00; // an event code, passed on to the base
    /* 0x4 */ char Unknown04[0x4];
    /* 0x8 */ unsigned int Unknown08; // a four-character code
};

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1A20[] = "ps2L1";
char D_004A1A28[] = "LOCID";
char D_004A1A30[] = "SSX3ID";
char D_004A1A38[] = "SZ1";
char D_004A1A40[] = "SZ2";
char D_004A1A48[] = "SZ3";
#endif

INCLUDE_ASM("fe/festatenetmessenger", __20cFEStateNetMessengerP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateNetMessenger::cFEStateNetMessenger(cUIEngine* engine, cUIState* parentState) : cFEStateNet(engine, parentState), Unknown6DC(0)
{
    Unknown6F4 = 0;
    Unknown6F8 = -1;
    setHashName(0x46);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", updateSkip__20cFEStateNetMessenger);
#ifdef SKIP_ASM
void cFEStateNetMessenger::updateSkip()
{
    BuddyMan::func_unknownInstance()->func_00262768(1, 0xA, 0, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", _$_20cFEStateNetMessenger);
#ifdef SKIP_ASM
cFEStateNetMessenger::~cFEStateNetMessenger()
{
    static_cast<cFEStateNet*>(mpParentState)->updateSkip();
    func_001A5450();
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onCreateScreen__20cFEStateNetMessenger);
#ifdef SKIP_ASM
void cFEStateNetMessenger::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("279EAMessenger"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
        func_001A5898();
        func_001A6978();
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onUpdate__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Refreshes the buddy list once a second.
void cFEStateNetMessenger::onUpdate()
{
    int frame = cAppMan::TheAppMan->TimerTick;
    if (static_cast<unsigned int>(frame - Unknown6DC - 1) < 59) {
        cFEStateNet::onUpdate();
    } else {
        Unknown6DC = frame;
        func_001A6978();
        cFEStateNet::onUpdate();
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001DE868__20cFEStateNetMessengerP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetMessenger::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(5);
    help->muiScreenName = GetHashValue32("kT_BTNEAMessenger");
    help->setDescription(0, GetHashValue32("kT_HELP279BuddiesOnline"));
    help->setDescription(1, GetHashValue32("kT_HELP279ReadMessages"));
    help->setDescription(2, GetHashValue32("kT_HELP279StoreBuddies"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->setOption(1, GetHashValue32("kT_HELP279SelectBuddy"), 0);
    help->setOption(2, GetHashValue32("kT_HELP279FindUser"), 2);
    help->setOption(3, GetHashValue32("kT_HELPCmnPrevious"), 1);
    help->setOption(4, GetHashValue32("kT_POPUPCMNNextChallenge"), 6);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onInputBegin__20cFEStateNetMessengerP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateNetMessenger::onInputBegin(cUIInput* input)
{
    if (input->isLShift1()) {
        func_001A6C40(Unknown6F8);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onWidgetCreate__20cFEStateNetMessengerP8cUIThing);
#ifdef SKIP_ASM
void cFEStateNetMessenger::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("TextTitle")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_BTNEAMessenger"));
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextFindUser")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_231FindPlayer"));
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextBuddyLocation")) {
        widget->setVisible(true);
        widget->setWrap(true);
    } else if (widget->getHashName() == GetHashValue32("TextEqGoToNext")) {
        widget->setVisible(false);
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_279GoToNext"));
    } else if (widget->getHashName() == GetHashValue32("playerMenu")) {
        widget->setOrientation(cUIThing::kORIENTATION_VERTICAL);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onWidgetMenu__20cFEStateNetMessengerP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateNetMessenger::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (event == cUIMenu::kSCROLLUPDATE) {
        Unknown6F4 = item;
        func_001A6978();
        return cUIThing::kDONOTHING;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_RODATA("fe/festatenetmessenger", D_00461448);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461458);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461470);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461488);

INCLUDE_RODATA("fe/festatenetmessenger", D_004614A0);

INCLUDE_RODATA("fe/festatenetmessenger", D_004614B8);

INCLUDE_RODATA("fe/festatenetmessenger", D_004614D0);

INCLUDE_RODATA("fe/festatenetmessenger", D_004614E8);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461500);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461520);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461530);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461540);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461558);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461570);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461580);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461590);

INCLUDE_RODATA("fe/festatenetmessenger", D_004615A0);

INCLUDE_RODATA("fe/festatenetmessenger", D_004615B0);

INCLUDE_ASM("fe/festatenetmessenger", onWidgetEvent__20cFEStateNetMessengerP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateNetMessenger::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONPREV:
        mpParentState->onPopupEvent(this, 0x14);
        break;
    case cUIState::kONMISC:
        func_001A9150(0, GetHashValue32("kT_231FindPlayer"), "", false, 1, 0x10);
        static_cast<cKeyboardPopup*>(Unknown69C)->mbReferEventsToParent = 1;
        static_cast<cKeyboardPopup*>(Unknown69C)->mbDisableForFirst = true;
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(static_cast<eScreenFullKeyboard>(0x35), false,
                                                                eKeyStateType_Both);
        break;
    case cUIState::kONNEXT: {
        int index = widget->mMiscData;
        if (index >= 0) {
            const char* name = BuddyMan::func_unknownInstance()->func_002625C8(index)->Name;
            if (name) {
                func_001A9890(name);
                func_001AB370(func_001A98B0(), 0);
            }
        }
        break;
    }
    case cUIState::kONKEYBOARDEND:
        func_001A4750();
        break;
    case cUIState::kONGAINFOCUS:
        for (int i = 0; i < 15; i++) {
            char name[0x20];
            sprintf(name, "persona%02d", i);
            if (widget->getHashName() == GetHashValue32(name)) {
                func_001A6070(i + Unknown6F4);
                func_001A5FB8(i);
                func_001A5128(i + Unknown6F4, Unknown6E4.size());
                func_001A66A8(i, true);
                break;
            }
        }
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    case cUIState::kONLOSEFOCUS:
        for (int j = 0; j < 15; j++) {
            char name[0x20];
            sprintf(name, "persona%02d", j);
            if (widget->getHashName() == GetHashValue32(name)) {
                sprintf(name, "ps2X%02d", j);
                cUIThing* cross = mpScreen->getObjectByHashName(GetHashValue32(name));
                if (cross) {
                    cross->setVisible(false);
                }
                widget->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
                func_001A66A8(j, false);
                break;
            }
        }
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A4670__20cFEStateNetMessengeri);
#ifdef SKIP_ASM
int cFEStateNetMessenger::func_001A4670(int index)
{
    if (!BuddyMan::func_unknownInstance()->func_00262400(index)) {
        return !BuddyMan::func_unknownInstance()->func_00263338(index) ? 1 : 2;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A4740__20cFEStateNetMessengeri);
#ifdef SKIP_ASM
int cFEStateNetMessenger::func_001A4740(int index)
{
    return Unknown6F4 + index;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A4750__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Acts on what the keyboard popup entered.
void cFEStateNetMessenger::func_001A4750()
{
    cKeyboardPopup* keyboard = static_cast<cKeyboardPopup*>(Unknown69C);
    switch (keyboard->miMiscData) {
    case 1:
        func_001A4810(keyboard->mszEditString);
        break;
    case 2: {
        BuddyMan* buddy = BuddyMan::func_unknownInstance();
        buddy->func_00262690(func_001A98B0(), static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A4810__20cFEStateNetMessengerPCc);
#ifdef SKIP_ASM
// Searches for a user by name.
void cFEStateNetMessenger::func_001A4810(const char* name)
{
    if (static_cast<int>(strlen(name)) < 3) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP220PersonaNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.setLayerOffset(3);
        popup->info.miMiscData = 0x806;
        func_001A9BC0(popup);
    } else {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(0);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP231SubmittingFind"));
        popup->info.setReceivePrevCommand(false);
        popup->info.miMiscData = 0x807;
        popup->info.setLayerOffset(3);
        func_001A9BC0(popup);
        Unknown6D4 = name;
        LobbyMan::mLobbyMan->func_0025E6D0(name);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A4928__20cFEStateNetMessengerP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetMessenger::func_001A4928(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        if (strcasecmp(LobbyMan::mLobbyMan->Unknown80, Unknown6D0) != 0) {
            func_001A9890(Unknown6D0);
            func_001AB370(func_001A98B0(), 0);
        }
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A49A0__20cFEStateNetMessengerP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetMessenger::func_001A49A0(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
        func_001ABCD0(func_001A98B0(), popup, 0xF, 1);
        break;
    case 0x10:
        cFEStateNet::onPopupEvent(popup, 0x10);
        func_001ABB30(func_001A98B0(), popup, 0x10);
        break;
    case 0x11: {
        int result;
        func_001ABE58(func_001A98B0(), &result);
        if (result == 1) {
            func_001ABED8();
        } else {
            cFEStateNet::onPopupEvent(popup, 0x11);
        }
        func_001A5898();
        func_001A6978();
        break;
    }
    case 0x12: {
        int result;
        func_001ABC50(func_001A98B0(), &result);
        if (result == 1) {
            func_001ABED8();
        } else {
            cFEStateNet::onPopupEvent(popup, 0x12);
        }
        func_001A5898();
        break;
    }
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A4B20__20cFEStateNetMessengerP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetMessenger::func_001A4B20(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
        cFEStateNet::onPopupEvent(popup, 0xF);
        func_001ABB30(func_001A98B0(), popup, 0xF);
        break;
    case 0x10: {
        int result;
        func_001ABE58(func_001A98B0(), &result);
        if (result == 1) {
            func_001ABED8();
        } else {
            cFEStateNet::onPopupEvent(popup, 0x10);
        }
        func_001A5898();
        func_001A6978();
        break;
    }
    case 0x11: {
        int result;
        func_001ABC50(func_001A98B0(), &result);
        if (result == 1) {
            func_001ABED8();
        } else {
            cFEStateNet::onPopupEvent(popup, 0x11);
        }
        func_001A5898();
        func_001A6978();
        break;
    }
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onPopupEvent__20cFEStateNetMessengerP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetMessenger::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x809:
        func_001A4928(popup, event);
        break;
    case 0x80B:
        func_001A49A0(popup, event);
        break;
    case 0x80C:
        func_001A4B20(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A4CE8__20cFEStateNetMessengerP17tUnknownUserReply);
#ifdef SKIP_ASM
void cFEStateNetMessenger::func_001A4CE8(tUnknownUserReply* reply)
{
    Unknown6D0 = reply->Unknown08;
    Unknown6D8 = reply->Unknown10;
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(1);
    popup->info.setPopupTitle(GetHashValue32("kT_POPUP279UserFound"));
    popup->info.setPopupOptionNames(0, static_cast<const char*>(Unknown6D0));
    popup->info.setLayerOffset(3);
    popup->info.miMiscData = 0x809;
    func_001A9BC0(popup);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A4D90__20cFEStateNetMessenger);
#ifdef SKIP_ASM
void cFEStateNetMessenger::func_001A4D90()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(1);
    popup->info.setPopupTitle(GetHashValue32("kT_279LookingForSelf"));
    popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
    popup->info.setLayerOffset(3);
    popup->info.miMiscData = 0x808;
    func_001A9BC0(popup);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A4E28__20cFEStateNetMessengerP17tUnknownUserReply);
#ifdef SKIP_ASM
// The reply to a user search that failed: the codes are 'inam' (a bad name) and 'iper' (no such user).
void cFEStateNetMessenger::func_001A4E28(tUnknownUserReply* reply)
{
    switch (*reinterpret_cast<int*>(&reply->Unknown08)) {
    case 'iper': {
        unsigned short* message = reinterpret_cast<unsigned short*>(Unknown09C);
        sprintf(message, SSXApp->getFELocale()->getString("kT_POPUP279InvalidName"),
                static_cast<const char*>(Unknown6D4));
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        unsigned int title = GetHashValue32("kT_POPUP279UserNotFound");
        popup->info.setPopupMessage(message);
        popup->info.setPopupTitle(title);
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.setLayerOffset(3);
        popup->info.miMiscData = 0x80A;
        func_001A9BC0(popup);
        break;
    }
    case 'inam': {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP220PersonaNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.setLayerOffset(3);
        popup->info.miMiscData = 0x806;
        func_001A9BC0(popup);
        break;
    }
    default:
        cFEStateNet::func_001A8E40(reply->Unknown00, reply);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A4FB0__20cFEStateNetMessengeriP17tUnknownUserReply);
#ifdef SKIP_ASM
int cFEStateNetMessenger::func_001A4FB0(int event, tUnknownUserReply* reply)
{
    if (mAttrState.mHasPopup) {
        if (mPopup->getMiscData() == 0x807) {
            func_001A4E28(reply);
        } else {
            return cFEStateNet::func_001A8E40(event, reply);
        }
    } else {
        return cFEStateNet::func_001A8E40(event, reply);
    }
}
#endif

INCLUDE_RODATA("fe/festatenetmessenger", D_004615F8);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461618);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461628);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461648);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461660);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461678);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461690);

INCLUDE_ASM("fe/festatenetmessenger", func_001A8E40__20cFEStateNetMessengeriPv);
#ifdef SKIP_ASM
int cFEStateNetMessenger::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0x107:
        func_001A5898();
    case 0xEA:
    case 0xEC:
    case 0xED:
    case 0xEF:
    case 0xF1:
    case 0x106:
    case 0x109:
    case 0x10A:
    case 0x10B:
    case 0x112:
    case 0x113:
        if (!Unknown6AC) {
            func_001A54D8();
            func_001A52B0();
            func_001A6978();
            func_001AB3D0(func_001A98B0(), 0);
        }
        break;
    case 0x10E:
        func_001A4D90();
        break;
    case 0xE3:
        func_001A4CE8(static_cast<tUnknownUserReply*>(data));
        break;
    case 0x102:
        func_001A4FB0(event, static_cast<tUnknownUserReply*>(data));
        break;
    default:
        func_001AB3D0(func_001A98B0(), 0);
        return cFEStateNet::func_001A8E40(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A5128__20cFEStateNetMessengerii);
#ifdef SKIP_ASM
// Places the scroll bar's button.
void cFEStateNetMessenger::func_001A5128(int selected, int count)
{
    if (mpScreen && selected >= 0 && selected <= count && count > 0) {
        cUIThing* bar = mpScreen->getObjectByHashName(GetHashValue32("ScrollVector"));
        cUIThing* button = mpScreen->getObjectByHashName(GetHashValue32("ScrollButton"));
        if (button && bar) {
            t3Vector size;
            bar->getSize(size);
            t3Vector position;
            bar->getPosition(position);
            if (count > 1) {
                count--;
            }
            float rows = selected;
            float step = (size.y + -15.0f) / count;
            t3Vector at = position;
            at.y += rows * step;
            at.x += -2.0f;
            button->setPosition(at);
            button->setVisible(true);
            bar->setVisible(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A52B0__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Picks the buddy to select: the first of mChallengers, or else the sender of the first message.
void cFEStateNetMessenger::func_001A52B0()
{
    const cBXString* name;
    if (BuddyMan::func_unknownInstance()->mChallengers.size() != 0
        && (name = BuddyMan::func_unknownInstance()->func_00263308(0)) != 0) {
        cBXString copy(*name);
        Unknown6F8 = func_001A5800(copy);
        return;
    }
    if (BuddyMan::func_unknownInstance()->func_00262938() > 0) {
        cPrivateMessage* message = BuddyMan::func_unknownInstance()->func_00263630(0);
        if (message) {
            cBXString copy(message->Unknown00);
            Unknown6F8 = func_001A5800(copy);
            return;
        }
    }
    Unknown6F8 = -1;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A5450__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Deletes the buddy names.
void cFEStateNetMessenger::func_001A5450()
{
    while (!Unknown6E4.empty()) {
        cBXString* name = Unknown6E4.back();
        Unknown6E4.pop_back();
        delete name;
    }
    Unknown6E4.clear();
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A54D8__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Adds the buddies that aren't listed yet.
void cFEStateNetMessenger::func_001A54D8()
{
    if (BuddyMan::func_unknownInstance()->UnknownE8) {
        for (int i = 0; i < BuddyMan::func_unknownInstance()->func_00262598(); i++) {
            const char* name = BuddyMan::func_unknownInstance()->func_002625C8(i)->Name;
            if (name && BuddyMan::func_unknownInstance()->func_00262438(name) && !func_001A56D0(name)) {
                Unknown6E4.push_back(new ("cBXString", 0x20000000, 0) cBXString(name));
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A56D0__20cFEStateNetMessengerPCc);
#ifdef SKIP_ASM
bool cFEStateNetMessenger::func_001A56D0(const char* name)
{
    for (unsigned int i = 0; i < Unknown6E4.size(); i++) {
        if (strcasecmp(*Unknown6E4[i], name) == 0) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A5768__20cFEStateNetMessengerPCc);
#ifdef SKIP_ASM
int cFEStateNetMessenger::func_001A5768(const char* name)
{
    for (unsigned int i = 0; i < Unknown6E4.size(); i++) {
        if (strcasecmp(*Unknown6E4[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A5800__20cFEStateNetMessengerRC9cBXString);
#ifdef SKIP_ASM
int cFEStateNetMessenger::func_001A5800(const cBXString& name)
{
    for (unsigned int i = 0; i < Unknown6E4.size(); i++) {
        if (strcasecmp(*Unknown6E4[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A5898__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Rebuilds the listed names: the buddies in mChallengers first, then the others by their two flags.
void cFEStateNetMessenger::func_001A5898()
{
    if (!BuddyMan::func_unknownInstance()->UnknownE8) {
        return;
    }
    func_001A5450();
    int count = BuddyMan::func_unknownInstance()->func_00262598();
    if (!count) {
        return;
    }
    int i;
    for (int n = 0; n < static_cast<int>(BuddyMan::func_unknownInstance()->mChallengers.size()); n++) {
        const cBXString* entry = BuddyMan::func_unknownInstance()->func_00263308(n);
        if (entry && BuddyMan::func_unknownInstance()->func_00262468(*entry) >= 0) {
            Unknown6E4.push_back(new ("cBXString", 0x20000000, 0) cBXString(*entry));
        }
    }
    for (i = 0; i < count; i++) {
        const char* name = BuddyMan::func_unknownInstance()->func_002625C8(i)->Name;
        if (name && name[0xA7] && !BuddyMan::func_unknownInstance()->func_00263128(name)
            && !BuddyMan::func_unknownInstance()->func_00262400(i)) {
            Unknown6E4.push_back(new ("cBXString", 0x20000000, 0) cBXString(name));
        }
    }
    for (i = 0; i < count; i++) {
        const char* name = BuddyMan::func_unknownInstance()->func_002625C8(i)->Name;
        if (name && BuddyMan::func_unknownInstance()->func_00262400(i)
            && !BuddyMan::func_unknownInstance()->func_00263128(name)) {
            Unknown6E4.push_back(new ("cBXString", 0x20000000, 0) cBXString(name));
        }
    }
    for (i = 0; i < count; i++) {
        const char* name = BuddyMan::func_unknownInstance()->func_002625C8(i)->Name;
        if (name && !name[0xA7] && !BuddyMan::func_unknownInstance()->func_00263128(name)
            && !BuddyMan::func_unknownInstance()->func_00262400(i)) {
            Unknown6E4.push_back(new ("cBXString", 0x20000000, 0) cBXString(name));
        }
    }
    if (mpScreen) {
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("playerMenu")));
        if (menu->mScrollItemNum != Unknown6E4.size()) {
            menu->setScrollableMenu(Unknown6E4.size());
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A5FB8__20cFEStateNetMessengeri);
#ifdef SKIP_ASM
// Shows the X button picture beside the selected row.
void cFEStateNetMessenger::func_001A5FB8(int selected)
{
    for (int i = 0; i < 15; i++) {
        char name[32];
        sprintf(name, "ps2X%02d", i);
        cUIThing* icon = mpScreen->getObjectByHashName(GetHashValue32(name));
        if (icon) {
            icon->setVisible(i == selected);
        }
        func_001A66A8(selected, i == selected);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A6070__20cFEStateNetMessengeri);
#ifdef SKIP_ASM
// Shows the buddy listed at index in the name and location texts; false when there is none.
int cFEStateNetMessenger::func_001A6070(int index)
{
    if (!mpScreen) {
        return 0;
    }
    cUIThing* nameText = mpScreen->getObjectByHashName(GetHashValue32("TextBuddyName"));
    cUIThing* location = mpScreen->getObjectByHashName(GetHashValue32("TextBuddyLocation"));
    if (!location || !nameText) {
        return 0;
    }
    int count = static_cast<int>(Unknown6E4.size());
    if (count == 0) {
        static_cast<cUIText*>(nameText)->setAsciiString(" ");
        if (BuddyMan::func_unknownInstance()->UnknownE8) {
            static_cast<cUIText*>(location)->setUnicodeStringByID(GetHashValue32("kT_279NoBuddies"));
        } else {
            static_cast<cUIText*>(location)->setUnicodeStringByID(GetHashValue32("kT_CMNUpdateEAMsgr"));
            BuddyMan::func_unknownInstance();
        }
        return 0;
    }
    if (index >= count) {
        return 0;
    }
    cBXString* listed = Unknown6E4[index];
    int buddy = BuddyMan::func_unknownInstance()->func_002624F8(listed);
    const char* name = BuddyMan::func_unknownInstance()->func_002625C8(buddy)->Name;
    if (!name) {
        return 0;
    }
    Unknown6E0 = name;
    static_cast<cUIText*>(nameText)->setAsciiString(name);
    nameText->setVisible(true);
    location->setVisible(true);
    if (BuddyMan::func_unknownInstance()->func_00263338(buddy)) {
        func_001A7390(name, BuddyMan::func_unknownInstance()->func_002633F8(buddy));
    } else {
        static_cast<cUIText*>(location)->setUnicodeStringByID(GetHashValue32("kT_279PresenceOffline"));
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A63C8__20cFEStateNetMessengerii);
#ifdef SKIP_ASM
// Shows one of a row's three icons: 0 blocked, 1 message, 2 challenge.
void cFEStateNetMessenger::func_001A63C8(int index, int state)
{
    if (mpScreen && static_cast<unsigned int>(index) < 15) {
        char name[32];
        sprintf(name, "IconMessage%02d", index);
        cUIThing* message = mpScreen->getObjectByHashName(GetHashValue32(name));
        sprintf(name, "IconBlocked%02d", index);
        cUIThing* blocked = mpScreen->getObjectByHashName(GetHashValue32(name));
        sprintf(name, "IconChallenge%02d", index);
        cUIThing* challenge = mpScreen->getObjectByHashName(GetHashValue32(name));
        switch (state) {
        case 0:
            if (message) {
                message->setVisible(false);
            }
            if (blocked) {
                blocked->setVisible(true);
            }
            if (challenge) {
                challenge->setVisible(false);
            }
            break;
        case 1:
            if (message) {
                message->setVisible(true);
            }
            if (blocked) {
                blocked->setVisible(false);
            }
            if (challenge) {
                challenge->setVisible(false);
            }
            break;
        case 2:
            if (message) {
                message->setVisible(false);
            }
            if (blocked) {
                blocked->setVisible(false);
            }
            if (challenge) {
                challenge->setVisible(true);
            }
            break;
        default:
            if (message) {
                message->setVisible(false);
            }
            if (blocked) {
                blocked->setVisible(false);
            }
            if (challenge) {
                challenge->setVisible(false);
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A6618__20cFEStateNetMessengeriPCci);
#ifdef SKIP_ASM
void cFEStateNetMessenger::func_001A6618(int index, const char* text, int miscData)
{
    if (mpScreen && static_cast<unsigned int>(index) < 15) {
        char name[32];
        sprintf(name, "persona%02d", index);
        cUIText* row = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (row) {
            row->setAsciiString(text);
            row->setMiscData(miscData);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A66A8__20cFEStateNetMessengerib);
#ifdef SKIP_ASM
// Sets a colour and passes it on (a matching device: retail reads the target's vtable before the stores).
static inline const tARGB& unknownSetColour(tARGB& colour, float a, float r, float g, float b)
{
    colour.set(a, r, g, b);
    return colour;
}

// Colours a row: the selected one, or by the buddy's state.
void cFEStateNetMessenger::func_001A66A8(int row, bool selected)
{
    if (mpScreen && static_cast<unsigned int>(row) < 15) {
        char name[32];
        sprintf(name, "persona%02d", row);
        cUIThing* text = mpScreen->getObjectByHashName(GetHashValue32(name));
        sprintf(name, "overlay%02d", row);
        cUIThing* overlay = mpScreen->getObjectByHashName(GetHashValue32(name));
        tARGB colour;
        if (selected) {
            overlay->setColour(unknownSetColour(colour, 1.0f, 155.0f * (1.0f / 255.0f), 62.0f * (1.0f / 255.0f), 0.0f));
            text->setColour(unknownSetColour(colour, 1.0f, 1.0f, 1.0f, 1.0f));
        } else {
            int index = func_001A4740(row);
            if (static_cast<unsigned int>(index) >= Unknown6E4.size()) {
                overlay->setColour(unknownSetColour(colour, 0.0f, 0.0f, 0.0f, 0.0f));
            } else {
                text->setColour(unknownSetColour(colour, 1.0f, 0.0f, 0.0f, 0.0f));
                switch (func_001A4670(
                    BuddyMan::func_unknownInstance()->func_002624F8(Unknown6E4[index]))) {
                case 2:
                    overlay->setColour(unknownSetColour(colour, 1.0f, 137.0f * (1.0f / 255.0f), 189.0f * (1.0f / 255.0f), 223.0f * (1.0f / 255.0f)));
                    break;
                case 0:
                    overlay->setColour(unknownSetColour(colour, 1.0f, 128.0f * (1.0f / 255.0f), 128.0f * (1.0f / 255.0f), 128.0f * (1.0f / 255.0f)));
                    break;
                case 1:
                default:
                    overlay->setColour(unknownSetColour(colour, 1.0f, 78.0f * (1.0f / 255.0f), 139.0f * (1.0f / 255.0f), 179.0f * (1.0f / 255.0f)));
                    break;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A6978__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Redraws the buddy list.
void cFEStateNetMessenger::func_001A6978()
{
    if (mpScreen) {
        func_001A6E70();
        func_001A6CA0();
        unsigned int offset = Unknown6F4;
        if (Unknown6E4.size() > 15) {
            if (Unknown6E4.size() - offset < 15) {
                offset = Unknown6E4.size() - 15;
            }
        }
        int shown = 0;
        int row;
        for (row = 0; row < 15 && offset < Unknown6E4.size(); row++, offset++) {
            cBXString* name = Unknown6E4[offset];
            int index = BuddyMan::func_unknownInstance()->func_002624F8(name);
            if (index < 0) {
                func_001A71B0(row, 0, -1);
            } else {
                shown++;
                func_001A71B0(row, BuddyMan::func_unknownInstance()->func_002625C8(index)->Name, index);
                func_001A66A8(row, false);
            }
        }
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("playerMenu")));
        if (menu) {
            if (menu->mScrollItemNum != Unknown6E4.size()) {
                menu->setScrollableMenu(Unknown6E4.size());
                if (Unknown6E4.size() == 0) {
                    menu->setScrollableMenu(1);
                }
            }
            if (func_001A6070(menu->mScrollItemCurrent) && Unknown6E4.size() != 0) {
                func_001A5FB8(menu->mScrollItemCurrent - menu->mScrollItemOffset);
                func_001A66A8(menu->mScrollItemCurrent - menu->mScrollItemOffset, true);
            } else {
                func_001A5FB8(-1);
            }
        }
        for (row = shown; row < 15; row++) {
            func_001A71B0(row, 0, -1);
            func_001A66A8(row, false);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A6C40__20cFEStateNetMessengeri);
#ifdef SKIP_ASM
void cFEStateNetMessenger::func_001A6C40(int index)
{
    if (mpScreen && index >= 0) {
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("playerMenu")));
        if (menu) {
            menu->setSelectedByIndex(index);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A6CA0__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Shows the "go to next" hint while there is a buddy to select, with a challenge or message icon.
void cFEStateNetMessenger::func_001A6CA0()
{
    if (mpScreen) {
        func_001A52B0();
        bool show = Unknown6F8 >= 0;
        cUIThing* button = mpScreen->getObjectByHashName(GetHashValue32("ps2L1"));
        if (button) {
            button->setVisible(show);
        }
        cUIThing* text = mpScreen->getObjectByHashName(GetHashValue32("TextEqGoToNext"));
        if (text) {
            text->setVisible(show);
        }
        cUIThing* challenge = mpScreen->getObjectByHashName(GetHashValue32("IconNextChallenge"));
        cUIThing* message = mpScreen->getObjectByHashName(GetHashValue32("IconNextMessage"));
        if (challenge && message) {
            if (!show) {
                challenge->setVisible(false);
                message->setVisible(false);
            } else if (BuddyMan::func_unknownInstance()->mChallengers.size() != 0) {
                challenge->setVisible(show);
                message->setVisible(false);
            } else {
                message->setVisible(show);
                challenge->setVisible(false);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A6E70__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Drops the listed names that are no longer buddies.
void cFEStateNetMessenger::func_001A6E70()
{
    for (int i = static_cast<int>(Unknown6E4.size()) - 1; i >= 0; i--) {
        cBXString* name = Unknown6E4[i];
        if (BuddyMan::func_unknownInstance()->func_002624F8(name) < 0) {
            Unknown6E4.erase(Unknown6E4.begin() + i);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A6F70__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Calls func_00261EF8 for each flagged buddy that is in neither of the two name lists.
void cFEStateNetMessenger::func_001A6F70()
{
    int count = BuddyMan::func_unknownInstance()->func_00262598();
    for (int i = 0; i < count; i++) {
        const char* name = BuddyMan::func_unknownInstance()->func_002625C8(i)->Name;
        if (name && BuddyMan::func_unknownInstance()->func_00262400(i)) {
            bool listed = BuddyMan::func_unknownInstance()->func_00263128(name);
            bool other = BuddyMan::func_unknownInstance()->func_00262A38(name);
            if (!listed && !other) {
                int result;
                BuddyMan::func_unknownInstance()->func_00261EF8(name, 2, &result);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A71B0__20cFEStateNetMessengeriPCci);
#ifdef SKIP_ASM
// Fills a row with a buddy and its icon.
void cFEStateNetMessenger::func_001A71B0(int row, const char* name, int index)
{
    if (static_cast<unsigned int>(row) < 15) {
        if (!name) {
            func_001A63C8(row, 3);
            func_001A6618(row, " ", index);
            func_001A66A8(row, true);
        } else {
            if (BuddyMan::func_unknownInstance()->func_00263128(name)) {
                func_001A63C8(row, 2);
            } else if (BuddyMan::func_unknownInstance()->func_002623B0(name)) {
                func_001A63C8(row, 0);
            } else if (BuddyMan::func_unknownInstance()->func_00262A38(name)) {
                func_001A63C8(row, 1);
            } else {
                func_001A63C8(row, 3);
            }
            func_001A6618(row, name, index);
        }
    }
}
#endif

INCLUDE_RODATA("fe/festatenetmessenger", D_00461778);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461788);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461798);

INCLUDE_RODATA("fe/festatenetmessenger", D_004617A8);

INCLUDE_RODATA("fe/festatenetmessenger", D_004617B8);

INCLUDE_RODATA("fe/festatenetmessenger", D_004617C8);

INCLUDE_RODATA("fe/festatenetmessenger", D_004617E0);

INCLUDE_RODATA("fe/festatenetmessenger", D_004617F8);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461808);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461818);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461830);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461840);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461858);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461868);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461880);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461898);

INCLUDE_RODATA("fe/festatenetmessenger", D_004618B0);

INCLUDE_RODATA("fe/festatenetmessenger", D_004618C8);

INCLUDE_RODATA("fe/festatenetmessenger", D_004618E0);

INCLUDE_RODATA("fe/festatenetmessenger", D_004618F8);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461910);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461930);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461950);

INCLUDE_ASM("fe/festatenetmessenger", func_001A7390__20cFEStateNetMessengerPCcb);
#ifdef SKIP_ASM
// Shows a buddy's presence in the location text; offline, the name and its extra text split across both.
void cFEStateNetMessenger::func_001A7390(const char* record, bool unknown)
{
    unsigned short text[0x50];
    char sz1[0x20];
    char sz2[0x20];
    char sz3[0x20];

    if (!mpScreen || !record) {
        return;
    }
    cUIThing* nameText = mpScreen->getObjectByHashName(GetHashValue32("TextBuddyName"));
    cUIText* location = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextBuddyLocation")));
    if (!location) {
        return;
    }
    const char* presence = record + 0x54;
    int state = TagFieldGetNumber(TagFieldFind(presence, "LOCID"), -1);
    TagFieldGetNumber(TagFieldFind(presence, "SSX3ID"), -1);
    TagFieldGetString(TagFieldFind(presence, "SZ1"), sz1, sizeof(sz1), "");
    TagFieldGetString(TagFieldFind(presence, "SZ2"), sz2, sizeof(sz2), "");
    TagFieldGetString(TagFieldFind(presence, "SZ3"), sz3, sizeof(sz3), "");

    if (!unknown) {
        char buffer[0x60];
        unsigned short wide[0x60];
        unsigned short limited[0x60];
        t3Vector size;
        t3Vector scale;

        strcpy(buffer, record);
        strcat(buffer, " ");
        strcat(buffer, presence);
        Utf8DecodeToUCS2(wide, 0x60, buffer);
        nameText->getSize(size);
        static_cast<cUIText*>(nameText)->getScale(scale);
        const unsigned short* rest =
            static_cast<cUIText*>(nameText)->getFont()->textSmartLimit(scale.x, wide, size.x, limited, 0x30);
        static_cast<cUIText*>(nameText)->setUnicodeString(limited);
        if (rest) {
            location->setUnicodeString(rest);
        } else {
            location->setAsciiString(" ");
        }
        return;
    }

    switch (state) {
    case 1:
        location->setUnicodeStringByID(GetHashValue32("kT_279PresenceOffline"));
        break;
    case 0:
        location->setUnicodeStringByID(GetHashValue32("kT_279PresenceOnline"));
        break;
    case 2:
        location->setUnicodeStringByID(GetHashValue32("kT_279PresenceLobby"));
        break;
    case 4:
        location->setUnicodeStringByID(GetHashValue32("kT_279PresenceNews"));
        break;
    case 5:
        location->setUnicodeStringByID(GetHashValue32("kT_279PresenceStats"));
        break;
    case 10:
        location->setUnicodeStringByID(GetHashValue32("kT_279PresenceMessenger"));
        break;
    case 6:
        location->setUnicodeStringByID(GetHashValue32("kT_279PresenceSelecting"));
        break;
    case 3: {
        unsigned short* label = SSXApp->getFELocale()->getString("kT_279PresenceRoom");
        unsigned short room[0x40];
        char space[] = " ";
        unsigned short wideSpace[2];

        UIAsciiToUnicode(wideSpace, space);
        func_001B25E0(sz1, room);
        strcpy(text, label);
        func_002C2688(text, wideSpace);
        func_002C2688(text, room);
        location->setUnicodeString(text);
        break;
    }
    case 8:
        sprintf(text, SSXApp->getFELocale()->getString("kT_279PresenceBeingChallenged"), sz1);
        location->setUnicodeString(text);
        break;
    case 7:
        sprintf(text, SSXApp->getFELocale()->getString("kT_279PresenceChallenging"), sz1);
        location->setUnicodeString(text);
        break;
    case 9:
        sprintf(text, SSXApp->getFELocale()->getString("kT_279PresenceRacing"), sz1);
        location->setUnicodeString(text);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", __24cFEStateReadMessagePopupP9cUIEngineP8cUIStatePCc);
#ifdef SKIP_ASM
cFEStateReadMessagePopup::cFEStateReadMessagePopup(cUIEngine* engine, cUIState* parentState, const char* name)
    : cFEStateNet(engine, parentState), Unknown6D0(name), Unknown6D4(0)
{
    Unknown6E8 = 1;
    setHashName(0x49);
    Unknown6EC = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", _$_24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
cFEStateReadMessagePopup::~cFEStateReadMessagePopup()
{
    while (!Unknown6D8.empty()) {
        const cPrivateMessage* message = Unknown6D8.back();
        Unknown6D8.pop_back();
        delete message;
    }
    Unknown6D8.clear();
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onCreateScreen__24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("282ReadPrivateMessage"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
    }
    cUIScrollBar* slider = static_cast<cUIScrollBar*>(
        mpScreen->getObjectByHashName(GetHashValue32("AgreementSlider")));
    slider->setOrientation(cUIThing::kORIENTATION_VERTICAL);
    cUIThing* up = mpScreen->getObjectByHashName(GetHashValue32("ChatUpArrow"));
    cUIThing* down = mpScreen->getObjectByHashName(GetHashValue32("ChatDownArrow"));
    cUIThing* outline = mpScreen->getObjectByHashName(GetHashValue32("slideroutline2"));
    slider->mpDownArrow = down;
    slider->mpUpArrow = up;
    slider->mUnknown88 = 2;
    slider->mpHideOnEmpty = outline;
    cUITextScroll* chat = static_cast<cUITextScroll*>(
        mpScreen->getObjectByHashName(GetHashValue32("textScrollChat")));
    if (chat) {
        chat->mAttrTextScroll.mMode = 1;
        chat->setInputMap(1);
        chat->setVisible(true);
        chat->setWrap(true);
        tARGB colour;
        chat->setColour(unknownSetColour(colour, 1.0f, 0.0f, 0.0f, 0.0f));
        chat->mSelectedColour = Unknown6EC;
        chat->mpScrollBar = slider;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onUpdate__24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", updateSkip__24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::updateSkip()
{
    BuddyMan::func_unknownInstance()->func_00262768(1, 0xA, 0, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onWidgetCreate__24cFEStateReadMessagePopupP8cUIThing);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::onWidgetCreate(cUIThing* widget)
{
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onWidgetEvent__24cFEStateReadMessagePopupP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONPREV:
        mpParentState->onPopupEvent(this, 0x14);
        break;
    case cUIState::kONNEXT:
        func_001A9090(0, Unknown6D0, "", false, 0, 0x3F);
        static_cast<cKeyboardPopup*>(Unknown69C)->meType = 0;
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeQuickKeyRow(true);
        static_cast<cKeyboardPopup*>(Unknown69C)->mbReferEventsToParent = 1;
        break;
    case cUIState::kONKEYBOARDEND: {
        func_001A7ED8(static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
        BuddyMan* buddy = BuddyMan::func_unknownInstance();
        buddy->func_00262690(Unknown6D0, static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
        func_001A81F0();
        break;
    }
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    case cUIState::kONOPTION:
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onWidgetMenu__24cFEStateReadMessagePopupP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateReadMessagePopup::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (event == cUIMenu::kSCROLLUPDATE) {
        Unknown6D4 = item;
        func_001A81F0();
        return cUIThing::kDONOTHING;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A8E40__24cFEStateReadMessagePopupiPv);
#ifdef SKIP_ASM
int cFEStateReadMessagePopup::func_001A8E40(int event, void* data)
{
    if (event == 0x109) {
        func_001A7F78();
        func_001A81F0();
        return 0;
    }
    return cFEStateNet::func_001A8E40(event, data);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onGainTransition__24cFEStateReadMessagePopupb);
#ifdef SKIP_ASM
bool cFEStateReadMessagePopup::onGainTransition(bool firstTime)
{
    updateSkip();
    func_001A7F78();
    func_001A81F0();
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A7DD8__24cFEStateReadMessagePopupPC15cPrivateMessage);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::func_001A7DD8(const cPrivateMessage* message)
{
    while (Unknown6D8.size() > 30) {
        const cPrivateMessage* oldest = Unknown6D8.front();
        if (oldest) {
            Unknown6D8.erase(Unknown6D8.begin());
            delete oldest;
        }
    }
    Unknown6D8.push_back(message);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A7ED8__24cFEStateReadMessagePopupPCc);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::func_001A7ED8(const char* text)
{
    func_001A7DD8(new ("cPrivateMessage", 0x20000000, 0) cPrivateMessage(
        LobbyMan::mLobbyMan->Unknown80, text, ""));
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A7F78__24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::func_001A7F78()
{
    for (int i = 0; i < BuddyMan::func_unknownInstance()->func_00262938(); i++) {
        cPrivateMessage* message = BuddyMan::func_unknownInstance()->func_00263630(i);
        if (message && strcasecmp(message->Unknown00, Unknown6D0) == 0) {
            func_001A7DD8(new ("cPrivateMessage", 0x20000000, 0) cPrivateMessage(*message));
        }
    }
    for (int i2 = BuddyMan::func_unknownInstance()->func_00262938() - 1; i2 >= 0; i2--) {
        cPrivateMessage* message = BuddyMan::func_unknownInstance()->func_00263630(i2);
        if (message && strcasecmp(message->Unknown00, Unknown6D0) == 0) {
            BuddyMan::func_unknownInstance()->func_002635A8(i2);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A81F0__24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::func_001A81F0()
{
    if (mpScreen) {
        cUIText* from = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextFromX")));
        if (from && Unknown6D8.size() != 0) {
            unsigned short text[128];
            const cPrivateMessage* first = Unknown6D8.front();
            const char* sender = Unknown6D0;
            sprintf(text, SSXApp->getFELocale()->getString("kT_POPUP242PlayerID"), sender,
                    static_cast<const char*>(first->Unknown08), "");
            from->setUnicodeString(text);
            from->setVisible(true);
        }
        cUITextScroll* chat = static_cast<cUITextScroll*>(
            mpScreen->getObjectByHashName(GetHashValue32("textScrollChat")));
        if (chat) {
            unsigned short lineSize = chat->mLineSize;
            unsigned short selected = chat->mSelectedIndex;
            unsigned short offset = chat->mLinesOffset;
            chat->clearBuffer();
            for (unsigned int i = 0; i < Unknown6D8.size(); i++) {
                char line[256];
                const cPrivateMessage* message = Unknown6D8[i];
                strcpy(line, message->Unknown00);
                strcat(line, ": ");
                strcat(line, message->Unknown04);
                chat->addAsciiString(line);
            }
            func_001A83D8(chat, 0x28, 8, lineSize, selected, offset, Unknown6E8, 0);
            Unknown6E8 = 0;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", func_001A83D8__FP13cUITextScrolliiiiiii);
#ifdef SKIP_ASM
// Keeps the view where it was, or at the end when it was there (or always on the first time).
void func_001A83D8(cUITextScroll* scroll, int width, int numLines, int oldLineSize,
                   int oldSelected, int oldOffset, int first, int step)
{
    if (scroll) {
        bool atEnd = oldLineSize == oldSelected + 1 || first;
        bool atTop = oldSelected == 0;
        int removed = 0;
        int extra = scroll->mLineSize - width;
        if (extra > 0 && step) {
            for (removed = extra; removed != 0; removed--) {
                scroll->deleteLineByIndex(0);
            }
            removed = extra;
        }
        if (atEnd) {
            if (static_cast<unsigned int>(numLines) >= scroll->mLineSize) {
                scroll->mLinesOffset = 0;
            } else {
                scroll->mLinesOffset = scroll->mLineSize - numLines;
            }
            scroll->mSelectedIndex = scroll->mLineSize - 1;
        } else if (atTop) {
            scroll->mLinesOffset = 0;
            scroll->mSelectedIndex = 0;
        } else {
            int offset = oldOffset - removed;
            int selected = oldSelected - removed;
            if (selected <= 0) {
                scroll->mSelectedIndex = 0;
                scroll->mLinesOffset = 0;
            } else {
                if (offset <= 0) {
                    scroll->mLinesOffset = 0;
                } else {
                    scroll->mLinesOffset = offset;
                }
                scroll->mSelectedIndex = selected;
            }
        }
    }
}
#endif

INCLUDE_RODATA("fe/festatenetmessenger", D_004619A0);

INCLUDE_RODATA("fe/festatenetmessenger", D_004619B8);

INCLUDE_RODATA("fe/festatenetmessenger", D_004619C8);

INCLUDE_RODATA("fe/festatenetmessenger", D_004619D8);

INCLUDE_RODATA("fe/festatenetmessenger", D_004619E8);

INCLUDE_RODATA("fe/festatenetmessenger", D_004619F8);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461A08);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461A18);

INCLUDE_RODATA("fe/festatenetmessenger", D_00461A28);

