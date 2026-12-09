#include "common.h"
#include "fe/festateeventselect.h"
#include "fe/festatenetconfig.h"
#include "online/lobbyman.h"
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
#include "fe/festatenetbase.h"
#include "ui/uithing.h"
#include "online/setupman.h"

#ifdef SKIP_ASM
// The room-name level prefixes func_001B25E0 looks for (small data).
extern const char* D_004A1A60;
extern const char* D_004A1A64;
extern const char* D_004A1A68;
extern const char* D_004A1A6C;
extern const char* D_004A1B30; // "%s %d", for the ranking
extern const char* D_004A1B34; // "%s %d", for the games played
extern const char* D_004A1B38; // the win ratio line's format
extern const char* D_004A1B3C; // "%s %d", for the disconnects
extern const char* D_004A1B40; // "%s %d", for the overall ranking
extern char D_004A1390[]; // an empty string
extern const char D_004A12C0[]; // "%d"
extern const char D_004A1B98[]; // "%d: "
extern const char* D_004A1B90[2]; // the netconfig path of each memory card slot
extern const char* D_004A1B7C;
extern const char D_004A19F8[]; // "%s%s"
extern char D_004A1B18[]; // "R"
extern char D_004A1B20[]; // "L"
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

extern char D_004639E0[];
extern char D_004A1B28[];
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1A88[] = "%s %d";
char D_004A1A90[] = "True";
char D_004A1A98[] = "bessy";
char D_004A1AA0[] = "bunny";
char D_004A1AA8[] = "hiro";
char D_004A1AB0[] = "jurgen";
char D_004A1AB8[] = "snowman";
char D_004A1AC0[] = "stretch";
char D_004A1AC8[] = "yeti";
char D_004A1AD0[] = "brodi";
char D_004A1AD8[] = "eddie";
char D_004A1AE0[] = "jp";
char D_004A1AE8[] = "luther";
char D_004A1AF0[] = "marisol";
char D_004A1AF8[] = "marty";
char D_004A1B00[] = "seeiah";
char D_004A1B08[] = "unknown";
char D_004A1B10[] = "beaver";
char D_004A1B18[] = "R";
char D_004A1B20[] = "L";
char D_004A1B28[] = "%s %d%";
#endif
const char* D_004A1B30 = D_004A1B28;
const char* D_004A1B34 = D_004A1B28;
const char* D_004A1B38 = D_004639E0 + 0x10;
const char* D_004A1B3C = D_004A1A88;
const char* D_004A1B40 = D_004A1A88;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1B48[] = "hlu2";
char D_004A1B50[] = "hld2";
char D_004A1B58[] = "UpArrow";
char D_004A1B60[] = "ps2X";
char D_004A1B68[] = "slider1";
char D_004A1B70[] = "slider2";
#endif

INCLUDE_ASM("fe/festatenetchallenge", __22cFEStateChallengePopupP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateChallengePopup::cFEStateChallengePopup(cUIEngine* engine, cUIState* parentState)
    : cFEStateNet(engine, parentState), Unknown6D0(0), Unknown6D8(&D_00441268), Unknown6DC(0)
{
    mHashName = 0x3F;
    D_004A4E88 = 0;
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    newRace->setLocationID(0);
    newRace->setGameMode(kGAMEMODE_RACE);
    newRace->setGameEvent(kGAMEEVENT_RACE);
    newRace->submit();
    Unknown6D4 = 1;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onCreateScreen__22cFEStateChallengePopup);
#ifdef SKIP_ASM
void cFEStateChallengePopup::onCreateScreen()
{
    updateSkip();
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("240challenge_popup"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
        cBENewRaceInterface* newRace =
            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        newRace->setNumberAI(D_004A4E8C);
        newRace->submit();
        func_001AF728(newRace, mpScreen);
        func_001AF688();
        LobbyMan::mLobbyMan->func_0025E6D0(LobbyMan::mLobbyMan->Unknown98);
        func_001AF930(mpScreen);
        if (!Unknown6D4) {
            static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("MenuChallenge")))->setSelectedByIndex(6);
        } else {
            Unknown6D4 = 0;
        }
    }
    if (!LobbyMan::mLobbyMan->Unknown00) {
        func_001A9930();
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onGainTransition__22cFEStateChallengePopupb);
#ifdef SKIP_ASM
bool cFEStateChallengePopup::onGainTransition(bool gain)
{
    updateSkip();
    return true;
}
#endif

INCLUDE_RODATA("fe/festatenetchallenge", D_004630C8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004630E0);

INCLUDE_ASM("fe/festatenetchallenge", onGainFocus__22cFEStateChallengePopupP8cUIState);
#ifdef SKIP_ASM
void cFEStateChallengePopup::onGainFocus(cUIState* state)
{
    cFEStateNet::onGainFocus(state);
    SSXApp->getBE()->getInterface(kInt_Network);
    Unknown6DC->setCurrentEntryByIndex(!cBENetworkInterface::networkOpt.bIsRankedGame);
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    switch (newRace->getGameEvent()) {
    case 3:
        Unknown6D8 = &D_00441288;
        break;
    case 1:
        Unknown6D8 = &D_00441278;
        break;
    case 2:
        Unknown6D8 = &D_00441298;
        break;
    case 5:
        Unknown6D8 = &D_004412A8;
        break;
    case 4:
        Unknown6D8 = &D_004412B8;
        break;
    case 0:
    default:
        Unknown6D8 = &D_00441268;
        break;
    }
    func_001AF098(cBENetworkInterface::networkOpt.bIsRankedGame);
    func_001AEC60(Unknown6D0);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onUpdate__22cFEStateChallengePopup);
#ifdef SKIP_ASM
void cFEStateChallengePopup::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onWidgetMenu__22cFEStateChallengePopupP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateChallengePopup::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data)
{
    switch (event) {
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onWidgetCreate__22cFEStateChallengePopupP8cUIThing);
#ifdef SKIP_ASM
// 97.83%: before the last setCurrentEntryByIndex retail loads the count ahead of the list argument (see
// docs/problematic_functions.md).
void cFEStateChallengePopup::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("TextTitle")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextPlayerName")) {
        static_cast<cUIText*>(widget)->setAsciiString(LobbyMan::mLobbyMan->Unknown98);
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextSelectPeakEvent")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("Textselectevent")) {
        widget->setMiscData(7);
        static_cast<cUIText*>(widget)->setUseStaticColour(true);
    } else if (widget->getHashName() == GetHashValue32("PeakLabel")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_OVRCMNPeakColon"));
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("CourseLabel")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_OVRCMNCourseColon"));
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("EventLabel")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_OVRCMNEventColon"));
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextRankedGame")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextSubmit")) {
        cUIText* text = static_cast<cUIText*>(widget);
        text->setUnicodeStringByID(GetHashValue32("kT_CMNSubmit"));
        text->setMiscData(9);
        text->setUseStaticColour(true);
        text->setVisible(true);
        text->setUseStaticColour(true);
    } else if (widget->getHashName() == GetHashValue32("TextCancel")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_BTNCancel"));
        widget->setMiscData(10);
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("ListBoxRankedGame")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        list->addEntryByStringID(GetHashValue32("kT_CMNYes"), reinterpret_cast<void*>(1));
        list->addEntryByStringID(GetHashValue32("kT_CMNNo"), reinterpret_cast<void*>(0));
        list->setVisible(true);
        list->setUseStaticColour(true);
        Unknown6DC = list;
    } else if (widget->getHashName() == GetHashValue32("ListBoxCPURiders")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        list->addEntryByStringID(GetHashValue32("kT_CMNHUDNone"), reinterpret_cast<void*>(0));
        list->addEntryByAsciiString("1", reinterpret_cast<void*>(1));
        list->addEntryByAsciiString("2", reinterpret_cast<void*>(2));
        list->addEntryByAsciiString("3", reinterpret_cast<void*>(3));
        list->addEntryByAsciiString("4", reinterpret_cast<void*>(4));
        list->setVisible(true);
        list->setUseStaticColour(true);
        Unknown6E0 = list;
        list->setCurrentEntryByIndex(D_004A4E8C);
    } else if (widget->getHashName() == GetHashValue32("ListBoxPowerUps")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        list->addEntryByStringID(GetHashValue32("kT_CMNYes"), reinterpret_cast<void*>(0));
        list->addEntryByStringID(GetHashValue32("kT_CMNNo"), reinterpret_cast<void*>(1));
        list->setVisible(true);
        list->setUseStaticColour(true);
        Unknown6E4 = list;
    } else if (widget->getHashName() == GetHashValue32("ListBoxMultipliers")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        list->addEntryByStringID(GetHashValue32("kT_CMNYes"), reinterpret_cast<void*>(0));
        list->addEntryByStringID(GetHashValue32("kT_CMNNo"), reinterpret_cast<void*>(1));
        list->setVisible(true);
        list->setUseStaticColour(true);
        Unknown6E8 = list;
    } else if (widget->getHashName() == GetHashValue32("ListBoxPointicons")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        list->addEntryByStringID(GetHashValue32("kT_CMNYes"), reinterpret_cast<void*>(0));
        list->addEntryByStringID(GetHashValue32("kT_CMNNo"), reinterpret_cast<void*>(1));
        list->setVisible(true);
        list->setUseStaticColour(true);
        Unknown6EC = list;
    } else if (widget->getHashName() == GetHashValue32("MenuChallenge")) {
        widget->setWrap(true);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001AE680__22cFEStateChallengePopup);
