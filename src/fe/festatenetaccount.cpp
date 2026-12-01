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

INCLUDE_ASM("fe/festatenetaccount", __20cFEStateNetMessengerP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateNetMessenger::cFEStateNetMessenger(cUIEngine* engine, cUIState* parentState) : cFEStateNet(engine, parentState), Unknown6DC(0)
{
    Unknown6F4 = 0;
    Unknown6F8 = -1;
    setHashName(0x46);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", updateSkip__20cFEStateNetMessenger);
#ifdef SKIP_ASM
void cFEStateNetMessenger::updateSkip()
{
    BuddyMan::func_unknownInstance()->func_00262768(1, 0xA, 0, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", _$_20cFEStateNetMessenger);
#ifdef SKIP_ASM
cFEStateNetMessenger::~cFEStateNetMessenger()
{
    static_cast<cFEStateNet*>(mpParentState)->updateSkip();
    func_001A5450();
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onCreateScreen__20cFEStateNetMessenger);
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

INCLUDE_ASM("fe/festatenetaccount", onUpdate__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Refreshes the buddy list once a second.
void cFEStateNetMessenger::onUpdate()
{
    int frame = TheAppMan->TimerTick;
    if (static_cast<unsigned int>(frame - Unknown6DC - 1) < 59) {
        cFEStateNet::onUpdate();
    } else {
        Unknown6DC = frame;
        func_001A6978();
        cFEStateNet::onUpdate();
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001DE868__20cFEStateNetMessengerP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetMessenger::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->func_001DA528(5);
    help->muiScreenName = GetHashValue32("kT_BTNEAMessenger");
    help->func_001DA530(0, GetHashValue32("kT_HELP279BuddiesOnline"));
    help->func_001DA530(1, GetHashValue32("kT_HELP279ReadMessages"));
    help->func_001DA530(2, GetHashValue32("kT_HELP279StoreBuddies"));
    help->func_001DA510(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->func_001DA510(1, GetHashValue32("kT_HELP279SelectBuddy"), 0);
    help->func_001DA510(2, GetHashValue32("kT_HELP279FindUser"), 2);
    help->func_001DA510(3, GetHashValue32("kT_HELPCmnPrevious"), 1);
    help->func_001DA510(4, GetHashValue32("kT_POPUPCMNNextChallenge"), 6);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onInputBegin__20cFEStateNetMessengerP8cUIInput);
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

INCLUDE_ASM("fe/festatenetaccount", onWidgetCreate__20cFEStateNetMessengerP8cUIThing);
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
        widget->setOrientation(1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetMenu__20cFEStateNetMessengerP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateNetMessenger::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (event == 4) {
        Unknown6F4 = item;
        func_001A6978();
        return 0;
    }
    return 0x101;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetEvent__20cFEStateNetMessengerP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateNetMessenger::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case 6:
        mpParentState->onPopupEvent(this, 0x14);
        break;
    case 8:
        func_001A9150(0, GetHashValue32("kT_231FindPlayer"), "", false, 1, 0x10);
        static_cast<cKeyboardPopup*>(Unknown69C)->mbReferEventsToParent = 1;
        static_cast<cKeyboardPopup*>(Unknown69C)->mbDisableForFirst = true;
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(static_cast<eScreenFullKeyboard>(0x35), false,
                                                                eKeyStateType_Both);
        break;
    case 5: {
        int index = widget->mMiscData;
        if (index >= 0) {
            const char* name = BuddyMan::func_unknownInstance()->func_002625C8(index);
            if (name) {
                func_001A9890(name);
                func_001AB370(func_001A98B0(), 0);
            }
        }
        break;
    }
    case 0xD:
        func_001A4750();
        break;
    case 1:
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
    case 2:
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

INCLUDE_ASM("fe/festatenetaccount", func_001A4670__20cFEStateNetMessengeri);
#ifdef SKIP_ASM
int cFEStateNetMessenger::func_001A4670(int index)
{
    if (!BuddyMan::func_unknownInstance()->func_00262400(index)) {
        return !BuddyMan::func_unknownInstance()->func_00263338(index) ? 1 : 2;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A4740__20cFEStateNetMessengeri);
#ifdef SKIP_ASM
int cFEStateNetMessenger::func_001A4740(int index)
{
    return Unknown6F4 + index;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A4750__20cFEStateNetMessenger);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A4810__20cFEStateNetMessengerPCc);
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
        D_004A3028->func_0025E6D0(name);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A4928__20cFEStateNetMessengerP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetMessenger::func_001A4928(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        if (strcasecmp(D_004A3028->Unknown80, Unknown6D0) != 0) {
            func_001A9890(Unknown6D0);
            func_001AB370(func_001A98B0(), 0);
        }
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A49A0__20cFEStateNetMessengerP8cUIStateUi);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A4B20__20cFEStateNetMessengerP8cUIStateUi);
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

INCLUDE_ASM("fe/festatenetaccount", onPopupEvent__20cFEStateNetMessengerP8cUIStateUi);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A4CE8__20cFEStateNetMessengerP17tUnknownUserReply);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A4D90__20cFEStateNetMessenger);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A4E28__20cFEStateNetMessengerP17tUnknownUserReply);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A4FB0__20cFEStateNetMessengeriP17tUnknownUserReply);
#ifdef SKIP_ASM
int cFEStateNetMessenger::func_001A4FB0(int event, tUnknownUserReply* reply)
{
    if (mHasPopup) {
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

INCLUDE_ASM("fe/festatenetaccount", func_001A8E40__20cFEStateNetMessengeriPv);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A5128__20cFEStateNetMessengerii);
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
            t3Vector at = position;
            float rows = selected;
            float step = (size.y + -15.0f) / count;
            at.x += -2.0f;
            at.y += rows * step;
            button->setPosition(at);
            button->setVisible(true);
            bar->setVisible(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A52B0__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Picks the buddy to select: the first of Unknown0BC, or else the sender of the first message.
void cFEStateNetMessenger::func_001A52B0()
{
    const cBXString* name;
    if (BuddyMan::func_unknownInstance()->Unknown0BC.size() != 0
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

INCLUDE_ASM("fe/festatenetaccount", func_001A5450__20cFEStateNetMessenger);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A54D8__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Adds the buddies that aren't listed yet.
void cFEStateNetMessenger::func_001A54D8()
{
    if (BuddyMan::func_unknownInstance()->UnknownE8) {
        for (int i = 0; i < BuddyMan::func_unknownInstance()->func_00262598(); i++) {
            const char* name = BuddyMan::func_unknownInstance()->func_002625C8(i);
            if (name && BuddyMan::func_unknownInstance()->func_00262438(name) && !func_001A56D0(name)) {
                Unknown6E4.push_back(new ("cBXString", 0x20000000, 0) cBXString(name));
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A56D0__20cFEStateNetMessengerPCc);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A5768__20cFEStateNetMessengerPCc);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A5800__20cFEStateNetMessengerRC9cBXString);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A5898__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Rebuilds the listed names: the buddies in Unknown0BC first, then the others by their two flags.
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
    for (int n = 0; n < static_cast<int>(BuddyMan::func_unknownInstance()->Unknown0BC.size()); n++) {
        const cBXString* entry = BuddyMan::func_unknownInstance()->func_00263308(n);
        if (entry && BuddyMan::func_unknownInstance()->func_00262468(*entry) >= 0) {
            Unknown6E4.push_back(new ("cBXString", 0x20000000, 0) cBXString(*entry));
        }
    }
    for (i = 0; i < count; i++) {
        const char* name = BuddyMan::func_unknownInstance()->func_002625C8(i);
        if (name && name[0xA7] && !BuddyMan::func_unknownInstance()->func_00263128(name)
            && !BuddyMan::func_unknownInstance()->func_00262400(i)) {
            Unknown6E4.push_back(new ("cBXString", 0x20000000, 0) cBXString(name));
        }
    }
    for (i = 0; i < count; i++) {
        const char* name = BuddyMan::func_unknownInstance()->func_002625C8(i);
        if (name && BuddyMan::func_unknownInstance()->func_00262400(i)
            && !BuddyMan::func_unknownInstance()->func_00263128(name)) {
            Unknown6E4.push_back(new ("cBXString", 0x20000000, 0) cBXString(name));
        }
    }
    for (i = 0; i < count; i++) {
        const char* name = BuddyMan::func_unknownInstance()->func_002625C8(i);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A5FB8__20cFEStateNetMessengeri);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A6070__20cFEStateNetMessengeri);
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
    const char* name = BuddyMan::func_unknownInstance()->func_002625C8(buddy);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A63C8__20cFEStateNetMessengerii);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A6618__20cFEStateNetMessengeriPCci);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A66A8__20cFEStateNetMessengerib);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A6978__20cFEStateNetMessenger);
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
        for (row = 0; offset < Unknown6E4.size();) {
            cBXString* name = Unknown6E4[offset];
            int index = BuddyMan::func_unknownInstance()->func_002624F8(name);
            if (index < 0) {
                func_001A71B0(row, 0, -1);
            } else {
                shown++;
                func_001A71B0(row, BuddyMan::func_unknownInstance()->func_002625C8(index), index);
                func_001A66A8(row, false);
            }
            row++;
            if (row >= 15) {
                break;
            }
            offset++;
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

INCLUDE_ASM("fe/festatenetaccount", func_001A6C40__20cFEStateNetMessengeri);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A6CA0__20cFEStateNetMessenger);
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
            } else if (BuddyMan::func_unknownInstance()->Unknown0BC.size() != 0) {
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

INCLUDE_ASM("fe/festatenetaccount", func_001A6E70__20cFEStateNetMessenger);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A6F70__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Calls func_00261EF8 for each flagged buddy that is in neither of the two name lists.
void cFEStateNetMessenger::func_001A6F70()
{
    int count = BuddyMan::func_unknownInstance()->func_00262598();
    for (int i = 0; i < count; i++) {
        const char* name = BuddyMan::func_unknownInstance()->func_002625C8(i);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A71B0__20cFEStateNetMessengeriPCci);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A7390__20cFEStateNetMessengerPCcb);

INCLUDE_ASM("fe/festatenetaccount", __24cFEStateReadMessagePopupP9cUIEngineP8cUIStatePCc);
#ifdef SKIP_ASM
cFEStateReadMessagePopup::cFEStateReadMessagePopup(cUIEngine* engine, cUIState* parentState, const char* name)
    : cFEStateNet(engine, parentState), Unknown6D0(name), Unknown6D4(0)
{
    Unknown6E8 = 1;
    setHashName(0x49);
    Unknown6EC = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", _$_24cFEStateReadMessagePopup);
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

INCLUDE_ASM("fe/festatenetaccount", onCreateScreen__24cFEStateReadMessagePopup);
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
    slider->setOrientation(1);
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

INCLUDE_ASM("fe/festatenetaccount", onUpdate__24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetaccount", updateSkip__24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::updateSkip()
{
    BuddyMan::func_unknownInstance()->func_00262768(1, 0xA, 0, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetCreate__24cFEStateReadMessagePopupP8cUIThing);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::onWidgetCreate(cUIThing* widget)
{
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetEvent__24cFEStateReadMessagePopupP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case 6:
        mpParentState->onPopupEvent(this, 0x14);
        break;
    case 5:
        func_001A9090(0, Unknown6D0, "", false, 0, 0x3F);
        static_cast<cKeyboardPopup*>(Unknown69C)->meType = 0;
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeQuickKeyRow(true);
        static_cast<cKeyboardPopup*>(Unknown69C)->mbReferEventsToParent = 1;
        break;
    case 0xD: {
        func_001A7ED8(static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
        BuddyMan* buddy = BuddyMan::func_unknownInstance();
        buddy->func_00262690(Unknown6D0, static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
        func_001A81F0();
        break;
    }
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    case 7:
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetMenu__24cFEStateReadMessagePopupP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateReadMessagePopup::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (event == 4) {
        Unknown6D4 = item;
        func_001A81F0();
        return 0;
    }
    return 0x101;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A8E40__24cFEStateReadMessagePopupiPv);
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

INCLUDE_ASM("fe/festatenetaccount", onGainTransition__24cFEStateReadMessagePopupb);
#ifdef SKIP_ASM
bool cFEStateReadMessagePopup::onGainTransition(bool firstTime)
{
    updateSkip();
    func_001A7F78();
    func_001A81F0();
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A7DD8__24cFEStateReadMessagePopupPC15cPrivateMessage);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A7ED8__24cFEStateReadMessagePopupPCc);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::func_001A7ED8(const char* text)
{
    func_001A7DD8(new ("cPrivateMessage", 0x20000000, 0) cPrivateMessage(
        D_004A3028->Unknown80, text, ""));
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A7F78__24cFEStateReadMessagePopup);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A81F0__24cFEStateReadMessagePopup);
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

INCLUDE_ASM("fe/festatenetaccount", func_001A83D8__FP13cUITextScrolliiiiiii);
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
            int selected = oldSelected - removed;
            int offset = oldOffset - removed;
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

INCLUDE_ASM("fe/festatenetaccount", __11cFEStateNetP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateNet::cFEStateNet(cUIEngine* engine, cUIState* parentState)
    : cUIState(engine, parentState), Unknown48(0), Unknown4C(0), Unknown50(0), Unknown54(0), Unknown58(0),
      Unknown69C(0), mPopup(0), Unknown6A4(0), Unknown6A8(1), Unknown6AC(0), Unknown6B0(0), Unknown6B4(0),
      Unknown6B8(0), Unknown6BC(2), Unknown6C0(" "), Unknown6C4(0)
{
    mUserNum = 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", _$_11cFEStateNet);
#ifdef SKIP_ASM
cFEStateNet::~cFEStateNet()
{
    while (!Unknown6C8.empty()) {
        const online::Event* event = Unknown6C8.front();
        Unknown6C8.pop_front();
        delete event;
    }
    if (Unknown6B8) {
        delete[] Unknown6B8;
        Unknown6B8 = 0;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A86E8__Fi);
#ifdef SKIP_ASM
void func_001A86E8(int path)
{
    D_004A1A70 = path;
    if (path == 0) {
        if (D_004A3328 && D_004A3328->func_00261460()) {
            if (!D_004A3328) {
                BuddyMan::func_00260F80();
            }
            if (!D_004A3328->func_00261460()) {
                D_004A3328->func_002613C8();
            }
            if (!D_004A3328) {
                D_004A3028->func_0025B800();
            }
            D_004A3328->func_00261408();
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onCreateScreen__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::onCreateScreen()
{
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onUpdate__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::onUpdate()
{
    func_001AAB68();
    func_001AA9B0();
    cUIState::onUpdate();
    cFEStateNet::handleEvent(0x114, 0);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onGainFocus__11cFEStateNetP8cUIState);
#ifdef SKIP_ASM
void cFEStateNet::onGainFocus(cUIState* state)
{
    updateSkip();
    cUIState::onGainFocus(state);
    Unknown48 = 1;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onGainTransition__11cFEStateNetb);
#ifdef SKIP_ASM
bool cFEStateNet::onGainTransition(bool firstTime)
{
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", updateSkip__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::updateSkip()
{
    if (func_001DE870()) {
        if (!D_004A3328) {
            BuddyMan::func_00260F80();
        }
        if (!D_004A3328->func_00261460()) {
            D_004A3328->func_002613C8();
        }
        if (!D_004A3328) {
            D_004A3028->func_0025B800();
        }
        D_004A3328->func_00262768(1, 0, 0, 0, 0);
    } else {
        if (!D_004A3328) {
            BuddyMan::func_00260F80();
        }
        if (!D_004A3328->func_00261460()) {
            D_004A3328->func_002613C8();
        }
        if (!D_004A3328) {
            D_004A3028->func_0025B800();
        }
        D_004A3328->func_00262768(0, 1, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetEvent__11cFEStateNetP8cUIThingUi);
#ifdef SKIP_ASM
// Event 7 opens the help popup.
void cFEStateNet::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget && event == 7) {
        cFEStateNetHelpPopup* help = new ("cFEStateNetHelpPopup", 0x100, 0) cFEStateNetHelpPopup(mpEngine, this);
        help->mbReferEventsToParent = 1;
        func_001DE868(help);
        mpEngine->getStateStack()->pushPopup(help);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A89B0__11cFEStateNetP8cUIState);
#ifdef SKIP_ASM
// While online, a screen pushed after the connection dropped is deleted and the popup shown instead.
cUIState* cFEStateNet::func_001A89B0(cUIState* state)
{
    if (Unknown6A8 && state->getHashName() != 0x31 && state->getHashName() != 0x33 && state->getHashName() != 0x4D
        && state->getHashName() != 0x4E && D_004A3028->Unknown00 == 0) {
        delete state;
        func_001A9930();
        return 0;
    }
    return state;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A8A40__11cFEStateNetP8cUIState);
#ifdef SKIP_ASM
bool cFEStateNet::func_001A8A40(cUIState* popup)
{
    if (mpParentState) {
        return static_cast<cFEStateNet*>(mpParentState)->func_001A8A40(popup);
    }
    cUIState* next = func_001A89B0(popup);
    if (next) {
        int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, static_cast<cUIThread::tType>(1));
        }
        mpEngine->getStateStack()->pushCheck(next);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A8AE8__11cFEStateNetPQ26online5Event);
#ifdef SKIP_ASM
// Keeps a copy of an event until the screen can process it.
void cFEStateNet::func_001A8AE8(online::Event* event)
{
    if (event) {
        online::Event* copy = event->clone();
        if (copy) {
            Unknown6C8.push_back(copy);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", handleEvent__11cFEStateNetiPv);
#ifdef SKIP_ASM
// The online events (0xC8-0x116) are held back until the screen is processing events.
int cFEStateNet::handleEvent(int event, void* data)
{
    if (static_cast<unsigned int>(event - 0xC8) < 0x4F) {
        if (static_cast<unsigned int>(event - 0x115) < 2 || Unknown6B4) {
            if (event == 0x115 && D_004A3328) {
                D_004A3328->func_00261058();
                D_004A3328->func_00261408();
            }
            if (func_001DE8A8()) {
                if (static_cast<unsigned int>(event - 0x115) < 2) {
                    func_001A8E40(static_cast<online::Event*>(data)->Type, data);
                } else {
                    func_001A8E40(0x115, 0);
                }
                Unknown6B4 = 0;
            } else {
                Unknown6B4 = 1;
            }
            return 1;
        }
        if (event != 0x114) {
            func_001A8AE8(static_cast<online::Event*>(data));
        }
        if (!Unknown6C8.empty()) {
            if (!func_001DE8A8()) {
                return 0;
            }
            if (mHasPopup && mPopup) {
                cPopupInfo* info = &mPopup->info;
                if (info && info->mbDeferEventsFlag) {
                    return 0;
                }
            }
            while (!Unknown6C8.empty()) {
                const online::Event* next = Unknown6C8.front();
                Unknown6C8.pop_front();
                func_001A8E40(next->Type, const_cast<online::Event*>(next));
                switch (next->Type) {
                case 0xEC:
                    cAudioInterface::bxAudio()->func_00294F78(7);
                case 0xED:
                case 0xEF:
                case 0xF1:
                case 0x112:
                case 0x113:
                    func_001AAB68();
                    break;
                case 0x109:
                    cAudioInterface::bxAudio()->func_00294F78(8);
                    func_001AAB68();
                    break;
                }
                delete next;
            }
        }
    } else {
        func_001A8E40(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A8E40__11cFEStateNetiPv);
#ifdef SKIP_ASM
int cFEStateNet::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0x115:
    case 0x116:
        func_001A9930();
        break;
    case 0xDC:
        if (!D_004A3028->func_0025DA90()) {
            func_001A8A40(new ("cFEStateLobbyMenu", 0, 0) cFEStateLobbyMenu(mpEngine));
        }
        break;
    case 0xEF:
        func_001A8A40(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        break;
    case 0x102:
        if (static_cast<tUnknownNetErrorReply*>(data)->Unknown08 == 'time') {
            func_001A8F98();
        } else {
            cScreenPopup* popup = createPopup();
            func_001A9CC0(popup, this, data);
            func_001A9BC0(popup);
        }
        break;
    case 0xDD:
    case 0xDE:
    case 0xE0:
    case 0xE1:
        if (mpParentState) {
            mpParentState->handleEvent(event, data);
        }
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A8F98__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::func_001A8F98()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(1);
    popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
    popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNNetInterrupted"));
    popup->info.miMiscData = 0x83E;
    popup->info.setLayerOffset(6);
    func_001A9BC0(popup);
    if (!D_004A3328) {
        BuddyMan::func_00260F80();
    }
    if (!D_004A3328->func_00261460()) {
        D_004A3328->func_002613C8();
    }
    if (!D_004A3328) {
        D_004A3028->func_0025B800();
    }
    D_004A3328->func_00261408();
    D_004A3028->func_0025B800();
    func_002636F0(func_002591B8(), 0);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9090__11cFEStateNetP7cUITextPCcT2bii);
#ifdef SKIP_ASM
void cFEStateNet::func_001A9090(cUIText* target, const char* title, const char* input, bool password, int miscData,
                                int maxChars)
{
    func_001A91B0(target, password, miscData, maxChars);
    static_cast<cKeyboardPopup*>(Unknown69C)->setStatic(title);
    static_cast<cKeyboardPopup*>(Unknown69C)->setInputText(input);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A90F0__11cFEStateNetP7cUITextPCUsPCcbii);
#ifdef SKIP_ASM
void cFEStateNet::func_001A90F0(cUIText* target, const unsigned short* title, const char* input, bool password, int miscData,
                                int maxChars)
{
    func_001A91B0(target, password, miscData, maxChars);
    static_cast<cKeyboardPopup*>(Unknown69C)->setStatic(title);
    static_cast<cKeyboardPopup*>(Unknown69C)->setInputText(input);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9150__11cFEStateNetP7cUITextUiPCcbii);
#ifdef SKIP_ASM
void cFEStateNet::func_001A9150(cUIText* target, unsigned int titleID, const char* input, bool password, int miscData,
                                int maxChars)
{
    func_001A91B0(target, password, miscData, maxChars);
    static_cast<cKeyboardPopup*>(Unknown69C)->setStatic(titleID);
    static_cast<cKeyboardPopup*>(Unknown69C)->setInputText(input);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A91B0__11cFEStateNetP7cUITextbii);
#ifdef SKIP_ASM
void cFEStateNet::func_001A91B0(cUIText* target, bool password, int miscData, int maxChars)
{
    cKeyboardPopup* keyboard = new ("cKeyboardPopup", 0x100, 0) cKeyboardPopup(mpEngine, this, password, 0xF);
    Unknown69C = keyboard;
    mpScreen->getEngine()->getStateStack()->pushPopup(keyboard);
    Unknown69C->miMiscData = miscData;
    static_cast<cKeyboardPopup*>(Unknown69C)->setMaxCharacters(maxChars);
    Unknown6A4 = target;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9268__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x833: on event 0xF, closes it and opens the online character select.
void cFEStateNet::func_001A9268(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        func_001A93D0(state, 0xF);
        func_001A8A40(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
    } else {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A92D8__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x834.
void cFEStateNet::func_001A92D8(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0x15:
        Unknown6BC = 2;
        func_001A93D0(state, 0x15);
        break;
    case 0xF:
        Unknown6BC = 0;
        func_001A93D0(state, 0xF);
        break;
    case 0x16:
        updateSkip();
        if (Unknown6BC == 0) {
            mpParentState->onPopupEvent(this, 0xF);
        }
        func_001A93D0(state, 0x16);
        break;
    default:
        func_001A93D0(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A93D0__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// The default popup handling: most answers close the popup; 0x16 forgets it when it is the state's own.
void cFEStateNet::func_001A93D0(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x14:
        mpEngine->getStateStack()->pop(1);
        break;
    case 0x16:
        if (state == mPopup) {
            mPopup = 0;
        }
        break;
    case 0x13:
    case 0x15:
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9438__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x832: on 0x16, goes to the login screen.
void cFEStateNet::func_001A9438(cUIState* state, unsigned int event)
{
    if (event == 0x16) {
        updateSkip();
        func_001A8A40(new ("cFEStateLogin MemoryCard", 0, 0) cFEStateLogin(mpEngine));
        func_001A93D0(state, 0x16);
    } else {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A94D8__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::func_001A94D8() {}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A94E0__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// The stored popup (Unknown69C): on 0x16 it is skipped and forgotten.
void cFEStateNet::func_001A94E0(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0x15:
        func_001A93D0(state, 0x15);
        break;
    case 0x16:
        updateSkip();
        Unknown69C = 0;
        func_001A93D0(state, 0x16);
        break;
    default:
        func_001A93D0(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9578__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x837: on 0xF or 0x14, closes it and moves on to the chat room (when in a lobby room) or the online main menu.
void cFEStateNet::func_001A9578(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        func_001A93D0(state, event);
        cUIState* next;
        if (D_004A3028->func_0025DA90() && D_004A4E88 == 0) {
            next = new ("cFEStateChatRoom", 0, 0) cFEStateChatRoom(mpEngine);
        } else {
            next = new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine);
        }
        func_001A8A40(next);
    } else {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9638__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNet::func_001A9638(cUIState* state, unsigned int event)
{
    if (event != 0xF && event != 0x14) {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9668__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x83D: drops back and opens the login screen.
void cFEStateNet::func_001A9668(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        func_001A93D0(state, event);
        mpEngine->getStateStack()->func_0039F698();
        Unknown58 = 1;
        mpEngine->getStateStack()->getCurrentState()->setPendingDelete(true);
        func_001A8A40(new ("cFEStateLogin", 0, 0) cFEStateLogin(mpEngine));
        Unknown6AC = 0;
    } else {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9710__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x83E: drops back and opens the network configuration.
void cFEStateNet::func_001A9710(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        func_001A93D0(state, event);
        mpEngine->getStateStack()->func_0039F698();
        Unknown58 = 1;
        mpEngine->getStateStack()->getCurrentState()->setPendingDelete(true);
        func_001A8A40(new ("cFEStateNetConfig", 0, 0) cFEStateNetConfig(mpEngine));
        Unknown6AC = 0;
    } else {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onPopupEvent__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNet::onPopupEvent(cUIState* state, unsigned int event)
{
    if (state == Unknown69C) {
        func_001A94E0(state, event);
        return;
    }
    switch (state->miMiscData) {
    case 0x832:
        func_001A9438(state, event);
        break;
    case 0x833:
        func_001A9268(state, event);
        break;
    case 0x834:
        func_001A92D8(state, event);
        break;
    case 0x837:
        func_001A9578(state, event);
        break;
    case 0x836:
        func_001A9638(state, event);
        break;
    case 0x83D:
        func_001A9668(state, event);
        break;
    case 0x83E:
        func_001A9710(state, event);
        break;
    default:
        func_001A93D0(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9890__11cFEStateNetPCc);
#ifdef SKIP_ASM
void cFEStateNet::func_001A9890(const char* text)
{
    Unknown6C0 = text;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A98B0__11cFEStateNet);
#ifdef SKIP_ASM
const char* cFEStateNet::func_001A98B0()
{
    return Unknown6C0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A98B8__11cFEStateNetPCc);
#ifdef SKIP_ASM
void cFEStateNet::func_001A98B8(const char* text)
{
    int length = strlen(text);
    for (int i = 0; i < length && i < 0x3F; i++) {
        Unknown05C[i] = '*';
    }
    if (length == 0) {
        Unknown05C[0] = ' ';
        length = 1;
    }
    Unknown05C[length] = '\0';
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9930__11cFEStateNet);
#ifdef SKIP_ASM
// Drops back and shows the connection-lost popup, once.
void cFEStateNet::func_001A9930()
{
    if (!Unknown6AC) {
        Unknown6AC = 1;
        mpEngine->getStateStack()->func_0039F698();
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.mbDeferEventsFlag = true;
        popup->info.setReceivePrevCommand(false);
        popup->info.setLayerOffset(6);
        if (*func_002591B8() == 0) {
            popup->info.miMiscData = 0x83E;
            popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNNetInterrupted"));
        } else {
            popup->info.miMiscData = 0x83D;
            popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNDisconnected"));
        }
        func_001A9BC0(popup);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9A18__11cFEStateNetP10cUIListBoxi);
#ifdef SKIP_ASM
// Fills a yes/no list box.
void cFEStateNet::func_001A9A18(cUIListBox* list, int no)
{
    list->mAttr.mOrientation = 0;
    list->mAttr.mWrap = 1;
    list->addEntryByStringID(GetHashValue32("kT_CMNYes"), reinterpret_cast<void*>(1));
    list->addEntryByStringID(GetHashValue32("kT_CMNNo"), 0);
    list->setCurrentEntryByIndex(!no);
    list->setVisible(true);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9AB8__11cFEStateNetP10cUIListBoxi);
#ifdef SKIP_ASM
// Fills an on/off list box.
void cFEStateNet::func_001A9AB8(cUIListBox* list, int off)
{
    list->mAttr.mOrientation = 0;
    list->mAttr.mWrap = 1;
    list->addEntryByStringID(GetHashValue32("kT_CMNOn"), reinterpret_cast<void*>(1));
    list->addEntryByStringID(GetHashValue32("kT_CMNOff"), 0);
    list->setCurrentEntryByIndex(!off);
    list->setVisible(true);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9B58__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::func_001A9B58()
{
    cFEStateNetMessenger* messenger = new ("cFEStateNetMessenger", 0x100, 0) cFEStateNetMessenger(mpEngine, this);
    messenger->miMiscData = 0x833;
    mpScreen->getEngine()->getStateStack()->pushPopup(messenger);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9BC0__11cFEStateNetP12cScreenPopup);
#ifdef SKIP_ASM
void cFEStateNet::func_001A9BC0(cScreenPopup* popup)
{
    cUIState* top = mpScreen->getEngine()->getStateStack()->func_0039FAE8();
    if (popup->mbShowing == 0) {
        if (popup != top) {
            mpScreen->getEngine()->getStateStack()->pushPopup(popup);
        }
    } else {
        popup->setMode(5);
        mPopup->redrawPopup();
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", createPopup__11cFEStateNet);
#ifdef SKIP_ASM
// 88.75%: same code; retail schedules ld ra after lq s0 (docs/problematic_functions.md).
cScreenPopup* cFEStateNet::createPopup()
{
    if (mPopup == 0) {
        mPopup = new ("createPopup", 0x100, 0) cScreenPopup(mpEngine, this);
    } else {
        mPopup->info.clear();
    }
    mPopup->info.mbCenterText = false;
    return mPopup;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9CC0__11cFEStateNetRP12cScreenPopupP8cUIStatePv);

INCLUDE_ASM("fe/festatenetaccount", func_001AA9B0__11cFEStateNet);
#ifdef SKIP_ASM
// Blinks the challenge and message hints: off for the first 31 frames of every 60.
void cFEStateNet::func_001AA9B0()
{
    unsigned int frame = TheAppMan->TimerTick;
    cUIThing* icon = mpScreen->getObjectByHashName(GetHashValue32("IconChallengeHint"));
    if (icon) {
        if (Unknown54) {
            icon->setVisible((frame - Unknown54) % 60 > 30);
        } else {
            icon->setVisible(false);
        }
    }
    cUIThing* count = mpScreen->getObjectByHashName(GetHashValue32("TextMessageCount"));
    icon = mpScreen->getObjectByHashName(GetHashValue32("IconMessageHint"));
    if (icon) {
        if (Unknown50) {
            icon->setVisible((frame - Unknown50) % 60 > 30);
            if (count) {
                count->setVisible((frame - Unknown50) % 60 > 30);
            }
        } else {
            icon->setVisible(false);
            if (count) {
                count->setVisible(false);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AAB68__11cFEStateNet);
#ifdef SKIP_ASM
// Once a second, notes when messages or challenges are waiting and shows the number of messages.
void cFEStateNet::func_001AAB68()
{
    if (mpScreen && func_001DE870()) {
        int frame = TheAppMan->TimerTick;
        if (static_cast<unsigned int>(frame - Unknown4C - 1) >= 59) {
            Unknown4C = frame;
            int messages = BuddyMan::func_unknownInstance()->func_00262938();
            if (Unknown50) {
                if (messages <= 0) {
                    Unknown50 = 0;
                }
            } else if (messages > 0) {
                Unknown50 = frame;
            }
            bool challenged = BuddyMan::func_unknownInstance()->Unknown0BC.size() != 0;
            if (Unknown54) {
                if (!challenged) {
                    Unknown54 = 0;
                }
            } else if (challenged) {
                Unknown54 = frame;
            }
            cUIThing* count = mpScreen->getObjectByHashName(GetHashValue32("TextMessageCount"));
            if (count) {
                if (messages > 0) {
                    count->setVisible(true);
                    char buffer[16];
                    sprintf(buffer, "%d", messages);
                    static_cast<cUIText*>(count)->setAsciiString(buffer);
                } else {
                    count->setVisible(false);
                    static_cast<cUIText*>(count)->setAsciiString(" ");
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AAD50__FP9cUIScreenii);
#ifdef SKIP_ASM
// Colours the "quality<n><a-e>" bars of row no and shows as many as the ping allows.
void func_001AAD50(cUIScreen* screen, int no, int ping)
{
    if (screen) {
        tARGB colour(1.0f, 0.22f, 0.54f, 0.1f);
        int count = 5;
        char name[0x20];
        cUIThing* bars[5];
        for (unsigned char i = 0; i < 5; i++) {
            sprintf(name, "quality%d%c", no + 1, i + 'a');
            cUIThing* bar = screen->getObjectByHashName(GetHashValue32(name));
            if (bar) {
                bars[i] = bar;
            }
        }
        if (ping >= 201 && ping < 300) {
            count = 4;
            colour = tARGB(1.0f, 0.22f, 0.54f, 0.1f);
        } else if (ping >= 301 && ping < 400) {
            count = 3;
            colour = tARGB(1.0f, 0.95f, 0.82f, 0.2f);
        } else if (ping >= 401 && ping < 500) {
            count = 2;
            colour = tARGB(1.0f, 0.95f, 0.82f, 0.2f);
        } else if (ping > 500) {
            count = 1;
            colour = tARGB(1.0f, 0.8f, 0.16f, 0.02f);
        }
        for (int j = 0; j < 5; j++) {
            cUIThing* bar = bars[j];
            if (j < count) {
                bar->setVisible(true);
                bar->setColour(colour);
            } else {
                bar->setVisible(false);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AAF90__11cFEStateNetPC21tUnknownNetErrorReply);
#ifdef SKIP_ASM
// The message for an error event's four-character code.
const unsigned short* cFEStateNet::func_001AAF90(const tUnknownNetErrorReply* reply)
{
    unsigned int hash;
    switch (reply->Unknown08) {
    case '-dif':
        hash = GetHashValue32("kT_POPUP200DifferentPS2");
        break;
    case '-dev':
        hash = GetHashValue32("kT_POPUP200Locate");
        break;
    case '-cfg':
        hash = GetHashValue32("kT_POPUP200NetConfig");
        break;
    case '-ini':
        hash = GetHashValue32("kT_POPUP200HardwareInit");
        break;
    case '-ton':
        hash = GetHashValue32("kT_POPUP200Dialtone");
        break;
    case '-bsy':
        hash = GetHashValue32("kT_POPUP200Busy");
        break;
    case '-con':
        hash = GetHashValue32("kT_POPUP200Connect");
        break;
    case '-ath':
        hash = GetHashValue32("kT_POPUP200PPP");
        break;
    case '-???':
    case '-dns':
    case 'time':
        hash = GetHashValue32("kT_POPUP200ISPFail");
        break;
    default:
        return 0;
    }
    return SSXApp->FELocale->getStringByHash(hash);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AB108__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::func_001AB108()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(0);
    popup->info.mbDeferEventsFlag = false;
    popup->info.miMiscData = 0x836;
    popup->info.setLayerOffset(6);
    popup->info.mtMessage.Data = GetHashValue32("kT_OVRCMNWaitPlayer");
    popup->info.mtMessage.eType = 3;
    popup->info.setReceivePrevCommand(false);
    func_001A9BC0(popup);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AB178__11cFEStateNeti);
#ifdef SKIP_ASM
void cFEStateNet::func_001AB178(int event)
{
    cScreenPopup* popup = createPopup();
    cPopupInfo& info = popup->info;
    info.setPopupType(1);
    info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
    info.miMiscData = 0x835;
    info.setLayerOffset(6);
    info.mbDeferEventsFlag = false;
    switch (event) {
    case 0xF2:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNBadVersion"));
        break;
    case 0xF1:
    case 0x10C:
    case 0x113:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNConnectionLost"));
        break;
    case 0x112:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNNotEstablish"));
        break;
    case 0xF0:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNIgnore"));
        break;
    case 0xED:
        info.setPopupMessage(GetHashValue32("kT_POPUP241DeclineChallenge"));
        break;
    case 0xEE:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNExitedChallenge"));
        break;
    }
    func_001A9BC0(popup);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AB288__11cFEStateNeti);
#ifdef SKIP_ASM
void cFEStateNet::func_001AB288(int event)
{
    cScreenPopup* popup = createPopup();
    cPopupInfo& info = popup->info;
    info.setPopupType(1);
    info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
    info.miMiscData = 0x837;
    info.setLayerOffset(6);
    info.mbDeferEventsFlag = false;
    switch (event) {
    case 0xF1:
    case 0xFA:
    case 0x10C:
    case 0x113:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNConnectionLost"));
        break;
    case 0x112:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNNotEstablish"));
        break;
    case 0xEE:
    case 0xF8:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNExitedChallenge"));
        break;
    }
    func_001A9BC0(popup);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AB370__11cFEStateNetPCci);
#ifdef SKIP_ASM
void cFEStateNet::func_001AB370(const char* name, int unknown)
{
    cScreenPopup* popup = createPopup();
    Unknown6C4 = 1;
    func_001AB478(popup, name, unknown, 0);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AB3D0__11cFEStateNetPCci);
#ifdef SKIP_ASM
// Rebuilds the player-options popup (0x80B or 0x80C) while it is up, keeping the selection.
void cFEStateNet::func_001AB3D0(const char* name, int unknown)
{
    if (mHasPopup && mPopup && Unknown6C4
        && (mPopup->getMiscData() == 0x80B || mPopup->getMiscData() == 0x80C) && mPopup->getMode() < 6) {
        int selected = mPopup->getCurrentlySelected();
        func_001AB478(mPopup, name, unknown, selected);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AB478__11cFEStateNetP12cScreenPopupPCcii);

INCLUDE_ASM("fe/festatenetaccount", func_001ABB30__11cFEStateNetPCcP8cUIStateUi);
#ifdef SKIP_ASM
// Reads the player's messages, or opens a keyboard popup to write one.
void cFEStateNet::func_001ABB30(const char* name, cUIState* popup, unsigned int event)
{
    Unknown6C4 = 0;
    if (!D_004A3328) {
        BuddyMan::func_00260F80();
    }
    if (!D_004A3328->func_00261460()) {
        D_004A3328->func_002613C8();
    }
    if (!D_004A3328) {
        D_004A3028->func_0025B800();
    }
    if (D_004A3328->func_00262A38(name)) {
        cFEStateReadMessagePopup* popup
            = new ("cFEStateReadMessagePopup", 0x100, 0) cFEStateReadMessagePopup(mpEngine, this, name);
        mpScreen->getEngine()->getStateStack()->pushPopup(popup);
    } else {
        func_001A9090(0, name, "", false, 2, 0x3F);
        static_cast<cKeyboardPopup*>(Unknown69C)->meType = 0;
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_SPACE, true,
                                                                eKeyStateType_Both);
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeQuickKeyRow(true);
        static_cast<cKeyboardPopup*>(Unknown69C)->mbReferEventsToParent = 1;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ABC50__11cFEStateNetPCcPi);
#ifdef SKIP_ASM
void cFEStateNet::func_001ABC50(const char* name, int* result)
{
    Unknown6C4 = 0;
    if (!D_004A3328) {
        BuddyMan::func_00260F80();
    }
    if (!D_004A3328->func_00261460()) {
        D_004A3328->func_002613C8();
    }
    if (!D_004A3328) {
        D_004A3028->func_0025B800();
    }
    D_004A3328->func_00261EF8(name, 1, result);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ABCD0__11cFEStateNetPCcP8cUIStateUii);
#ifdef SKIP_ASM
// Challenges name: shows their own challenge if they already sent one, else opens the challenge popup.
void cFEStateNet::func_001ABCD0(const char* name, cUIState* popup, unsigned int event, int unknown)
{
    Unknown6C4 = 0;
    cFEStateNet::onPopupEvent(popup, event);
    if (BuddyMan::func_unknownInstance()->func_00263128(name)) {
        cFEStateChallengeReceivedPopup* received =
            new ("cFEStateChallengeReceivedPopup", 0x100, 0) cFEStateChallengeReceivedPopup(mpEngine, this, name);
        if (unknown) {
            received->miMiscData = 0x834;
        } else {
            received->miMiscData = 0x801;
        }
        mpScreen->mpState->mpEngine->getStateStack()->pushPopup(received);
    } else {
        MEM_fill(&cBERules::mRules, 0, 0x20);
        {
            LobbyMan* lobby = D_004A3028;
            D_004A4E8C = 4;
            cBXString player(name);
            lobby->Unknown98 = player;
        }
        cFEStateChallengePopup* challenge =
            new ("cFEStateChallengePopup", 0x100, 0) cFEStateChallengePopup(mpEngine, this);
        if (unknown) {
            challenge->miMiscData = 0x834;
        } else {
            challenge->miMiscData = 0x800;
        }
        mpScreen->mpState->mpEngine->getStateStack()->pushPopup(challenge);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ABE58__11cFEStateNetPCcPi);
#ifdef SKIP_ASM
void cFEStateNet::func_001ABE58(const char* name, int* result)
{
    Unknown6C4 = 0;
    if (!D_004A3328) {
        BuddyMan::func_00260F80();
    }
    if (!D_004A3328->func_00261460()) {
        D_004A3328->func_002613C8();
    }
    if (!D_004A3328) {
        D_004A3028->func_0025B800();
    }
    D_004A3328->func_00261EF8(name, 0, result);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ABED8__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::func_001ABED8()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(1);
    popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
    popup->info.mtMessage.Data = GetHashValue32("kT_POPUP235MaxBuddiesExceeded");
    popup->info.mtMessage.eType = 3;
    popup->info.miMiscData = 0x845;
    popup->info.setLayerOffset(6);
    func_001A9BC0(popup);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", __24cUnknownFEStateNet46B6F8P9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cUnknownFEStateNet46B6F8::cUnknownFEStateNet46B6F8(cUIEngine* engine, cUIState* parentState)
    : cFEStateNet(engine, parentState)
{
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onCreateScreen__24cUnknownFEStateNet46B6F8);
#ifdef SKIP_ASM
void cUnknownFEStateNet46B6F8::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("Blank"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", __21cFEUseExistingAccountP9cUIEngine);
#ifdef SKIP_ASM
cFEUseExistingAccount::cFEUseExistingAccount(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    setHashName(0x35);
    Unknown6D0 = 0;
    mpTextForgotPassword = 0;
    Unknown6A8 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", _$_21cFEUseExistingAccount);
#ifdef SKIP_ASM
cFEUseExistingAccount::~cFEUseExistingAccount()
{
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onCreateScreen__21cFEUseExistingAccount);
#ifdef SKIP_ASM
void cFEUseExistingAccount::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("204use_existing_account"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
    }
    D_004A3028->Unknown48 = "";
    D_004A3028->Unknown4C = "";
    cFEStateNet::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onUpdate__21cFEUseExistingAccount);
#ifdef SKIP_ASM
void cFEUseExistingAccount::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetCreate__21cFEUseExistingAccountP8cUIThing);
#ifdef SKIP_ASM
void cFEUseExistingAccount::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("PairAccountName")) {
        widget->setMiscData(0);
    } else if (widget->getHashName() == GetHashValue32("PairPassword")) {
        widget->setMiscData(1);
    } else if (widget->getHashName() == GetHashValue32("TextForgotPassword")) {
        mpTextForgotPassword = widget;
        widget->setMiscData(2);
        static_cast<cUIText*>(mpTextForgotPassword)->setUseStaticColour(true);
        mpTextForgotPassword->setStatic(true);
    } else if (widget->getHashName() == GetHashValue32("TextForgotAccount")) {
        widget->setMiscData(3);
    } else if (widget->getHashName() == GetHashValue32("EnterAccountName")
        || widget->getHashName() == GetHashValue32("EnterPassword")) {
        static_cast<cUIText*>(widget)->setAsciiString("");
    } else if (widget->getHashName() == GetHashValue32("TextOK")) {
        widget->setMiscData(4);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AC2B8__21cFEUseExistingAccount);
#ifdef SKIP_ASM
bool cFEUseExistingAccount::func_001AC2B8()
{
    if (strlen(D_004A3028->Unknown4C) == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210PasswordMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AC360__21cFEUseExistingAccount);
#ifdef SKIP_ASM
bool cFEUseExistingAccount::func_001AC360()
{
    if (strlen(D_004A3028->Unknown48) == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210AccountNameMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AC408__21cFEUseExistingAccount);
#ifdef SKIP_ASM
bool cFEUseExistingAccount::func_001AC408()
{
    int ok = func_001AC360();
    int result = 0;
    if (ok) {
        int second = func_001AC2B8();
        result = 1;
        if (!second) {
            result = 0;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AC448__21cFEUseExistingAccount);
#ifdef SKIP_ASM
bool cFEUseExistingAccount::func_001AC448()
{
    if (Unknown6DC.length() == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210EmailMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001DE868__21cFEUseExistingAccountP8cUIState);
#ifdef SKIP_ASM
void cFEUseExistingAccount::func_001DE868(cUIState* state)
{
    cFEStateNetHelpPopup* popup = static_cast<cFEStateNetHelpPopup*>(state);
    popup->func_001DA528(3);
    popup->muiScreenName = GetHashValue32("kT_HELP204UseAnotherAccount");
    popup->func_001DA530(0, GetHashValue32("kT_HELP204UseAnotherAccountMessage"));
    popup->func_001DA510(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    popup->func_001DA510(1, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    popup->func_001DA510(2, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetMenu__21cFEUseExistingAccountP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEUseExistingAccount::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (event == 9) {
        return 0x100;
    }
    return 0x101;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetEvent__21cFEUseExistingAccountP8cUIThingUi);
#ifdef SKIP_ASM
void cFEUseExistingAccount::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case 5:
        switch (widget->mMiscData) {
        case 4:
            if (func_001AC408()) {
                cScreenPopup* popup = createPopup();
                popup->info.setPopupType(1);
                popup->info.setPopupMessage(GetHashValue32("kT_POPUP201Verify"));
                popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
                popup->info.miMiscData = 0x80E;
                func_001A9BC0(popup);
                Unknown6D8 = 4;
                D_004A3028->func_0025B6D8(0);
            }
            break;
        case 2:
            if (func_001AC360()) {
                cScreenPopup* popup = createPopup();
                popup->info.setPopupType(0);
                popup->info.mtMessage.Data = GetHashValue32("kT_POPUP204RequestPassword");
                popup->info.mtMessage.eType = 3;
                popup->info.setReceivePrevCommand(false);
                popup->info.miMiscData = 0x812;
                func_001A9BC0(popup);
                Unknown6D8 = 2;
                D_004A3028->func_0025B6D8(0);
            }
            break;
        case 3: {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(-1);
            popup->info.miMaxChars = 0x32;
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP204CheckAccount"));
            popup->info.setEntryBoxTitle(GetHashValue32("kT_210EmailAddress"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
            popup->info.miMiscData = 0x80F;
            func_001A9BC0(popup);
            break;
        }
        case 0: {
            cUIThing* text = mpScreen->getObjectByHashName(GetHashValue32("EnterAccountName"));
            if (text) {
                const char* input = D_004A3028->Unknown48;
                func_001A9150(static_cast<cUIText*>(text), GetHashValue32("kT_204AccountName"),
                              input, false, 6, 0x10);
                static_cast<cKeyboardPopup*>(Unknown69C)->mbDisableForFirst = true;
                static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
                static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(static_cast<eScreenFullKeyboard>(0x35),
                                                                        false, eKeyStateType_Both);
            }
            break;
        }
        case 1: {
            cUIThing* text = mpScreen->getObjectByHashName(GetHashValue32("EnterPassword"));
            if (text) {
                const char* input = D_004A3028->Unknown4C;
                func_001A9150(static_cast<cUIText*>(text), GetHashValue32("kT_210Password"), input,
                              true, 7, 0x10);
                static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(static_cast<eScreenFullKeyboard>(0x35),
                                                                        false, eKeyStateType_Both);
            }
            break;
        }
        }
        break;
    case 6: {
        cFEStateNetAccountMem* account =
            new ("cFEStateNetAccountMem", 0, 0) cFEStateNetAccountMem(mpEngine, this, 0, 0, 0);
        account->miMiscData = 0x832;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    case 0xD:
        func_001ACDD0();
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onPopupEvent__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
void cFEUseExistingAccount::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x80E:
        func_001ACA88(popup, event);
        break;
    case 0x80F:
        func_001AC9C0(popup, event);
        break;
    case 0x82C:
        func_001ACB48(popup, event);
        break;
    case 0x81E:
        func_001ACCD0(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AC9C0__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x80F: on 0xF, takes the typed e-mail address and requests the account.
void cFEUseExistingAccount::func_001AC9C0(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        Unknown6DC = static_cast<const char*>(static_cast<cScreenPopup*>(popup)->mszInputText);
        cScreenPopup* wait = createPopup();
        wait->info.setPopupType(0);
        wait->info.setPopupMessage(GetHashValue32("kT_POPUP204RequestAccount"));
        wait->info.miMiscData = 0x810;
        wait->info.setReceivePrevCommand(false);
        func_001A9BC0(wait);
        if (func_001AC448()) {
            Unknown6D8 = 3;
            D_004A3028->func_0025B6D8(0);
        }
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ACA88__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x80E: cancelling resets the buddy and lobby connections.
void cFEUseExistingAccount::func_001ACA88(cUIState* popup, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        if (!D_004A3328) {
            BuddyMan::func_00260F80();
        }
        if (!D_004A3328->func_00261460()) {
            D_004A3328->func_002613C8();
        }
        if (!D_004A3328) {
            D_004A3028->func_0025B800();
        }
        D_004A3328->func_00261408();
        D_004A3028->func_0025B800();
        cFEStateNet::onPopupEvent(popup, event);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ACB48__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x82C.
void cFEUseExistingAccount::func_001ACB48(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x10:
        Unknown6D4 = 0;
        cFEStateNet::onPopupEvent(popup, event);
        func_001A8A40(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        break;
    case 0x11:
        Unknown6D4 = 1;
        cFEStateNet::onPopupEvent(popup, 0x11);
        break;
    case 0x16:
        if (Unknown6D4) {
            cScreenPopup* save = createPopup();
            save->info.setPopupType(2);
            save->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
            save->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
            save->info.miMiscData = 0x81E;
            save->info.mtMessage.Data = GetHashValue32("kT_POPUP204SaveAccount");
            save->info.mtMessage.eType = 3;
            save->info.setDefaultOption(0);
            save->info.setReceivePrevCommand(false);
            func_001A9BC0(save);
        }
        Unknown6D4 = 0;
        cFEStateNet::onPopupEvent(popup, 0x16);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ACCD0__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x81E.
void cFEUseExistingAccount::func_001ACCD0(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF: {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cFEStateNetAccountMem* account = new ("cFEStateNetAccountMem", 0, 0)
            cFEStateNetAccountMem(mpEngine, this, 1, D_004A3028->Unknown48, D_004A3028->Unknown4C);
        account->miMiscData = 0x82C;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    case 0x10:
    case 0x14:
        func_001A8A40(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ACDD0__21cFEUseExistingAccount);
#ifdef SKIP_ASM
// The keyboard popup's result: stores the account name or the password.
void cFEUseExistingAccount::func_001ACDD0()
{
    cKeyboardPopup* keyboard = static_cast<cKeyboardPopup*>(Unknown69C);
    switch (keyboard->miMiscData) {
    case 6: {
        const char* text = keyboard->mszEditString;
        cUIText* name = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterAccountName")));
        if (name) {
            name->setAsciiString(text);
        }
        if (strlen(text)) {
            mpTextForgotPassword->setStatic(false);
        } else {
            mpTextForgotPassword->setStatic(true);
        }
        D_004A3028->Unknown48 = text;
        break;
    }
    case 7: {
        const char* text = keyboard->mszEditString;
        if (mpScreen->getObjectByHashName(GetHashValue32("EnterPassword"))) {
            func_001A98B8(text);
            Unknown6A4->setAsciiString(Unknown05C);
        }
        D_004A3028->Unknown4C = text;
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A8E40__21cFEUseExistingAccountiPv);
#ifdef SKIP_ASM
int cFEUseExistingAccount::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xC9:
        switch (Unknown6D8) {
        case 2:
            D_004A3028->func_0025C3F8(D_004A3028->Unknown48);
            break;
        case 3:
            D_004A3028->func_0025C1E0(Unknown6DC);
            break;
        case 4:
            D_004A3028->func_0025C610();
            break;
        }
        break;
    case 0xCF: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP204MailAccount"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x811;
        func_001A9BC0(popup);
        break;
    }
    case 0xD2: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP204MailPassword"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x813;
        func_001A9BC0(popup);
        break;
    }
    case 0xD4: {
        cScreenPopup* save = createPopup();
        save->info.setPopupType(2);
        save->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        save->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        save->info.miMiscData = 0x81E;
        save->info.mtMessage.Data = GetHashValue32("kT_POPUP204SaveAccount");
        save->info.mtMessage.eType = 3;
        save->info.setDefaultOption(0);
        save->info.setReceivePrevCommand(false);
        func_001A9BC0(save);
        break;
    }
    default:
        return cFEStateNet::func_001A8E40(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", __21cFEStateSelectPersonaP9cUIEngine);
#ifdef SKIP_ASM
cFEStateSelectPersona::cFEStateSelectPersona(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    setHashName(0x38);
    Unknown6D0 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onCreateScreen__21cFEStateSelectPersona);
#ifdef SKIP_ASM
void cFEStateSelectPersona::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("220select_persona"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
    }
    cFEStateNet::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onUpdate__21cFEStateSelectPersona);
#ifdef SKIP_ASM
void cFEStateSelectPersona::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AD208__21cFEStateSelectPersonaPCc);
#ifdef SKIP_ASM
// Submits a new persona name of at least three characters.
void cFEStateSelectPersona::func_001AD208(const char* name)
{
    if (static_cast<int>(strlen(name)) < 3) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP220PersonaNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x814;
        func_001A9BC0(popup);
    } else {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(0);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP220SubmittingPersona");
        popup->info.mtMessage.eType = 3;
        popup->info.miMiscData = 0x815;
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
        D_004A3028->func_0025D1B8(name);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetCreate__21cFEStateSelectPersonaP8cUIThing);
#ifdef SKIP_ASM
void cFEStateSelectPersona::onWidgetCreate(cUIThing* widget)
{
    LobbyMan* lobby = D_004A3028;
    if (widget->getHashName() == GetHashValue32("PersonaMenu")) {
        func_001AD3E8(static_cast<cUIMenu*>(widget));
    } else if (widget->getHashName() == GetHashValue32("EditAccount")) {
        widget->setMiscData(-1);
    } else if (widget->getHashName() == GetHashValue32("TextAccountName")) {
        static_cast<cUIText*>(widget)->setAsciiString(lobby->Unknown48);
    } else if (widget->getHashName() == GetHashValue32("TextESRBNotice")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_220ESRBNotice"));
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AD3E8__21cFEStateSelectPersonaP7cUIMenu);
#ifdef SKIP_ASM
// Lists the account's personas, then "create new" entries up to four.
void cFEStateSelectPersona::func_001AD3E8(cUIMenu* menu)
{
    LobbyMan* lobby = D_004A3028;
    int i;
    for (i = 0; i < lobby->Unknown6C; i++) {
        cUIText* entry = static_cast<cUIText*>(menu->mList.getByIndex(i));
        entry->setMiscData(i);
        entry->setAsciiString(lobby->Unknown70[i]);
        entry->setVisible(true);
    }
    for (; i < 4; i++) {
        cUIText* entry = static_cast<cUIText*>(menu->mList.getByIndex(i));
        entry->setMiscData(i);
        entry->setUnicodeStringByID(GetHashValue32("kT_220CreateNewPersona"));
        entry->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001DE868__21cFEStateSelectPersonaP8cUIState);
#ifdef SKIP_ASM
void cFEStateSelectPersona::func_001DE868(cUIState* state)
{
    cFEStateNetHelpPopup* popup = static_cast<cFEStateNetHelpPopup*>(state);
    popup->func_001DA528(4);
    popup->muiScreenName = GetHashValue32("kT_HELP220Persona");
    popup->func_001DA530(0, GetHashValue32("kT_HELP220CreateName"));
    popup->func_001DA530(1, GetHashValue32("kT_HELP220SelectName"));
    popup->func_001DA510(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    popup->func_001DA510(1, GetHashValue32("kT_HELP220DeleteName"), 2);
    popup->func_001DA510(2, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    popup->func_001DA510(3, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetEvent__21cFEStateSelectPersonaP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateSelectPersona::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case 5:
        if (widget->mMiscData == -1) {
            func_001A8A40(new ("cFEStateCreateStep1", 0, 0) cFEStateCreateStep1(mpEngine, 0));
        } else if (widget->mMiscData >= D_004A3028->Unknown6C) {
            func_001A9150(static_cast<cUIText*>(widget), GetHashValue32("kT_220CreateNewPersona"), "", false, -1, 0xC);
            static_cast<cKeyboardPopup*>(Unknown69C)->mbDisableForFirst = true;
            static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
            static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(static_cast<eScreenFullKeyboard>(0x35), false,
                                                                    eKeyStateType_Both);
            Unknown6D0 = 0;
        } else {
            D_004A3028->func_0025CD28(widget->mMiscData);
            Unknown6D0 = 1;
        }
        break;
    case 6: {
        BuddyMan::func_unknownInstance()->func_00261408();
        D_004A3028->func_0025B800();
        cFEStateNetAccountMem* account =
            new ("cFEStateNetAccountMem", 0, 0) cFEStateNetAccountMem(mpEngine, this, 0, 0, 0);
        account->miMiscData = 0x832;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    case 8: {
        int persona = widget->mMiscData;
        if (persona >= 0 && persona < D_004A3028->Unknown6C) {
            Unknown6D4 = persona;
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(2);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP220DeleteInitial"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNDelete"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_BTNCancel"));
            popup->info.setPopupConfirmation(0, GetHashValue32("kT_POPUP220DeleteFinal"), 1);
            popup->info.setDefaultOption(1);
            popup->info.miMiscData = 0x816;
            func_001A9BC0(popup);
        }
        break;
    }
    case 0xD:
        func_001AD208(static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    case 0xE:
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onPopupEvent__21cFEStateSelectPersonaP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateSelectPersona::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x816:
        func_001AD9C8(popup, event);
        break;
    case 0x819:
        func_001AD930(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AD930__21cFEStateSelectPersonaP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x819.
void cFEStateSelectPersona::func_001AD930(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cFEStateNetAccountMem* account
            = new ("cFEStateNetAccountMem", 0, 0) cFEStateNetAccountMem(mpEngine, this, 0, 0, 0);
        account->miMiscData = 0x832;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AD9C8__21cFEStateSelectPersonaP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x816: deletes the persona.
void cFEStateSelectPersona::func_001AD9C8(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        D_004A3028->func_0025D428(Unknown6D4);
        cFEStateNet::onPopupEvent(popup, 0xF);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A8E40__21cFEStateSelectPersonaiPv);
#ifdef SKIP_ASM
int cFEStateSelectPersona::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xD9: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(0);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP220SelectingPersona");
        popup->info.mtMessage.eType = 3;
        popup->info.miMiscData = 0x817;
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
        break;
    }
    case 0x104: {
        if (!D_004A3328) {
            BuddyMan::func_00260F80();
        }
        if (!D_004A3328->func_00261460()) {
            D_004A3328->func_002613C8();
        }
        if (!D_004A3328) {
            D_004A3028->func_0025B800();
        }
        D_004A3328->func_00261408();
        D_004A3028->func_0025B800();
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNErrorEAMessenger"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x819;
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
    } // falls through
    case 0xD6:
        mpEngine->getStateStack()->pop(1);
        // falls through
    case 0xD8:
        onWidgetCreate(mpScreen->getObjectByHashName(GetHashValue32("PersonaMenu")));
        break;
    case 0xE1:
        break;
    case 0x102:
        func_001ADC30(data);
        break;
    case 0x111:
        func_001A8A40(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        break;
    default:
        return cFEStateNet::func_001A8E40(event, data);
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ADC30__21cFEStateSelectPersonaPv);
#ifdef SKIP_ASM
// The lobby's answer to a new persona: a duplicate name, an invalid one, or a rejected one.
void cFEStateSelectPersona::func_001ADC30(void* data)
{
    tUnknownPersonaReply* reply = static_cast<tUnknownPersonaReply*>(data);
    switch (reply->Unknown08) {
    case 0x6475706C: // 'dupl'
        func_001A8A40(new ("cFEStateCreateDuplicate", 0, 0) cFEStateCreateDuplicate(mpEngine, 0));
        break;
    case 0x696E616D: { // 'inam'
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP220PersonaNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x818;
        func_001A9BC0(popup);
        break;
    }
    case 0x66696C74: { // 'filt'
        cScreenPopup* popup = createPopup();
        cPopupInfo& info = popup->info;
        info.setPopupType(1);
        if (Unknown6D0 == 0) {
            info.mtMessage.Data = GetHashValue32("kT_POPUPCMNProfanityPersona");
            info.mtMessage.eType = 3;
            info.miMiscData = 0x818;
        } else {
            info.mtMessage.Data = GetHashValue32("kT_POPUPCMNProfanity");
            info.mtMessage.eType = 3;
            info.miMiscData = 0x83D;
        }
        info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        func_001A9BC0(popup);
        break;
    }
    default:
        cFEStateNet::func_001A8E40(reply->Unknown00, data);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", __22cFEStateChallengePopupP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateChallengePopup::cFEStateChallengePopup(cUIEngine* engine, cUIState* parentState)
    : cFEStateNet(engine, parentState), Unknown6D0(0), Unknown6D8(&D_00441268), Unknown6DC(0)
{
    mHashName = 0x3F;
    D_004A4E88 = 0;
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    newRace->setLocationID(0);
    newRace->setGameMode(static_cast<eBEGameMode>(0));
    newRace->setGameEvent(static_cast<eBEGameEvent>(0));
    newRace->submit();
    Unknown6D4 = 1;
}
#endif

