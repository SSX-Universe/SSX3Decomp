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
// The room-name level prefixes formatPlayerLevel looks for (small data).
extern const char* kpLevelElite;
extern const char* kpLevelAdvanced;
extern const char* kpLevelIntermediate;
extern const char* kpLevelBeginner;
extern const char* kpRankingFormat; // "%s %d", for the ranking
extern const char* kpGamesPlayedFormat; // "%s %d", for the games played
extern const char* kpWinRatioFormat; // the win ratio line's format
extern const char* kpDisconnectsFormat; // "%s %d", for the disconnects
extern const char* kpOverallRankingFormat; // "%s %d", for the overall ranking
extern const char* kNetConfigPaths[2]; // the netconfig path of each memory card slot
extern const char* kpNetAdaptorName;
// Widget names whose first character is overwritten with the stat's digit.
extern char D_00441340[]; // "0LeftValue"
extern char D_00441350[]; // "0RightValue"
extern char D_00441360[]; // "0LeftAttribute"
extern char D_00441378[]; // "0RightAttribute"
extern char kCharSelectOrder[];
extern cMemCard* gpNetConfigMemCard;
extern int gNetConfigMemCardPort;

// What fillConnectionQuality reads (no source name).
struct tNetPlayer {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C;
};

// What the chat window's message handler passes (no source name).
struct tChatMessage {
    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ cBXString Name; // who said it (ChatEvent's members)
    /* 0x0C */ cBXString Text;
};

void usprintf(unsigned short* s, const char* fmt, ...);

// What event 0xE3 passes: one player's lobby record (no source name).
struct tPlayerReply {
    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ int Unknown14;
    /* 0x18 */ tLobbyPlayerStats Stats;
};

// The challenge popup's per-event tables (no source names).
extern tChallengeEventOptions kChallengeEventOptions1;
extern tChallengeEventOptions kChallengeEventOptions2;
extern tChallengeEventOptions kChallengeEventOptions3;
extern tChallengeEventOptions kChallengeEventOptions4;
extern tChallengeEventOptions kChallengeEventOptions5;

// Free functions that have no names yet (see docs/unnamed_symbols.md).
void showConnectionQuality(cUIScreen* screen, int unknown, int quality);
// Scrolls the chat window after a line is added (declared with int arguments; the callers pass unsigned shorts).
void keepScrollPosition(cUITextScroll* scroll, int width, int numLines, int oldLineSize, int oldSelected, int oldOffset,
                   int first, int step);
int sharedLoginIsUnformatted(cSharedLoginMan* login);
void fillPlayerInfo(cUIScreen* screen, void* data);
void clearPlayerInfo(cUIScreen* screen); // blanks the other player's details
void launchNetGui();
#endif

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
#ifdef SKIP_ASM
const char* kpRankingFormat = "%s %d%";
const char* kpGamesPlayedFormat = "%s %d%";
const char* kpWinRatioFormat = "%s %d%/%d      %02.2f%%";
const char* kpDisconnectsFormat = "%s %d";
const char* kpOverallRankingFormat = "%s %d";
#else
// The asm build has the strings in the guarded block above and in .rodata.
extern char D_004639E0[];
extern char D_004A1B28[];
const char* kpRankingFormat = D_004A1B28;
const char* kpGamesPlayedFormat = D_004A1B28;
const char* kpWinRatioFormat = D_004639E0 + 0x10;
const char* kpDisconnectsFormat = D_004A1A88;
const char* kpOverallRankingFormat = D_004A1A88;
#endif
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1B48[] = "hlu2";
char D_004A1B50[] = "hld2";
char D_004A1B58[] = "UpArrow";
char D_004A1B60[] = "ps2X";
char D_004A1B68[] = "slider1";
char D_004A1B70[] = "slider2";
#endif

// This unit's .data (split_data had named the piece after fe/festatenetconfig, but only this unit reads it).
// The challenge popup's per-event tables.
tChallengeEventOptions kChallengeEventOptions_Default = { 1, 1, 0, 0 };
tChallengeEventOptions kChallengeEventOptions1 = { 0, 0, 1, 1 };
tChallengeEventOptions kChallengeEventOptions2 = { 0, 0, 1, 0 };
tChallengeEventOptions kChallengeEventOptions3 = { 0, 0, 1, 0 };
tChallengeEventOptions kChallengeEventOptions4 = { 0, 0, 0, 0 };
tChallengeEventOptions kChallengeEventOptions5 = { 0, 0, 0, 0 };
// The riders' widget name prefixes.
#ifdef SKIP_ASM
const char* kOnlineRiderWidgetPrefixes[30] = {
    "moby", "kaori", "allegra", "mac", "zoe",
    "griff", "elise", "nate", "psymon", "viggo",
    "bessy", "bunny", "churchill", "hiro", "jurgen",
    "skeleton", "snowman", "stretch", "yeti", "brodi",
    "eddie", "jp", "luther", "nakedluther", "marisol",
    "marty", "seeiah", "unknown", "beaver", "abominable",
};
#else
// The asm build has the strings in several front-end units' small data and .rodata.
extern char D_004637C0[]; extern char D_004637D0[]; extern char D_004637E0[]; extern char D_004637F0[];
extern char D_004A1620[]; extern char D_004A1628[]; extern char D_004A1638[]; extern char D_004A1640[];
extern char D_004A1650[]; extern char D_004A1660[]; extern char D_004A1980[]; extern char D_004A1988[];
extern char D_004A1990[]; extern char D_004A1998[]; extern char D_004A1A98[]; extern char D_004A1AA0[];
extern char D_004A1AA8[]; extern char D_004A1AB0[]; extern char D_004A1AB8[]; extern char D_004A1AC0[];
extern char D_004A1AC8[]; extern char D_004A1AD0[]; extern char D_004A1AD8[]; extern char D_004A1AE0[];
extern char D_004A1AE8[]; extern char D_004A1AF0[]; extern char D_004A1AF8[]; extern char D_004A1B00[];
extern char D_004A1B08[]; extern char D_004A1B10[];
const char* kOnlineRiderWidgetPrefixes[30] = {
    D_004A1620, D_004A1628, D_004A1980, D_004A1638, D_004A1640,
    D_004A1988, D_004A1650, D_004A1990, D_004A1660, D_004A1998,
    D_004A1A98, D_004A1AA0, D_004637C0, D_004A1AA8, D_004A1AB0,
    D_004637D0, D_004A1AB8, D_004A1AC0, D_004A1AC8, D_004A1AD0,
    D_004A1AD8, D_004A1AE0, D_004A1AE8, D_004637E0, D_004A1AF0,
    D_004A1AF8, D_004A1B00, D_004A1B08, D_004A1B10, D_004637F0,
};
#endif
// Widget names whose first character is overwritten with the stat's digit.
char D_00441340[16] = "0LeftValue";
char D_00441350[16] = "0RightValue";
char D_00441360[24] = "0LeftAttribute";
char D_00441378[24] = "0RightAttribute";

