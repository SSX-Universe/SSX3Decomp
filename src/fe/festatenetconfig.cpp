#include "common.h"
#include "fe/festatenetconfig.h"
#include "online/lobbyman.h"
#include "fe/fereal.h"
#include "online/sharedloginman.h"
#include "be/be.h"
#include "bx/appman.h"
#include "main/ssxapp.h"
#include "bx/memman.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uiscreen.h"
#include "ui/uistatestack.h"
#include "ui/uitext.h"
#include "ui/uithread.h"
#include "ui/uilistbox.h"
#include "be/beintcharacter.h"
#include "be/beintnetwork.h"
#include "be/beintoption.h"
#include "main/memcard.h"
#include "util/bxps2memcard.h"
#include "network/gamecomm.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "fe/felocale.h"
#include "fe/fefullkeyboard.h"
#include "fe/fepopup.h"
#include "fe/festatenethelppopup.h"
#include "fe/festatenetcreate.h"
#include "fe/festatenetaccount.h"
#include "ui/uimenu.h"
#include "ui/uitextscroll.h"
#include "util/bxustr.h"
#include "ustr.h"
#include "fe/festatemainmenu.h"
#include <stdio.h>
#include "be/beintplayer.h"
#include "argb.h"
#include "be/berules.h"
#include "be/beintnewrace.h"
#include "realmem.h"
#include "fe/festateruleselect.h"
#include "fe/festatenetmainmenu.h"
#include <string.h>
#include "network/commsystem.h"
#include "ui/uiprogress.h"
#include "be/beintstat.h"
#include "render/font.h"
#include "dirtysock/lobbyutf8.h"
#include "online/setupman.h"

#ifdef SKIP_ASM
// The room-name level prefixes func_001B25E0 looks for (small data).
extern const char* D_004A1A60;
extern const char* D_004A1A64;
extern const char* D_004A1A68;
extern const char* D_004A1A6C;
extern char D_004A1390[]; // an empty string
extern const char D_004A12C0[]; // "%d"
extern char D_004A1B98[]; // "%d: "
extern const char* D_004A1B90[2]; // the netconfig path of each memory card slot
extern const char* D_004A1B7C;
extern const char D_004A19F8[]; // "%s%s"
extern const char D_004A1B18[]; // "R"
extern const char D_004A1B20[]; // "L"
extern const char* D_004412C8[]; // the riders' widget name prefixes
// Widget names whose first character is overwritten with the stat's digit.
extern char D_00441340[]; // "0LeftValue"
extern char D_00441350[]; // "0RightValue"
extern char D_00441360[]; // "0LeftAttribute"
extern char D_00441378[]; // "0RightAttribute"
extern char D_004A1A88[]; // "%s %d"
extern char kCharSelectOrder[];
extern cMemCard* D_004A1B78;
extern int D_004A1B80;

// What func_001AFD88 reads (no source name).
struct tUnknownNetPlayer {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C;
};

// What the chat window's message handler passes (no source name).
struct tUnknownChatMessage {
    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ cBXString Unknown08; // who said it
    /* 0x0C */ cBXString Unknown0C; // the text
};

void usprintf(unsigned short* dest, const char* format, ...);

// What event 0xE3 passes: one player's lobby record (no source name).
struct tUnknownPlayerReply {
    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ int Unknown14;
    /* 0x18 */ tUnknownPlayerStats Stats;
};

// The challenge popup's per-event tables (no source names).
extern tUnknownEventOptions D_00441278;
extern tUnknownEventOptions D_00441288;
extern tUnknownEventOptions D_00441298;
extern tUnknownEventOptions D_004412A8;
extern tUnknownEventOptions D_004412B8;
extern int D_004A4E8C; // the number of AI riders to preselect

// Free functions that have no names yet (see docs/unnamed_symbols.md).
void func_001AAD50(cUIScreen* screen, int unknown, int quality);
// Scrolls the chat window after a line is added (declared with int arguments; the callers pass unsigned shorts).
void func_001A83D8(cUITextScroll* scroll, int width, int numLines, int oldLineSize, int oldSelected, int oldOffset,
                   int first, int step);
int func_00265CB0(cSharedLoginMan* login);
void func_001AFA60(cUIScreen* screen, void* data);
void func_001AF930(cUIScreen* screen); // blanks the other player's details
void func_00256088();
#endif

extern char D_00463EA0[];
extern char D_004A12B0[];
extern char D_004A1B88[];
cMemCard* D_004A1B78 = 0;
const char* D_004A1B7C = D_00463EA0 + 0x10;
int D_004A1B80 = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1B88[] = "mc1:";
#endif
const char* D_004A1B90[2] = { D_004A12B0, D_004A1B88 };
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1B98[] = "%d: ";
char D_004A1BA0[] = "XButton";
char D_004A1BA8[] = "Footer";
char D_004A1BB0[] = "Body";
char D_004A1BB8[] = "Title";
char D_004A1BC0[] = "short";
char D_004A1BC8[] = "full";
#endif

