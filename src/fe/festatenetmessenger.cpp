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

extern int gFEPath;

// The data of event 0x102 (no source name).
struct tNetErrorReply {
    /* 0x0 */ char Unknown00[0x8];
    /* 0x8 */ unsigned int Unknown08; // a four-character code
};

// What the lobby sends back for a new persona (no source name).
struct tPersonaReply {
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
cFEStateNetMessenger::cFEStateNetMessenger(cUIEngine* engine, cUIState* parentState) : cFEStateNet(engine, parentState), LastRefresh(0)
{
    ScrollOffset = 0;
    PendingSelection = -1;
    setHashName(0x46);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", updateSkip__20cFEStateNetMessenger);
#ifdef SKIP_ASM
void cFEStateNetMessenger::updateSkip()
{
    BuddyMan::func_unknownInstance()->setPresence(1, 0xA, 0, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", _$_20cFEStateNetMessenger);
#ifdef SKIP_ASM
cFEStateNetMessenger::~cFEStateNetMessenger()
{
    static_cast<cFEStateNet*>(mpParentState)->updateSkip();
    clearNames();
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onCreateScreen__20cFEStateNetMessenger);
#ifdef SKIP_ASM
void cFEStateNetMessenger::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("279EAMessenger"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        sortNames();
        redrawList();
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onUpdate__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Refreshes the buddy list once a second.
void cFEStateNetMessenger::onUpdate()
{
    int frame = cAppMan::TheAppMan->TimerTick;
    if (static_cast<unsigned int>(frame - LastRefresh - 1) < 59) {
        cFEStateNet::onUpdate();
    } else {
        LastRefresh = frame;
        redrawList();
        cFEStateNet::onUpdate();
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", setupHelp__20cFEStateNetMessengerP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetMessenger::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(5);
    help->muiScreenName = GetHashValue32("kT_BTNEAMessenger");
    help->setDescription(0, GetHashValue32("kT_HELP279BuddiesOnline"));
    help->setDescription(1, GetHashValue32("kT_HELP279ReadMessages"));
    help->setDescription(2, GetHashValue32("kT_HELP279StoreBuddies"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELP279SelectBuddy"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(2, GetHashValue32("kT_HELP279FindUser"), cFEStateNetHelpPopup::eHelpObjectType_Circle);
    help->setOption(3, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
    help->setOption(4, GetHashValue32("kT_POPUPCMNNextChallenge"), cFEStateNetHelpPopup::eHelpObjectType_L1);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onInputBegin__20cFEStateNetMessengerP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateNetMessenger::onInputBegin(cUIInput* input)
{
    if (input->isLShift1()) {
        setSelectedRow(PendingSelection);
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
        ScrollOffset = item;
        redrawList();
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
        openKeyboard(0, GetHashValue32("kT_231FindPlayer"), "", false, 1, 0x10);
        static_cast<cKeyboardPopup*>(KeyboardPopup)->mbReferEventsToParent = 1;
        static_cast<cKeyboardPopup*>(KeyboardPopup)->mbDisableForFirst = true;
        static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
        static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_APOS, false,
                                                                eKeyStateType_Both);
        break;
    case cUIState::kONNEXT: {
        int index = widget->mMiscData;
        if (index >= 0) {
            const char* name = BuddyMan::func_unknownInstance()->getRosterEntry(index)->Name;
            if (name) {
                setSelectedPlayer(name);
                showPlayerOptions(getSelectedPlayer(), 0);
            }
        }
        break;
    }
    case cUIState::kONKEYBOARDEND:
        onKeyboardDone();
        break;
    case cUIState::kONGAINFOCUS:
        for (int i = 0; i < 15; i++) {
            char name[0x20];
            sprintf(name, "persona%02d", i);
            if (widget->getHashName() == GetHashValue32(name)) {
                showBuddyInfo(i + ScrollOffset);
                showXButton(i);
                setScrollButton(i + ScrollOffset, Names.size());
                colourRow(i, true);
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
                colourRow(j, false);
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

INCLUDE_ASM("fe/festatenetmessenger", getRowIconType__20cFEStateNetMessengeri);
#ifdef SKIP_ASM
int cFEStateNetMessenger::getRowIconType(int index)
{
    if (!BuddyMan::func_unknownInstance()->isTemporary(index)) {
        return !BuddyMan::func_unknownInstance()->isOnline(index) ? 1 : 2;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", getListIndex__20cFEStateNetMessengeri);
#ifdef SKIP_ASM
int cFEStateNetMessenger::getListIndex(int index)
{
    return ScrollOffset + index;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onKeyboardDone__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Acts on what the keyboard popup entered.
void cFEStateNetMessenger::onKeyboardDone()
{
    cKeyboardPopup* keyboard = static_cast<cKeyboardPopup*>(KeyboardPopup);
    switch (keyboard->miMiscData) {
    case 1:
        findUser(keyboard->mszEditString);
        break;
    case 2: {
        BuddyMan* buddy = BuddyMan::func_unknownInstance();
        buddy->sendMessage(getSelectedPlayer(), static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString);
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", findUser__20cFEStateNetMessengerPCc);
#ifdef SKIP_ASM
// Searches for a user by name.
void cFEStateNetMessenger::findUser(const char* name)
{
    if (static_cast<int>(strlen(name)) < 3) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP220PersonaNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.setLayerOffset(3);
        popup->info.miMiscData = 0x806;
        showPopup(popup);
    } else {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_NoButton);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP231SubmittingFind"));
        popup->info.setReceivePrevCommand(false);
        popup->info.miMiscData = 0x807;
        popup->info.setLayerOffset(3);
        showPopup(popup);
        SearchName = name;
        LobbyMan::mLobbyMan->findPlayer(name);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onUserFoundPopupEvent__20cFEStateNetMessengerP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetMessenger::onUserFoundPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        if (strcasecmp(LobbyMan::mLobbyMan->currentpersona, FoundUser) != 0) {
            setSelectedPlayer(FoundUser);
            showPlayerOptions(getSelectedPlayer(), 0);
        }
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onBuddyOptionsPopupEvent__20cFEStateNetMessengerP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetMessenger::onBuddyOptionsPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
        challengePlayer(getSelectedPlayer(), popup, 0xF, 1);
        break;
    case 0x10:
        cFEStateNet::onPopupEvent(popup, 0x10);
        readOrSendMessage(getSelectedPlayer(), popup, 0x10);
        break;
    case 0x11: {
        int result;
        toggleBuddy(getSelectedPlayer(), &result);
        if (result == 1) {
            showMaxBuddiesPopup();
        } else {
            cFEStateNet::onPopupEvent(popup, 0x11);
        }
        sortNames();
        redrawList();
        break;
    }
    case 0x12: {
        int result;
        toggleBlocked(getSelectedPlayer(), &result);
        if (result == 1) {
            showMaxBuddiesPopup();
        } else {
            cFEStateNet::onPopupEvent(popup, 0x12);
        }
        sortNames();
        break;
    }
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onPlayerOptionsPopupEvent__20cFEStateNetMessengerP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetMessenger::onPlayerOptionsPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
        cFEStateNet::onPopupEvent(popup, 0xF);
        readOrSendMessage(getSelectedPlayer(), popup, 0xF);
        break;
    case 0x10: {
        int result;
        toggleBuddy(getSelectedPlayer(), &result);
        if (result == 1) {
            showMaxBuddiesPopup();
        } else {
            cFEStateNet::onPopupEvent(popup, 0x10);
        }
        sortNames();
        redrawList();
        break;
    }
    case 0x11: {
        int result;
        toggleBlocked(getSelectedPlayer(), &result);
        if (result == 1) {
            showMaxBuddiesPopup();
        } else {
            cFEStateNet::onPopupEvent(popup, 0x11);
        }
        sortNames();
        redrawList();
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
        onUserFoundPopupEvent(popup, event);
        break;
    case 0x80B:
        onBuddyOptionsPopupEvent(popup, event);
        break;
    case 0x80C:
        onPlayerOptionsPopupEvent(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onUserFound__20cFEStateNetMessengerP10tUserReply);
#ifdef SKIP_ASM
void cFEStateNetMessenger::onUserFound(tUserReply* reply)
{
    FoundUser = reply->Persona;
    FoundOnline = reply->Online;
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(ePopupType_1Option);
    popup->info.setPopupTitle(GetHashValue32("kT_POPUP279UserFound"));
    popup->info.setPopupOptionNames(0, static_cast<const char*>(FoundUser));
    popup->info.setLayerOffset(3);
    popup->info.miMiscData = 0x809;
    showPopup(popup);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", showLookingForSelf__20cFEStateNetMessenger);
#ifdef SKIP_ASM
void cFEStateNetMessenger::showLookingForSelf()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(ePopupType_1Option);
    popup->info.setPopupTitle(GetHashValue32("kT_279LookingForSelf"));
    popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
    popup->info.setLayerOffset(3);
    popup->info.miMiscData = 0x808;
    showPopup(popup);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onUserNotFound__20cFEStateNetMessengerP10tUserReply);
#ifdef SKIP_ASM
// The reply to a user search that failed: the codes are 'inam' (a bad name) and 'iper' (no such user).
void cFEStateNetMessenger::onUserNotFound(tUserReply* reply)
{
    switch (*reinterpret_cast<int*>(&reply->Persona)) {
    case 'iper': {
        unsigned short* message = reinterpret_cast<unsigned short*>(MessageBuffer);
        sprintf(message, SSXApp->getFELocale()->getString("kT_POPUP279InvalidName"),
                static_cast<const char*>(SearchName));
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        unsigned int title = GetHashValue32("kT_POPUP279UserNotFound");
        popup->info.setPopupMessage(message);
        popup->info.setPopupTitle(title);
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.setLayerOffset(3);
        popup->info.miMiscData = 0x80A;
        showPopup(popup);
        break;
    }
    case 'inam': {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP220PersonaNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.setLayerOffset(3);
        popup->info.miMiscData = 0x806;
        showPopup(popup);
        break;
    }
    default:
        cFEStateNet::onNetEvent(reply->Type, reply);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onUserReply__20cFEStateNetMessengeriP10tUserReply);
#ifdef SKIP_ASM
int cFEStateNetMessenger::onUserReply(int event, tUserReply* reply)
{
    if (mAttrState.mHasPopup) {
        if (mPopup->getMiscData() == 0x807) {
            onUserNotFound(reply);
        } else {
            return cFEStateNet::onNetEvent(event, reply);
        }
    } else {
        return cFEStateNet::onNetEvent(event, reply);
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

INCLUDE_ASM("fe/festatenetmessenger", onNetEvent__20cFEStateNetMessengeriPv);
#ifdef SKIP_ASM
int cFEStateNetMessenger::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0x107:
        sortNames();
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
        if (!ConnectionLostShown) {
            addNewBuddies();
            getNextBuddy();
            redrawList();
            refreshPlayerOptions(getSelectedPlayer(), 0);
        }
        break;
    case 0x10E:
        showLookingForSelf();
        break;
    case 0xE3:
        onUserFound(static_cast<tUserReply*>(data));
        break;
    case 0x102:
        onUserReply(event, static_cast<tUserReply*>(data));
        break;
    default:
        refreshPlayerOptions(getSelectedPlayer(), 0);
        return cFEStateNet::onNetEvent(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", setScrollButton__20cFEStateNetMessengerii);
#ifdef SKIP_ASM
// Places the scroll bar's button.
void cFEStateNetMessenger::setScrollButton(int selected, int count)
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
            float step = (size.Vector.Y + -15.0f) / count;
            t3Vector at = position;
            at.Vector.Y += rows * step;
            at.Vector.X += -2.0f;
            button->setPosition(at);
            button->setVisible(true);
            bar->setVisible(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", getNextBuddy__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Picks the buddy to select: the first of mChallengers, or else the sender of the first message.
void cFEStateNetMessenger::getNextBuddy()
{
    const cBXString* name;
    if (BuddyMan::func_unknownInstance()->mChallengers.size() != 0
        && (name = BuddyMan::func_unknownInstance()->getChallengerName(0)) != 0) {
        cBXString copy(*name);
        PendingSelection = findName(copy);
        return;
    }
    if (BuddyMan::func_unknownInstance()->getMessageCount() > 0) {
        cPrivateMessage* message = BuddyMan::func_unknownInstance()->getMessage(0);
        if (message) {
            cBXString copy(message->Unknown00);
            PendingSelection = findName(copy);
            return;
        }
    }
    PendingSelection = -1;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", clearNames__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Deletes the buddy names.
void cFEStateNetMessenger::clearNames()
{
    while (!Names.empty()) {
        cBXString* name = Names.back();
        Names.pop_back();
        delete name;
    }
    Names.clear();
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", addNewBuddies__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Adds the buddies that aren't listed yet.
void cFEStateNetMessenger::addNewBuddies()
{
    if (BuddyMan::func_unknownInstance()->UnknownE8) {
        for (int i = 0; i < BuddyMan::func_unknownInstance()->getRosterCount(); i++) {
            const char* name = BuddyMan::func_unknownInstance()->getRosterEntry(i)->Name;
            if (name && BuddyMan::func_unknownInstance()->isTemporary(name) && !isNameListed(name)) {
                Names.push_back(new ("cBXString", 0x20000000, 0) cBXString(name));
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", isNameListed__20cFEStateNetMessengerPCc);
#ifdef SKIP_ASM
bool cFEStateNetMessenger::isNameListed(const char* name)
{
    for (unsigned int i = 0; i < Names.size(); i++) {
        if (strcasecmp(*Names[i], name) == 0) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", findName__20cFEStateNetMessengerPCc);
#ifdef SKIP_ASM
int cFEStateNetMessenger::findName(const char* name)
{
    for (unsigned int i = 0; i < Names.size(); i++) {
        if (strcasecmp(*Names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", findName__20cFEStateNetMessengerRC9cBXString);
#ifdef SKIP_ASM
int cFEStateNetMessenger::findName(const cBXString& name)
{
    for (unsigned int i = 0; i < Names.size(); i++) {
        if (strcasecmp(*Names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", sortNames__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Rebuilds the listed names: the buddies in mChallengers first, then the others by their two flags.
void cFEStateNetMessenger::sortNames()
{
    if (!BuddyMan::func_unknownInstance()->UnknownE8) {
        return;
    }
    clearNames();
    int count = BuddyMan::func_unknownInstance()->getRosterCount();
    if (!count) {
        return;
    }
    int i;
    for (int n = 0; n < static_cast<int>(BuddyMan::func_unknownInstance()->mChallengers.size()); n++) {
        const cBXString* entry = BuddyMan::func_unknownInstance()->getChallengerName(n);
        if (entry && BuddyMan::func_unknownInstance()->findBuddy(*entry) >= 0) {
            Names.push_back(new ("cBXString", 0x20000000, 0) cBXString(*entry));
        }
    }
    for (i = 0; i < count; i++) {
        const char* name = BuddyMan::func_unknownInstance()->getRosterEntry(i)->Name;
        if (name && name[0xA7] && !BuddyMan::func_unknownInstance()->hasChallenged(name)
            && !BuddyMan::func_unknownInstance()->isTemporary(i)) {
            Names.push_back(new ("cBXString", 0x20000000, 0) cBXString(name));
        }
    }
    for (i = 0; i < count; i++) {
        const char* name = BuddyMan::func_unknownInstance()->getRosterEntry(i)->Name;
        if (name && BuddyMan::func_unknownInstance()->isTemporary(i)
            && !BuddyMan::func_unknownInstance()->hasChallenged(name)) {
            Names.push_back(new ("cBXString", 0x20000000, 0) cBXString(name));
        }
    }
    for (i = 0; i < count; i++) {
        const char* name = BuddyMan::func_unknownInstance()->getRosterEntry(i)->Name;
        if (name && !name[0xA7] && !BuddyMan::func_unknownInstance()->hasChallenged(name)
            && !BuddyMan::func_unknownInstance()->isTemporary(i)) {
            Names.push_back(new ("cBXString", 0x20000000, 0) cBXString(name));
        }
    }
    if (mpScreen) {
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("playerMenu")));
        if (menu->mScrollItemNum != Names.size()) {
            menu->setScrollableMenu(Names.size());
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", showXButton__20cFEStateNetMessengeri);
#ifdef SKIP_ASM
// Shows the X button picture beside the selected row.
void cFEStateNetMessenger::showXButton(int selected)
{
    for (int i = 0; i < 15; i++) {
        char name[32];
        sprintf(name, "ps2X%02d", i);
        cUIThing* icon = mpScreen->getObjectByHashName(GetHashValue32(name));
        if (icon) {
            icon->setVisible(i == selected);
        }
        colourRow(selected, i == selected);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", showBuddyInfo__20cFEStateNetMessengeri);
#ifdef SKIP_ASM
// Shows the buddy listed at index in the name and location texts; false when there is none.
int cFEStateNetMessenger::showBuddyInfo(int index)
{
    if (!mpScreen) {
        return 0;
    }
    cUIThing* nameText = mpScreen->getObjectByHashName(GetHashValue32("TextBuddyName"));
    cUIThing* location = mpScreen->getObjectByHashName(GetHashValue32("TextBuddyLocation"));
    if (!location || !nameText) {
        return 0;
    }
    int count = static_cast<int>(Names.size());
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
    cBXString* listed = Names[index];
    int buddy = BuddyMan::func_unknownInstance()->findBuddy(listed);
    const char* name = BuddyMan::func_unknownInstance()->getRosterEntry(buddy)->Name;
    if (!name) {
        return 0;
    }
    ShownBuddy = name;
    static_cast<cUIText*>(nameText)->setAsciiString(name);
    nameText->setVisible(true);
    location->setVisible(true);
    if (BuddyMan::func_unknownInstance()->isOnline(buddy)) {
        showPresence(name, BuddyMan::func_unknownInstance()->isUsingSameResource(buddy));
    } else {
        static_cast<cUIText*>(location)->setUnicodeStringByID(GetHashValue32("kT_279PresenceOffline"));
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", showRowIcon__20cFEStateNetMessengerii);
#ifdef SKIP_ASM
// Shows one of a row's three icons: 0 blocked, 1 message, 2 challenge.
void cFEStateNetMessenger::showRowIcon(int index, int state)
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

INCLUDE_ASM("fe/festatenetmessenger", setRowText__20cFEStateNetMessengeriPCci);
#ifdef SKIP_ASM
void cFEStateNetMessenger::setRowText(int index, const char* text, int miscData)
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

INCLUDE_ASM("fe/festatenetmessenger", colourRow__20cFEStateNetMessengerib);
#ifdef SKIP_ASM
// Sets a colour and passes it on (a matching device: retail reads the target's vtable before the stores).
static inline const tARGB& unknownSetColour(tARGB& colour, float a, float r, float g, float b)
{
    colour.set(a, r, g, b);
    return colour;
}

// Colours a row: the selected one, or by the buddy's state.
void cFEStateNetMessenger::colourRow(int row, bool selected)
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
            int index = getListIndex(row);
            if (static_cast<unsigned int>(index) >= Names.size()) {
                overlay->setColour(unknownSetColour(colour, 0.0f, 0.0f, 0.0f, 0.0f));
            } else {
                text->setColour(unknownSetColour(colour, 1.0f, 0.0f, 0.0f, 0.0f));
                switch (getRowIconType(
                    BuddyMan::func_unknownInstance()->findBuddy(Names[index]))) {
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

INCLUDE_ASM("fe/festatenetmessenger", redrawList__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Redraws the buddy list.
void cFEStateNetMessenger::redrawList()
{
    if (mpScreen) {
        remOldBuddies();
        updateNextHint();
        unsigned int offset = ScrollOffset;
        if (Names.size() > 15) {
            if (Names.size() - offset < 15) {
                offset = Names.size() - 15;
            }
        }
        int shown = 0;
        int row;
        for (row = 0; row < 15 && offset < Names.size(); row++, offset++) {
            cBXString* name = Names[offset];
            int index = BuddyMan::func_unknownInstance()->findBuddy(name);
            if (index < 0) {
                setRow(row, 0, -1);
            } else {
                shown++;
                setRow(row, BuddyMan::func_unknownInstance()->getRosterEntry(index)->Name, index);
                colourRow(row, false);
            }
        }
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("playerMenu")));
        if (menu) {
            if (menu->mScrollItemNum != Names.size()) {
                menu->setScrollableMenu(Names.size());
                if (Names.size() == 0) {
                    menu->setScrollableMenu(1);
                }
            }
            if (showBuddyInfo(menu->mScrollItemCurrent) && Names.size() != 0) {
                showXButton(menu->mScrollItemCurrent - menu->mScrollItemOffset);
                colourRow(menu->mScrollItemCurrent - menu->mScrollItemOffset, true);
            } else {
                showXButton(-1);
            }
        }
        for (row = shown; row < 15; row++) {
            setRow(row, 0, -1);
            colourRow(row, false);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", setSelectedRow__20cFEStateNetMessengeri);
#ifdef SKIP_ASM
void cFEStateNetMessenger::setSelectedRow(int index)
{
    if (mpScreen && index >= 0) {
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("playerMenu")));
        if (menu) {
            menu->setSelectedByIndex(index);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", updateNextHint__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Shows the "go to next" hint while there is a buddy to select, with a challenge or message icon.
void cFEStateNetMessenger::updateNextHint()
{
    if (mpScreen) {
        getNextBuddy();
        bool show = PendingSelection >= 0;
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

INCLUDE_ASM("fe/festatenetmessenger", remOldBuddies__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Drops the listed names that are no longer buddies.
void cFEStateNetMessenger::remOldBuddies()
{
    for (int i = static_cast<int>(Names.size()) - 1; i >= 0; i--) {
        cBXString* name = Names[i];
        if (BuddyMan::func_unknownInstance()->findBuddy(name) < 0) {
            Names.erase(Names.begin() + i);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", addMessageSenders__20cFEStateNetMessenger);
#ifdef SKIP_ASM
// Calls addToRoster for each flagged buddy that is in neither of the two name lists.
void cFEStateNetMessenger::addMessageSenders()
{
    int count = BuddyMan::func_unknownInstance()->getRosterCount();
    for (int i = 0; i < count; i++) {
        const char* name = BuddyMan::func_unknownInstance()->getRosterEntry(i)->Name;
        if (name && BuddyMan::func_unknownInstance()->isTemporary(i)) {
            bool listed = BuddyMan::func_unknownInstance()->hasChallenged(name);
            bool other = BuddyMan::func_unknownInstance()->hasMessageFrom(name);
            if (!listed && !other) {
                int result;
                BuddyMan::func_unknownInstance()->addToRoster(name, 2, &result);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", setRow__20cFEStateNetMessengeriPCci);
#ifdef SKIP_ASM
// Fills a row with a buddy and its icon.
void cFEStateNetMessenger::setRow(int row, const char* name, int index)
{
    if (static_cast<unsigned int>(row) < 15) {
        if (!name) {
            showRowIcon(row, 3);
            setRowText(row, " ", index);
            colourRow(row, true);
        } else {
            if (BuddyMan::func_unknownInstance()->hasChallenged(name)) {
                showRowIcon(row, 2);
            } else if (BuddyMan::func_unknownInstance()->isBlocked(name)) {
                showRowIcon(row, 0);
            } else if (BuddyMan::func_unknownInstance()->hasMessageFrom(name)) {
                showRowIcon(row, 1);
            } else {
                showRowIcon(row, 3);
            }
            setRowText(row, name, index);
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

INCLUDE_ASM("fe/festatenetmessenger", showPresence__20cFEStateNetMessengerPCcb);
#ifdef SKIP_ASM
// Shows a buddy's presence in the location text; offline, the name and its extra text split across both.
void cFEStateNetMessenger::showPresence(const char* record, bool unknown)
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
            static_cast<cUIText*>(nameText)->getFont()->textSmartLimit(scale.Vector.X, wide, size.Vector.X, limited, 0x30);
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
        formatPlayerLevel(sz1, room);
        strcpy(text, label);
        strcat(text, wideSpace);
        strcat(text, room);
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
    : cFEStateNet(engine, parentState), OtherPlayer(name), ScrollItem(0)
{
    FirstShow = 1;
    setHashName(0x49);
    TextColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", _$_24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
cFEStateReadMessagePopup::~cFEStateReadMessagePopup()
{
    while (!Messages.empty()) {
        const cPrivateMessage* message = Messages.back();
        Messages.pop_back();
        delete message;
    }
    Messages.clear();
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onCreateScreen__24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("282ReadPrivateMessage"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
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
        chat->mSelectedColour = TextColour;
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
    BuddyMan::func_unknownInstance()->setPresence(1, 0xA, 0, 0, 0);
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
        openKeyboard(0, OtherPlayer, "", false, 0, 0x3F);
        static_cast<cKeyboardPopup*>(KeyboardPopup)->meType = 0;
        static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
        static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeQuickKeyRow(true);
        static_cast<cKeyboardPopup*>(KeyboardPopup)->mbReferEventsToParent = 1;
        break;
    case cUIState::kONKEYBOARDEND: {
        addSentMessage(static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString);
        BuddyMan* buddy = BuddyMan::func_unknownInstance();
        buddy->sendMessage(OtherPlayer, static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString);
        updateText();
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
        ScrollItem = item;
        updateText();
        return cUIThing::kDONOTHING;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onNetEvent__24cFEStateReadMessagePopupiPv);
#ifdef SKIP_ASM
int cFEStateReadMessagePopup::onNetEvent(int event, void* data)
{
    if (event == 0x109) {
        collectMessages();
        updateText();
        return 0;
    }
    return cFEStateNet::onNetEvent(event, data);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", onGainTransition__24cFEStateReadMessagePopupb);
#ifdef SKIP_ASM
bool cFEStateReadMessagePopup::onGainTransition(bool firstTime)
{
    updateSkip();
    collectMessages();
    updateText();
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", addMessage__24cFEStateReadMessagePopupPC15cPrivateMessage);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::addMessage(const cPrivateMessage* message)
{
    while (Messages.size() > 30) {
        const cPrivateMessage* oldest = Messages.front();
        if (oldest) {
            Messages.erase(Messages.begin());
            delete oldest;
        }
    }
    Messages.push_back(message);
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", addSentMessage__24cFEStateReadMessagePopupPCc);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::addSentMessage(const char* text)
{
    addMessage(new ("cPrivateMessage", 0x20000000, 0) cPrivateMessage(
        LobbyMan::mLobbyMan->currentpersona, text, ""));
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", collectMessages__24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::collectMessages()
{
    for (int i = 0; i < BuddyMan::func_unknownInstance()->getMessageCount(); i++) {
        cPrivateMessage* message = BuddyMan::func_unknownInstance()->getMessage(i);
        if (message && strcasecmp(message->Unknown00, OtherPlayer) == 0) {
            addMessage(new ("cPrivateMessage", 0x20000000, 0) cPrivateMessage(*message));
        }
    }
    for (int i2 = BuddyMan::func_unknownInstance()->getMessageCount() - 1; i2 >= 0; i2--) {
        cPrivateMessage* message = BuddyMan::func_unknownInstance()->getMessage(i2);
        if (message && strcasecmp(message->Unknown00, OtherPlayer) == 0) {
            BuddyMan::func_unknownInstance()->removeMessage(i2);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", updateText__24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
void cFEStateReadMessagePopup::updateText()
{
    if (mpScreen) {
        cUIText* from = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextFromX")));
        if (from && Messages.size() != 0) {
            unsigned short text[128];
            const cPrivateMessage* first = Messages.front();
            const char* sender = OtherPlayer;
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
            for (unsigned int i = 0; i < Messages.size(); i++) {
                char line[256];
                const cPrivateMessage* message = Messages[i];
                strcpy(line, message->Unknown00);
                strcat(line, ": ");
                strcat(line, message->Unknown04);
                chat->addAsciiString(line);
            }
            keepScrollPosition(chat, 0x28, 8, lineSize, selected, offset, FirstShow, 0);
            FirstShow = 0;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmessenger", keepScrollPosition__FP13cUITextScrolliiiiiii);
#ifdef SKIP_ASM
// Keeps the view where it was, or at the end when it was there (or always on the first time).
void keepScrollPosition(cUITextScroll* scroll, int width, int numLines, int oldLineSize,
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

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
const char* kpLevelElite = "Elite";
const char* kpLevelAdvanced = "Advanced";
const char* kpLevelIntermediate = "Intermediate";
const char* kpLevelBeginner = "Beginner";
int gFEPath = 0;
#endif
