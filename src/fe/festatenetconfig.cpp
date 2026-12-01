#include "common.h"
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

#ifdef SKIP_ASM
extern int D_004A33CC;
// The room-name level prefixes func_001B25E0 looks for (small data).
extern const char* D_004A1A60;
extern const char* D_004A1A64;
extern const char* D_004A1A68;
extern const char* D_004A1A6C;
extern char D_004A1390[]; // an empty string
extern const char D_004A12C0[]; // "%d"
extern const char D_004A1B98[]; // "%d: "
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
extern char D_00440F68[];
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
int func_00265CB0(tUnknownLoginState* login);
void func_001AFA60(cUIScreen* screen, void* data);
void func_001AF930(cUIScreen* screen); // blanks the other player's details
void func_00256088();
void func_00264F88(int handle, void* character);
void func_00265018(int handle, void* character);
void func_00265140(int handle);
#endif

INCLUDE_ASM("fe/festatenetconfig", onCreateScreen__22cFEStateChallengePopup);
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
        D_004A3028->func_0025E6D0(D_004A3028->Unknown98);
        func_001AF930(mpScreen);
        if (!Unknown6D4) {
            static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("MenuChallenge")))->setSelectedByIndex(6);
        } else {
            Unknown6D4 = 0;
        }
    }
    if (!D_004A3028->Unknown00) {
        func_001A9930();
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onGainTransition__22cFEStateChallengePopupb);
#ifdef SKIP_ASM
bool cFEStateChallengePopup::onGainTransition(bool gain)
{
    updateSkip();
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onGainFocus__22cFEStateChallengePopupP8cUIState);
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