#ifdef SKIP_ASM
void cFEStateChallengePopup::func_001AE680()
{
    if (mpScreen) {
        cBENetworkInterface* network =
            static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
        cBENetworkInterface::networkOpt.bIsRankedGame = Unknown6DC->getCurrentEntryData() != 0;
        network->submit();
        cBERules::mRules.MyRules.UnknownBit6 = reinterpret_cast<int>(Unknown6E8->getCurrentEntryData());
        cBERules::mRules.MyRules.UnknownBit8 = reinterpret_cast<int>(Unknown6E4->getCurrentEntryData());
        cBERules::mRules.MyRules.UnknownBit7 = reinterpret_cast<int>(Unknown6EC->getCurrentEntryData());
        cBENewRaceInterface* newRace =
            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        newRace->setNumberAI(reinterpret_cast<int>(Unknown6E0->getCurrentEntryData()));
        newRace->submit();
    }
}
#endif

INCLUDE_RODATA("fe/festatenetchallenge", D_00463108);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463118);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463130);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463140);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463150);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463168);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463178);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463190);

INCLUDE_RODATA("fe/festatenetchallenge", D_004631A0);

INCLUDE_RODATA("fe/festatenetchallenge", D_004631B8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004631C8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004631D8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004631E8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004631F8);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463210);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463228);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463238);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463248);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463260);

INCLUDE_ASM("fe/festatenetchallenge", onWidgetEvent__22cFEStateChallengePopupP8cUIThingUi);
#ifdef SKIP_ASM
// 99.09%: in the ListBoxCPURiders case retail stores D_004A4E8C before loading submit's vtable slot (see
// docs/problematic_functions.md).
void cFEStateChallengePopup::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget) {
        switch (event) {
        case 5:
            switch (widget->getMiscData()) {
            case 7: {
                func_001AE680();
                cUITemplate_MAP::mPeak = 1;
                cUITemplate_MAP::mMapStyle = kMAPSTYLE_FE_SELECTPEAKEVENT;
                cUITemplate_MAP::mMapFEStart = kMAPFESTARTPOINT_PEAK;
                cFEStateEventSelect* state = new ("cFEStateEventSelect", 0x100, 0) cFEStateEventSelect(mpEngine, 1);
                state->setMode(cUIState::kPENDINGNEXT);
                mpEngine->getStateStack()->pushSpecial(state, false, false);
                break;
            }
            case 9:
                if (!Unknown6D0) {
                    func_001AE680();
                    func_001AF568();
                    cBENetworkInterface* network =
                        static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
                    cBENetworkInterface::networkOpt.bIsRankedGame = Unknown6DC->getCurrentEntryData() != 0;
                    network->submit();
                    if (Unknown6DC->getCurrentEntryData()) {
                        cBERules::mRules.MyRules.UnknownBit6 = 1;
                        cBERules::mRules.MyRules.UnknownBit7 = 1;
                        cBERules::mRules.MyRules.UnknownBit8 = 1;
                        cBENewRaceInterface* newRace =
                            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
                        newRace->setNumberAI(0);
                        newRace->submit();
                    } else {
                        cBERules::mRules.MyRules.UnknownBit6 = reinterpret_cast<int>(Unknown6E8->getCurrentEntryData());
                        cBERules::mRules.MyRules.UnknownBit8 = reinterpret_cast<int>(Unknown6E4->getCurrentEntryData());
                        cBERules::mRules.MyRules.UnknownBit7 = reinterpret_cast<int>(Unknown6EC->getCurrentEntryData());
                        cBENewRaceInterface* newRace =
                            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
                        newRace->setNumberAI(reinterpret_cast<int>(Unknown6E0->getCurrentEntryData()));
                        newRace->submit();
                    }
                    LobbyMan::mLobbyMan->func_0025F4C0(LobbyMan::mLobbyMan->Unknown98, mCurrentCtrl);
                }
                break;
            case 10:
                if (Unknown6D0) {
                    LobbyMan::mLobbyMan->func_0025F628(0, 1);
                }
                mpEngine->getStateStack()->popToFloor();
                break;
            }
            break;
        case 6:
            LobbyMan::mLobbyMan->func_0025F628(0, Unknown6D0);
            mpEngine->getStateStack()->popToFloor();
            break;
        case 9:
            if (widget == Unknown6DC) {
                cBENetworkInterface* network =
                    static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
                cBENetworkInterface::networkOpt.bIsRankedGame = Unknown6DC->getCurrentEntryData() != 0;
                network->submit();
                func_001AF098(Unknown6DC->getCurrentEntryData() != 0);
                func_001AEC60(Unknown6D0);
            } else if (widget == Unknown6E8) {
                cBERules::mRules.MyRules.UnknownBit6 = reinterpret_cast<int>(Unknown6E8->getCurrentEntryData());
            } else if (widget == Unknown6E4) {
                cBERules::mRules.MyRules.UnknownBit8 = reinterpret_cast<int>(Unknown6E4->getCurrentEntryData());
            } else if (widget == Unknown6EC) {
                cBERules::mRules.MyRules.UnknownBit7 = reinterpret_cast<int>(Unknown6EC->getCurrentEntryData());
            } else if (widget == Unknown6E0) {
                cBENewRaceInterface* newRace =
                    static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
                newRace->setNumberAI(reinterpret_cast<int>(Unknown6E0->getCurrentEntryData()));
                D_004A4E8C = reinterpret_cast<int>(Unknown6E0->getCurrentEntryData());
                newRace->submit();
            }
            break;
        case 1:
            func_001AF208(widget, true);
            break;
        case 2:
            func_001AF208(widget, false);
            break;
        case 7:
            break;
        default:
            cFEStateNet::onWidgetEvent(widget, event);
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", updateSkip__22cFEStateChallengePopup);
#ifdef SKIP_ASM
void cFEStateChallengePopup::updateSkip()
{
    if (!BuddyMan::mBuddyMan) {
        BuddyMan::func_00260F80();
    }
    if (!BuddyMan::mBuddyMan->func_00261460()) {
        BuddyMan::mBuddyMan->func_002613C8();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->func_0025B800();
    }
    BuddyMan::mBuddyMan->func_00262768(1, 7, LobbyMan::mLobbyMan->Unknown98, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001AEC60__22cFEStateChallengePopupb);
#ifdef SKIP_ASM
// 87.36%: retail builds each option flag with branches (see docs/problematic_functions.md).
// Locks or unlocks the settings: each pair and its list box follow `locked`; when unlocked, an option the event
// allows stays open only in a ranked game.
void cFEStateChallengePopup::func_001AEC60(bool locked)
{
    if (mpScreen) {
        bool ranked =
            static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network))->getIsRankedGame();
        cUIThing* pair = mpScreen->getObjectByHashName(GetHashValue32("PairRankedGame"));
        if (pair) {
            pair->setStatic(locked);
        }
        pair = mpScreen->getObjectByHashName(GetHashValue32("PairNumCPURiders"));
        if (pair) {
            Unknown6E0->setStatic(locked);
            pair->setStatic(locked);
            if (!locked) {
                pair->setStatic(Unknown6D8->Unknown00 && ranked);
                Unknown6E0->setStatic(Unknown6D8->Unknown00 && ranked);
            }
        }
        pair = mpScreen->getObjectByHashName(GetHashValue32("PairPowerUps"));
        if (pair) {
            pair->setStatic(locked);
            Unknown6E4->setStatic(locked);
            if (!locked) {
                Unknown6E4->setStatic(Unknown6D8->Unknown04 && ranked);
                pair->setStatic(Unknown6D8->Unknown04 && ranked);
            }
        }
        pair = mpScreen->getObjectByHashName(GetHashValue32("PairMultipliers"));
        if (pair) {
            pair->setStatic(locked);
            Unknown6E8->setStatic(locked);
            if (!locked) {
                Unknown6E8->setStatic(Unknown6D8->Unknown0C && ranked);
                pair->setStatic(Unknown6D8->Unknown0C && ranked);
            }
        }
        pair = mpScreen->getObjectByHashName(GetHashValue32("PairPointIcons"));
        if (pair) {
            pair->setStatic(locked);
            Unknown6EC->setStatic(locked);
            if (!locked) {
                Unknown6EC->setStatic(Unknown6D8->Unknown08 && ranked);
                pair->setStatic(Unknown6D8->Unknown08 && ranked);
            }
        }
        cUIThing* text = mpScreen->getObjectByHashName(GetHashValue32("Textselectevent"));
        if (text) {
            text->setStatic(locked);
            Unknown6DC->setStatic(locked);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001AF098__22cFEStateChallengePopupb);
#ifdef SKIP_ASM
void cFEStateChallengePopup::func_001AF098(bool ranked)
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (ranked) {
        Unknown6E4->setCurrentEntryByIndex(1);
        Unknown6E8->setCurrentEntryByIndex(1);
        Unknown6EC->setCurrentEntryByIndex(1);
        Unknown6E0->setCurrentEntryByIndex(0);
    } else {
        if (Unknown6D8->Unknown04) {
            Unknown6E4->setCurrentEntryByIndex(cBERules::getUnknownBit8());
        } else {
            Unknown6E4->setCurrentEntryByIndex(1);
        }
        if (Unknown6D8->Unknown0C) {
            Unknown6E8->setCurrentEntryByIndex(cBERules::getUnknownBit6());
        } else {
            Unknown6E8->setCurrentEntryByIndex(1);
        }
        if (Unknown6D8->Unknown08) {
            Unknown6EC->setCurrentEntryByIndex(cBERules::getUnknownBit7());
        } else {
            Unknown6EC->setCurrentEntryByIndex(1);
        }
        if (newRace->getGameEvent()) {
            newRace->setNumberAI(0);
            newRace->submit();
            Unknown6E0->setCurrentEntryByIndex(0);
        } else {
            Unknown6E0->setCurrentEntryByIndex(D_004A4E8C);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001AF208__22cFEStateChallengePopupP8cUIThingb);
#ifdef SKIP_ASM
// Shows or hides the two arrows beside one of the settings list boxes.
void cFEStateChallengePopup::func_001AF208(cUIThing* widget, bool visible)
{
    if (widget) {
        cUIThing* right = 0;
        cUIThing* left = 0;
        if (widget->getHashName() == GetHashValue32("ListBoxRankedGame")) {
            right = mpScreen->getObjectByHashName(GetHashValue32("InformRight1"));
            left = mpScreen->getObjectByHashName(GetHashValue32("InformLeft1"));
        } else if (widget->getHashName() == GetHashValue32("ListBoxCPURiders")) {
            right = mpScreen->getObjectByHashName(GetHashValue32("InformRight2"));
            left = mpScreen->getObjectByHashName(GetHashValue32("InformLeft2"));
        } else if (widget->getHashName() == GetHashValue32("ListBoxPowerUps")) {
            right = mpScreen->getObjectByHashName(GetHashValue32("InformRight3"));
            left = mpScreen->getObjectByHashName(GetHashValue32("InformLeft3"));
        } else if (widget->getHashName() == GetHashValue32("ListBoxMultipliers")) {
            right = mpScreen->getObjectByHashName(GetHashValue32("InformRight4"));
            left = mpScreen->getObjectByHashName(GetHashValue32("InformLeft4"));
        } else if (widget->getHashName() == GetHashValue32("ListBoxPointicons")) {
            right = mpScreen->getObjectByHashName(GetHashValue32("InformRight5"));
            left = mpScreen->getObjectByHashName(GetHashValue32("InformLeft5"));
        }
        if (right) {
            right->setVisible(visible);
        }
        if (left) {
            left->setVisible(visible);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001AF3E0__22cFEStateChallengePopupP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChallengePopup::func_001AF3E0(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        mpEngine->getStateStack()->func_0039F698();
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onPopupEvent__22cFEStateChallengePopupP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChallengePopup::onPopupEvent(cUIState* state, unsigned int event)
{
    if (state->miMiscData == 0x835) {
        func_001AF3E0(state, event);
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_RODATA("fe/festatenetchallenge", D_004632A8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004632B8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004632D0);

INCLUDE_RODATA("fe/festatenetchallenge", D_004632E0);

INCLUDE_RODATA("fe/festatenetchallenge", D_004632F0);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463300);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463310);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463320);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463330);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463340);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463350);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463360);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463370);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463380);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463390);