INCLUDE_ASM("fe/festatenetchallenge", __22cFEStateChallengePopupP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateChallengePopup::cFEStateChallengePopup(cUIEngine* engine, cUIState* parentState)
    : cFEStateNet(engine, parentState), mChallengeSent(0), mpEventOptions(&kChallengeEventOptions_Default), mpRankedGameListBox(0)
{
    mHashName = 0x3F;
    gNetChallengePending.mPending = 0;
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
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        cBENewRaceInterface* newRace =
            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        newRace->setNumberAI(gNetChallengePending.mNumAIRidersToPreselect);
        newRace->submit();
        fillSettingsText(newRace, mpScreen);
        showChallengeOptions();
        LobbyMan::mLobbyMan->findPlayer(LobbyMan::mLobbyMan->opponent);
        clearPlayerInfo(mpScreen);
        if (!Unknown6D4) {
            static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("MenuChallenge")))->setSelectedByIndex(6);
        } else {
            Unknown6D4 = 0;
        }
    }
    if (!LobbyMan::mLobbyMan->state) {
        showConnectionLost();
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
    mpRankedGameListBox->setCurrentEntryByIndex(!cBENetworkInterface::networkOpt.bIsRankedGame);
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    switch (newRace->getGameEvent()) {
    case kGAMEEVENT_BIGAIR:
        mpEventOptions = &kChallengeEventOptions2;
        break;
    case kGAMEEVENT_SLOPESTYLE:
        mpEventOptions = &kChallengeEventOptions1;
        break;
    case kGAMEEVENT_SUPERPIPE:
        mpEventOptions = &kChallengeEventOptions3;
        break;
    case kGAMEEVENT_RIVALPOINTS:
        mpEventOptions = &kChallengeEventOptions4;
        break;
    case kGAMEEVENT_RIVALTIME:
        mpEventOptions = &kChallengeEventOptions5;
        break;
    case kGAMEEVENT_RACE:
    default:
        mpEventOptions = &kChallengeEventOptions_Default;
        break;
    }
    setRankedSettings(cBENetworkInterface::networkOpt.bIsRankedGame);
    lockSettings(mChallengeSent);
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
void cFEStateChallengePopup::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("TextTitle")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextPlayerName")) {
        static_cast<cUIText*>(widget)->setAsciiString(LobbyMan::mLobbyMan->opponent);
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
        mpRankedGameListBox = list;
    } else if (widget->getHashName() == GetHashValue32("ListBoxCPURiders")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        list->addEntryByStringID(GetHashValue32("kT_CMNHUDNone"), reinterpret_cast<void*>(0));
        list->addEntryByAsciiString("1", reinterpret_cast<void*>(1));
        list->addEntryByAsciiString("2", reinterpret_cast<void*>(2));
        list->addEntryByAsciiString("3", reinterpret_cast<void*>(3));
        list->addEntryByAsciiString("4", reinterpret_cast<void*>(4));
        list->setVisible(true);
        list->setUseStaticColour(true);
        mpCPURidersListBox = list;
        list->setCurrentEntryByIndex(gNetChallengePending.mNumAIRidersToPreselect);
    } else if (widget->getHashName() == GetHashValue32("ListBoxPowerUps")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        list->addEntryByStringID(GetHashValue32("kT_CMNYes"), reinterpret_cast<void*>(0));
        list->addEntryByStringID(GetHashValue32("kT_CMNNo"), reinterpret_cast<void*>(1));
        list->setVisible(true);
        list->setUseStaticColour(true);
        mpPowerUpsListBox = list;
    } else if (widget->getHashName() == GetHashValue32("ListBoxMultipliers")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        list->addEntryByStringID(GetHashValue32("kT_CMNYes"), reinterpret_cast<void*>(0));
        list->addEntryByStringID(GetHashValue32("kT_CMNNo"), reinterpret_cast<void*>(1));
        list->setVisible(true);
        list->setUseStaticColour(true);
        mpMultipliersListBox = list;
    } else if (widget->getHashName() == GetHashValue32("ListBoxPointicons")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        list->addEntryByStringID(GetHashValue32("kT_CMNYes"), reinterpret_cast<void*>(0));
        list->addEntryByStringID(GetHashValue32("kT_CMNNo"), reinterpret_cast<void*>(1));
        list->setVisible(true);
        list->setUseStaticColour(true);
        mpPointIconsListBox = list;
    } else if (widget->getHashName() == GetHashValue32("MenuChallenge")) {
        widget->setWrap(true);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", applySettings__22cFEStateChallengePopup);
#ifdef SKIP_ASM
void cFEStateChallengePopup::applySettings()
{
    if (mpScreen) {
        cBENetworkInterface* network =
            static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
        cBENetworkInterface::networkOpt.bIsRankedGame = mpRankedGameListBox->getCurrentEntryData() != 0;
        network->submit();
        cBERules::mRules.MyRules.UnknownBit6 = reinterpret_cast<int>(mpMultipliersListBox->getCurrentEntryData());
        cBERules::mRules.MyRules.UnknownBit8 = reinterpret_cast<int>(mpPowerUpsListBox->getCurrentEntryData());
        cBERules::mRules.MyRules.UnknownBit7 = reinterpret_cast<int>(mpPointIconsListBox->getCurrentEntryData());
        cBENewRaceInterface* newRace =
            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        newRace->setNumberAI(reinterpret_cast<int>(mpCPURidersListBox->getCurrentEntryData()));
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
void cFEStateChallengePopup::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget) {
        switch (event) {
        case cUIState::kONNEXT:
            switch (widget->getMiscData()) {
            case 7: {
                applySettings();
                cUITemplate_MAP::mPeak = 1;
                cUITemplate_MAP::mMapStyle = kMAPSTYLE_FE_SELECTPEAKEVENT;
                cUITemplate_MAP::mMapFEStart = kMAPFESTARTPOINT_PEAK;
                cFEStateEventSelect* state = new ("cFEStateEventSelect", 0x100, 0) cFEStateEventSelect(mpEngine, 1);
                state->setMode(cUIState::kPENDINGNEXT);
                mpEngine->getStateStack()->pushSpecial(state, false, false);
                break;
            }
            case 9:
                if (!mChallengeSent) {
                    applySettings();
                    showChallengeSent();
                    cBENetworkInterface* network =
                        static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
                    cBENetworkInterface::networkOpt.bIsRankedGame = mpRankedGameListBox->getCurrentEntryData() != 0;
                    network->submit();
                    if (mpRankedGameListBox->getCurrentEntryData()) {
                        cBERules::mRules.MyRules.UnknownBit6 = 1;
                        cBERules::mRules.MyRules.UnknownBit7 = 1;
                        cBERules::mRules.MyRules.UnknownBit8 = 1;
                        cBENewRaceInterface* newRace =
                            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
                        newRace->setNumberAI(0);
                        newRace->submit();
                    } else {
                        cBERules::mRules.MyRules.UnknownBit6 = reinterpret_cast<int>(mpMultipliersListBox->getCurrentEntryData());
                        cBERules::mRules.MyRules.UnknownBit8 = reinterpret_cast<int>(mpPowerUpsListBox->getCurrentEntryData());
                        cBERules::mRules.MyRules.UnknownBit7 = reinterpret_cast<int>(mpPointIconsListBox->getCurrentEntryData());
                        cBENewRaceInterface* newRace =
                            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
                        newRace->setNumberAI(reinterpret_cast<int>(mpCPURidersListBox->getCurrentEntryData()));
                        newRace->submit();
                    }
                    LobbyMan::mLobbyMan->challengePlayer(LobbyMan::mLobbyMan->opponent, mCurrentCtrl);
                }
                break;
            case 10:
                if (mChallengeSent) {
                    LobbyMan::mLobbyMan->cancelChallenge(0, 1);
                }
                mpEngine->getStateStack()->popToFloor();
                break;
            }
            break;
        case cUIState::kONPREV:
            LobbyMan::mLobbyMan->cancelChallenge(0, mChallengeSent);
            mpEngine->getStateStack()->popToFloor();
            break;
        case cUIState::kONCHANGE:
            if (widget == mpRankedGameListBox) {
                cBENetworkInterface* network =
                    static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
                cBENetworkInterface::networkOpt.bIsRankedGame = mpRankedGameListBox->getCurrentEntryData() != 0;
                network->submit();
                setRankedSettings(mpRankedGameListBox->getCurrentEntryData() != 0);
                lockSettings(mChallengeSent);
            } else if (widget == mpMultipliersListBox) {
                cBERules::mRules.MyRules.UnknownBit6 = reinterpret_cast<int>(mpMultipliersListBox->getCurrentEntryData());
            } else if (widget == mpPowerUpsListBox) {
                cBERules::mRules.MyRules.UnknownBit8 = reinterpret_cast<int>(mpPowerUpsListBox->getCurrentEntryData());
            } else if (widget == mpPointIconsListBox) {
                cBERules::mRules.MyRules.UnknownBit7 = reinterpret_cast<int>(mpPointIconsListBox->getCurrentEntryData());
            } else if (widget == mpCPURidersListBox) {
                cBENewRaceInterface* newRace =
                    static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
                newRace->setNumberAI(reinterpret_cast<int>(mpCPURidersListBox->getCurrentEntryData()));
                gNetChallengePending.mNumAIRidersToPreselect = reinterpret_cast<int>(mpCPURidersListBox->getCurrentEntryData());
                newRace->submit();
            }
            break;
        case cUIState::kONGAINFOCUS:
            showArrows(widget, true);
            break;
        case cUIState::kONLOSEFOCUS:
            showArrows(widget, false);
            break;
        case cUIState::kONOPTION:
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
        BuddyMan::construct();
    }
    if (!BuddyMan::mBuddyMan->isConnected()) {
        BuddyMan::mBuddyMan->reconnect();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->disconnect();
    }
    BuddyMan::mBuddyMan->setPresence(1, 7, LobbyMan::mLobbyMan->opponent, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", lockSettings__22cFEStateChallengePopupb);
#ifdef SKIP_ASM
// Locks or unlocks the settings: each pair and its list box follow `locked`; when unlocked, an option stays locked
// if the event turns it off or the game is ranked.
void cFEStateChallengePopup::lockSettings(bool locked)
{
    if (mpScreen == 0) {
        return;
    }
    bool ranked = static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network))->getIsRankedGame();
    cUIThing* pair = mpScreen->getObjectByHashName(GetHashValue32("PairRankedGame"));
    if (pair != 0) {
        pair->setStatic(locked);
    }
    pair = mpScreen->getObjectByHashName(GetHashValue32("PairNumCPURiders"));
    if (pair != 0) {
        mpCPURidersListBox->setStatic(locked);
        pair->setStatic(locked);
        if (!locked) {
            pair->setStatic(mpEventOptions->Unknown00 == 0 || ranked);
            mpCPURidersListBox->setStatic(mpEventOptions->Unknown00 == 0 || ranked);
        }
    }
    pair = mpScreen->getObjectByHashName(GetHashValue32("PairPowerUps"));
    if (pair != 0) {
        pair->setStatic(locked);
        mpPowerUpsListBox->setStatic(locked);
        if (!locked) {
            mpPowerUpsListBox->setStatic(mpEventOptions->Unknown04 == 0 || ranked);
            pair->setStatic(mpEventOptions->Unknown04 == 0 || ranked);
        }
    }
    pair = mpScreen->getObjectByHashName(GetHashValue32("PairMultipliers"));
    if (pair != 0) {
        pair->setStatic(locked);
        mpMultipliersListBox->setStatic(locked);
        if (!locked) {
            mpMultipliersListBox->setStatic(mpEventOptions->Unknown0C == 0 || ranked);
            pair->setStatic(mpEventOptions->Unknown0C == 0 || ranked);
        }
    }
    pair = mpScreen->getObjectByHashName(GetHashValue32("PairPointIcons"));
    if (pair != 0) {
        pair->setStatic(locked);
        mpPointIconsListBox->setStatic(locked);
        if (!locked) {
            mpPointIconsListBox->setStatic(mpEventOptions->Unknown08 == 0 || ranked);
            pair->setStatic(mpEventOptions->Unknown08 == 0 || ranked);
        }
    }
    pair = mpScreen->getObjectByHashName(GetHashValue32("Textselectevent"));
    if (pair != 0) {
        pair->setStatic(locked);
    }
    mpRankedGameListBox->setStatic(locked);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", setRankedSettings__22cFEStateChallengePopupb);
#ifdef SKIP_ASM
void cFEStateChallengePopup::setRankedSettings(bool ranked)
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (ranked) {
        mpPowerUpsListBox->setCurrentEntryByIndex(1);
        mpMultipliersListBox->setCurrentEntryByIndex(1);
        mpPointIconsListBox->setCurrentEntryByIndex(1);
        mpCPURidersListBox->setCurrentEntryByIndex(0);
    } else {
        if (mpEventOptions->Unknown04) {
            mpPowerUpsListBox->setCurrentEntryByIndex(cBERules::getUnknownBit8());
        } else {
            mpPowerUpsListBox->setCurrentEntryByIndex(1);
        }
        if (mpEventOptions->Unknown0C) {
            mpMultipliersListBox->setCurrentEntryByIndex(cBERules::getUnknownBit6());
        } else {
            mpMultipliersListBox->setCurrentEntryByIndex(1);
        }
        if (mpEventOptions->Unknown08) {
            mpPointIconsListBox->setCurrentEntryByIndex(cBERules::getUnknownBit7());
        } else {
            mpPointIconsListBox->setCurrentEntryByIndex(1);
        }
        if (newRace->getGameEvent()) {
            newRace->setNumberAI(0);
            newRace->submit();
            mpCPURidersListBox->setCurrentEntryByIndex(0);
        } else {
            mpCPURidersListBox->setCurrentEntryByIndex(gNetChallengePending.mNumAIRidersToPreselect);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", showArrows__22cFEStateChallengePopupP8cUIThingb);
#ifdef SKIP_ASM
// Shows or hides the two arrows beside one of the settings list boxes.
void cFEStateChallengePopup::showArrows(cUIThing* widget, bool visible)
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

INCLUDE_ASM("fe/festatenetchallenge", onChallengeErrorPopupEvent__22cFEStateChallengePopupP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChallengePopup::onChallengeErrorPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        mpEngine->getStateStack()->popToState();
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
        onChallengeErrorPopupEvent(state, event);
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

INCLUDE_ASM("fe/festatenetchallenge", onNetEvent__22cFEStateChallengePopupiPv);
#ifdef SKIP_ASM
int cFEStateChallengePopup::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0xF3:
        gotoState(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
        break;
    case 0xED:
    case 0xEE:
    case 0xF0:
    case 0xF1:
    case 0xF2:
    case 0x10C:
    case 0x112:
    case 0x113:
        showChallengeOptions();
        showChallengeErrorPopup(event);
        break;
    case 0x110:
        showWaitPlayerPopup();
        break;
    case 0xE3:
        fillPlayerInfo(mpScreen, data);
        break;
    case 0xE5:
        fillConnectionQuality(mpScreen, static_cast<tNetPlayer*>(data));
        break;
    default:
        return cFEStateNet::onNetEvent(event, data);
    case 0xEF:
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", showChallengeSent__22cFEStateChallengePopup);
#ifdef SKIP_ASM
void cFEStateChallengePopup::showChallengeSent()
{
    mChallengeSent = true;
    cUIText* title = static_cast<cUIText*>(
        mpScreen->getObjectByHashName(GetHashValue32("staticTextSetchallenge")));
    if (title) {
        unsigned short message[0x200];
        const char* player = LobbyMan::mLobbyMan->opponent;
        sprintf(message, SSXApp->FELocale->getString("kT_240WaitingChallenge"), player);
        title->setUnicodeString(message);
        mpScreen->getObjectByHashName(GetHashValue32("TextSubmit"))->setStatic(true);
        static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("MenuChallenge")))
            ->setSelectedByIndex(7);
        lockSettings(1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", showChallengeOptions__22cFEStateChallengePopup);
#ifdef SKIP_ASM
void cFEStateChallengePopup::showChallengeOptions()
{
    mChallengeSent = false;
    cUIText* title = static_cast<cUIText*>(
        mpScreen->getObjectByHashName(GetHashValue32("staticTextSetchallenge")));
    if (title) {
        title->setUnicodeStringByID(GetHashValue32("kT_241SetChallengeOptions"));
        mpScreen->getObjectByHashName(GetHashValue32("TextSubmit"))->setStatic(false);
        lockSettings(0);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", fillSettingsText__22cFEStateChallengePopupP19cBENewRaceInterfaceP9cUIScreen);
#ifdef SKIP_ASM
void cFEStateChallengePopup::fillSettingsText(cBENewRaceInterface* newRace, cUIScreen* screen)
{
    if (screen) {
        cUIText* text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPeak")));
        if (!newRace) {
            text->setAsciiString(" ");
        } else {
            switch (newRace->getLocationPeak()) {
            case kPEAK_1:
                text->setAsciiString("1");
                break;
            case kPEAK_2:
                text->setAsciiString("2");
                break;
            case kPEAK_3:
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
                mpCPURidersListBox->setCurrentEntryByIndex(0);
                mpCPURidersListBox->setStatic(true);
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

INCLUDE_ASM("fe/festatenetchallenge", clearPlayerInfo__FP9cUIScreen);
#ifdef SKIP_ASM
// Blanks the other player's details.
void clearPlayerInfo(cUIScreen* screen)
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

INCLUDE_ASM("fe/festatenetchallenge", fillPlayerInfo__FP9cUIScreenPv);
#ifdef SKIP_ASM
void fillPlayerInfo(cUIScreen* screen, void* data)
{
    cBXString player(LobbyMan::mLobbyMan->opponent);
    tPlayerReply* reply = static_cast<tPlayerReply*>(data);
    tLobbyPlayerStats& stats = reply->Stats;
    LobbyMan::mLobbyMan->opponentstats = reply->Stats;
    LobbyMan::mLobbyMan->pingPlayer(player, reply->Unknown14);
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

INCLUDE_ASM("fe/festatenetchallenge", fillConnectionQuality__FP9cUIScreenP10tNetPlayer);
#ifdef SKIP_ASM
void fillConnectionQuality(cUIScreen* screen, tNetPlayer* player)
{
    cUIText* text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPlayerConQuality")));
    if (text) {
        text->setUnicodeStringByID(GetHashValue32("kT_CMNConnection"));
        showConnectionQuality(screen, 0, player->Unknown0C);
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
    gNetChallengePending.mPending = 0;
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
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        cChallenger* challenge = BuddyMan::func_unknownInstance()->getChallenger(mName);
        LobbyMan::mLobbyMan->opponent = mName;
        LobbyMan::mLobbyMan->opponentstats = challenge->Stats;
        if (challenge) {
            LobbyMan::mLobbyMan->match.Text = static_cast<const char*>(challenge->Text);
            MEM_fill(&cBERules::mRules, 0, sizeof(cBERules::mRules));
            cBERules::mRules.MyRules.UnknownBit6 = challenge->Multipliers;
            cBERules::mRules.MyRules.UnknownBit7 = challenge->PointIcons;
            cBERules::mRules.MyRules.UnknownBit8 = challenge->PowerUps;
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
            fillSettingsText(newRace, mpScreen);
            LobbyMan::mLobbyMan->findPlayer(LobbyMan::mLobbyMan->opponent);
            clearPlayerInfo(mpScreen);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", updateSkip__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::updateSkip()
{
    if (!BuddyMan::mBuddyMan) {
        BuddyMan::construct();
    }
    if (!BuddyMan::mBuddyMan->isConnected()) {
        BuddyMan::mBuddyMan->reconnect();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->disconnect();
    }
    BuddyMan::mBuddyMan->setPresence(1, 8, mName, 0, 0);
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
        static_cast<cUIText*>(widget)->setAsciiString(LobbyMan::mLobbyMan->opponent);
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
        case cUIState::kONNEXT:
            switch (widget->mMiscData) {
            case 0xB:
                if (Unknown6D4 == 0) {
                    showWaitingForPlayer();
                    LobbyMan::mLobbyMan->acceptChallenge(LobbyMan::mLobbyMan->opponent, mCurrentCtrl);
                }
                break;
            case 0xC:
                declineChallenge();
                break;
            }
            break;
        case cUIState::kONOPTION:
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
        onChallengeErrorPopupEvent(state, event);
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onChallengeErrorPopupEvent__30cFEStateChallengeReceivedPopupP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::onChallengeErrorPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        mpEngine->getStateStack()->popToState();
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
        fillSettingsText(cBE::getBE()->getInterface(kInt_Newrace), mpScreen);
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

INCLUDE_ASM("fe/festatenetchallenge", onNetEvent__30cFEStateChallengeReceivedPopupiPv);
#ifdef SKIP_ASM
int cFEStateChallengeReceivedPopup::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0xEF:
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->removeChallenger(mName);
        break;
    case 0x110:
        showWaitPlayerPopup();
        break;
    case 0xED:
    case 0xEE:
    case 0xF0:
    case 0xF1:
    case 0x10C:
    case 0x112:
    case 0x113:
        showWaitingForPlayer();
        showChallengeErrorPopup(event);
        break;
    case 0xF3:
        gotoState(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
        break;
    case 0xE3:
        fillPlayerInfo(mpScreen, data);
        break;
    case 0xE5:
        fillConnectionQuality(mpScreen, static_cast<tNetPlayer*>(data));
        break;
    default:
        return cFEStateNet::onNetEvent(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", fillSettingsText__30cFEStateChallengeReceivedPopupP12cBEInterfaceP9cUIScreen);
#ifdef SKIP_ASM
// Fills the received challenge's settings texts (blank without newRace).
void cFEStateChallengeReceivedPopup::fillSettingsText(cBEInterface* playerInterface, cUIScreen* screen)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(playerInterface);
    if (screen) {
        cUIText* text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextEventResult")));
        if (text) {
            if (!newRace) {
                text->setAsciiString(" ");
            } else {
                text->setAsciiString(newRace->getEventName());
            }
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextCourseResult")));
        if (text) {
            if (!newRace) {
                text->setAsciiString(" ");
            } else {
                text->setAsciiString(newRace->getLocationName());
            }
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextRankedGameResult")));
        if (text) {
            if (!newRace) {
                text->setAsciiString(" ");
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
                text->setAsciiString(" ");
            } else if (cBERules::getUnknownBit8()) {
                text->setUnicodeStringByID(GetHashValue32("kT_CMNNo"));
            } else {
                text->setUnicodeStringByID(GetHashValue32("kT_CMNYes"));
            }
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextMultipliersResult")));
        if (text) {
            if (!newRace) {
                text->setAsciiString(" ");
            } else if (cBERules::getUnknownBit6()) {
                text->setUnicodeStringByID(GetHashValue32("kT_CMNNo"));
            } else {
                text->setUnicodeStringByID(GetHashValue32("kT_CMNYes"));
            }
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextPointiconsResult")));
        if (text) {
            if (!newRace) {
                text->setAsciiString(" ");
            } else if (cBERules::getUnknownBit7()) {
                text->setUnicodeStringByID(GetHashValue32("kT_CMNNo"));
            } else {
                text->setUnicodeStringByID(GetHashValue32("kT_CMNYes"));
            }
        }
        text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("TextCPURidersResult")));
        if (text) {
            if (!newRace) {
                text->setAsciiString(" ");
            } else {
                cBENewRaceInterface* race =
                    static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
                int numAI = race->getAIRiders_Num();
                if (numAI <= 0) {
                    text->setUnicodeStringByID(GetHashValue32("kT_CMNHUDNone"));
                } else {
                    char number[0x10];
                    sprintf(number, "%d", numAI);
                    text->setAsciiString(number);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", showWaitingForPlayer__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::showWaitingForPlayer()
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

INCLUDE_ASM("fe/festatenetchallenge", hideWaitingForPlayer__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::hideWaitingForPlayer()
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

INCLUDE_ASM("fe/festatenetchallenge", declineChallenge__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
void cFEStateChallengeReceivedPopup::declineChallenge()
{
    showWaitingForPlayer();
    if (Unknown6D4) {
        LobbyMan::mLobbyMan->withdrawChallenge(0);
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->removeChallenger(LobbyMan::mLobbyMan->opponent);
        closeRaceConnection(getGameConnMan(), 2);
    } else {
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->removeChallenger(LobbyMan::mLobbyMan->opponent);
    }
    mpParentState->onPopupEvent(this, 0x14);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", getCharSelectIndex__Fi);
#ifdef SKIP_ASM
int getCharSelectIndex(int c)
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
        showRiderFrame(i, 1, false);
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
        updateRiderFrames(reinterpret_cast<int>(Unknown6D0->getCurrentEntryData()), 0);
        SSXApp->getBE()->getInterface(kInt_Network);
        if (cBENetworkInterface::networkOpt.Unknown32C >= 0) {
            showOpponentChar(cBENetworkInterface::networkOpt.Unknown32C);
            updateRiderFrames(cBENetworkInterface::networkOpt.Unknown32C, 1);
        }
        showPlayerName();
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
        list->setCurrentEntryByIndex(getCharSelectIndex(character));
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
                setup->confirmCharacter(Unknown6D0->getCurrentEntryData());
                Unknown6D8 = mCurrentCtrl;
                widget->setStatic(true);
                raiseFrame(true, false);
                Unknown6DC = 1;
            }
            break;
        case cUIState::kONPREV:
            if (Unknown6DC == 0) {
                cScreenPopup* popup = createPopup();
                popup->info.setPopupType(ePopupType_2Option);
                popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNCancelChallenge"));
                popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
                popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
                popup->info.miMiscData = 0x838;
                popup->info.setDefaultOption(1);
                showPopup(popup);
            } else {
                cSetupMan::mSetupMan->cancelCharacter();
                widget->setStatic(false);
                raiseFrame(false, false);
                Unknown6DC = 0;
            }
            break;
        case cUIState::kONCHANGE:
            if (widget->getHashName() == GetHashValue32("LBChallengerSelect")) {
                cSetupMan* setup = cSetupMan::mSetupMan;
                setup->selectCharacter(Unknown6D0->getCurrentEntryData());
                updateRiderFrames(reinterpret_cast<int>(Unknown6D0->getCurrentEntryData()), 0);
            }
        default:
            cFEStateNet::onWidgetEvent(widget, event);
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", setupHelp__29cFEStateOnlineCharacterSelectP8cUIState);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(3);
    help->muiScreenName = GetHashValue32("kT_HELP245SelectCharacter");
    help->setDescription(0, GetHashValue32("kT_HELP245SelectCharacterMessage"));
    help->setOption(0, GetHashValue32("kT_HELP245ChangeCharacter"), cFEStateNetHelpPopup::eHelpObjectType_HArrows);
    help->setOption(1, GetHashValue32("kT_HELP245SelectCharacterButton"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(2, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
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

INCLUDE_ASM("fe/festatenetchallenge", onNetEvent__29cFEStateOnlineCharacterSelectiPv);
#ifdef SKIP_ASM
int cFEStateOnlineCharacterSelect::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0xF3: {
        cBENetworkInterface* network =
            static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
        if (network->networkOpt.Unknown32C >= 0) {
            showOpponentChar(network->networkOpt.Unknown32C);
            updateRiderFrames(network->networkOpt.Unknown32C, 1);
        }
        break;
    }
    case 0xF5:
        raiseFrame(true, true);
        break;
    case 0xF7:
        raiseFrame(false, true);
        break;
    case 0xEE:
    case 0xF1:
    case 0xF8:
    case 0xFA:
    case 0x112:
    case 0x113:
        showChallengeEndedPopup(event);
        break;
    case 0xF6:
        gotoState(new ("cFEStateBraggingRights", 0, 0) cFEStateBraggingRights(mpEngine));
        break;
    case 0x10C:
        if (LobbyMan::mLobbyMan->getCurrentRoomName() && gNetChallengePending.mPending == 0) {
            gotoState(new ("cFEStateChatRoom", 0, 0) cFEStateChatRoom(mpEngine));
        } else {
            gotoState(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        }
        break;
    default:
        return cFEStateNet::onNetEvent(event, data);
    case 0xE0:
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", showOpponentChar__29cFEStateOnlineCharacterSelecti);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::showOpponentChar(int index)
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

INCLUDE_ASM("fe/festatenetchallenge", showPlayerName__29cFEStateOnlineCharacterSelect);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::showPlayerName()
{
    if (mpScreen) {
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextPlayerName")));
        if (text) {
            text->setAsciiString(LobbyMan::mLobbyMan->currentpersona);
            text->setVisible(true);
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextChallengerName")));
        if (text) {
            text->setAsciiString(LobbyMan::mLobbyMan->opponent);
            text->setVisible(true);
        }
        unsigned short rank[0x80];
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextPlayerRank")));
        if (text) {
            LobbyMan* lobby = LobbyMan::mLobbyMan;
            unsigned short* label = SSXApp->FELocale->getString("kT_OVRCMNRanking");
            usprintf(rank, "%s %d", label, lobby->playerstats.Rank);
            text->setUnicodeString(rank);
            text->setVisible(true);
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextChallengerRank")));
        if (text) {
            LobbyMan* lobby = LobbyMan::mLobbyMan;
            unsigned short* label = SSXApp->FELocale->getString("kT_OVRCMNRanking");
            usprintf(rank, "%s %d", label, lobby->opponentstats.Rank);
            text->setUnicodeString(rank);
            text->setVisible(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", raiseFrame__29cFEStateOnlineCharacterSelectbT1);
#ifdef SKIP_ASM
// Moves the player's (or, with opponent, the challenger's) frame two draw layers up when selected, down when not.
void cFEStateOnlineCharacterSelect::raiseFrame(bool selected, bool opponent)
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

INCLUDE_ASM("fe/festatenetchallenge", updateRiderFrames__29cFEStateOnlineCharacterSelectii);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::updateRiderFrames(int selected, int unknown)
{
    for (int i = 0; i < 0x1E; i++) {
        if (i == selected && unknown) {
            showOpponentChar(i);
        }
        showRiderFrame(i, unknown, i == selected);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", showRiderFrame__29cFEStateOnlineCharacterSelectiib);
#ifdef SKIP_ASM
// Shows or hides a rider's frame ("<rider>R" or "<rider>L") and fills the stat bars for the selected one.
void cFEStateOnlineCharacterSelect::showRiderFrame(int index, int opponent, bool selected)
{
    if (static_cast<unsigned int>(index) <= 0x1E) {
        char name[0x30];
        if (opponent) {
            sprintf(name, "%s%s", kOnlineRiderWidgetPrefixes[index], "R");
        } else {
            sprintf(name, "%s%s", kOnlineRiderWidgetPrefixes[index], "L");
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
                const unsigned char* attributes = network->networkOpt.oppCharacterAttributes;
                for (int i = 0; i < 7; i++) {
                    values[i] = attributes[i];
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
                valueName[0] = i + '0';
                cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(valueName)));
                attributeName[0] = i + '0';
                cUIProgress* bar =
                    static_cast<cUIProgress*>(mpScreen->getObjectByHashName(GetHashValue32(attributeName)));
                if (text && bar) {
                    int value = values[i];
                    int shown = value / 5;
                    sprintf(number, "%d", shown);
                    text->setVisible(true);
                    text->setAsciiString(number);
                    bar->mNumValues = 0x37;
                    bar->setValue(value);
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
        onAbortPopupEvent(state, event);
        break;
    case 0x835:
        onChallengeError();
        break;
    default:
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onAbortPopupEvent__29cFEStateOnlineCharacterSelectP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOnlineCharacterSelect::onAbortPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        if (cSetupMan::mSetupMan) {
            cSetupMan::mSetupMan->abort(0xF9);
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
        mpMenus[i] = 0;
        mMenuSelection[i] = 0;
    }
    Unknown6EC = 0;
    mpChatTextScroll = 0;
    mpChatScrollBar = 0;
    tARGB colour;
    colour.set(1.0f, 1.0f, 1.0f, 1.0f);
    mChatColour = colour;
    strcpy(mRoomName, LobbyMan::mLobbyMan->currentpersona);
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
        fillPlayerList(1);
        selectPlayer(LobbyMan::mLobbyMan->currentpersona);
        mpChatTextScroll->mAttrTextScroll.mMode = 1;
        mpChatTextScroll->setInputMap(1);
        mpChatTextScroll->mSelectedColour = mChatColour;
        mpChatTextScroll->mpScrollBar = mpChatScrollBar;
        cUIThing* up = mpScreen->getObjectByHashName(GetHashValue32("ChatUpArrow"));
        cUIThing* down = mpScreen->getObjectByHashName(GetHashValue32("ChatDownArrow"));
        cUIThing* outline = mpScreen->getObjectByHashName(GetHashValue32("slideroutline2"));
        mpChatScrollBar->mpUpArrow = up;
        mpChatScrollBar->mpDownArrow = down;
        mpChatScrollBar->setUpHighlight("hlu2");
        mpChatScrollBar->setDownHighlight("hld2");
        mpChatScrollBar->mpHideOnEmpty = outline;
        mpChatScrollBar->mUnknown88 = 2;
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
        BuddyMan::construct();
    }
    if (!BuddyMan::mBuddyMan->isConnected()) {
        BuddyMan::mBuddyMan->reconnect();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->disconnect();
    }
    BuddyMan* buddy = BuddyMan::mBuddyMan;
    buddy->setPresence(1, 3, LobbyMan::mLobbyMan->getCurrentRoomName(), 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onUpdate__16cFEStateChatRoom);
#ifdef SKIP_ASM
void cFEStateChatRoom::onUpdate()
{
    if (cAppMan::TheAppMan->TimerTick % 10000 == 0) {
        updatePlayerList();
    }
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", fillPlayerList__16cFEStateChatRoomi);
#ifdef SKIP_ASM
// Fills the six player list entries from the room's list; arg also selects the room's own entry.
void cFEStateChatRoom::fillPlayerList(int arg)
{
    if (mpScreen) {
        int count = LobbyMan::mLobbyMan->getUserCount();
        fillPlayerRow(-1, false);
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("PlayerListMenu")));
        if (menu->mScrollItemNum != count) {
            menu->setScrollableMenu(count);
        }
        if (count < 7) {
            mMenuSelection[0] = 0;
        }
        char itemName[] = "PlayerListItem00";
        cBXString player;
        int flag = 0;
        for (int i = 5; i >= 0; i--) {
            int index = mMenuSelection[0] + i;
            sprintf(itemName, "PlayerListItem%02d", i);
            cUIText* item = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(itemName)));
            tARGB colour;
            item->setColour((colour.set(1.0f, 0.0f, 0.0f, 0.0f), colour));
            if (index < count) {
                player = LobbyMan::mLobbyMan->getUserName(index, &flag);
                if (flag) {
                    unsigned short title[0x80];
                    formatPlayerLevel(LobbyMan::mLobbyMan->getCurrentRoomName(), title);
                    if (!LobbyMan::mLobbyMan->getCurrentRoomName()) {
                        gotoState(new ("cFEStateLobbyMenu", 0, 0) cFEStateLobbyMenu(mpEngine));
                    }
                    static_cast<cUIText*>(mpRoomNameText)->setUnicodeString(title);
                }
            } else {
                player = " ";
            }
            item->setAsciiString(player);
            item->setMiscData(index);
        }
        if (arg) {
            selectPlayer(mRoomName);
        }
        updatePlayerList();
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", formatPlayerLevel__FPCcPUs);
#ifdef SKIP_ASM
// Splits "<level>.<name>" and writes the localised level, a space and the name.
void formatPlayerLevel(const char* source, unsigned short* dest)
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
        if (strcmp(level, kpLevelElite) == 0) {
            strcpy(dest, SSXApp->FELocale->getString("kT_POPUP232Elite"));
        } else if (strcmp(level, kpLevelAdvanced) == 0) {
            strcpy(dest, SSXApp->FELocale->getString("kT_POPUP232Advanced"));
        } else if (strcmp(level, kpLevelIntermediate) == 0) {
            strcpy(dest, SSXApp->FELocale->getString("kT_POPUP232Voice"));
        } else if (strcmp(level, kpLevelBeginner) == 0) {
            strcpy(dest, SSXApp->FELocale->getString("kT_POPUP232Beginner"));
        } else {
            strcpy(dest, level);
        }
        UIAsciiToUnicode(wideName, name);
        strcat(dest, wideName);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", showPlayerInfo__16cFEStateChatRoomi);
#ifdef SKIP_ASM
// Shows the listed player's name and record; the texts are blank when there is no such player.
void cFEStateChatRoom::showPlayerInfo(int player)
{
    int flag = 0;
    cBXString name(LobbyMan::mLobbyMan->getUserName(player, &flag));
    strcpy(mRoomName, name);
    if (!mpScreen) {
        return;
    }
    int show = 0;
    if (LobbyMan::mLobbyMan->getUserCount() > 0) {
        show = player < LobbyMan::mLobbyMan->getUserCount();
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
    tRoomPlayer info;
    LobbyMan::mLobbyMan->getUserInfo(player, &info);

    cUIText* item = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextRanking")));
    if (item) {
        if (show) {
            sprintf(text, kpRankingFormat, SSXApp->getFELocale()->getString("kT_CMNRaceRanking"), info.Rank);
            item->setUnicodeString(text);
        } else {
            item->setAsciiString("");
        }
    }
    item = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextGamesPlayed")));
    if (item) {
        if (show) {
            sprintf(text, kpGamesPlayedFormat, SSXApp->getFELocale()->getString("kT_CMNGamesPlayed"), info.NumGames);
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
            sprintf(text, kpWinRatioFormat, SSXApp->getFELocale()->getString("kT_CMNWinRatio"), info.Wins, info.NumGames,
                    ratio);
            item->setUnicodeString(text);
        } else {
            item->setAsciiString("");
        }
    }
    item = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextDisconnects")));
    if (item) {
        if (show) {
            sprintf(text, kpDisconnectsFormat, SSXApp->getFELocale()->getString("kT_CMNDisconnects"), info.Disconnects);
            item->setUnicodeString(text);
        } else {
            item->setAsciiString("");
        }
    }
    item = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextOverallRanking")));
    if (item) {
        if (show) {
            sprintf(text, kpOverallRankingFormat, SSXApp->getFELocale()->getString("kT_235OverallRanking"), info.Rank);
            item->setUnicodeString(text);
        } else {
            item->setAsciiString("");
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", addChatMessage__16cFEStateChatRoomP12tChatMessage);
#ifdef SKIP_ASM
void cFEStateChatRoom::addChatMessage(tChatMessage* message)
{
    if (mpScreen && mpChatTextScroll) {
        unsigned short lineSize = mpChatTextScroll->mLineSize;
        unsigned short selected = mpChatTextScroll->mSelectedIndex;
        unsigned short linesOffset = mpChatTextScroll->mLinesOffset;
        bool empty = lineSize == 0;
        cBXString line(message->Name);
        line += ": ";
        line += message->Text;
        mpChatTextScroll->addAsciiString(line);
        keepScrollPosition(mpChatTextScroll, 0x40, 6, lineSize, selected, linesOffset, empty, true);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", setupHelp__16cFEStateChatRoomP8cUIState);
#ifdef SKIP_ASM
void cFEStateChatRoom::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(6);
    help->muiScreenName = GetHashValue32("kT_HELP235ChatRoom");
    help->setDescription(0, GetHashValue32("kT_HELP235InitiateChallenge"));
    help->setOption(0, GetHashValue32("kT_HELP235ChangePlayer"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELP235PlayerOptions"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(2, GetHashValue32("kT_HELP235TypeMessages"), cFEStateNetHelpPopup::eHelpObjectType_L1);
    help->setOption(3, GetHashValue32("kT_BTNEAMessenger"), cFEStateNetHelpPopup::eHelpObjectType_Circle);
    help->setOption(4, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
    help->setOption(5, GetHashValue32("kT_HELP235ScrollChat"), cFEStateNetHelpPopup::eHelpObjectType_Analog);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onWidgetCreate__16cFEStateChatRoomP8cUIThing);
#ifdef SKIP_ASM
void cFEStateChatRoom::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("TextRoomName")) {
        mpRoomNameText = widget;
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
        int count = LobbyMan::mLobbyMan->getUserCount();
        if (count <= 0) {
            static_cast<cUIMenu*>(widget)->setScrollableMenu(6);
        } else {
            static_cast<cUIMenu*>(widget)->setScrollableMenu(count);
        }
        mpMenus[0] = static_cast<cUIMenu*>(widget);
    } else if (hashName == GetHashValue32("MenuChat")) {
        widget->setFocus(true);
        mpMenus[1] = static_cast<cUIMenu*>(widget);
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
        mpChatTextScroll = static_cast<cUITextScroll*>(widget);
    } else if (hashName == GetHashValue32("slider2")) {
        mpChatScrollBar = static_cast<cUIScrollBar*>(widget);
        widget->mAttr.mOrientation = 1;
    }
    for (int i = 0; i < 6; i++) {
        char name[0x20];
        sprintf(name, "quality%d", i + 1);
        if (hashName == GetHashValue32(name)) {
            mpQualityIcons[i] = widget;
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
        if (!LobbyMan::mLobbyMan->isPlayerInGame(index)) {
            setSelectedPlayer(LobbyMan::mLobbyMan->getUserName(index, 0));
            showPlayerOptions(getSelectedPlayer(), 1);
        }
        break;
    }
    case cUIState::kONGAINFOCUS: {
        for (int i = 0; i < 6; i++) {
            char name[0x20];
            sprintf(name, "PlayerListItem%02d", i);
            if (widget->getHashName() == GetHashValue32(name)) {
                fillPlayerRow(i, true);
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
                fillPlayerRow(i, false);
                return;
            }
        }
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
    case cUIState::kONPREV: {
        Unknown6F8 = 1;
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_NoButton);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP231ExitingRoom");
        popup->info.mtMessage.eType = ePopupStringType_ID;
        popup->info.miMiscData = 0x802;
        popup->info.setReceivePrevCommand(false);
        showPopup(popup);
        int room = -1;
        LobbyMan::mLobbyMan->joinRoom(room, 0);
        break;
    }
    case cUIState::kONMISC:
        if (mAttrState.mHasPopup == 0) {
            openMessenger();
        }
        break;
    case cUIState::kONKEYBOARDEND:
        onKeyboardDone();
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onKeyboardDone__16cFEStateChatRoom);
#ifdef SKIP_ASM
void cFEStateChatRoom::onKeyboardDone()
{
    switch (KeyboardPopup->miMiscData) {
    case 4:
        LobbyMan::mLobbyMan->sendChat(static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString);
        break;
    case 2: {
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan* buddy = BuddyMan::mBuddyMan;
        buddy->sendMessage(getSelectedPlayer(), static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString);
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
        mpChatScrollBar->setScrollVisibile(false);
        cUIMenu** menus = mpMenus;
        for (int i = 0; i < 2; i++) {
            if (menus[i]) {
                menus[i]->setFocus(true);
            }
        }
        selectPlayer(LobbyMan::mLobbyMan->currentpersona);
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onGainFocus__16cFEStateChatRoomP8cUIState);
#ifdef SKIP_ASM
void cFEStateChatRoom::onGainFocus(cUIState* state)
{
    updatePlayerList();
    cFEStateNet::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onWidgetMenu__16cFEStateChatRoomP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateChatRoom::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data)
{
    if (event == cUIMenu::kSCROLLUPDATE) {
        if (menu == mpMenus[0]) {
            mMenuSelection[0] = data;
            fillPlayerList(0);
            return defaultWidgetMenuResult();
        } else if (menu == mpMenus[1]) {
            mMenuSelection[1] = data;
        }
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_RODATA("fe/festatenetchallenge", D_00463D78);

INCLUDE_ASM("fe/festatenetchallenge", onPlayerOptionsPopupEvent__16cFEStateChatRoomP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChatRoom::onPlayerOptionsPopupEvent(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0xF:
        challengePlayer(getSelectedPlayer(), state, event, 0);
        break;
    case 0x10:
        cFEStateNet::onPopupEvent(state, event);
        readOrSendMessage(getSelectedPlayer(), state, event);
        break;
    case 0x11: {
        int result[2];
        toggleBuddy(getSelectedPlayer(), &result[0]);
        if (result[0] == 1) {
            showMaxBuddiesPopup();
        } else {
            cFEStateNet::onPopupEvent(state, event);
        }
        break;
    }
    case 0x12: {
        int result[2];
        toggleBlocked(getSelectedPlayer(), &result[1]);
        if (result[1] == 1) {
            showMaxBuddiesPopup();
        } else {
            cFEStateNet::onPopupEvent(state, event);
        }
        break;
    }
    case 0x13: {
        PlayerOptionsShown = 0;
        LobbyMan* lobby = LobbyMan::mLobbyMan;
        lobby->reportAbuse(getSelectedPlayer());
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_NoButton);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP235SubmittingAbuse");
        popup->info.mtMessage.eType = ePopupStringType_ID;
        popup->info.setReceivePrevCommand(false);
        popup->info.miMiscData = 0x805;
        showPopup(popup);
    }
    default:
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onChallengeSentPopupEvent__16cFEStateChatRoomP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChatRoom::onChallengeSentPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        mpEngine->getStateStack()->popToFloor();
        gotoState(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", onChallengeReceivedPopupEvent__16cFEStateChatRoomP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateChatRoom::onChallengeReceivedPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        mpEngine->getStateStack()->popToFloor();
        gotoState(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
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
        onPlayerOptionsPopupEvent(state, event);
        break;
    case 0x800:
        onChallengeSentPopupEvent(state, event);
        break;
    case 0x801:
        onChallengeReceivedPopupEvent(state, event);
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
        openKeyboard(0, GetHashValue32("kT_POPUP235Chat"), "", false, 4, 0x3F);
        static_cast<cKeyboardPopup*>(KeyboardPopup)->meType = 0;
        static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeQuickKeyRow(true);
        static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_SPACE, true,
                                                                eKeyStateType_Both);
        static_cast<cKeyboardPopup*>(KeyboardPopup)->mbReferEventsToParent = true;
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", selectPlayer__16cFEStateChatRoomPCc);
#ifdef SKIP_ASM
void cFEStateChatRoom::selectPlayer(const char* name)
{
    if (mpScreen) {
        int selected = -1;
        int count = LobbyMan::mLobbyMan->getUserCount();
        for (int i = 0; i < count; i++) {
            if (strcmp(LobbyMan::mLobbyMan->getUserName(i, 0), name) == 0) {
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

INCLUDE_ASM("fe/festatenetchallenge", onNetEvent__16cFEStateChatRoomiPv);
#ifdef SKIP_ASM
int cFEStateChatRoom::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0xE0: {
        char name[0x20];
        strcpy(name, mRoomName);
        fillPlayerList(1);
        selectPlayer(name);
        break;
    }
    case 0xDC:
        if (!LobbyMan::mLobbyMan->getCurrentRoomName()) {
            gotoState(new ("cFEStateLobbyMenu", 0, 0) cFEStateLobbyMenu(mpEngine));
        } else {
            fillPlayerList(1);
        }
        break;
    case 0xE8: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP235Abuse"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x804;
        showPopup(popup);
        break;
    }
    case 0xDE:
        if (!Unknown6F8) {
            addChatMessage(static_cast<tChatMessage*>(data));
        }
        break;
    case 0xE1:
        fillPlayerList(1);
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
        refreshPlayerOptions(getSelectedPlayer(), 1);
        break;
    default:
        refreshPlayerOptions(getSelectedPlayer(), 1);
        return cFEStateNet::onNetEvent(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", updatePlayerList__16cFEStateChatRoom);
#ifdef SKIP_ASM
void cFEStateChatRoom::updatePlayerList()
{
    int numPlayers = LobbyMan::mLobbyMan->getUserCount();
    for (int i = 0; i < 6; i++) {
        char name[0x20];
        int player = mMenuSelection[0] + i;
        sprintf(name, "PlayerListItem%02d", i);
        if (player < numPlayers) {
            int hidden = LobbyMan::mLobbyMan->isPlayerInGame(player);
            mpQualityIcons[i]->setVisible(true);
            if (hidden) {
                mpQualityIcons[i]->setVisible(false);
            } else {
                tRoomPlayer info;
                LobbyMan::mLobbyMan->getUserInfo(player, &info);
                showConnectionQuality(mpScreen, i, info.Quality);
            }
        } else {
            mpQualityIcons[i]->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetchallenge", fillPlayerRow__16cFEStateChatRoomib);
#ifdef SKIP_ASM
void cFEStateChatRoom::fillPlayerRow(int item, bool unknown)
{
    char name[0x20];
    if (mpScreen == 0) {
        return;
    }
    sprintf(name, "PlayerListItem%02d", item);
    cUIThing* entry = mpScreen->getObjectByHashName(GetHashValue32(name));
    Unknown6EC->setValues(mMenuSelection[0], 6, LobbyMan::mLobbyMan->getUserCount());
    if (entry == 0) {
        if (item >= 0) {
            if (item < 6) {
                return;
            }
        }
    }
    int i;
    for (i = 0; i < 6; i++) {
        sprintf(name, "PlayerListItem%02d", i);
        mpScreen->getObjectByHashName(GetHashValue32(name))->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    }
    cUIThing* highlight = mpScreen->getObjectByHashName(GetHashValue32("hl"));
    if (highlight == 0) {
        return;
    }
    if (!unknown) {
        highlight->setVisible(false);
        return;
    }
    sprintf(name, "whitebar%02d", item);
    cUIThing* bar = mpScreen->getObjectByHashName(GetHashValue32(name));
    if (bar == 0) {
        return;
    }
    t3Vector pos;
    bar->getAbsPosition(pos);
    pos.Vector.X += 2.0f;
    pos.Vector.Y += 3.0f;
    highlight->setPosition(pos);
    highlight->setVisible(true);
    showPlayerInfo(entry->getMiscData());
    entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
}
#endif

INCLUDE_RODATA("fe/festatenetchallenge", D_00463EA0);