INCLUDE_ASM("fe/festatenetconfig", __17cFEStateNetConfigP9cUIEngine);
#ifdef SKIP_ASM
cFEStateNetConfig::cFEStateNetConfig(cUIEngine* engine)
    : cFEStateNet(engine, 0)
{
    Unknown6D0 = 0;
    Unknown6D4 = 0;
    Unknown6D8 = 0;
    Unknown6E4 = 0;
    Unknown6E8 = 0;
    Unknown6F4 = 0;
    Unknown6F8 = 0;
    Unknown6FC = 0;
    Unknown700 = 0;
    Unknown704 = 0;
    Unknown708 = 0;
    Unknown710 = 0;
    Unknown714 = 0;
    Unknown718 = 0;
    Unknown6A8 = 0;
    mHashName = 0x31;
    D_004A1B78 = cMemCard::CreateInstance();
    D_004A1B78->Init();
    Unknown6E0 = -1;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", _$_17cFEStateNetConfig);
#ifdef SKIP_ASM
cFEStateNetConfig::~cFEStateNetConfig()
{
    if (Unknown710) {
        delete[] Unknown710;
        Unknown710 = 0;
    }
    if (Unknown714) {
        delete[] Unknown714;
        Unknown714 = 0;
    }
    if (Unknown718) {
        delete[] Unknown718;
        Unknown718 = 0;
    }
    if (Unknown704) {
        delete[] Unknown704;
        Unknown704 = 0;
    }
    if (D_004A1B78) {
        cMemCard::DeleteInstance(D_004A1B78);
        D_004A1B78 = 0;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onCreateScreen__17cFEStateNetConfig);
#ifdef SKIP_ASM
void cFEStateNetConfig::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("200net_config"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    if (cGameComm::mGameComm) {
        cGameComm::destroy();
    }
    func_001B5268(0);
    cAudioInterface::bxAudio()->func_0028FC38();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onDestroyScreen__17cFEStateNetConfig);
#ifdef SKIP_ASM
void cFEStateNetConfig::onDestroyScreen()
{
    cUIState::onDestroyScreen();
    cAudioInterface::bxAudio()->func_0028FC58();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B4198__17cFEStateNetConfig);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B4198()
{
    Unknown708 = 6;
}
#endif

INCLUDE_RODATA("fe/festatenetconfig", D_00463ED0);

INCLUDE_ASM("fe/festatenetconfig", onUpdate__17cFEStateNetConfig);
#ifdef SKIP_ASM
// Steps the memory card checks (Unknown708 is the step).
void cFEStateNetConfig::onUpdate()
{
    if (D_004A1B78) {
        D_004A1B78->Update();
    }
    switch (Unknown708) {
    case 1:
        Unknown708 = 2;
        break;
    case 2:
        if (!D_004A1B78->IsBusy()) {
            static_cast<cPS2MemCard*>(D_004A1B78)->func_002C67E8(D_004A1B80);
            Unknown708 = 3;
        }
        break;
    case 3:
        if (!D_004A1B78->IsBusy()) {
            func_001B4470();
        }
        break;
    case 4:
        func_001B43A8();
        break;
    case 5:
        if (Unknown6E0-- < 0) {
            if (!D_004A1B78->IsAvailable()) {
                func_001B5068(-1);
                func_001B4888(0x842, 0x18, D_004A1B80);
            } else {
                mpEngine->getStateStack()->func_0039F698();
            }
            Unknown708 = 0;
            break;
        }
        // fall through: keep checking the device until the wait runs out
    case 0:
        if (!D_004A1B78->IsBusy()) {
            D_004A1B78->CheckDevice(D_004A1B80);
        }
        break;
    case 6:
        Unknown708 = 7;
        break;
    case 7:
        if (!D_004A1B78->IsBusy()) {
            static_cast<cPS2MemCard*>(D_004A1B78)->func_002C67E8(D_004A1B80);
            Unknown708 = 8;
        }
        break;
    case 8:
        if (!D_004A1B78->IsBusy()) {
            func_001B45E8();
        }
        break;
    }
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B43A8__17cFEStateNetConfig);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B43A8()
{
    bool available = D_004A1B78->IsAvailable();
    if (!D_004A1B78->IsFormatted()) {
        Unknown708 = 0;
        func_001B5068(-1);
        func_001B4888(0x840, 0x14, -1);
    } else if (available) {
        func_001B4CD8();
    } else {
        Unknown708 = 0;
        func_001B5068(-1);
        func_001B4888(0x840, 2, -1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B4470__17cFEStateNetConfig);
#ifdef SKIP_ASM
// Handles the memory card check's result: the card is missing, or present and possibly formatted.
void cFEStateNetConfig::func_001B4470()
{
    if (!D_004A1B78->IsAvailable()) {
        if (D_004A1B80 == 0) {
            D_004A1B80 = 1;
            func_001B47C0(2);
            Unknown708 = 2;
            return;
        }
        Unknown708 = 0;
        if (Unknown70C != 1) {
            D_004A1B80 = (D_004A1B80 + 1) % 2;
            func_001B4FA0(Unknown70C);
        } else {
            func_001B5068(-1);
            func_001B4888(0x840, 2, -1);
        }
        return;
    }
    if (!D_004A1B78->IsFormatted()) {
        if (D_004A1B80 == 0) {
            Unknown70C = -200;
            D_004A1B80 = 1;
            func_001B47C0(2);
            Unknown708 = 2;
            return;
        }
        Unknown708 = 0;
        if (Unknown70C != 1) {
            D_004A1B80 = (D_004A1B80 + 1) % 2;
            func_001B4FA0(Unknown70C);
        } else {
            func_001B4888(0x841, 0x14, 1);
        }
        func_001B5068(-1);
        return;
    }
    Unknown708 = 4;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B45E8__17cFEStateNetConfig);
#ifdef SKIP_ASM
// Tells the player the memory card is missing, or starts connecting.
void cFEStateNetConfig::func_001B45E8()
{
    if (!D_004A1B78->IsAvailable()) {
        Unknown708 = 0;
        func_001B5068(-1);
        cScreenPopup* popup = createPopup();
        unsigned short* network = SSXApp->FELocale->getString("kT_POPUPCMNYourNetwork");
        sprintf(Unknown71C, SSXApp->FELocale->getString("kT_MEMFENotDetectedFile"), D_004A1B80 + 1, network);
        popup->info.setPopupMessage(Unknown71C);
        popup->info.setPopupType(1);
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNContinue"));
        popup->info.setReceivePrevCommand(false);
        popup->info.miMiscData = 0x843;
        func_001A9BC0(popup);
    } else {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP200ConnectingISP"));
        popup->info.miMiscData = 0x80E;
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
        func_001A9BC0(popup);
        func_002591B8()->func_002636A8(Unknown6D0);
        Unknown708 = 0;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B47C0__17cFEStateNetConfigi);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B47C0(int arg)
{
    unsigned short number[16];
    usprintf(number, "%d", arg);
    sprintf(Unknown71C, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(0);
    popup->info.setPopupMessage(Unknown71C);
    popup->info.setPassUpdate(true);
    popup->info.miMiscData = 0x83F;
    popup->info.setReceivePrevCommand(false);
    popup->info.setDefaultOption(0);
    func_001A9BC0(popup);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B4888__17cFEStateNetConfigiii);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B4888(int id, int kind, int arg)
{
    bool cancel = false;
    cScreenPopup* popup = createPopup();
    cPopupInfo* info = &popup->info;
    switch (kind) {
    case 2:
        if (arg == -1) {
            arg = 1; // the card number shown
            unsigned short* network = SSXApp->FELocale->getString("kT_POPUPCMNYourNetwork");
            sprintf(Unknown71C, SSXApp->FELocale->getString("kT_MEMFENotDetectedFile"), arg, network);
            popup->info.setPopupMessage(Unknown71C);
        } else {
            cancel = true;
            unsigned short* network = SSXApp->FELocale->getString("kT_POPUPCMNYourNetwork");
            sprintf(Unknown71C, SSXApp->FELocale->getString("kT_MEMFENotDetectedFile"), arg + 1, network);
            popup->info.setPopupMessage(Unknown71C);
        }
        break;
    case 0x14: {
        unsigned short number[0x10];
        usprintf(number, D_004A12C0, arg + 1);
        sprintf(Unknown71C, SSXApp->FELocale->getString("kT_MEMOVNotFormattedPS2"), number);
        popup->info.setPopupMessage(Unknown71C);
        break;
    }
    case 0x18: {
        unsigned short number[0x10];
        usprintf(number, D_004A12C0, arg + 1);
        unsigned short* network = SSXApp->FELocale->getString("kT_POPUPCMNYourNetwork");
        sprintf(Unknown71C, SSXApp->FELocale->getString("kT_MEMFECorruptPS2"), network, number);
        popup->info.setPopupMessage(Unknown71C);
        break;
    }
    case 6:
        info->setPopupMessage(GetHashValue32("kT_POPUP200DifferentPS2"));
        break;
    }
    info->setPopupType(2);
    info->setPopupOptionNames(0, GetHashValue32("kT_MEMOVRetry"));
    if (!cancel) {
        info->setPopupOptionNames(1, GetHashValue32("kT_CMNContinue"));
    } else {
        info->setPopupOptionNames(1, GetHashValue32("kT_BTNCancel"));
    }
    info->miMiscData = id;
    info->setReceivePrevCommand(false);
    func_001A9BC0(popup);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B4C00__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B4C00(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        cFEStateNet::onPopupEvent(state, event);
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B4C40__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B4C40(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0xF:
        D_004A1B80 = 0;
        Unknown70C = 1;
        func_001B47C0(1);
        Unknown708 = 1;
        break;
    case 0x10:
    case 0x14:
        cFEStateNet::onPopupEvent(state, event);
        break;
    default:
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B4CD8__17cFEStateNetConfig);
#ifdef SKIP_ASM
// Reads the memory card's network settings and fills the settings list box with their names.
void cFEStateNetConfig::func_001B4CD8()
{
    char number[0x40];
    unsigned short title[0x40];
    unsigned short entry[0x40];
    tRect rect;
    t3Vector scale;
    t3Vector size;
    cCommSystem::mCommSystem->func_00255F20(D_004A1B90[D_004A1B80]);
    Unknown6D4 = D_004A2EBC;
    if (Unknown6D4 > 4) {
        Unknown6D4 = 4;
    }
    if (Unknown6D4 <= 0) {
        if (D_004A1B80 == 0) {
            D_004A1B80 = 1;
            func_001B47C0(2);
            Unknown708 = 1;
            Unknown70C = Unknown6D4;
            return;
        }
        if (Unknown6D4 != 0) {
            if (Unknown70C == 0) {
                D_004A1B80 = 0;
                Unknown708 = 5;
                Unknown6E0 = 0xF;
            } else {
                func_001B4FA0(Unknown6D4);
                Unknown708 = 0;
            }
            return;
        }
    } else {
        mpScreen->getObjectByHashName(GetHashValue32("LBSettings"))->getSize(size);
        Unknown6E8->getScale(scale);
        if (Unknown6D4 > 4) {
            Unknown6D4 = 4;
        }
        for (int i = 0; i < Unknown6D4; i++) {
            const char* source = D_005367D2[i];
            int length;
            float width;
            if (Unknown6D4 >= 2) {
                length = sprintf(number, D_004A1B98, i + 1);
                width = size.x - Unknown6E8->getFont()->textExtent(scale.x, scale.y, number, &rect, true);
            } else {
                width = size.x;
                length = 0;
                number[0] = 0;
            }
            Utf8DecodeToUCS2(title, 0x40, source);
            UIAsciiToUnicode(entry, number);
            Unknown6E8->getFont()->textSmartLimit(scale.x, title, width, entry + length, 0x40 - length);
            Unknown6E8->addEntryByUnicodeString(entry, reinterpret_cast<void*>(i + 0x14));
            char* name = D_00536794[i];
            if (strcmp(D_004A1B7C, name) == 0) {
                Unknown6E4->addEntryByAsciiString(name, reinterpret_cast<void*>(i + 0x1E));
            } else {
                Unknown6E4->addEntryByAsciiString(name, reinterpret_cast<void*>(i + 0x1E));
            }
        }
        func_001B5068(Unknown6D4);
    }
    Unknown708 = 5;
    Unknown6E0 = 0xF;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B4FA0__17cFEStateNetConfigi);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B4FA0(int result)
{
    switch (result) {
    case 0:
        mpEngine->getStateStack()->func_0039F698();
        break;
    case -21 ... -16:
    case -14 ... -1:
        func_001B4888(0x842, 0x18, D_004A1B80);
        break;
    case -15:
        func_001B4888(0x841, 6, -1);
        break;
    case -200:
        func_001B4888(0x841, 0x14, 0);
        break;
    }
    func_001B5068(-1);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B5068__17cFEStateNetConfigi);
#ifdef SKIP_ASM
extern tARGB gStaticColour;

// Shows the configuration lists (arg > 0), or empties and hides them.
void cFEStateNetConfig::func_001B5068(int arg)
{
    if (arg <= 0) {
        Unknown6E4->deleteAllEntries();
        Unknown6E8->deleteAllEntries();
        Unknown6E8->setStatic(true);
        Unknown6E4->setStatic(true);
        Unknown6EC->setStatic(true);
        Unknown6E8->setVisible(false);
        Unknown6E4->setVisible(false);
        Unknown6F8->setVisible(false);
        Unknown6FC->setVisible(true);
        Unknown6FC->setColour(gStaticColour);
        Unknown6F4->setSelectedByIndex(0);
    } else {
        Unknown6EC->setStatic(false);
        Unknown6E8->setStatic(false);
        Unknown6E4->setStatic(false);
        Unknown6E8->setVisible(true);
        Unknown6E4->setVisible(true);
        Unknown6F8->setVisible(true);
        Unknown6FC->setVisible(false);
        Unknown6F4->setSelectedByIndex(1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B5268__17cFEStateNetConfigi);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B5268(int arg)
{
    Unknown6F4->setSelectedByIndex(0);
    D_004A1B80 = 0;
    Unknown70C = 1;
    Unknown6E4->deleteAllEntries();
    Unknown6E8->deleteAllEntries();
    func_001B47C0(1);
    Unknown708 = 1;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetCreate__17cFEStateNetConfigP8cUIThing);
#ifdef SKIP_ASM
void cFEStateNetConfig::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("TextCreateConfig")) {
        widget->mMiscData = 1;
        widget->setVisible(true);
        widget->setEnabled(true);
    } else if (widget->getHashName() == GetHashValue32("TextTitle")) {
        widget->mMiscData = -1;
        widget->setVisible(true);
        widget->setEnabled(false);
    } else if (widget->getHashName() == GetHashValue32("TextSettings")) {
        widget->mMiscData = -1;
        widget->setVisible(false);
        widget->setEnabled(false);
    } else if (widget->getHashName() == GetHashValue32("TextInstructions")) {
        widget->mMiscData = -1;
        widget->setVisible(true);
        widget->setEnabled(false);
    } else if (widget->getHashName() == GetHashValue32("LBSettings")) {
        widget->mMiscData = 100;
        Unknown6E8 = static_cast<cUIListBox*>(widget);
        Unknown6E8->setUseStaticColour(true);
    } else if (widget->getHashName() == GetHashValue32("configrectangle1")) {
        Unknown6F8 = widget;
    } else if (widget->getHashName() == GetHashValue32("NoConfiguration")) {
        Unknown6FC = widget;
    } else if (widget->getHashName() == GetHashValue32("LBAdapters")) {
        widget->mMiscData = 101;
        Unknown6E4 = static_cast<cUIListBox*>(widget);
        Unknown6E4->setUseStaticColour(true);
    } else if (widget->getHashName() == GetHashValue32("MenuConfig")) {
        Unknown6F4 = static_cast<cUIMenu*>(widget);
        widget->mMiscData = -1;
        widget->mAttr.mWrap = 1;
    } else if (widget->getHashName() == GetHashValue32("PairSettings")) {
        Unknown6EC = widget;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001DE868__17cFEStateNetConfigP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(5);
    help->muiScreenName = GetHashValue32("kT_HELP200NetworkConfig");
    help->setDescription(0, GetHashValue32("kT_HELP200NetworkConfigMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), 4);
    help->setOption(2, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    help->setOption(3, GetHashValue32("kT_HELP200Refresh"), 2);
    help->setOption(4, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B55B0__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B55B0(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x14:
        Unknown6D8 = 1;
        Unknown6EC->setStatic(false);
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::func_00260F80();
        }
        if (!BuddyMan::mBuddyMan->func_00261460()) {
            BuddyMan::mBuddyMan->func_002613C8();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->func_0025B800();
        }
        BuddyMan::mBuddyMan->func_00261408();
        LobbyMan::mLobbyMan->func_0025B800();
        func_002591B8()->func_002636F0(0);
        cFEStateNet::onPopupEvent(state, event);
        break;
    case 0x16:
        if (!Unknown6D8) {
            cFEStateAuthDNAS* auth = new ("NetConfigAuthPopup", 0, 0) cFEStateAuthDNAS(mpEngine, this);
            auth->miMiscData = 0x81A;
            mpScreen->getEngine()->getStateStack()->pushPopup(auth);
        }
        Unknown6D8 = 0;
        cFEStateNet::onPopupEvent(state, 0x16);
        break;
    default:
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B5740__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B5740(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::func_00260F80();
        }
        if (!BuddyMan::mBuddyMan->func_00261460()) {
            BuddyMan::mBuddyMan->func_002613C8();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->func_0025B800();
        }
        BuddyMan::mBuddyMan->func_00261408();
        LobbyMan::mLobbyMan->func_0025B800();
        func_002591B8()->func_002636F0(0);
        Unknown6EC->setStatic(false);
        cFEStateNet::onPopupEvent(state, event);
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B5830__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B5830(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0xF:
        cFEStateNet::onPopupEvent(state, 0xF);
        Unknown700 = 0;
        break;
    case 0x10:
        Unknown700 = 1;
        cFEStateNet::onPopupEvent(state, 0x10);
        break;
    case 0x14:
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::func_00260F80();
        }
        if (!BuddyMan::mBuddyMan->func_00261460()) {
            BuddyMan::mBuddyMan->func_002613C8();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->func_0025B800();
        }
        BuddyMan::mBuddyMan->func_00261408();
        LobbyMan::mLobbyMan->func_0025B800();
        func_002591B8()->func_002636F0(0);
        Unknown6D8 = 1;
        Unknown6EC->setStatic(false);
        cFEStateNet::onPopupEvent(state, 0x14);
        break;
    case 0x16:
        cFEStateNet::onPopupEvent(state, 0x16);
        if (Unknown700) {
            cFEStateAuthDNASError* error = new ("cFEStateAuthDNASError", 0, 0)
                cFEStateAuthDNASError(mpEngine, this, Unknown714, Unknown718, Unknown710);
            error->miMiscData = 0x81B;
            mpScreen->getEngine()->getStateStack()->pushPopup(error);
            Unknown6D8 = 0;
        } else {
            if (!Unknown6D8) {
                cFEStateNetAccountMem* account = new ("cFEStateNetAccountMem", 0, 0)
                    cFEStateNetAccountMem(mpEngine, this, 0, 0, 0);
                account->miMiscData = 0x82C;
                mpScreen->getEngine()->getStateStack()->pushPopup(account);
            }
            Unknown6D8 = 0;
        }
        Unknown700 = 0;
        break;
    default:
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_RODATA("fe/festatenetconfig", D_00463F08);

INCLUDE_RODATA("fe/festatenetconfig", D_00463F20);

INCLUDE_RODATA("fe/festatenetconfig", D_00463F38);

INCLUDE_RODATA("fe/festatenetconfig", D_00463F58);

INCLUDE_RODATA("fe/festatenetconfig", D_00463F70);

INCLUDE_RODATA("fe/festatenetconfig", D_00463F88);

INCLUDE_RODATA("fe/festatenetconfig", D_00463F98);

INCLUDE_RODATA("fe/festatenetconfig", D_00463FB0);

INCLUDE_RODATA("fe/festatenetconfig", D_00463FC0);

INCLUDE_RODATA("fe/festatenetconfig", D_00463FD8);

INCLUDE_RODATA("fe/festatenetconfig", D_00463FF0);

INCLUDE_RODATA("fe/festatenetconfig", D_00464000);

INCLUDE_RODATA("fe/festatenetconfig", D_00464010);

INCLUDE_RODATA("fe/festatenetconfig", D_00464020);

INCLUDE_RODATA("fe/festatenetconfig", D_00464030);

INCLUDE_RODATA("fe/festatenetconfig", D_00464048);

INCLUDE_RODATA("fe/festatenetconfig", D_00464068);

INCLUDE_RODATA("fe/festatenetconfig", D_00464080);

INCLUDE_RODATA("fe/festatenetconfig", D_00464098);

INCLUDE_ASM("fe/festatenetconfig", func_001B5A58__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B5A58(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0x15:
        Unknown6DC = 0;
        cFEStateNet::onPopupEvent(state, event);
        break;
    case 0xF:
        cFEStateNet::onPopupEvent(state, event);
        Unknown6DC = 1;
        break;
    case 0x10:
    case 0x14:
        cFEStateNet::onPopupEvent(state, event);
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::func_00260F80();
        }
        if (!BuddyMan::mBuddyMan->func_00261460()) {
            BuddyMan::mBuddyMan->func_002613C8();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->func_0025B800();
        }
        BuddyMan::mBuddyMan->func_00261408();
        LobbyMan::mLobbyMan->func_0025B800();
        func_002591B8()->func_002636F0(0);
        Unknown6EC->setStatic(false);
        break;
    case 0x16:
        if (Unknown6DC) {
            func_001A8A40(new ("cFEStateLogin", 0, 0) cFEStateLogin(mpEngine));
        }
        cFEStateNet::onPopupEvent(state, event);
        break;
    case 0x11:
    case 0x12:
    case 0x13:
    default:
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B5BD8__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B5BD8(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0xF: {
        cFEStateNet::onPopupEvent(state, 0xF);
        cAudioInterface::bxAudio()->FrontEndPurge();
        func_00256088();
        cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("TextCreateConfig"));
        if (thing) {
            thing->setEnabled(false);
            tARGB colour;
            thing->setColour((colour.set(1.0f, 0.5f, 0.5f, 0.5f), colour));
        }
        setMode(cUIState::kLOSEFOCUS);
        break;
    }
    case 0x10:
    case 0x14:
        cFEStateNet::onPopupEvent(state, event);
        break;
    default:
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B5CF8__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::func_001B5CF8(cUIState* state, unsigned int event)
{
    if (event == 0x16) {
        cFEStateNet::onPopupEvent(state, 0x16);
        Unknown6EC->setStatic(false);
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onPopupEvent__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::onPopupEvent(cUIState* state, unsigned int event)
{
    switch (state->miMiscData) {
    case 0x81C:
        func_001B5CF8(state, event);
        break;
    case 0x80E:
        func_001B55B0(state, event);
        break;
    case 0x81B:
        func_001B5740(state, event);
        break;
    case 0x81A:
        func_001B5830(state, event);
        break;
    case 0x82C:
        func_001B5A58(state, event);
        break;
    case 0x840:
    case 0x841:
    case 0x842:
        func_001B4C40(state, event);
        break;
    case 0x843:
        func_001B4C00(state, event);
        break;
    case 0x844:
        func_001B5BD8(state, event);
        break;
    default:
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001A8E40__17cFEStateNetConfigiPv);
#ifdef SKIP_ASM
int cFEStateNetConfig::func_001A8E40(int event, void* data)
{
    if (event == 0x105) {
        if (mAttrState.mHasPopup) {
            mpEngine->getStateStack()->pop(1);
        }
    } else {
        switch (event) {
        case 0x105:
        case 0x115:
        case 0x116: {
            tUnknownUserReply* reply = static_cast<tUnknownUserReply*>(data);
            int code = *reinterpret_cast<int*>(&reply->Unknown08);
            if (code == 0) {
                break;
            }
            unsigned short* text;
            switch (code) {
            case '-ath':
            case '-cfg':
            case '-dev':
            case '-dif':
            case '-ini':
            case '-ton':
                text = SSXApp->FELocale->getString("kT_POPUP200WarningCommProblem");
                break;
            default:
                text = SSXApp->FELocale->getString("kT_POPUP200WarningProblemISP");
                break;
            }
            if (Unknown704) {
                delete[] Unknown704;
                Unknown704 = 0;
            }
            const unsigned short* error = func_001AAF90(static_cast<tUnknownNetErrorReply*>(data));
            if (error) {
                Unknown704 = new ("disconnected_from_serverErrorString", 0x100, 0) unsigned short[USTR_length(error) + 1];
                USTR_copy(Unknown704, error);
            } else {
                Unknown704 = new ("disconnected_from_serverErrorString", 0x100, 0) unsigned short[USTR_length(text) + 1];
                strcpy(Unknown704, text);
            }
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(1);
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
            popup->info.setPopupMessage(Unknown704);
            popup->info.miMiscData = 0x81C;
            func_001A9BC0(popup);
            break;
        }
        default:
            return cFEStateNet::func_001A8E40(event, data);
        }
    }
    return 0;
}
#endif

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

INCLUDE_ASM("fe/festatenetconfig", onWidgetEvent__17cFEStateNetConfigP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget) {
        switch (event) {
        case 5:
            switch (widget->getMiscData()) {
            case 0:
                Unknown6EC->setStatic(true);
                func_001B4198();
                break;
            case 1: {
                cScreenPopup* popup = createPopup();
                popup->info.setPopupType(2);
                popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
                popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
                popup->info.mtMessage.Data = GetHashValue32("kT_POPUP200CreateEdit");
                popup->info.mtMessage.eType = 3;
                popup->info.miMiscData = 0x844;
                popup->info.setDefaultOption(1);
                func_001A9BC0(popup);
                break;
            }
            }
            break;
        case 9:
            if (widget->getHashName() == GetHashValue32("LBSettings")) {
                Unknown6D0 = static_cast<cUIListBox*>(widget)->mCurrentEntry;
                Unknown6E4->setCurrentEntryByIndex(Unknown6D0);
            }
            break;
        case 8:
            func_001B5268(0);
            break;
        case 6:
            setFEPath(0);
            func_001A8A40(new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine));
            break;
        default:
            cFEStateNet::onWidgetEvent(widget, event);
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", __16cFEStateAuthDNASP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateAuthDNAS::cFEStateAuthDNAS(cUIEngine* engine, cUIState* parentState)
    : cFEStateNet(engine, parentState)
{
    Unknown6F4 = 2;
    Unknown6F8 = 0x1E;
    mHashName = 0x44;
    Unknown6D0 = 0;
    mpTextAuth = 0;
    Unknown6E4 = 0;
    Unknown6FC = 0;
    int length = USTR_length(SSXApp->FELocale->getString("kT_205Authenticating"));
    if (Unknown6FC) {
        delete[] Unknown6FC;
        Unknown6FC = 0;
    }
    Unknown6FC = new ("cFEStateAuthDNAS", 0x100, 0) unsigned short[length + 5];
    Unknown6A8 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", _$_16cFEStateAuthDNAS);
#ifdef SKIP_ASM
cFEStateAuthDNAS::~cFEStateAuthDNAS()
{
    if (Unknown6D0) {
        Unknown6D0->func_002563A8();
        delete Unknown6D0;
    }
    if (Unknown6FC) {
        delete[] Unknown6FC;
        Unknown6FC = 0;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onCreateScreen__16cFEStateAuthDNAS);
#ifdef SKIP_ASM
void cFEStateAuthDNAS::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("205AuthenticatingDNAS"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
        cUIThing* group = mpScreen->getObjectByHashName(GetHashValue32("dnasGroup"));
        if (group) {
            group->setVisible(false);
        }
    }
    Unknown6D0 = new ("cFEStateAuthDNASCreate", 0x100, 0) tUnknownDNASAuth;
    Unknown6E4 = 1;
    cBEOptionInterface* optionInterface =
        static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    int language = 0;
    tBEOptionDB options = optionInterface->mOption;
    // Read through the word: a bit-field read compiles to a 64-bit load and shifts.
    switch ((*reinterpret_cast<unsigned int*>(&options) >> 22) & 7) {
    case 0:
        language = 0;
        break;
    case 1:
        language = 1;
        break;
    case 2:
        language = 2;
        break;
    case 3:
        language = 3;
        break;
    }
    Unknown6D0->func_00256258(language);
}
#endif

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

INCLUDE_ASM("fe/festatenetconfig", onInputBegin__16cFEStateAuthDNASP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateAuthDNAS::onInputBegin(cUIInput* input)
{
    if (Unknown6E4 == 2) {
        if (input->isNext() || input->isPrevious()) {
            Unknown6D0->Unknown14 = 1;
            Unknown6E4 = 4;
        }
    }
    return true;
}
#endif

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
    if (event != cUIState::kONKEYBOARDEND) {
        cFEStateNet::onWidgetEvent(widget, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onUpdate__16cFEStateAuthDNAS);
#ifdef SKIP_ASM
void cFEStateAuthDNAS::onUpdate()
{
    switch (Unknown6E4) {
    case 1: {
        bool ready = Unknown6D0->Unknown00 >= 3;
        if (ready) {
            mpTextCancel->setVisible(true);
            mpXButton->setVisible(true);
            mpSubmitRect->setVisible(true);
            mpTextAuth->setVisible(true);
            mpTextAuth->setUnicodeStringByID(GetHashValue32("kT_205Authenticating"));
            cUIThing* group = mpScreen->getObjectByHashName(GetHashValue32("dnasGroup"));
            if (group) {
                group->setVisible(true);
            }
            Unknown6E4 = 2;
            Unknown6D0->func_002562D0();
        }
        break;
    }
    case 2: {
        bool done = Unknown6D0->Unknown00 == 5;
        if (done) {
            Unknown6E4 = 3;
        }
        break;
    }
    case 3: {
        tUnknownDNASAuth* auth = Unknown6D0;
        if (auth->Unknown1C) {
            cFEStateNetConfig* config = static_cast<cFEStateNetConfig*>(mpParentState);
            const unsigned short* body = auth->Unknown450;
            const unsigned short* footer = auth->Unknown650;
            const unsigned short* title = auth->Unknown850;
            if (config->Unknown710) {
                delete[] config->Unknown710;
                config->Unknown710 = 0;
            }
            config->Unknown710 =
                new ("cFEStateAuthDNAS", 0x100, 0) unsigned short[USTR_length(body) + 1];
            if (config->Unknown714) {
                delete[] config->Unknown714;
                config->Unknown714 = 0;
            }
            config->Unknown714 =
                new ("cFEStateAuthDNAS", 0x100, 0) unsigned short[USTR_length(footer) + 1];
            if (config->Unknown718) {
                delete[] config->Unknown718;
                config->Unknown718 = 0;
            }
            config->Unknown718 =
                new ("cFEStateAuthDNAS", 0x100, 0) unsigned short[USTR_length(title) + 1];
            USTR_copy(config->Unknown710, body);
            USTR_copy(config->Unknown714, footer);
            USTR_copy(config->Unknown718, title);
            mpParentState->onPopupEvent(this, 0x10);
        } else {
            mpParentState->onPopupEvent(this, 0xF);
        }
        break;
    }
    case 4: {
        bool done = Unknown6D0->Unknown00 == 5;
        if (done) {
            mpParentState->onPopupEvent(this, 0x14);
        }
        break;
    }
    }
    Unknown6D0->func_002563F8();
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetMenu__16cFEStateAuthDNASP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateAuthDNAS::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data)
{
    switch (event) {
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", __21cFEStateAuthDNASErrorP9cUIEngineP8cUIStatePCUsN23);
#ifdef SKIP_ASM
cFEStateAuthDNASError::cFEStateAuthDNASError(cUIEngine* engine, cUIState* parentState, const unsigned short* body,
                                             const unsigned short* footer, const unsigned short* title)
    : cFEStateNet(engine, parentState)
{
    Unknown6D0 = body;
    Unknown6D4 = footer;
    Unknown6D8 = title;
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
#ifdef SKIP_ASM
void cFEStateAuthDNASError::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("Footer")) {
        mpFooter = widget;
    } else if (widget->getHashName() == GetHashValue32("Body")) {
        mpBody = widget;
    } else if (widget->getHashName() == GetHashValue32("Title")) {
        mpTitle = widget;
    } else if (widget->getHashName() == GetHashValue32("dnasGroup")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("MenuDNAS")) {
        static_cast<cUIMenu*>(widget)->mDisableDirSound = 1;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onGainTransition__21cFEStateAuthDNASErrorb);
#ifdef SKIP_ASM
// Fills in the three messages, hiding the texts that are empty.
bool cFEStateAuthDNASError::onGainTransition(bool gaining)
{
    if (gaining) {
        if (strlen(Unknown6D4) == 0) {
            int frame = mpScreen->getFrameByLabel(GetHashValue32("short"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
            mpFooter->setVisible(false);
        } else {
            int frame = mpScreen->getFrameByLabel(GetHashValue32("full"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
            static_cast<cUIText*>(mpFooter)->setUnicodeStringWrap(Unknown6D4);
        }
        if (strlen(Unknown6D0) == 0) {
            mpBody->setVisible(false);
        } else {
            static_cast<cUIText*>(mpBody)->setUnicodeStringWrap(Unknown6D0);
        }
        if (strlen(Unknown6D8) == 0) {
            mpTitle->setVisible(false);
        } else {
            static_cast<cUIText*>(mpTitle)->setUnicodeStringWrap(Unknown6D8);
        }
        int frame = mpScreen->getFrameByLabel(GetHashValue32("Animation Start"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
    }
    return true;
}
#endif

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
    case cUIState::kONNEXT:
    case cUIState::kONPREV:
        mpParentState->onPopupEvent(this, 0xF);
        break;
    case cUIState::kONOPTION:
    case cUIState::kONMISC:
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetMenu__21cFEStateAuthDNASErrorP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateAuthDNASError::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data)
{
    switch (event) {
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", __21cFEStateNetAccountMemP9cUIEngineP8cUIStateiPCcT4);
#ifdef SKIP_ASM
cFEStateNetAccountMem::cFEStateNetAccountMem(cUIEngine* engine, cUIState* parentState, int unknown,
                                             const char* name, const char* password)
    : cUnknownFEStateNet46B6F8(engine, parentState)
{
    Unknown6E0[0] = 0;
    Unknown6F1[0] = 0;
    Unknown6D4 = 0;
    Unknown6D8 = 0;
    UnknownB04 = 0;
    UnknownB08 = 0;
    if (name) {
        strcpy(Unknown6E0, name);
    }
    if (password) {
        strcpy(Unknown6F1, password);
    }
    switch (unknown) {
    case 0:
        func_001B70D0(0);
        UnknownB0C = 0;
        break;
    case 1:
        func_001B70D0(5);
        UnknownB0C = 5;
        break;
    case 2:
        func_001B70D0(0xB);
        UnknownB0C = 0xB;
        break;
    case 3: {
        const char* account = D_00536760;
        const char* accountPassword = account + 0x11;
        if (account) {
            strcpy(Unknown6E0, account);
        }
        if (accountPassword) {
            strcpy(Unknown6F1, accountPassword);
        }
        func_001B70D0(0x13);
        UnknownB0C = 0x13;
        break;
    }
    }
    func_00265880();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", _$_21cFEStateNetAccountMem);
#ifdef SKIP_ASM
cFEStateNetAccountMem::~cFEStateNetAccountMem()
{
    func_002658B8();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onCreateScreen__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::onCreateScreen()
{
    cUnknownFEStateNet46B6F8::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B70A8__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B70A8()
{
    Unknown6E0[0] = 0;
    Unknown6F1[0] = 0;
    func_001B7778();
}
#endif

INCLUDE_RODATA("fe/festatenetconfig", D_004641B0);

INCLUDE_RODATA("fe/festatenetconfig", D_004641D0);

INCLUDE_RODATA("fe/festatenetconfig", D_004641F0);

INCLUDE_RODATA("fe/festatenetconfig", D_00464208);

INCLUDE_RODATA("fe/festatenetconfig", D_00464220);

INCLUDE_RODATA("fe/festatenetconfig", D_00464238);

INCLUDE_RODATA("fe/festatenetconfig", D_00464250);

INCLUDE_RODATA("fe/festatenetconfig", D_00464260);

INCLUDE_RODATA("fe/festatenetconfig", D_00464278);

INCLUDE_RODATA("fe/festatenetconfig", D_00464288);

INCLUDE_RODATA("fe/festatenetconfig", D_004642A0);

INCLUDE_RODATA("fe/festatenetconfig", D_004642B0);

INCLUDE_RODATA("fe/festatenetconfig", D_004642C0);

INCLUDE_RODATA("fe/festatenetconfig", D_004642D0);

INCLUDE_RODATA("fe/festatenetconfig", D_004642E0);

INCLUDE_RODATA("fe/festatenetconfig", D_004642F8);

INCLUDE_RODATA("fe/festatenetconfig", D_00464310);

INCLUDE_RODATA("fe/festatenetconfig", D_00464330);

INCLUDE_RODATA("fe/festatenetconfig", D_00464348);

INCLUDE_RODATA("fe/festatenetconfig", D_00464360);

INCLUDE_RODATA("fe/festatenetconfig", D_00464380);

INCLUDE_RODATA("fe/festatenetconfig", D_00464398);

INCLUDE_ASM("fe/festatenetconfig", func_001B70D0__21cFEStateNetAccountMemi);
#ifdef SKIP_ASM
// Starts a step of the memory card sequence (Unknown6DC).
void cFEStateNetAccountMem::func_001B70D0(int arg)
{
    Unknown6DC = arg;
    const unsigned short* login = SSXApp->FELocale->getString("kT_POPUPCMNEABigLogin");
    unsigned short number[0x10];
    usprintf(number, D_004A12C0, 1);
    switch (arg) {
    case 1:
        func_00265D08(SharedLoginMan);
        SharedLoginMan->func_00265DF0();
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
        func_001B7650(0, 0, 0, 0, 0, Unknown702);
        break;
    case 6:
        func_00265D08(SharedLoginMan);
        SharedLoginMan->func_00265DF0();
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
        func_001B7650(0, 0, 0, 0, 0, Unknown702);
        break;
    case 7:
        Unknown6D8 = 0;
        UnknownB04 = 0;
        func_00265D08(SharedLoginMan);
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMOVOverWriteFile"), login);
        func_001B7650(8, 1, GetHashValue32("kT_CMNYes"), GetHashValue32("kT_CMNNo"), 0, Unknown702);
        break;
    case 8:
        func_001B7778();
        UnknownB04 = 1;
        if (Unknown6D8) {
            func_001B70D0(9);
        } else {
            SharedLoginMan->func_00265E00();
            sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMOVSaveSavingPS2NGC"), number);
            func_001B7650(0, 0, 0, 0, 0, Unknown702);
        }
        break;
    case 0xC:
        func_00265D08(SharedLoginMan);
        SharedLoginMan->func_00265DF0();
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
        func_001B7650(0, 0, 0, 0, 0, Unknown702);
        break;
    case 0xD:
        UnknownB04 = 0;
        Unknown6D8 = 0;
        func_00265D08(SharedLoginMan);
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMFormatCardPS2"), number);
        func_001B7650(0xE, 1, GetHashValue32("kT_CMNYes"), GetHashValue32("kT_CMNNo"), 0, Unknown702);
        break;
    case 0xE:
        UnknownB04 = 1;
        SharedLoginMan->func_00265E30();
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMFormattingPS2"), number);
        func_001B7650(0, 0, 0, 0, 0, Unknown702);
        break;
    case 0x10:
        UnknownB04 = 0;
        if (func_00265A38(SharedLoginMan) <= 0x10) {
            Unknown6D4 = 3;
            func_001B70D0(0x11);
        } else {
            UnknownB04 = 1;
            func_001B7778();
            SharedLoginMan->func_00265E10();
            sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMOVSaveSavingPS2NGC"), number);
            func_001B7650(0, 0, 0, 0, 0, Unknown702);
        }
        break;
    case 0:
    case 5:
    case 0xB:
    case 0x13:
        Unknown6D8 = 0;
    case 2:
        UnknownB04 = 0;
        break;
    case 0x14:
        func_00265D08(SharedLoginMan);
        SharedLoginMan->func_00265DF0();
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
        func_001B7650(0, 0, 0, 0, 0, Unknown702);
        break;
    case 0x15:
        UnknownB04 = 0;
        Unknown6D8 = 0;
        func_00265D08(SharedLoginMan);
        strcpy(Unknown702, SSXApp->FELocale->getString("kT_POPUPTITLEDeleteAccount"));
        func_001B7650(0x16, 1, GetHashValue32("kT_CMNYes"), GetHashValue32("kT_CMNNo"), 0, Unknown702);
        break;
    case 0x16:
        UnknownB04 = 1;
        if (Unknown6D8) {
            func_001B70D0(0x17);
        } else {
            SharedLoginMan->func_00265E20();
            strcpy(Unknown702, SSXApp->FELocale->getString("kT_MEMDeletingPS2"));
            func_001B7650(0, 0, 0, 0, 0, Unknown702);
        }
        break;
    case 0x17:
        func_001B7778();
    case 3:
    case 9:
    case 0xF:
    case 0x11:
        func_001B7E40(Unknown6D4);
        break;
    case 0x19:
        UnknownB04 = 0;
        Unknown6D8 = 0;
        func_00265D08(SharedLoginMan);
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMOVDamagedDataPS2"), number);
        func_001B7650(0x1A, 1, GetHashValue32("kT_CMNYes"), GetHashValue32("kT_CMNNo"), 0, Unknown702);
        break;
    case 0x1A:
        UnknownB04 = 1;
        if (Unknown6D8) {
            func_001B70D0(0x1C);
        } else {
            SharedLoginMan->func_00265E20();
            sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMOVSaveSavingPS2NGC"), number);
            func_001B7650(0, 0, 0, 0, 0, Unknown702);
        }
        break;
    case 0x1B:
        UnknownB04 = 1;
        func_001B7778();
        SharedLoginMan->func_00265E10();
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMOVSaveSavingPS2NGC"), number);
        func_001B7650(0, 0, 0, 0, 0, Unknown702);
        break;
    case 4:
    case 0xA:
    case 0x12:
    case 0x18:
    case 0x1D:
        mpEngine->getStateStack()->pop(1);
        break;
    case 0x1C:
        func_001B7E40(Unknown6D4);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B7650__21cFEStateNetAccountMemiiUiUiPCUsT5);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B7650(int id, int defaultOption, unsigned int option0,
                                             unsigned int option1, const unsigned short* title,
                                             const unsigned short* message)
{
    cScreenPopup* popup = createPopup();
    cPopupInfo* info = &popup->info;
    if (option0) {
        if (option1) {
            popup->info.setPopupType(2);
            info->setPopupOptionNames(0, option0);
            info->setPopupOptionNames(1, option1);
            popup->info.setDefaultOption(defaultOption);
        } else {
            popup->info.setPopupType(1);
            info->setPopupOptionNames(0, option0);
            popup->info.setDefaultOption(0);
        }
    } else {
        popup->info.setPopupType(0);
        popup->info.setReceivePrevCommand(false);
        popup->info.setDefaultOption(0);
    }
    if (title) {
        info->mtTitle.eType = 1;
        info->mtTitle.Data = reinterpret_cast<int>(title);
    }
    if (message) {
        info->setPopupMessage(message);
    }
    info->miMiscData = id;
    info->setReceivePrevCommand(false);
    info->setPassUpdate(true);
    func_001A9BC0(popup);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B7778__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B7778()
{
    func_00265F18(Unknown6E0);
    func_00265F68(Unknown6F1);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B77A8__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B77A8()
{
    func_001B70D0(2);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B77C8__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B77C8()
{
    int state = SharedLoginMan->State;
    bool done = state == 4;
    if (!done) {
        bool failed = state == 5;
        if (!failed) {
            return;
        }
    }
    if (done || Unknown6D4 == 1) {
        func_001B70D0(4);
    } else {
        func_001B70D0(3);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B7820__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B7820()
{
    int state = SharedLoginMan->State;
    bool done = state == 4;
    if (done) {
        func_001B70D0(7);
    } else {
        bool failed = state == 5;
        if (failed) {
            if (Unknown6D4 == 2 && func_00265CB0(SharedLoginMan)) {
                func_001B70D0(0xD);
            } else if (Unknown6D4 == 1) {
                func_001B70D0(0x10);
            } else if (Unknown6D4 == 5) {
                func_001B70D0(0x19);
            } else if (Unknown6D4 == 6) {
                func_001B70D0(0x19);
            } else {
                func_001B70D0(9);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B78F0__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B78F0()
{
    int state = SharedLoginMan->State;
    bool done = state == 0x8;
    if (done) {
        func_001B70D0(0xA);
    } else {
        bool failed = state == 0x9;
        if (failed) {
            func_001B70D0(0x9);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B7938__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B7938()
{
    int state = SharedLoginMan->State;
    bool done = state == 4;
    if (done) {
        func_001B70D0(7);
    } else {
        bool failed = state == 5;
        if (failed) {
            if (Unknown6D4 == 2 && func_00265CB0(SharedLoginMan)) {
                func_001B70D0(0xD);
            } else if (Unknown6D4 == 1) {
                func_001B70D0(0x10);
            } else if (Unknown6D4 == 5) {
                func_001B70D0(0x19);
            } else if (Unknown6D4 == 6) {
                func_001B70D0(0x19);
            } else {
                func_001B70D0(0x11);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B7A08__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B7A08()
{
    int state = SharedLoginMan->State;
    bool done = state == 0x15;
    if (done) {
        func_001B70D0(0x10);
    } else {
        bool failed = state == 0x16;
        if (failed) {
            func_001B70D0(0xF);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B7A50__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B7A50()
{
    int state = SharedLoginMan->State;
    bool done = state == 0xC;
    if (done) {
        func_001B70D0(0x12);
    } else {
        bool failed = state == 0xD;
        if (failed) {
            func_001B70D0(0x11);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B7A98__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B7A98()
{
    int state = SharedLoginMan->State;
    bool done = state == 4;
    if (done) {
        if (strcmp(D_00536760, Unknown6E0) == 0 && strcmp(D_00536760 + 0x11, Unknown6F1) == 0) {
            func_001B70D0(0x15);
        } else {
            Unknown6D4 = 0x18;
            UnknownB08 = 1;
            Unknown6D8 = 1;
            func_001B70D0(0x17);
        }
    } else {
        bool failed = state == 5;
        if (failed) {
            if (Unknown6D4 == 1) {
                UnknownB08 = 1;
                Unknown6D8 = 1;
                Unknown6D4 = 0x18;
                func_001B70D0(0x17);
            } else if (Unknown6D4 == 5) {
                func_001B70D0(0x15);
            } else if (Unknown6D4 == 6) {
                func_001B70D0(0x15);
            } else {
                if (Unknown6D4 == 2) {
                    if (func_00265CB0(SharedLoginMan)) {
                        UnknownB08 = 1;
                        Unknown6D4 = 0x18;
                    }
                    func_001B70D0(0x17);
                }
                func_001B70D0(0x17);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B7BC0__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B7BC0()
{
    int state = SharedLoginMan->State;
    bool done = state == 0x10;
    if (done) {
        func_001B70A8();
        func_001B70D0(0x18);
    } else {
        bool failed = state == 0x11;
        if (failed) {
            func_001B70D0(0x17);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B7C28__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B7C28()
{
    int state = SharedLoginMan->State;
    bool done = state == 0x10;
    if (done) {
        func_001B70D0(0x1B);
    } else {
        bool failed = state == 0x11;
        if (failed) {
            func_001B70D0(0x1C);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B7C70__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B7C70()
{
    int state = SharedLoginMan->State;
    bool done = state == 0xC;
    if (done) {
        func_001B70D0(0x1D);
    } else {
        bool failed = state == 0xD;
        if (failed) {
            func_001B70D0(0x1C);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onUpdate__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::onUpdate()
{
    func_00265A68(SharedLoginMan);
    Unknown6D4 = SharedLoginMan->Unknown4;
    if (func_00265D38(SharedLoginMan)) {
        Unknown6D8 = 1;
        if (Unknown6D4 == 0) {
            Unknown6D4 = 2;
        }
    }
    switch (Unknown6DC) {
    case 0:
        func_001B70D0(1);
        break;
    case 1:
        func_001B77A8();
        break;
    case 2:
        func_001B77C8();
        break;
    case 5:
        func_001B70D0(6);
        break;
    case 6:
        func_001B7820();
        break;
    case 8:
        func_001B78F0();
        break;
    case 0xB:
        func_001B70D0(0xC);
        break;
    case 0xC:
        func_001B7938();
        break;
    case 0xE:
        func_001B7A08();
        break;
    case 0x10:
        func_001B7A50();
        break;
    case 0x13:
        func_001B70D0(0x14);
        break;
    case 0x14:
        func_001B7A98();
        break;
    case 0x16:
        func_001B7BC0();
        break;
    case 7:
    case 0xD:
    case 0x15:
    case 0x19:
        func_002659E8(SharedLoginMan);
        break;
    case 0x1A:
        func_001B7C28();
        break;
    case 0x1B:
        func_001B7C70();
        break;
    case 3:
    case 4:
    case 9:
    case 0xA:
    case 0xF:
    case 0x11:
    case 0x12:
    case 0x17:
    case 0x18:
    case 0x1C:
    case 0x1D:
        break;
    }
}
#endif