INCLUDE_ASM("fe/festatenetchallenge", func_001A8E40__22cFEStateChallengePopupiPv);
#ifdef SKIP_ASM
int cFEStateChallengePopup::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xF3:
        func_001A8A40(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
        break;
    case 0xED:
    case 0xEE:
    case 0xF0:
    case 0xF1:
    case 0xF2:
    case 0x10C:
    case 0x112:
    case 0x113:
        func_001AF688();
        func_001AB178(event);
        break;
    case 0x110:
        func_001AB108();
        break;
    case 0xE3:
        func_001AFA60(mpScreen, data);
        break;
    case 0xE5:
        func_001AFD88(mpScreen, static_cast<tUnknownNetPlayer*>(data));
        break;
    default:
        return cFEStateNet::func_001A8E40(event, data);
    case 0xEF:
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001AF568__22cFEStateChallengePopup);
#ifdef SKIP_ASM
void cFEStateChallengePopup::func_001AF568()
{
    Unknown6D0 = true;
    cUIText* title = static_cast<cUIText*>(
        mpScreen->getObjectByHashName(GetHashValue32("staticTextSetchallenge")));
    if (title) {
        unsigned short message[0x200];
        const char* player = LobbyMan::mLobbyMan->Unknown98;
        sprintf(message, SSXApp->FELocale->getString("kT_240WaitingChallenge"), player);
        title->setUnicodeString(message);
        mpScreen->getObjectByHashName(GetHashValue32("TextSubmit"))->setStatic(true);
        static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("MenuChallenge")))
            ->setSelectedByIndex(7);
        func_001AEC60(1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001AF688__22cFEStateChallengePopup);