INCLUDE_ASM("fe/festatenetconfig", onUpdate__22cFEStateChallengePopup);
#ifdef SKIP_ASM
void cFEStateChallengePopup::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetMenu__22cFEStateChallengePopupP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateChallengePopup::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data)
{
    switch (event) {
    case 8:
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetCreate__22cFEStateChallengePopupP8cUIThing);

INCLUDE_ASM("fe/festatenetconfig", func_001AE680__22cFEStateChallengePopup);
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

INCLUDE_ASM("fe/festatenetconfig", onWidgetEvent__22cFEStateChallengePopupP8cUIThingUi);

INCLUDE_ASM("fe/festatenetconfig", updateSkip__22cFEStateChallengePopup);
#ifdef SKIP_ASM
void cFEStateChallengePopup::updateSkip()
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
    D_004A3328->func_00262768(1, 7, D_004A3028->Unknown98, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001AEC60__22cFEStateChallengePopupi);

INCLUDE_ASM("fe/festatenetconfig", func_001AF098__22cFEStateChallengePopupb);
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

INCLUDE_ASM("fe/festatenetconfig", func_001AF208__22cFEStateChallengePopupP8cUIThingb);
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

INCLUDE_ASM("fe/festatenetconfig", func_001AF3E0__22cFEStateChallengePopupP8cUIStateUi);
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

INCLUDE_ASM("fe/festatenetconfig", onPopupEvent__22cFEStateChallengePopupP8cUIStateUi);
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

INCLUDE_ASM("fe/festatenetconfig", func_001A8E40__22cFEStateChallengePopupiPv);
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

INCLUDE_ASM("fe/festatenetconfig", func_001AF568__22cFEStateChallengePopup);
#ifdef SKIP_ASM
void cFEStateChallengePopup::func_001AF568()
{
    Unknown6D0 = 1;
    cUIText* title = static_cast<cUIText*>(
        mpScreen->getObjectByHashName(GetHashValue32("staticTextSetchallenge")));
    if (title) {
        unsigned short message[0x200];
        const char* player = D_004A3028->Unknown98;
        sprintf(message, SSXApp->FELocale->getString("kT_240WaitingChallenge"), player);
        title->setUnicodeString(message);
        mpScreen->getObjectByHashName(GetHashValue32("TextSubmit"))->setStatic(true);
        static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("MenuChallenge")))
            ->setSelectedByIndex(7);
        func_001AEC60(1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001AF688__22cFEStateChallengePopup);
#ifdef SKIP_ASM
void cFEStateChallengePopup::func_001AF688()
{
    Unknown6D0 = 0;
    cUIText* title = static_cast<cUIText*>(
        mpScreen->getObjectByHashName(GetHashValue32("staticTextSetchallenge")));
    if (title) {
        title->setUnicodeStringByID(GetHashValue32("kT_241SetChallengeOptions"));
        mpScreen->getObjectByHashName(GetHashValue32("TextSubmit"))->setStatic(false);
        func_001AEC60(0);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001AF728__22cFEStateChallengePopupP19cBENewRaceInterfaceP9cUIScreen);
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

INCLUDE_ASM("fe/festatenetconfig", func_001AF930__FP9cUIScreen);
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

INCLUDE_ASM("fe/festatenetconfig", func_001AFA60__FP9cUIScreenPv);
#ifdef SKIP_ASM
void func_001AFA60(cUIScreen* screen, void* data)
{
    cBXString player(D_004A3028->Unknown98);
    tUnknownPlayerReply* reply = static_cast<tUnknownPlayerReply*>(data);
    tUnknownPlayerStats& stats = reply->Stats;
    D_004A3028->UnknownCC = reply->Stats;
    D_004A3028->func_0025DD08(player, reply->Unknown14);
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

INCLUDE_ASM("fe/festatenetconfig", func_001AFD88__FP9cUIScreenP17tUnknownNetPlayer);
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

INCLUDE_ASM("fe/festatenetconfig", __30cFEStateChallengeReceivedPopupP9cUIEngineP8cUIStatePCc);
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

INCLUDE_ASM("fe/festatenetconfig", onCreateScreen__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::onCreateScreen()
{
    updateSkip();
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("241challenge_received_popup"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
        tUnknownChallengeInfo* challenge = BuddyMan::func_unknownInstance()->func_00263270(mName);
        D_004A3028->Unknown98 = mName;
        D_004A3028->UnknownCC = challenge->Stats;
        if (challenge) {
            D_004A3028->Unknown8C = challenge->Unknown04;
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
            D_004A3028->func_0025E6D0(D_004A3028->Unknown98);
            func_001AF930(mpScreen);
        }
    }
}
#endif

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
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetCreate__30cFEStateChallengeReceivedPopupP8cUIThing);

INCLUDE_ASM("fe/festatenetconfig", onWidgetEvent__30cFEStateChallengeReceivedPopupP8cUIThingUi);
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
                    D_004A3028->func_0025FB58(D_004A3028->Unknown98, mCurrentCtrl);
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

INCLUDE_ASM("fe/festatenetconfig", onPopupEvent__30cFEStateChallengeReceivedPopupP8cUIStateUi);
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

INCLUDE_ASM("fe/festatenetconfig", func_001B0628__30cFEStateChallengeReceivedPopupP8cUIStateUi);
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

INCLUDE_ASM("fe/festatenetconfig", func_001A8E40__30cFEStateChallengeReceivedPopupiPv);
#ifdef SKIP_ASM
int cFEStateChallengeReceivedPopup::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xEF:
        if (!D_004A3328) {
            BuddyMan::func_00260F80();
        }
        if (!D_004A3328->func_00261460()) {
            D_004A3328->func_002613C8();
        }
        if (!D_004A3328) {
            D_004A3028->func_0025B800();
        }
        D_004A3328->func_00263018(mName);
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

INCLUDE_ASM("fe/festatenetconfig", func_001B0850__30cFEStateChallengeReceivedPopupP12cBEInterfaceP9cUIScreen);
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

INCLUDE_ASM("fe/festatenetconfig", func_001B0C08__30cFEStateChallengeReceivedPopup);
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

INCLUDE_ASM("fe/festatenetconfig", func_001B0D30__30cFEStateChallengeReceivedPopup);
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

INCLUDE_ASM("fe/festatenetconfig", func_001B0E10__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::func_001B0E10()
{
    func_001B0C08();
    if (Unknown6D4) {
        D_004A3028->func_0025F740(0);
        if (!D_004A3328) {
            BuddyMan::func_00260F80();
        }
        if (!D_004A3328->func_00261460()) {
            D_004A3328->func_002613C8();
        }
        if (!D_004A3328) {
            D_004A3028->func_0025B800();
        }
        D_004A3328->func_00263018(D_004A3028->Unknown98);
        func_00263BA8(func_002591D0(), 2);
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
        D_004A3328->func_00263018(D_004A3028->Unknown98);
    }
    mpParentState->onPopupEvent(this, 0x14);
}
#endif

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
    : cFEStateNet(engine, 0)
{
    Unknown6DC = 1;
    mHashName = 0x41;
    Unknown6D8 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onCreateScreen__29cFEStateOnlineCharacterSelect);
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

INCLUDE_ASM("fe/festatenetconfig", onUpdate__29cFEStateOnlineCharacterSelect);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onGainTransition__29cFEStateOnlineCharacterSelectb);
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

INCLUDE_ASM("fe/festatenetconfig", onWidgetCreate__29cFEStateOnlineCharacterSelectP8cUIThing);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("LBChallengerSelect")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        list->mAttr.mOrientation = 0;
        for (int i = 0; i < 10; i++) {
            cBECharacterInterface* characters =
                static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
            list->addEntryByAsciiString(characters->func_0014EEC8(D_00440F68[i], 0),
                                        reinterpret_cast<void*>(D_00440F68[i]));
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

INCLUDE_ASM("fe/festatenetconfig", onWidgetEvent__29cFEStateOnlineCharacterSelectP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget) {
        switch (event) {
        case 5:
            if (Unknown6DC == 0 && D_004A33CC) {
                if (Unknown6E0 != reinterpret_cast<int>(Unknown6D0->getCurrentEntryData())) {
                    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(
                        SSXApp->getBE()->getInterface(kInt_Newplayer));
                    player->setPlayerCheatCharID(0, 0);
                    player->submit();
                }
                int handle = D_004A33CC;
                func_00265018(handle, Unknown6D0->getCurrentEntryData());
                Unknown6D8 = mCurrentCtrl;
                widget->setStatic(true);
                func_001B1A08(true, false);
                Unknown6DC = 1;
            }
            break;
        case 6:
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
                func_00265140(D_004A33CC);
                widget->setStatic(false);
                func_001B1A08(false, false);
                Unknown6DC = 0;
            }
            break;
        case 9:
            if (widget->getHashName() == GetHashValue32("LBChallengerSelect")) {
                int handle = D_004A33CC;
                func_00264F88(handle, Unknown6D0->getCurrentEntryData());
                func_001B1B10(reinterpret_cast<int>(Unknown6D0->getCurrentEntryData()), 0);
            }
        default:
            cFEStateNet::onWidgetEvent(widget, event);
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001DE868__29cFEStateOnlineCharacterSelectP8cUIState);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->func_001DA528(3);
    help->muiScreenName = GetHashValue32("kT_HELP245SelectCharacter");
    help->func_001DA530(0, GetHashValue32("kT_HELP245SelectCharacterMessage"));
    help->func_001DA510(0, GetHashValue32("kT_HELP245ChangeCharacter"), 4);
    help->func_001DA510(1, GetHashValue32("kT_HELP245SelectCharacterButton"), 0);
    help->func_001DA510(2, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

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

INCLUDE_ASM("fe/festatenetconfig", func_001A8E40__29cFEStateOnlineCharacterSelectiPv);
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
        if (D_004A3028->func_0025DA90() && D_004A4E88 == 0) {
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

INCLUDE_ASM("fe/festatenetconfig", func_001B1760__29cFEStateOnlineCharacterSelecti);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::func_001B1760(int index)
{
    if (mpScreen) {
        cBECharacterInterface* characters =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        const char* name = characters->func_0014EEC8(index, 0);
        cUIText* text = static_cast<cUIText*>(
            mpScreen->getObjectByHashName(GetHashValue32("TextOpponentSelect")));
        text->setVisible(true);
        text->setAsciiString(name);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B1808__29cFEStateOnlineCharacterSelect);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::func_001B1808()
{
    if (mpScreen) {
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextPlayerName")));
        if (text) {
            text->setAsciiString(D_004A3028->Unknown80);
            text->setVisible(true);
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextChallengerName")));
        if (text) {
            text->setAsciiString(D_004A3028->Unknown98);
            text->setVisible(true);
        }
        unsigned short rank[0x80];
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextPlayerRank")));
        if (text) {
            LobbyMan* lobby = D_004A3028;
            unsigned short* label = SSXApp->FELocale->getString("kT_OVRCMNRanking");
            usprintf(rank, D_004A1A88, label, lobby->UnknownB8.Rank);
            text->setUnicodeString(rank);
            text->setVisible(true);
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextChallengerRank")));
        if (text) {
            LobbyMan* lobby = D_004A3028;
            unsigned short* label = SSXApp->FELocale->getString("kT_OVRCMNRanking");
            usprintf(rank, D_004A1A88, label, lobby->UnknownCC.Rank);
            text->setUnicodeString(rank);
            text->setVisible(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B1A08__29cFEStateOnlineCharacterSelectbT1);
#ifdef SKIP_ASM
// 92.50%: retail loads mAttr once and inserts the layer with other registers (docs/problematic_functions.md).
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
            unsigned char layer = frame->mAttr.mLayer;
            frame->setDrawLayer(selected ? layer + 2 : layer - 2);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B1B10__29cFEStateOnlineCharacterSelectii);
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

INCLUDE_ASM("fe/festatenetconfig", func_001B1B98__29cFEStateOnlineCharacterSelectiib);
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
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B1F18__29cFEStateOnlineCharacterSelectP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::func_001B1F18(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        if (D_004A33CC) {
            func_00265768(D_004A33CC, 0xF9);
        }
        cFEStateNet::onPopupEvent(state, 0xF);
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", __16cFEStateChatRoomP9cUIEngine);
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
    strcpy(Unknown70C, D_004A3028->Unknown80);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", _$_16cFEStateChatRoom);
#ifdef SKIP_ASM
cFEStateChatRoom::~cFEStateChatRoom()
{
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onCreateScreen__16cFEStateChatRoom);
#ifdef SKIP_ASM
void cFEStateChatRoom::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("235chat_room"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        func_001B2378(1);
        func_001B3978(D_004A3028->Unknown80);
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
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B2378__16cFEStateChatRoomi);
#ifdef SKIP_ASM
// Fills the six player list entries from the room's list; arg also selects the room's own entry.
void cFEStateChatRoom::func_001B2378(int arg)
{
    if (mpScreen) {
        int count = D_004A3028->func_0025F1B0();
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
                player = D_004A3028->func_0025F1E0(index, &flag);
                if (flag) {
                    unsigned short title[0x80];
                    func_001B25E0(D_004A3028->func_0025DA90(), title);
                    if (!D_004A3028->func_0025DA90()) {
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

INCLUDE_ASM("fe/festatenetconfig", func_001B25E0__FPCcPUs);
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

INCLUDE_ASM("fe/festatenetconfig", func_001B27B0__16cFEStateChatRoomi);

INCLUDE_ASM("fe/festatenetconfig", func_001B2CD0__16cFEStateChatRoomP19tUnknownChatMessage);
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

INCLUDE_ASM("fe/festatenetconfig", func_001DE868__16cFEStateChatRoomP8cUIState);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->func_001DA528(6);
    help->muiScreenName = GetHashValue32("kT_HELP235ChatRoom");
    help->func_001DA530(0, GetHashValue32("kT_HELP235InitiateChallenge"));
    help->func_001DA510(0, GetHashValue32("kT_HELP235ChangePlayer"), 3);
    help->func_001DA510(1, GetHashValue32("kT_HELP235PlayerOptions"), 0);
    help->func_001DA510(2, GetHashValue32("kT_HELP235TypeMessages"), 6);
    help->func_001DA510(3, GetHashValue32("kT_BTNEAMessenger"), 2);
    help->func_001DA510(4, GetHashValue32("kT_HELPCmnPrevious"), 1);
    help->func_001DA510(5, GetHashValue32("kT_HELP235ScrollChat"), 8);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetCreate__16cFEStateChatRoomP8cUIThing);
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
        int count = D_004A3028->func_0025F1B0();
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

INCLUDE_ASM("fe/festatenetconfig", onWidgetEvent__16cFEStateChatRoomP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateChatRoom::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case 5: {
        int index = widget->getMiscData();
        if (!D_004A3028->func_0025F248(index)) {
            func_001A9890(D_004A3028->func_0025F1E0(index, 0));
            func_001AB370(func_001A98B0(), 1);
        }
        break;
    }
    case 1: {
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
    case 2: {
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
    case 6: {
        Unknown6F8 = 1;
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(0);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP231ExitingRoom");
        popup->info.mtMessage.eType = 3;
        popup->info.miMiscData = 0x802;
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
        int room = -1;
        D_004A3028->func_0025D800(reinterpret_cast<const char*>(room), 0);
        break;
    }
    case 8:
        if (mHasPopup == 0) {
            func_001A9B58();
        }
        break;
    case 0xD:
        func_001B33D8();
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B33D8__16cFEStateChatRoom);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B33D8()
{
    switch (Unknown69C->miMiscData) {
    case 4:
        D_004A3028->func_0025AAE0(static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
        break;
    case 2: {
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
        buddy->func_00262690(func_001A98B0(), static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onGainTransition__16cFEStateChatRoomb);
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
        func_001B3978(D_004A3028->Unknown80);
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onGainFocus__16cFEStateChatRoomP8cUIState);
#ifdef SKIP_ASM
void cFEStateChatRoom::onGainFocus(cUIState* state)
{
    func_001B3BF0();
    cFEStateNet::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onWidgetMenu__16cFEStateChatRoomP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateChatRoom::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data)
{
    if (event == 4) {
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

INCLUDE_ASM("fe/festatenetconfig", func_001B35B0__16cFEStateChatRoomP8cUIStateUi);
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
        LobbyMan* lobby = D_004A3028;
        lobby->func_0025DF00(func_001A98B0());
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(0);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP235SubmittingAbuse"));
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

INCLUDE_ASM("fe/festatenetconfig", func_001B3760__16cFEStateChatRoomP8cUIStateUi);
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

INCLUDE_ASM("fe/festatenetconfig", func_001B37D8__16cFEStateChatRoomP8cUIStateUi);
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
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onInputBegin__16cFEStateChatRoomP8cUIInput);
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

INCLUDE_ASM("fe/festatenetconfig", func_001B3978__16cFEStateChatRoomPCc);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B3978(const char* name)
{
    if (mpScreen) {
        int selected = -1;
        int count = D_004A3028->func_0025F1B0();
        for (int i = 0; i < count; i++) {
            if (strcmp(D_004A3028->func_0025F1E0(i, 0), name) == 0) {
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

INCLUDE_ASM("fe/festatenetconfig", func_001A8E40__16cFEStateChatRoomiPv);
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
        if (!D_004A3028->func_0025DA90()) {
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

INCLUDE_ASM("fe/festatenetconfig", func_001B3BF0__16cFEStateChatRoom);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B3BF0()
{
    int numPlayers = D_004A3028->func_0025F1B0();
    for (int i = 0; i < 6; i++) {
        char name[0x20];
        int player = Unknown704[0] + i;
        sprintf(name, "PlayerListItem%02d", i);
        if (player < numPlayers) {
            int hidden = D_004A3028->func_0025F248(player);
            Unknown6D0[i]->setVisible(true);
            if (hidden) {
                Unknown6D0[i]->setVisible(false);
            } else {
                tUnknownRoomPlayer info;
                D_004A3028->func_0025F288(player, &info);
                func_001AAD50(mpScreen, i, info.Unknown10);
            }
        } else {
            Unknown6D0[i]->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", func_001B3D20__16cFEStateChatRoomib);
#ifdef SKIP_ASM
void cFEStateChatRoom::func_001B3D20(int item, bool unknown)
{
    if (mpScreen) {
        char name[0x20];
        sprintf(name, "PlayerListItem%02d", item);
        cUIThing* entry = mpScreen->getObjectByHashName(GetHashValue32(name));
        Unknown6EC->setValues(Unknown704[0], 6, D_004A3028->func_0025F1B0());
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
    if (cGameComm::instance) {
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
// 86.74%: retail keeps the two "first try" blocks apart; GCC cross-jumps them (docs/problematic_functions.md).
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
    if (D_004A1B78->IsFormatted()) {
        Unknown708 = 4;
        return;
    }
    if (D_004A1B80 == 0) {
        D_004A1B80 = 1;
        Unknown70C = -200;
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
        func_002636A8(func_002591B8(), Unknown6D0);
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
            Unknown6E8->getFont()->func_00392680(title, entry + length, 0x40 - length, scale.x, width);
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
extern tARGB D_004C66C8;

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
        Unknown6FC->setColour(D_004C66C8);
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
    help->func_001DA528(5);
    help->muiScreenName = GetHashValue32("kT_HELP200NetworkConfig");
    help->func_001DA530(0, GetHashValue32("kT_HELP200NetworkConfigMessage"));
    help->func_001DA510(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->func_001DA510(1, GetHashValue32("kT_HELPCmnToggleHighlight"), 4);
    help->func_001DA510(2, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    help->func_001DA510(3, GetHashValue32("kT_HELP200Refresh"), 2);
    help->func_001DA510(4, GetHashValue32("kT_HELPCmnPrevious"), 1);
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
        setMode(7);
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
        if (mHasPopup) {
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
            func_001A86E8(0);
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
    if (event != 0xD) {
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
    case 8:
    case 9:
        return 0x100;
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
    case 5:
    case 6:
        mpParentState->onPopupEvent(this, 0xF);
        break;
    case 7:
    case 8:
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
    case 8:
    case 9:
        return 0x100;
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
        func_00265D08(D_004A33D0);
        D_004A33D0->func_00265DF0();
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
        func_001B7650(0, 0, 0, 0, 0, Unknown702);
        break;
    case 6:
        func_00265D08(D_004A33D0);
        D_004A33D0->func_00265DF0();
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
        func_001B7650(0, 0, 0, 0, 0, Unknown702);
        break;
    case 7:
        Unknown6D8 = 0;
        UnknownB04 = 0;
        func_00265D08(D_004A33D0);
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMOVOverWriteFile"), login);
        func_001B7650(8, 1, GetHashValue32("kT_CMNYes"), GetHashValue32("kT_CMNNo"), 0, Unknown702);
        break;
    case 8:
        func_001B7778();
        UnknownB04 = 1;
        if (Unknown6D8) {
            func_001B70D0(9);
        } else {
            D_004A33D0->func_00265E00();
            sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMOVSaveSavingPS2NGC"), number);
            func_001B7650(0, 0, 0, 0, 0, Unknown702);
        }
        break;
    case 0xC:
        func_00265D08(D_004A33D0);
        D_004A33D0->func_00265DF0();
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
        func_001B7650(0, 0, 0, 0, 0, Unknown702);
        break;
    case 0xD:
        UnknownB04 = 0;
        Unknown6D8 = 0;
        func_00265D08(D_004A33D0);
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMFormatCardPS2"), number);
        func_001B7650(0xE, 1, GetHashValue32("kT_CMNYes"), GetHashValue32("kT_CMNNo"), 0, Unknown702);
        break;
    case 0xE:
        UnknownB04 = 1;
        D_004A33D0->func_00265E30();
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMFormattingPS2"), number);
        func_001B7650(0, 0, 0, 0, 0, Unknown702);
        break;
    case 0x10:
        UnknownB04 = 0;
        if (func_00265A38(D_004A33D0) <= 0x10) {
            Unknown6D4 = 3;
            func_001B70D0(0x11);
        } else {
            UnknownB04 = 1;
            func_001B7778();
            D_004A33D0->func_00265E10();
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
        func_00265D08(D_004A33D0);
        D_004A33D0->func_00265DF0();
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
        func_001B7650(0, 0, 0, 0, 0, Unknown702);
        break;
    case 0x15:
        UnknownB04 = 0;
        Unknown6D8 = 0;
        func_00265D08(D_004A33D0);
        strcpy(Unknown702, SSXApp->FELocale->getString("kT_POPUPTITLEDeleteAccount"));
        func_001B7650(0x16, 1, GetHashValue32("kT_CMNYes"), GetHashValue32("kT_CMNNo"), 0, Unknown702);
        break;
    case 0x16:
        UnknownB04 = 1;
        if (Unknown6D8) {
            func_001B70D0(0x17);
        } else {
            D_004A33D0->func_00265E20();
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
        func_00265D08(D_004A33D0);
        sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMOVDamagedDataPS2"), number);
        func_001B7650(0x1A, 1, GetHashValue32("kT_CMNYes"), GetHashValue32("kT_CMNNo"), 0, Unknown702);
        break;
    case 0x1A:
        UnknownB04 = 1;
        if (Unknown6D8) {
            func_001B70D0(0x1C);
        } else {
            D_004A33D0->func_00265E20();
            sprintf(Unknown702, SSXApp->FELocale->getString("kT_MEMOVSaveSavingPS2NGC"), number);
            func_001B7650(0, 0, 0, 0, 0, Unknown702);
        }
        break;
    case 0x1B:
        UnknownB04 = 1;
        func_001B7778();
        D_004A33D0->func_00265E10();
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
    int state = D_004A33D0->State;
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
    int state = D_004A33D0->State;
    bool done = state == 4;
    if (done) {
        func_001B70D0(7);
    } else {
        bool failed = state == 5;
        if (failed) {
            if (Unknown6D4 == 2 && func_00265CB0(D_004A33D0)) {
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
    int state = D_004A33D0->State;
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
    int state = D_004A33D0->State;
    bool done = state == 4;
    if (done) {
        func_001B70D0(7);
    } else {
        bool failed = state == 5;
        if (failed) {
            if (Unknown6D4 == 2 && func_00265CB0(D_004A33D0)) {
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
    int state = D_004A33D0->State;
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
    int state = D_004A33D0->State;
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
    int state = D_004A33D0->State;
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
                    if (func_00265CB0(D_004A33D0)) {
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
    int state = D_004A33D0->State;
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
    int state = D_004A33D0->State;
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
    int state = D_004A33D0->State;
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
    func_00265A68(D_004A33D0);
    Unknown6D4 = D_004A33D0->Unknown4;
    if (func_00265D38(D_004A33D0)) {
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
        func_002659E8(D_004A33D0);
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