#ifdef SKIP_ASM
void cFEStateChallengePopup::func_001AF688()
{
    Unknown6D0 = false;
    cUIText* title = static_cast<cUIText*>(
        mpScreen->getObjectByHashName(GetHashValue32("staticTextSetchallenge")));
    if (title) {
        title->setUnicodeStringByID(GetHashValue32("kT_241SetChallengeOptions"));
        mpScreen->getObjectByHashName(GetHashValue32("TextSubmit"))->setStatic(false);
        func_001AEC60(0);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001AF728__22cFEStateChallengePopupP19cBENewRaceInterfaceP9cUIScreen);
#ifdef SKIP_ASM
void cFEStateChallengePopup::func_001AF728(cBENewRaceInterface* newRace, cUIScreen* screen)
{
    if (screen) {
        cUIText* text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPeak")));
        if (!newRace) {
            text->setAsciiString(" ");
        } else {
            switch (newRace->getLocationPeak()) {
            case 0:
                text->setAsciiString("1");
                break;
            case 1:
                text->setAsciiString("2");
                break;
            case 2:
                text->setAsciiString("3");
                break;
            }
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextEvent")));
        if (!newRace) {
            text->setAsciiString(" ");
        } else {
            if (newRace->getGameEvent()) {
                cBENewRaceInterface* race =
                    static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
                race->setNumberAI(0);
                race->submit();
                Unknown6E0->setCurrentEntryByIndex(0);
                Unknown6E0->setStatic(true);
            }
            text->setAsciiString(newRace->getEventName());
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextCourse")));
        if (!newRace) {
            text->setAsciiString(" ");
        } else {
            text->setAsciiString(newRace->getLocationName());
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001AF930__FP9cUIScreen);
#ifdef SKIP_ASM
// Blanks the other player's details.
void func_001AF930(cUIScreen* screen)
{
    if (screen) {
        cUIText* text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPlayerName")));
        if (text) {
            text->setAsciiString(" ");
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPlayerRank")));
        if (text) {
            text->setAsciiString(" ");
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextNumGames")));
        if (text) {
            text->setAsciiString(" ");
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPlayerWinsRatio")));
        if (text) {
            text->setAsciiString(" ");
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPlayerDisconnects")));
        if (text) {
            text->setAsciiString(" ");
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPlayerConQuality")));
        if (text) {
            text->setAsciiString(" ");
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001AFA60__FP9cUIScreenPv);
#ifdef SKIP_ASM
void func_001AFA60(cUIScreen* screen, void* data)
{
    cBXString player(LobbyMan::mLobbyMan->Unknown98);
    tUnknownPlayerReply* reply = static_cast<tUnknownPlayerReply*>(data);
    tUnknownPlayerStats& stats = reply->Stats;
    LobbyMan::mLobbyMan->UnknownCC = reply->Stats;
    LobbyMan::mLobbyMan->func_0025DD08(player, reply->Unknown14);
    cUIText* text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPlayerName")));
    if (text) {
        text->setAsciiString(player);
    }
    text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPlayerRank")));
    if (text) {
        unsigned short message[0x80];
        const unsigned short* label = SSXApp->FELocale->getString("kT_OVRCMNRanking");
        usprintf(message, "%s %d", label, reply->Stats.Rank);
        text->setUnicodeString(message);
    }
    text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextNumGames")));
    if (text) {
        unsigned short message[0x80];
        const unsigned short* label = SSXApp->FELocale->getString("kT_CMNGamesPlayed");
        usprintf(message, "%s %d", label, reply->Stats.NumGames);
        text->setUnicodeString(message);
    }
    text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPlayerWinsRatio")));
    if (text) {
        float ratio = 0.0f;
        if (reply->Stats.NumGames > reply->Stats.Wins) {
            ratio = static_cast<float>(reply->Stats.Wins) / static_cast<float>(reply->Stats.NumGames) * 100.0f;
        } else if (reply->Stats.Wins) {
            ratio = 100.0f;
        }
        unsigned short message[0x80];
        const unsigned short* label = SSXApp->FELocale->getString("kT_CMNWinRatio");
        usprintf(message, "%s %d / %d     %02.2f%%", label, stats.Wins, stats.NumGames, ratio);
        text->setUnicodeString(message);
    }
    text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPlayerDisconnects")));
    if (text) {
        unsigned short message[0x80];
        const unsigned short* label = SSXApp->FELocale->getString("kT_CMNDisconnects");
        usprintf(message, "%s %d", label, stats.Disconnects);
        text->setUnicodeString(message);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001AFD88__FP9cUIScreenP17tUnknownNetPlayer);
#ifdef SKIP_ASM
void func_001AFD88(cUIScreen* screen, tUnknownNetPlayer* player)
{
    cUIText* text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPlayerConQuality")));
    if (text) {
        text->setUnicodeStringByID(GetHashValue32("kT_CMNConnection"));
        func_001AAD50(screen, 0, player->Unknown0C);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", __30cFEStateChallengeReceivedPopupP9cUIEngineP8cUIStatePCc);
#ifdef SKIP_ASM
cFEStateChallengeReceivedPopup::cFEStateChallengeReceivedPopup(cUIEngine* engine, cUIState* parentState,
                                                               const char* name)
    : cFEStateNet(engine, parentState), mName(name)
{
    Unknown6D4 = 0;
    mHashName = 0x40;
    D_004A4E88 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onCreateScreen__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::onCreateScreen()
{
    updateSkip();
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("241challenge_received_popup"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
        cChallenger* challenge = BuddyMan::func_unknownInstance()->func_00263270(mName);
        LobbyMan::mLobbyMan->Unknown98 = mName;
        LobbyMan::mLobbyMan->UnknownCC = challenge->Stats;
        if (challenge) {
            LobbyMan::mLobbyMan->Unknown8C = static_cast<const char*>(challenge->Unknown04);
            MEM_fill(&cBERules::mRules, 0, sizeof(cBERules::mRules));
            cBERules::mRules.MyRules.UnknownBit6 = challenge->Unknown18;
            cBERules::mRules.MyRules.UnknownBit7 = challenge->Unknown24;
            cBERules::mRules.MyRules.UnknownBit8 = challenge->Unknown1C;
            cBENewRaceInterface* newRace =
                static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
            newRace->setLocationID(challenge->Location);
            newRace->setGameMode(static_cast<eBEGameMode>(challenge->GameMode));
            newRace->setGameEvent(static_cast<eBEGameEvent>(challenge->GameEvent));
            newRace->setNumberAI(challenge->NumberAI);
            newRace->submit();
            cBENetworkInterface* network =
                static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
            network->networkOpt.bIsRankedGame = challenge->Ranked;
            network->submit();
            func_001B0850(newRace, mpScreen);
            LobbyMan::mLobbyMan->func_0025E6D0(LobbyMan::mLobbyMan->Unknown98);
            func_001AF930(mpScreen);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", updateSkip__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::updateSkip()
{
    if (!BuddyMan::mBuddyMan) {
        BuddyMan::func_00260F80();
    }
    if (!BuddyMan::mBuddyMan->func_00261460()) {
        BuddyMan::mBuddyMan->func_002613C8();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->func_0025B800();
    }
    BuddyMan::mBuddyMan->func_00262768(1, 8, mName, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onUpdate__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onWidgetCreate__30cFEStateChallengeReceivedPopupP8cUIThing);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("TextTitle")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextAccept")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_BTNAccept"));
        widget->setMiscData(11);
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextDecline")) {
        widget->setMiscData(12);
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextPlayerName")) {
        static_cast<cUIText*>(widget)->setAsciiString(LobbyMan::mLobbyMan->Unknown98);
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextSelectPeakEvent")) {
        widget->setMiscData(7);
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("PeakLabel")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_OVRCMNPeakColon"));
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("CourseLabel")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_OVRCMNCourseColon"));
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("EventLabel")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_OVRCMNEventColon"));
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextRankedGame")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextRankedGameResult")) {
        static_cast<cUIText*>(widget)->setAsciiString("True");
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextCPURidersResult")) {
        cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (newRace->getAIRiders_Num() == 0) {
            static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_CMNHUDNone"));
        } else {
            char text[0x10];
            sprintf(text, "%d", newRace->getAIRiders_Num());
            static_cast<cUIText*>(widget)->setAsciiString(text);
        }
    } else if (widget->getHashName() == GetHashValue32("TextPowerUpsResult")) {
        if (cBERules::getUnknownBit8()) {
            static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_CMNNo"));
        } else {
            static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_CMNYes"));
        }
        static_cast<cUIText*>(widget)->setAsciiString("True");
    } else if (widget->getHashName() == GetHashValue32("TextMultipliersResult")) {
        if (cBERules::getUnknownBit6()) {
            static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_CMNNo"));
        } else {
            static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_CMNYes"));
        }
    } else if (widget->getHashName() == GetHashValue32("TextPointiconsResult")) {
        if (cBERules::getUnknownBit7()) {
            static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_CMNNo"));
        } else {
            static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_CMNYes"));
        }
        // Retail tests TextRankedGameResult and TextCPURidersResult again below; those branches can never run.
    } else if (widget->getHashName() == GetHashValue32("TextEventResult")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextCourseResult")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextRankedGameResult")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextCPURidersResult")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("MenuChallenge")) {
        widget->setWrap(true);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onWidgetEvent__30cFEStateChallengeReceivedPopupP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget) {
        switch (event) {
        case 5:
            switch (widget->mMiscData) {
            case 0xB:
                if (Unknown6D4 == 0) {
                    func_001B0C08();
                    LobbyMan::mLobbyMan->func_0025FB58(LobbyMan::mLobbyMan->Unknown98, mCurrentCtrl);
                }
                break;
            case 0xC:
                func_001B0E10();
                break;
            }
            break;
        case 7:
            break;
        default:
            cFEStateNet::onWidgetEvent(widget, event);
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onPopupEvent__30cFEStateChallengeReceivedPopupP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::onPopupEvent(cUIState* state, unsigned int event)
{
    if (state->miMiscData == 0x835) {
        func_001B0628(state, event);
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B0628__30cFEStateChallengeReceivedPopupP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::func_001B0628(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        mpEngine->getStateStack()->func_0039F698();
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onGainTransition__30cFEStateChallengeReceivedPopupb);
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

INCLUDE_ASM("fe/festatenetchallenge", onWidgetMenu__30cFEStateChallengeReceivedPopupP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateChallengeReceivedPopup::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data)
{
    switch (event) {
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_RODATA("fe/festatenetchallenge", D_00463468);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463480);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463498);

INCLUDE_RODATA("fe/festatenetchallenge", D_004634B8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004634C8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004634D8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004634E8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004634F8);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463508);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463520);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463538);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463550);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463568);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463580);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463590);

INCLUDE_RODATA("fe/festatenetchallenge", D_004635A8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004635C0);

INCLUDE_RODATA("fe/festatenetchallenge", D_004635D8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004635F8);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463608);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463618);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463628);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463640);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463658);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463670);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463688);

INCLUDE_RODATA("fe/festatenetchallenge", D_004636A0);

INCLUDE_RODATA("fe/festatenetchallenge", D_004636B0);

INCLUDE_ASM("fe/festatenetchallenge", func_001A8E40__30cFEStateChallengeReceivedPopupiPv);
#ifdef SKIP_ASM
int cFEStateChallengeReceivedPopup::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xEF:
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::func_00260F80();
        }
        if (!BuddyMan::mBuddyMan->func_00261460()) {
            BuddyMan::mBuddyMan->func_002613C8();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->func_0025B800();
        }
        BuddyMan::mBuddyMan->func_00263018(mName);
        break;
    case 0x110:
        func_001AB108();
        break;
    case 0xED:
    case 0xEE:
    case 0xF0:
    case 0xF1:
    case 0xF2:
    case 0x10C:
    case 0x112:
    case 0x113:
        func_001B0C08();
        func_001AB178(event);
        break;
    case 0xF3:
        func_001A8A40(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
        break;
    case 0xE3:
        func_001AFA60(mpScreen, data);
        break;
    case 0xE5:
        func_001AFD88(mpScreen, static_cast<tUnknownNetPlayer*>(data));
        break;
    default:
        return cFEStateNet::func_001A8E40(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B0850__30cFEStateChallengeReceivedPopupP12cBEInterfaceP9cUIScreen);
#ifdef SKIP_ASM
// Fills the received challenge's settings texts (blank without newRace).
void cFEStateChallengeReceivedPopup::func_001B0850(cBEInterface* playerInterface, cUIScreen* screen)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(playerInterface);
    if (screen) {
        cUIText* text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextEventResult")));
        if (text) {
            if (!newRace) {
                text->setAsciiString(D_004A1390);
            } else {
                text->setAsciiString(newRace->getEventName());
            }
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextCourseResult")));
        if (text) {
            if (!newRace) {
                text->setAsciiString(D_004A1390);
            } else {
                text->setAsciiString(newRace->getLocationName());
            }
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextRankedGameResult")));
        if (text) {
            if (!newRace) {
                text->setAsciiString(D_004A1390);
            } else {
                SSXApp->getBE()->getInterface(kInt_Network);
                if (cBENetworkInterface::networkOpt.bIsRankedGame) {
                    text->setUnicodeStringByID(GetHashValue32("kT_CMNYes"));
                } else {
                    text->setUnicodeStringByID(GetHashValue32("kT_CMNNo"));
                }
            }
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPowerupsResult")));
        if (text) {
            if (!newRace) {
                text->setAsciiString(D_004A1390);
            } else if (cBERules::getUnknownBit8()) {
                text->setUnicodeStringByID(GetHashValue32("kT_CMNNo"));
            } else {
                text->setUnicodeStringByID(GetHashValue32("kT_CMNYes"));
            }
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextMultipliersResult")));
        if (text) {
            if (!newRace) {
                text->setAsciiString(D_004A1390);
            } else if (cBERules::getUnknownBit6()) {
                text->setUnicodeStringByID(GetHashValue32("kT_CMNNo"));
            } else {
                text->setUnicodeStringByID(GetHashValue32("kT_CMNYes"));
            }
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPointiconsResult")));
        if (text) {
            if (!newRace) {
                text->setAsciiString(D_004A1390);
            } else if (cBERules::getUnknownBit7()) {
                text->setUnicodeStringByID(GetHashValue32("kT_CMNNo"));
            } else {
                text->setUnicodeStringByID(GetHashValue32("kT_CMNYes"));
            }
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextCPURidersResult")));
        if (text) {
            if (!newRace) {
                text->setAsciiString(D_004A1390);
            } else {
                cBENewRaceInterface* race =
                    static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
                int numAI = race->getAIRiders_Num();
                if (numAI <= 0) {
                    text->setUnicodeStringByID(GetHashValue32("kT_CMNHUDNone"));
                } else {
                    char number[0x10];
                    sprintf(number, D_004A12C0, numAI);
                    text->setAsciiString(number);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B0C08__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::func_001B0C08()
{
    Unknown6D4 = 1;
    if (mpScreen) {
        cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("TextDecline"));
        if (thing) {
            thing->setFocus(true);
        }
        cUIMenu* menu =
            static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("MenuChallenge")));
        if (menu) {
            menu->setSelectedByIndex(1);
        }
        thing = mpScreen->getObjectByHashName(GetHashValue32("staticTextSetchallenge"));
        if (thing) {
            thing->setVisible(true);
            static_cast<cUIText*>(thing)->setUnicodeStringByID(GetHashValue32("kT_OVRCMNWaitPlayer"));
        }
        thing = mpScreen->getObjectByHashName(GetHashValue32("TextAccept"));
        if (thing) {
            thing->setStatic(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B0D30__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::func_001B0D30()
{
    Unknown6D4 = 0;
    if (mpScreen) {
        cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("TextAccept"));
        if (thing) {
            thing->setStatic(false);
        }
        thing = mpScreen->getObjectByHashName(GetHashValue32("staticTextSetchallenge"));
        if (thing) {
            thing->setVisible(false);
        }
        thing = mpScreen->getObjectByHashName(GetHashValue32("TextDecline"));
        if (thing) {
            static_cast<cUIText*>(thing)->setUnicodeStringByID(GetHashValue32("kT_BTNDecline"));
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B0E10__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::func_001B0E10()
{
    func_001B0C08();
    if (Unknown6D4) {
        LobbyMan::mLobbyMan->func_0025F740(0);
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::func_00260F80();
        }
        if (!BuddyMan::mBuddyMan->func_00261460()) {
            BuddyMan::mBuddyMan->func_002613C8();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->func_0025B800();
        }
        BuddyMan::mBuddyMan->func_00263018(LobbyMan::mLobbyMan->Unknown98);
        func_00263BA8(func_002591D0(), 2);
    } else {
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::func_00260F80();
        }
        if (!BuddyMan::mBuddyMan->func_00261460()) {
            BuddyMan::mBuddyMan->func_002613C8();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->func_0025B800();
        }
        BuddyMan::mBuddyMan->func_00263018(LobbyMan::mLobbyMan->Unknown98);
    }
    mpParentState->onPopupEvent(this, 0x14);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B0F28__Fi);
#ifdef SKIP_ASM
int func_001B0F28(int c)
{
    for (int i = 0; i < 10; i++) {
        if (c == kCharSelectOrder[i]) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", __29cFEStateOnlineCharacterSelectP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOnlineCharacterSelect::cFEStateOnlineCharacterSelect(cUIEngine* engine)
    : cFEStateNet(engine, 0)
{
    Unknown6DC = 1;
    mHashName = 0x41;
    Unknown6D8 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onCreateScreen__29cFEStateOnlineCharacterSelect);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::onCreateScreen()
{
    Unknown6E0 = 0;
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("245online_char_select"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    for (int i = 0; i < 0x1E; i++) {
        func_001B1B98(i, 1, false);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onUpdate__29cFEStateOnlineCharacterSelect);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onGainTransition__29cFEStateOnlineCharacterSelectb);
#ifdef SKIP_ASM
bool cFEStateOnlineCharacterSelect::onGainTransition(bool gain)
{
    if (gain) {
        func_001B1B10(reinterpret_cast<int>(Unknown6D0->getCurrentEntryData()), 0);
        SSXApp->getBE()->getInterface(kInt_Network);
        if (cBENetworkInterface::networkOpt.Unknown32C >= 0) {
            func_001B1760(cBENetworkInterface::networkOpt.Unknown32C);
            func_001B1B10(cBENetworkInterface::networkOpt.Unknown32C, 1);
        }
        func_001B1808();
        Unknown6DC = 0;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onWidgetCreate__29cFEStateOnlineCharacterSelectP8cUIThing);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("LBChallengerSelect")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        list->mAttr.mOrientation = 0;
        for (int i = 0; i < 10; i++) {
            cBECharacterInterface* characters =
                static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
            list->addEntryByAsciiString(characters->getShortNameByCharacter(kCharSelectOrder[i], 0),
                                        reinterpret_cast<void*>(kCharSelectOrder[i]));
        }
        list->mAttr.mOrientation = 0;
        list->setVisible(true);
        cBENewPlayerInterface* player =
            static_cast<cBENewPlayerInterface*>(SSXApp->getBE()->getInterface(kInt_Newplayer));
        int character = player->getPlayerCharID(0);
        Unknown6E0 = character;
        list->setCurrentEntryByIndex(func_001B0F28(character));
        Unknown6D0 = list;
        list->setUseStaticColour(true);
    } else if (widget->getHashName() == GetHashValue32("TextOpponentSelect")) {
        static_cast<cUIText*>(widget)->setAsciiString(" ");
        tARGB colour;
        widget->setColour((colour.set(1.0f, 0.0f, 0.0f, 0.0f), colour));
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onWidgetEvent__29cFEStateOnlineCharacterSelectP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget) {
        switch (event) {
        case cUIState::kONNEXT:
            if (Unknown6DC == 0 && cSetupMan::mSetupMan) {
                if (Unknown6E0 != reinterpret_cast<int>(Unknown6D0->getCurrentEntryData())) {
                    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(
                        SSXApp->getBE()->getInterface(kInt_Newplayer));
                    player->setPlayerCheatCharID(0, 0);
                    player->submit();
                }
                cSetupMan* setup = cSetupMan::mSetupMan;
                setup->func_00265018(Unknown6D0->getCurrentEntryData());
                Unknown6D8 = mCurrentCtrl;
                widget->setStatic(true);
                func_001B1A08(true, false);
                Unknown6DC = 1;
            }
            break;
        case cUIState::kONPREV:
            if (Unknown6DC == 0) {
                cScreenPopup* popup = createPopup();
                popup->info.setPopupType(2);
                popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNCancelChallenge"));
                popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
                popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
                popup->info.miMiscData = 0x838;
                popup->info.setDefaultOption(1);
                func_001A9BC0(popup);
            } else {
                cSetupMan::mSetupMan->func_00265140();
                widget->setStatic(false);
                func_001B1A08(false, false);
                Unknown6DC = 0;
            }
            break;
        case cUIState::kONCHANGE:
            if (widget->getHashName() == GetHashValue32("LBChallengerSelect")) {
                cSetupMan* setup = cSetupMan::mSetupMan;
                setup->func_00264F88(Unknown6D0->getCurrentEntryData());
                func_001B1B10(reinterpret_cast<int>(Unknown6D0->getCurrentEntryData()), 0);
            }
        default:
            cFEStateNet::onWidgetEvent(widget, event);
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001DE868__29cFEStateOnlineCharacterSelectP8cUIState);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(3);
    help->muiScreenName = GetHashValue32("kT_HELP245SelectCharacter");
    help->setDescription(0, GetHashValue32("kT_HELP245SelectCharacterMessage"));
    help->setOption(0, GetHashValue32("kT_HELP245ChangeCharacter"), 4);
    help->setOption(1, GetHashValue32("kT_HELP245SelectCharacterButton"), 0);
    help->setOption(2, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onInputBegin__29cFEStateOnlineCharacterSelectP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateOnlineCharacterSelect::onInputBegin(cUIInput* input)
{
    if (Unknown6DC != 0 || cSetupMan::mSetupMan == 0) {
        return !input->isPrevious();
    }
    return false;
}
#endif

INCLUDE_RODATA("fe/festatenetchallenge", D_00463798);

INCLUDE_RODATA("fe/festatenetchallenge", D_004637B0);

INCLUDE_RODATA("fe/festatenetchallenge", D_004637C0);

INCLUDE_RODATA("fe/festatenetchallenge", D_004637D0);

INCLUDE_RODATA("fe/festatenetchallenge", D_004637E0);

INCLUDE_RODATA("fe/festatenetchallenge", D_004637F0);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463800);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463818);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463830);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463848);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463868);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463890);

INCLUDE_RODATA("fe/festatenetchallenge", D_004638B0);

INCLUDE_ASM("fe/festatenetchallenge", func_001A8E40__29cFEStateOnlineCharacterSelectiPv);
#ifdef SKIP_ASM
int cFEStateOnlineCharacterSelect::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xF3: {
        cBENetworkInterface* network =
            static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
        if (network->networkOpt.Unknown32C >= 0) {
            func_001B1760(network->networkOpt.Unknown32C);
            func_001B1B10(network->networkOpt.Unknown32C, 1);
        }
        break;
    }
    case 0xF5:
        func_001B1A08(true, true);
        break;
    case 0xF7:
        func_001B1A08(false, true);
        break;
    case 0xEE:
    case 0xF1:
    case 0xF8:
    case 0xFA:
    case 0x112:
    case 0x113:
        func_001AB288(event);
        break;
    case 0xF6:
        func_001A8A40(new ("cFEStateBraggingRights", 0, 0) cFEStateBraggingRights(mpEngine));
        break;
    case 0x10C:
        if (LobbyMan::mLobbyMan->func_0025DA90() && D_004A4E88 == 0) {
            func_001A8A40(new ("cFEStateChatRoom", 0, 0) cFEStateChatRoom(mpEngine));
        } else {
            func_001A8A40(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        }
        break;
    default:
        return cFEStateNet::func_001A8E40(event, data);
    case 0xE0:
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B1760__29cFEStateOnlineCharacterSelecti);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::func_001B1760(int index)
{
    if (mpScreen) {
        cBECharacterInterface* characters =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        const char* name = characters->getShortNameByCharacter(index, 0);
        cUIText* text = static_cast<cUIText*>(
            mpScreen->getObjectByHashName(GetHashValue32("TextOpponentSelect")));
        text->setVisible(true);
        text->setAsciiString(name);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B1808__29cFEStateOnlineCharacterSelect);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::func_001B1808()
{
    if (mpScreen) {
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextPlayerName")));
        if (text) {
            text->setAsciiString(LobbyMan::mLobbyMan->Unknown80);
            text->setVisible(true);
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextChallengerName")));
        if (text) {
            text->setAsciiString(LobbyMan::mLobbyMan->Unknown98);
            text->setVisible(true);
        }
        unsigned short rank[0x80];
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextPlayerRank")));
        if (text) {
            LobbyMan* lobby = LobbyMan::mLobbyMan;
            unsigned short* label = SSXApp->FELocale->getString("kT_OVRCMNRanking");
            usprintf(rank, D_004A1A88, label, lobby->UnknownB8.Rank);
            text->setUnicodeString(rank);
            text->setVisible(true);
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextChallengerRank")));
        if (text) {
            LobbyMan* lobby = LobbyMan::mLobbyMan;
            unsigned short* label = SSXApp->FELocale->getString("kT_OVRCMNRanking");
            usprintf(rank, D_004A1A88, label, lobby->UnknownCC.Rank);
            text->setUnicodeString(rank);
            text->setVisible(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B1A08__29cFEStateOnlineCharacterSelectbT1);
#ifdef SKIP_ASM
// Moves the player's (or, with opponent, the challenger's) frame two draw layers up when selected, down when not.
void cFEStateOnlineCharacterSelect::func_001B1A08(bool selected, bool opponent)
{
    if (mpScreen) {
        cUIThing* frame;
        if (opponent) {
            frame = mpScreen->getObjectByHashName(GetHashValue32("frameChallenger"));
            cUIThing* name = mpScreen->getObjectByHashName(GetHashValue32("TextOpponentSelect"));
            tARGB colour;
            name->setColour((colour.set(1.0f, 0.0f, 0.0f, 0.0f), colour));
        } else {
            frame = mpScreen->getObjectByHashName(GetHashValue32("framePlayer"));
        }
        if (frame) {
            unsigned char layer = frame->getDrawLayer();
            if (selected) {
                frame->setDrawLayer(layer + 2);
            } else {
                frame->setDrawLayer(layer - 2);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B1B10__29cFEStateOnlineCharacterSelectii);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::func_001B1B10(int selected, int unknown)
{
    for (int i = 0; i < 0x1E; i++) {
        if (i == selected && unknown) {
            func_001B1760(i);
        }
        func_001B1B98(i, unknown, i == selected);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B1B98__29cFEStateOnlineCharacterSelectiib);
#ifdef SKIP_ASM
// Shows or hides a rider's frame ("<rider>R" or "<rider>L") and fills the stat bars for the selected one.
void cFEStateOnlineCharacterSelect::func_001B1B98(int index, int opponent, bool selected)
{
    if (static_cast<unsigned int>(index) <= 0x1E) {
        char name[0x30];
        if (opponent) {
            sprintf(name, D_004A19F8, D_004412C8[index], D_004A1B18);
        } else {
            sprintf(name, D_004A19F8, D_004412C8[index], D_004A1B20);
        }
        cUIThing* frame = mpScreen->getObjectByHashName(GetHashValue32(name));
        if (frame) {
            frame->setVisible(selected);
        }
        if (selected) {
            cBEStatInterface* stats = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
            cBENetworkInterface* network =
                static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
            int values[7];
            char number[0x10];
            char* valueName;
            char* attributeName;
            if (opponent) {
                valueName = D_00441350;
                attributeName = D_00441378;
                for (int i = 0; i < 7; i++) {
                    values[i] = network->networkOpt.oppCharacterAttributes[i];
                }
            } else {
                valueName = D_00441340;
                attributeName = D_00441360;
                if (network->networkOpt.bIsRankedGame) {
                    for (int i = 0; i < 7; i++) {
                        values[i] = 0x28;
                    }
                } else {
                    values[0] = stats->getHumanAccel(0, index);
                    values[1] = stats->getHumanEdging(0, index);
                    values[2] = stats->getHumanSpeed(0, index);
                    values[3] = stats->getHumanSpin(0, index);
                    values[4] = stats->getHumanStability(0, index);
                    values[5] = stats->getHumanToughness(0, index);
                    values[6] = stats->getHumanTrick(0, index);
                }
            }
            for (int i = 0; i < 7; i++) {
                char digit = i + '0';
                valueName[0] = digit;
                cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(valueName)));
                attributeName[0] = digit;
                cUIProgress* bar =
                    static_cast<cUIProgress*>(mpScreen->getObjectByHashName(GetHashValue32(attributeName)));
                if (text && bar) {
                    sprintf(number, D_004A12C0, values[i] / 5);
                    text->setVisible(true);
                    text->setAsciiString(number);
                    bar->mNumValues = 0x37;
                    bar->setValue(values[i]);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onPopupEvent__29cFEStateOnlineCharacterSelectP8cUIStateUi);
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
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B1F18__29cFEStateOnlineCharacterSelectP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::func_001B1F18(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        if (cSetupMan::mSetupMan) {
            cSetupMan::mSetupMan->func_00265768(0xF9);
        }
        cFEStateNet::onPopupEvent(state, 0xF);
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", __16cFEStateChatRoomP9cUIEngine);
#ifdef SKIP_ASM
cFEStateChatRoom::cFEStateChatRoom(cUIEngine* engine)
    : cFEStateNet(engine, 0)
{
    mHashName = 0x3D;
    Unknown6F8 = 0;
    for (int i = 0; i < 2; i++) {
        Unknown6FC[i] = 0;
        Unknown704[i] = 0;
    }
    Unknown6EC = 0;
    Unknown6F0 = 0;
    Unknown6F4 = 0;
    tARGB colour;
    colour.set(1.0f, 1.0f, 1.0f, 1.0f);
    Unknown72C = colour;
    strcpy(Unknown70C, LobbyMan::mLobbyMan->Unknown80);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", _$_16cFEStateChatRoom);
#ifdef SKIP_ASM
cFEStateChatRoom::~cFEStateChatRoom()
{
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onCreateScreen__16cFEStateChatRoom);
#ifdef SKIP_ASM
void cFEStateChatRoom::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("235chat_room"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        func_001B2378(1);
        func_001B3978(LobbyMan::mLobbyMan->Unknown80);
        Unknown6F0->mAttrTextScroll.mMode = 1;
        Unknown6F0->setInputMap(1);
        Unknown6F0->mSelectedColour = Unknown72C;
        Unknown6F0->mpScrollBar = Unknown6F4;
        cUIThing* up = mpScreen->getObjectByHashName(GetHashValue32("ChatUpArrow"));
        cUIThing* down = mpScreen->getObjectByHashName(GetHashValue32("ChatDownArrow"));
        cUIThing* outline = mpScreen->getObjectByHashName(GetHashValue32("slideroutline2"));
        Unknown6F4->mpUpArrow = up;
        Unknown6F4->mpDownArrow = down;
        Unknown6F4->setUpHighlight("hlu2");
        Unknown6F4->setDownHighlight("hld2");
        Unknown6F4->mpHideOnEmpty = outline;
        Unknown6F4->mUnknown88 = 2;
        cUIThing* up2 = mpScreen->getObjectByHashName(GetHashValue32("UpArrow"));
        cUIThing* down2 = mpScreen->getObjectByHashName(GetHashValue32("DownArrow"));
        cUIThing* outline2 = mpScreen->getObjectByHashName(GetHashValue32("slideroutline1"));
        Unknown6EC->mpUpArrow = up2;
        Unknown6EC->mpDownArrow = down2;
        Unknown6EC->mpHideOnEmpty = outline2;
        Unknown6EC->mUnknown88 = 2;
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", updateSkip__16cFEStateChatRoom);
#ifdef SKIP_ASM
void cFEStateChatRoom::updateSkip()
{
    if (!BuddyMan::mBuddyMan) {
        BuddyMan::func_00260F80();
    }
    if (!BuddyMan::mBuddyMan->func_00261460()) {
        BuddyMan::mBuddyMan->func_002613C8();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->func_0025B800();
    }
    BuddyMan* buddy = BuddyMan::mBuddyMan;
    buddy->func_00262768(1, 3, LobbyMan::mLobbyMan->func_0025DA90(), 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onUpdate__16cFEStateChatRoom);
#ifdef SKIP_ASM
void cFEStateChatRoom::onUpdate()
{
    if (cAppMan::TheAppMan->TimerTick % 10000 == 0) {
        func_001B3BF0();
    }
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B2378__16cFEStateChatRoomi);
#ifdef SKIP_ASM
// Fills the six player list entries from the room's list; arg also selects the room's own entry.
void cFEStateChatRoom::func_001B2378(int arg)
{
    if (mpScreen) {
        int count = LobbyMan::mLobbyMan->func_0025F1B0();
        func_001B3D20(-1, false);
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("PlayerListMenu")));
        if (menu->mScrollItemNum != count) {
            menu->setScrollableMenu(count);
        }
        if (count < 7) {
            Unknown704[0] = 0;
        }
        char itemName[] = "PlayerListItem00";
        cBXString player;
        int flag = 0;
        for (int i = 5; i >= 0; i--) {
            int index = Unknown704[0] + i;
            sprintf(itemName, "PlayerListItem%02d", i);
            cUIText* item = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(itemName)));
            tARGB colour;
            item->setColour((colour.set(1.0f, 0.0f, 0.0f, 0.0f), colour));
            if (index < count) {
                player = LobbyMan::mLobbyMan->func_0025F1E0(index, &flag);
                if (flag) {
                    unsigned short title[0x80];
                    func_001B25E0(LobbyMan::mLobbyMan->func_0025DA90(), title);
                    if (!LobbyMan::mLobbyMan->func_0025DA90()) {
                        func_001A8A40(new ("cFEStateLobbyMenu", 0, 0) cFEStateLobbyMenu(mpEngine));
                    }
                    static_cast<cUIText*>(Unknown6E8)->setUnicodeString(title);
                }
            } else {
                player = D_004A1390;
            }
            item->setAsciiString(player);
            item->setMiscData(index);
        }
        if (arg) {
            func_001B3978(Unknown70C);
        }
        func_001B3BF0();
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B25E0__FPCcPUs);
#ifdef SKIP_ASM
// Splits "<level>.<name>" and writes the localised level, a space and the name.
void func_001B25E0(const char* source, unsigned short* dest)
{
    if (source) {
        char level[0x80];
        char name[0x80];
        unsigned short wideName[0x80];
        int i;
        for (i = 0; source[i] != '.' && i < 0x7F; i++) {
            level[i] = source[i];
        }
        level[i] = 0;
        i++;
        name[0] = ' ';
        int j;
        for (j = 1; source[i] != 0 && j < 0x80; j++, i++) {
            name[j] = source[i];
        }
        name[j] = 0;
        if (strcmp(level, D_004A1A60) == 0) {
            strcpy(dest, SSXApp->FELocale->getString("kT_POPUP232Elite"));
        } else if (strcmp(level, D_004A1A64) == 0) {
            strcpy(dest, SSXApp->FELocale->getString("kT_POPUP232Advanced"));
        } else if (strcmp(level, D_004A1A68) == 0) {
            strcpy(dest, SSXApp->FELocale->getString("kT_POPUP232Voice"));
        } else if (strcmp(level, D_004A1A6C) == 0) {
            strcpy(dest, SSXApp->FELocale->getString("kT_POPUP232Beginner"));
        } else {
            strcpy(dest, level);
        }
        UIAsciiToUnicode(wideName, name);
        func_002C2688(dest, wideName);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B27B0__16cFEStateChatRoomi);
#ifdef SKIP_ASM
// Shows the listed player's name and record; the texts are blank when there is no such player.
void cFEStateChatRoom::func_001B27B0(int player)
{
    int flag = 0;
    cBXString name(LobbyMan::mLobbyMan->func_0025F1E0(player, &flag));
    strcpy(Unknown70C, name);
    if (!mpScreen) {
        return;
    }
    int show = 0;
    if (LobbyMan::mLobbyMan->func_0025F1B0() > 0) {
        show = player < LobbyMan::mLobbyMan->func_0025F1B0();
    }

    cUIText* nameText = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextPlayerName")));
    if (nameText) {
        cUIThing* select = mpScreen->getObjectByHashName(GetHashValue32("Txt_Select"));
        cUIThing* button = mpScreen->getObjectByHashName(GetHashValue32("ps2X"));
        if (select && button) {
            if (flag) {
                button->setVisible(false);
                select->setVisible(false);
            } else {
                button->setVisible(true);
                select->setVisible(true);
            }
        }
        if (show && name.length() > 0) {
            nameText->setAsciiString(name);
        } else {
            nameText->setAsciiString(" ");
        }
    }

    unsigned short text[0x200];
    tUnknownRoomPlayer info;
    LobbyMan::mLobbyMan->func_0025F288(player, &info);

    cUIText* item = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextRanking")));
    if (item) {
        if (show) {
            sprintf(text, D_004A1B30, SSXApp->getFELocale()->getString("kT_CMNRaceRanking"), info.Rank);
            item->setUnicodeString(text);
        } else {
            item->setAsciiString("");
        }
    }
    item = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextGamesPlayed")));
    if (item) {
        if (show) {
            sprintf(text, D_004A1B34, SSXApp->getFELocale()->getString("kT_CMNGamesPlayed"), info.NumGames);
            item->setUnicodeString(text);
        } else {
            item->setAsciiString("");
        }
    }
    item = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextWinRatio")));
    if (item) {
        if (show) {
            float ratio = 0.0f;
            if (info.Wins < info.NumGames) {
                ratio = static_cast<float>(info.Wins) / static_cast<float>(info.NumGames) * 100.0f;
            } else if (info.Wins) {
                ratio = 100.0f;
            }
            sprintf(text, D_004A1B38, SSXApp->getFELocale()->getString("kT_CMNWinRatio"), info.Wins, info.NumGames,
                    ratio);
            item->setUnicodeString(text);
        } else {
            item->setAsciiString("");
        }
    }
    item = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextDisconnects")));
    if (item) {
        if (show) {
            sprintf(text, D_004A1B3C, SSXApp->getFELocale()->getString("kT_CMNDisconnects"), info.Disconnects);
            item->setUnicodeString(text);
        } else {
            item->setAsciiString("");
        }
    }
    item = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextOverallRanking")));
    if (item) {
        if (show) {
            sprintf(text, D_004A1B40, SSXApp->getFELocale()->getString("kT_235OverallRanking"), info.Rank);
            item->setUnicodeString(text);
        } else {
            item->setAsciiString("");
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B2CD0__16cFEStateChatRoomP19tUnknownChatMessage);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B2CD0(tUnknownChatMessage* message)
{
    if (mpScreen && Unknown6F0) {
        unsigned short lineSize = Unknown6F0->mLineSize;
        unsigned short selected = Unknown6F0->mSelectedIndex;
        unsigned short linesOffset = Unknown6F0->mLinesOffset;
        bool empty = lineSize == 0;
        cBXString line(message->Unknown08);
        line += ": ";
        line += message->Unknown0C;
        Unknown6F0->addAsciiString(line);
        func_001A83D8(Unknown6F0, 0x40, 6, lineSize, selected, linesOffset, empty, true);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001DE868__16cFEStateChatRoomP8cUIState);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(6);
    help->muiScreenName = GetHashValue32("kT_HELP235ChatRoom");
    help->setDescription(0, GetHashValue32("kT_HELP235InitiateChallenge"));
    help->setOption(0, GetHashValue32("kT_HELP235ChangePlayer"), 3);
    help->setOption(1, GetHashValue32("kT_HELP235PlayerOptions"), 0);
    help->setOption(2, GetHashValue32("kT_HELP235TypeMessages"), 6);
    help->setOption(3, GetHashValue32("kT_BTNEAMessenger"), 2);
    help->setOption(4, GetHashValue32("kT_HELPCmnPrevious"), 1);
    help->setOption(5, GetHashValue32("kT_HELP235ScrollChat"), 8);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onWidgetCreate__16cFEStateChatRoomP8cUIThing);
#ifdef SKIP_ASM
void cFEStateChatRoom::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("TextRoomName")) {
        Unknown6E8 = widget;
        widget->setVisible(true);
    } else if (hashName == GetHashValue32("TextChatWindowTitle")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_235MessageHistory"));
        widget->setVisible(true);
    } else if (hashName == GetHashValue32("TextPlayerName")) {
        widget->setVisible(true);
        static_cast<cUIText*>(widget)->setAsciiString("");
    } else if (hashName == GetHashValue32("TextAvailablePlayersTitle")) {
        widget->setVisible(true);
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_235AvailablePlayers"));
    } else if (hashName == GetHashValue32("PlayerListMenu")) {
        widget->mAttr.mWrap = 1;
        widget->setFocus(true);
        int count = LobbyMan::mLobbyMan->func_0025F1B0();
        if (count <= 0) {
            static_cast<cUIMenu*>(widget)->setScrollableMenu(6);
        } else {
            static_cast<cUIMenu*>(widget)->setScrollableMenu(count);
        }
        Unknown6FC[0] = static_cast<cUIMenu*>(widget);
    } else if (hashName == GetHashValue32("MenuChat")) {
        widget->setFocus(true);
        Unknown6FC[1] = static_cast<cUIMenu*>(widget);
    } else if (hashName == GetHashValue32("Txt_Select")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_BTNSelect"));
    } else if (hashName == GetHashValue32("Txt_Options")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_BTNOptions"));
    } else if (hashName == GetHashValue32("Txt_Previous")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_BTNPrevious"));
    } else if (hashName == GetHashValue32("Txt_Buddies")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_BTNBuddies"));
    } else if (hashName == GetHashValue32("slider1")) {
        Unknown6EC = static_cast<cUIScrollBar*>(widget);
        widget->mAttr.mOrientation = 1;
    } else if (hashName == GetHashValue32("TextScrollChat")) {
        Unknown6F0 = static_cast<cUITextScroll*>(widget);
    } else if (hashName == GetHashValue32("slider2")) {
        Unknown6F4 = static_cast<cUIScrollBar*>(widget);
        widget->mAttr.mOrientation = 1;
    }
    for (int i = 0; i < 6; i++) {
        char name[0x20];
        sprintf(name, "quality%d", i + 1);
        if (hashName == GetHashValue32(name)) {
            Unknown6D0[i] = widget;
            break;
        }
    }
}
#endif

INCLUDE_RODATA("fe/festatenetchallenge", D_004639A0);

INCLUDE_RODATA("fe/festatenetchallenge", D_004639B8);

INCLUDE_RODATA("fe/festatenetchallenge", D_004639D0);

INCLUDE_RODATA("fe/festatenetchallenge", D_004639E0);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463A08);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463A18);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463A28);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463A38);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463A48);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463A60);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463A78);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463A90);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463AA8);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463AC0);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463AD8);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463AE8);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463AF8);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463B10);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463B20);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463B30);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463B40);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463B58);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463B70);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463B88);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463BA8);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463BC0);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463BD8);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463BF0);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463C08);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463C18);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463C30);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463C48);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463C68);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463C80);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463C90);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463CA0);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463CB0);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463CC0);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463CD0);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463CE0);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463CF0);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463D00);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463D10);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463D20);

INCLUDE_ASM("fe/festatenetchallenge", onWidgetEvent__16cFEStateChatRoomP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateChatRoom::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONNEXT: {
        int index = widget->getMiscData();
        if (!LobbyMan::mLobbyMan->func_0025F248(index)) {
            func_001A9890(LobbyMan::mLobbyMan->func_0025F1E0(index, 0));
            func_001AB370(func_001A98B0(), 1);
        }
        break;
    }
    case cUIState::kONGAINFOCUS: {
        for (int i = 0; i < 6; i++) {
            char name[0x20];
            sprintf(name, "PlayerListItem%02d", i);
            if (widget->getHashName() == GetHashValue32(name)) {
                func_001B3D20(i, true);
                return;
            }
        }
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
    case cUIState::kONLOSEFOCUS: {
        for (int i = 0; i < 6; i++) {
            char name[0x20];
            sprintf(name, "PlayerListItem%02d", i);
            if (widget->getHashName() == GetHashValue32(name)) {
                func_001B3D20(i, false);
                return;
            }
        }
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
    case cUIState::kONPREV: {
        Unknown6F8 = 1;
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(0);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP231ExitingRoom");
        popup->info.mtMessage.eType = 3;
        popup->info.miMiscData = 0x802;
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
        int room = -1;
        LobbyMan::mLobbyMan->func_0025D800(room, 0);
        break;
    }
    case cUIState::kONMISC:
        if (mAttrState.mHasPopup == 0) {
            func_001A9B58();
        }
        break;
    case cUIState::kONKEYBOARDEND:
        func_001B33D8();
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B33D8__16cFEStateChatRoom);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B33D8()
{
    switch (Unknown69C->miMiscData) {
    case 4:
        LobbyMan::mLobbyMan->func_0025AAE0(static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
        break;
    case 2: {
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::func_00260F80();
        }
        if (!BuddyMan::mBuddyMan->func_00261460()) {
            BuddyMan::mBuddyMan->func_002613C8();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->func_0025B800();
        }
        BuddyMan* buddy = BuddyMan::mBuddyMan;
        buddy->func_00262690(func_001A98B0(), static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onGainTransition__16cFEStateChatRoomb);
#ifdef SKIP_ASM
bool cFEStateChatRoom::onGainTransition(bool gain)
{
    if (gain) {
        Unknown6EC->setScrollVisibile(false);
        Unknown6F4->setScrollVisibile(false);
        cUIMenu** menus = Unknown6FC;
        for (int i = 0; i < 2; i++) {
            if (menus[i]) {
                menus[i]->setFocus(true);
            }
        }
        func_001B3978(LobbyMan::mLobbyMan->Unknown80);
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onGainFocus__16cFEStateChatRoomP8cUIState);
#ifdef SKIP_ASM
void cFEStateChatRoom::onGainFocus(cUIState* state)
{
    func_001B3BF0();
    cFEStateNet::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onWidgetMenu__16cFEStateChatRoomP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateChatRoom::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data)
{
    if (event == cUIMenu::kSCROLLUPDATE) {
        if (menu == Unknown6FC[0]) {
            Unknown704[0] = data;
            func_001B2378(0);
            return defaultWidgetMenuResult();
        } else if (menu == Unknown6FC[1]) {
            Unknown704[1] = data;
        }
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_RODATA("fe/festatenetchallenge", D_00463D78);

INCLUDE_ASM("fe/festatenetchallenge", func_001B35B0__16cFEStateChatRoomP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B35B0(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0xF:
        func_001ABCD0(func_001A98B0(), state, event, 0);
        break;
    case 0x10:
        cFEStateNet::onPopupEvent(state, event);
        func_001ABB30(func_001A98B0(), state, event);
        break;
    case 0x11: {
        int result[2];
        func_001ABE58(func_001A98B0(), &result[0]);
        if (result[0] == 1) {
            func_001ABED8();
        } else {
            cFEStateNet::onPopupEvent(state, event);
        }
        break;
    }
    case 0x12: {
        int result[2];
        func_001ABC50(func_001A98B0(), &result[1]);
        if (result[1] == 1) {
            func_001ABED8();
        } else {
            cFEStateNet::onPopupEvent(state, event);
        }
        break;
    }
    case 0x13: {
        Unknown6C4 = 0;
        LobbyMan* lobby = LobbyMan::mLobbyMan;
        lobby->func_0025DF00(func_001A98B0());
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(0);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP235SubmittingAbuse");
        popup->info.mtMessage.eType = 3;
        popup->info.setReceivePrevCommand(false);
        popup->info.miMiscData = 0x805;
        func_001A9BC0(popup);
    }
    default:
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B3760__16cFEStateChatRoomP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B3760(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        mpEngine->getStateStack()->popToFloor();
        func_001A8A40(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B37D8__16cFEStateChatRoomP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B37D8(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        mpEngine->getStateStack()->popToFloor();
        func_001A8A40(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onPopupEvent__16cFEStateChatRoomP8cUIStateUi);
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
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onInputBegin__16cFEStateChatRoomP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateChatRoom::onInputBegin(cUIInput* input)
{
    if (input->isLShift1()) {
        func_001A9150(0, GetHashValue32("kT_POPUP235Chat"), "", false, 4, 0x3F);
        static_cast<cKeyboardPopup*>(Unknown69C)->meType = 0;
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeQuickKeyRow(true);
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(static_cast<eScreenFullKeyboard>(0x4B), true,
                                                                static_cast<eKeyStateType>(2));
        static_cast<cKeyboardPopup*>(Unknown69C)->mbReferEventsToParent = true;
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B3978__16cFEStateChatRoomPCc);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B3978(const char* name)
{
    if (mpScreen) {
        int selected = -1;
        int count = LobbyMan::mLobbyMan->func_0025F1B0();
        for (int i = 0; i < count; i++) {
            if (strcmp(LobbyMan::mLobbyMan->func_0025F1E0(i, 0), name) == 0) {
                selected = i;
                break;
            }
        }
        if (selected >= 0) {
            static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("PlayerListMenu")))
                ->setSelectedByIndex(selected);
        }
    }
}
#endif

INCLUDE_RODATA("fe/festatenetchallenge", D_00463DB8);

INCLUDE_RODATA("fe/festatenetchallenge", D_00463DC8);

INCLUDE_ASM("fe/festatenetchallenge", func_001A8E40__16cFEStateChatRoomiPv);
#ifdef SKIP_ASM
int cFEStateChatRoom::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xE0: {
        char name[0x20];
        strcpy(name, Unknown70C);
        func_001B2378(1);
        func_001B3978(name);
        break;
    }
    case 0xDC:
        if (!LobbyMan::mLobbyMan->func_0025DA90()) {
            func_001A8A40(new ("cFEStateLobbyMenu", 0, 0) cFEStateLobbyMenu(mpEngine));
        } else {
            func_001B2378(1);
        }
        break;
    case 0xE8: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP235Abuse"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x804;
        func_001A9BC0(popup);
        break;
    }
    case 0xDE:
        if (!Unknown6F8) {
            func_001B2CD0(static_cast<tUnknownChatMessage*>(data));
        }
        break;
    case 0xE1:
        func_001B2378(1);
        break;
    case 0xEA:
    case 0xEB:
    case 0xEC:
    case 0xED:
    case 0xEE:
    case 0xEF:
    case 0xF0:
    case 0x106:
    case 0x10A:
    case 0x10B:
        func_001AB3D0(func_001A98B0(), 1);
        break;
    default:
        func_001AB3D0(func_001A98B0(), 1);
        return cFEStateNet::func_001A8E40(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B3BF0__16cFEStateChatRoom);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B3BF0()
{
    int numPlayers = LobbyMan::mLobbyMan->func_0025F1B0();
    for (int i = 0; i < 6; i++) {
        char name[0x20];
        int player = Unknown704[0] + i;
        sprintf(name, "PlayerListItem%02d", i);
        if (player < numPlayers) {
            int hidden = LobbyMan::mLobbyMan->func_0025F248(player);
            Unknown6D0[i]->setVisible(true);
            if (hidden) {
                Unknown6D0[i]->setVisible(false);
            } else {
                tUnknownRoomPlayer info;
                LobbyMan::mLobbyMan->func_0025F288(player, &info);
                func_001AAD50(mpScreen, i, info.Unknown10);
            }
        } else {
            Unknown6D0[i]->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", func_001B3D20__16cFEStateChatRoomib);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B3D20(int item, bool unknown)
{
    if (mpScreen) {
        char name[0x20];
        sprintf(name, "PlayerListItem%02d", item);
        cUIThing* entry = mpScreen->getObjectByHashName(GetHashValue32(name));
        Unknown6EC->setValues(Unknown704[0], 6, LobbyMan::mLobbyMan->func_0025F1B0());
        if (entry || item < 0 || item >= 6) {
            for (int i = 0; i < 6; i++) {
                sprintf(name, "PlayerListItem%02d", i);
                tARGB colour;
                colour.set(1.0f, 0.0f, 0.0f, 0.0f);
                mpScreen->getObjectByHashName(GetHashValue32(name))->setColour(colour);
            }
            cUIThing* highlight = mpScreen->getObjectByHashName(GetHashValue32("hl"));
            if (highlight) {
                if (!unknown) {
                    highlight->setVisible(false);
                } else {
                    sprintf(name, "whitebar%02d", item);
                    cUIThing* bar = mpScreen->getObjectByHashName(GetHashValue32(name));
                    if (bar) {
                        t3Vector pos;
                        bar->getAbsPosition(pos);
                        pos.x += 2.0f;
                        pos.y += 3.0f;
                        highlight->setPosition(pos);
                        highlight->setVisible(true);
                        func_001B27B0(entry->getMiscData());
                        tARGB selected;
                        selected.set(1.0f, 1.0f, 1.0f, 1.0f);
                        entry->setColour(selected);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_RODATA("fe/festatenetchallenge", D_00463EA0);

