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
// The room-name level prefixes formatPlayerLevel looks for (small data).
extern const char* kpLevelElite;
extern const char* kpLevelAdvanced;
extern const char* kpLevelIntermediate;
extern const char* kpLevelBeginner;
extern const char* kNetConfigPaths[2]; // the netconfig path of each memory card slot
extern const char* kpNetAdaptorName;
extern const char D_004A19F8[]; // "%s%s"
extern const char D_004A1B18[]; // "R"
extern const char D_004A1B20[]; // "L"
extern const char* kOnlineRiderWidgetPrefixes[]; // the riders' widget name prefixes
// Widget names whose first character is overwritten with the stat's digit.
extern char D_00441340[]; // "0LeftValue"
extern char D_00441350[]; // "0RightValue"
extern char D_00441360[]; // "0LeftAttribute"
extern char D_00441378[]; // "0RightAttribute"
extern char D_004A1A88[]; // "%s %d"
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

cMemCard* gpNetConfigMemCard = 0;
#ifdef SKIP_ASM
const char* kpNetAdaptorName = "SCE/Ethernet (Network Adaptor)";
#else
// The asm build has the string in this unit's INCLUDE_RODATA constants.
extern char D_00463EA0[];
const char* kpNetAdaptorName = D_00463EA0 + 0x10;
#endif
int gNetConfigMemCardPort = 0;
#ifdef SKIP_ASM
const char* kNetConfigPaths[2] = { "mc0:", "mc1:" };
#else
// The asm build has "mc0:" in fe/debugfe's small data and "mc1:" here.
extern char D_004A12B0[];
char D_004A1B88[] = "mc1:";
const char* kNetConfigPaths[2] = { D_004A12B0, D_004A1B88 };
#endif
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

// The account's login data and the network configurations read from the memory card (retail has them among the
// commons; this unit is their main user).
tSLoginAccountData AccountData;
NetConfigRecT gNetConfigList[10];

INCLUDE_ASM("fe/festatenetconfig", __17cFEStateNetConfigP9cUIEngine);
#ifdef SKIP_ASM
cFEStateNetConfig::cFEStateNetConfig(cUIEngine* engine)
    : cFEStateNet(engine, 0)
{
    mCurrentSetting = 0;
    Unknown6D4 = 0;
    Unknown6D8 = 0;
    mpDeviceListBox = 0;
    mpSettingsListBox = 0;
    mpConfigMenu = 0;
    mpConfigRectangle = 0;
    mpNoConfiguration = 0;
    Unknown700 = 0;
    mpErrorMessage = 0;
    Unknown708 = 0;
    Unknown710 = 0;
    Unknown714 = 0;
    Unknown718 = 0;
    CheckConnection = 0;
    mHashName = 0x31;
    gpNetConfigMemCard = cMemCard::CreateInstance();
    gpNetConfigMemCard->Init();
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
    if (mpErrorMessage) {
        delete[] mpErrorMessage;
        mpErrorMessage = 0;
    }
    if (gpNetConfigMemCard) {
        cMemCard::DeleteInstance(gpNetConfigMemCard);
        gpNetConfigMemCard = 0;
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
    recheckCard(0);
    cAudioInterface::bxAudio()->StopMusic();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onDestroyScreen__17cFEStateNetConfig);
#ifdef SKIP_ASM
void cFEStateNetConfig::onDestroyScreen()
{
    cUIState::onDestroyScreen();
    cAudioInterface::bxAudio()->RestartFrontEndMusic();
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
    if (gpNetConfigMemCard) {
        gpNetConfigMemCard->Update();
    }
    switch (Unknown708) {
    case 1:
        Unknown708 = 2;
        break;
    case 2:
        if (!gpNetConfigMemCard->IsBusy()) {
            static_cast<cPS2MemCard*>(gpNetConfigMemCard)->SelectDevice(gNetConfigMemCardPort);
            Unknown708 = 3;
        }
        break;
    case 3:
        if (!gpNetConfigMemCard->IsBusy()) {
            onCardChecked();
        }
        break;
    case 4:
        checkCard();
        break;
    case 5:
        if (Unknown6E0-- < 0) {
            if (!gpNetConfigMemCard->IsAvailable()) {
                showConfigLists(-1);
                showCardPopup(0x842, 0x18, gNetConfigMemCardPort);
            } else {
                mpEngine->getStateStack()->popToState();
            }
            Unknown708 = 0;
            break;
        }
        // fall through: keep checking the device until the wait runs out
    case 0:
        if (!gpNetConfigMemCard->IsBusy()) {
            gpNetConfigMemCard->CheckDevice(gNetConfigMemCardPort);
        }
        break;
    case 6:
        Unknown708 = 7;
        break;
    case 7:
        if (!gpNetConfigMemCard->IsBusy()) {
            static_cast<cPS2MemCard*>(gpNetConfigMemCard)->SelectDevice(gNetConfigMemCardPort);
            Unknown708 = 8;
        }
        break;
    case 8:
        if (!gpNetConfigMemCard->IsBusy()) {
            startConnecting();
        }
        break;
    }
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", checkCard__17cFEStateNetConfig);
#ifdef SKIP_ASM
void cFEStateNetConfig::checkCard()
{
    bool available = gpNetConfigMemCard->IsAvailable();
    if (!gpNetConfigMemCard->IsFormatted()) {
        Unknown708 = 0;
        showConfigLists(-1);
        showCardPopup(0x840, 0x14, -1);
    } else if (available) {
        readNetSettings();
    } else {
        Unknown708 = 0;
        showConfigLists(-1);
        showCardPopup(0x840, 2, -1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onCardChecked__17cFEStateNetConfig);
#ifdef SKIP_ASM
// Handles the memory card check's result: the card is missing, or present and possibly formatted.
void cFEStateNetConfig::onCardChecked()
{
    if (!gpNetConfigMemCard->IsAvailable()) {
        if (gNetConfigMemCardPort == 0) {
            gNetConfigMemCardPort = 1;
            showCheckingCard(2);
            Unknown708 = 2;
            return;
        }
        Unknown708 = 0;
        if (Unknown70C != 1) {
            gNetConfigMemCardPort = (gNetConfigMemCardPort + 1) % 2;
            showCardResult(Unknown70C);
        } else {
            showConfigLists(-1);
            showCardPopup(0x840, 2, -1);
        }
        return;
    }
    if (!gpNetConfigMemCard->IsFormatted()) {
        if (gNetConfigMemCardPort == 0) {
            Unknown70C = -200;
            gNetConfigMemCardPort = 1;
            showCheckingCard(2);
            Unknown708 = 2;
            return;
        }
        Unknown708 = 0;
        if (Unknown70C != 1) {
            gNetConfigMemCardPort = (gNetConfigMemCardPort + 1) % 2;
            showCardResult(Unknown70C);
        } else {
            showCardPopup(0x841, 0x14, 1);
        }
        showConfigLists(-1);
        return;
    }
    Unknown708 = 4;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", startConnecting__17cFEStateNetConfig);
#ifdef SKIP_ASM
// Tells the player the memory card is missing, or starts connecting.
void cFEStateNetConfig::startConnecting()
{
    if (!gpNetConfigMemCard->IsAvailable()) {
        Unknown708 = 0;
        showConfigLists(-1);
        cScreenPopup* popup = createPopup();
        unsigned short* network = SSXApp->FELocale->getString("kT_POPUPCMNYourNetwork");
        sprintf(mCheckingCardMessage, SSXApp->FELocale->getString("kT_MEMFENotDetectedFile"), gNetConfigMemCardPort + 1, network);
        popup->info.setPopupMessage(mCheckingCardMessage);
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNContinue"));
        popup->info.setReceivePrevCommand(false);
        popup->info.miMiscData = 0x843;
        showPopup(popup);
    } else {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP200ConnectingISP"));
        popup->info.miMiscData = 0x80E;
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
        showPopup(popup);
        getConnMan()->connect(mCurrentSetting);
        Unknown708 = 0;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", showCheckingCard__17cFEStateNetConfigi);
#ifdef SKIP_ASM
void cFEStateNetConfig::showCheckingCard(int arg)
{
    unsigned short number[16];
    usprintf(number, "%d", arg);
    sprintf(mCheckingCardMessage, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(ePopupType_NoButton);
    popup->info.setPopupMessage(mCheckingCardMessage);
    popup->info.setPassUpdate(true);
    popup->info.miMiscData = 0x83F;
    popup->info.setReceivePrevCommand(false);
    popup->info.setDefaultOption(0);
    showPopup(popup);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", showCardPopup__17cFEStateNetConfigiii);
#ifdef SKIP_ASM
void cFEStateNetConfig::showCardPopup(int id, int kind, int arg)
{
    bool cancel = false;
    cScreenPopup* popup = createPopup();
    cPopupInfo* info = &popup->info;
    switch (kind) {
    case 2:
        if (arg == -1) {
            arg = 1; // the card number shown
            unsigned short* network = SSXApp->FELocale->getString("kT_POPUPCMNYourNetwork");
            sprintf(mCheckingCardMessage, SSXApp->FELocale->getString("kT_MEMFENotDetectedFile"), arg, network);
            popup->info.setPopupMessage(mCheckingCardMessage);
        } else {
            unsigned short* network = SSXApp->FELocale->getString("kT_POPUPCMNYourNetwork");
            sprintf(mCheckingCardMessage, SSXApp->FELocale->getString("kT_MEMFENotDetectedFile"), arg + 1, network);
            popup->info.setPopupMessage(mCheckingCardMessage);
            cancel = true;
        }
        break;
    case 0x14: {
        unsigned short number[0x10];
        usprintf(number, "%d", arg + 1);
        sprintf(mCheckingCardMessage, SSXApp->FELocale->getString("kT_MEMOVNotFormattedPS2"), number);
        popup->info.setPopupMessage(mCheckingCardMessage);
        break;
    }
    case 0x18: {
        unsigned short number[0x10];
        usprintf(number, "%d", arg + 1);
        unsigned short* network = SSXApp->FELocale->getString("kT_POPUPCMNYourNetwork");
        sprintf(mCheckingCardMessage, SSXApp->FELocale->getString("kT_MEMFECorruptPS2"), network, number);
        popup->info.setPopupMessage(mCheckingCardMessage);
        break;
    }
    case 6:
        info->setPopupMessage(GetHashValue32("kT_POPUP200DifferentPS2"));
        break;
    }
    info->setPopupType(ePopupType_2Option);
    info->setPopupOptionNames(0, GetHashValue32("kT_MEMOVRetry"));
    if (!cancel) {
        info->setPopupOptionNames(1, GetHashValue32("kT_CMNContinue"));
    } else {
        info->setPopupOptionNames(1, GetHashValue32("kT_BTNCancel"));
    }
    info->miMiscData = id;
    info->setReceivePrevCommand(false);
    showPopup(popup);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onCardNotDetectedPopupEvent__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::onCardNotDetectedPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        cFEStateNet::onPopupEvent(state, event);
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onRetryCardPopupEvent__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::onRetryCardPopupEvent(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0xF:
        gNetConfigMemCardPort = 0;
        Unknown70C = 1;
        showCheckingCard(1);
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

INCLUDE_ASM("fe/festatenetconfig", readNetSettings__17cFEStateNetConfig);
#ifdef SKIP_ASM
// Reads the memory card's network settings and fills the settings list box with their names.
void cFEStateNetConfig::readNetSettings()
{
    char number[0x40];
    unsigned short title[0x40];
    unsigned short entry[0x40];
    tRect rect;
    t3Vector scale;
    t3Vector size;
    cCommSystem::mCommSystem->queryNetConn(kNetConfigPaths[gNetConfigMemCardPort]);
    Unknown6D4 = cCommSystem::mNumNetConn;
    if (Unknown6D4 > 4) {
        Unknown6D4 = 4;
    }
    if (Unknown6D4 <= 0) {
        if (gNetConfigMemCardPort == 0) {
            gNetConfigMemCardPort = 1;
            showCheckingCard(2);
            Unknown708 = 1;
            Unknown70C = Unknown6D4;
            return;
        }
        if (Unknown6D4 != 0) {
            if (Unknown70C == 0) {
                gNetConfigMemCardPort = 0;
                Unknown708 = 5;
                Unknown6E0 = 0xF;
            } else {
                showCardResult(Unknown6D4);
                Unknown708 = 0;
            }
            return;
        }
    } else {
        mpScreen->getObjectByHashName(GetHashValue32("LBSettings"))->getSize(size);
        mpSettingsListBox->getScale(scale);
        if (Unknown6D4 > 4) {
            Unknown6D4 = 4;
        }
        for (int i = 0; i < Unknown6D4; i++) {
            const char* source = gNetConfigList[i].strIsp;
            int length;
            float width;
            if (Unknown6D4 >= 2) {
                length = sprintf(number, "%d: ", i + 1);
                width = size.Vector.X - mpSettingsListBox->getFont()->textExtent(scale.Vector.X, scale.Vector.Y, number, &rect, true);
            } else {
                width = size.Vector.X;
                length = 0;
                number[0] = 0;
            }
            Utf8DecodeToUCS2(title, 0x40, source);
            UIAsciiToUnicode(entry, number);
            mpSettingsListBox->getFont()->textSmartLimit(scale.Vector.X, title, width, entry + length, 0x40 - length);
            mpSettingsListBox->addEntryByUnicodeString(entry, reinterpret_cast<void*>(i + 0x14));
            char* name = gNetConfigList[i].strDev;
            if (strcmp(kpNetAdaptorName, name) == 0) {
                mpDeviceListBox->addEntryByAsciiString(name, reinterpret_cast<void*>(i + 0x1E));
            } else {
                mpDeviceListBox->addEntryByAsciiString(name, reinterpret_cast<void*>(i + 0x1E));
            }
        }
        showConfigLists(Unknown6D4);
    }
    Unknown708 = 5;
    Unknown6E0 = 0xF;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", showCardResult__17cFEStateNetConfigi);
#ifdef SKIP_ASM
void cFEStateNetConfig::showCardResult(int result)
{
    switch (result) {
    case 0:
        mpEngine->getStateStack()->popToState();
        break;
    case -21 ... -16:
    case -14 ... -1:
        showCardPopup(0x842, 0x18, gNetConfigMemCardPort);
        break;
    case -15:
        showCardPopup(0x841, 6, -1);
        break;
    case -200:
        showCardPopup(0x841, 0x14, 0);
        break;
    }
    showConfigLists(-1);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", showConfigLists__17cFEStateNetConfigi);
#ifdef SKIP_ASM
extern tARGB gStaticColour;

// Shows the configuration lists (arg > 0), or empties and hides them.
void cFEStateNetConfig::showConfigLists(int arg)
{
    if (arg <= 0) {
        mpDeviceListBox->deleteAllEntries();
        mpSettingsListBox->deleteAllEntries();
        mpSettingsListBox->setStatic(true);
        mpDeviceListBox->setStatic(true);
        mpSettingsPair->setStatic(true);
        mpSettingsListBox->setVisible(false);
        mpDeviceListBox->setVisible(false);
        mpConfigRectangle->setVisible(false);
        mpNoConfiguration->setVisible(true);
        mpNoConfiguration->setColour(gStaticColour);
        mpConfigMenu->setSelectedByIndex(0);
    } else {
        mpSettingsPair->setStatic(false);
        mpSettingsListBox->setStatic(false);
        mpDeviceListBox->setStatic(false);
        mpSettingsListBox->setVisible(true);
        mpDeviceListBox->setVisible(true);
        mpConfigRectangle->setVisible(true);
        mpNoConfiguration->setVisible(false);
        mpConfigMenu->setSelectedByIndex(1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", recheckCard__17cFEStateNetConfigi);
#ifdef SKIP_ASM
void cFEStateNetConfig::recheckCard(int arg)
{
    mpConfigMenu->setSelectedByIndex(0);
    gNetConfigMemCardPort = 0;
    Unknown70C = 1;
    mpDeviceListBox->deleteAllEntries();
    mpSettingsListBox->deleteAllEntries();
    showCheckingCard(1);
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
        mpSettingsListBox = static_cast<cUIListBox*>(widget);
        mpSettingsListBox->setUseStaticColour(true);
    } else if (widget->getHashName() == GetHashValue32("configrectangle1")) {
        mpConfigRectangle = widget;
    } else if (widget->getHashName() == GetHashValue32("NoConfiguration")) {
        mpNoConfiguration = widget;
    } else if (widget->getHashName() == GetHashValue32("LBAdapters")) {
        widget->mMiscData = 101;
        mpDeviceListBox = static_cast<cUIListBox*>(widget);
        mpDeviceListBox->setUseStaticColour(true);
    } else if (widget->getHashName() == GetHashValue32("MenuConfig")) {
        mpConfigMenu = static_cast<cUIMenu*>(widget);
        widget->mMiscData = -1;
        widget->mAttr.mWrap = 1;
    } else if (widget->getHashName() == GetHashValue32("PairSettings")) {
        mpSettingsPair = widget;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", setupHelp__17cFEStateNetConfigP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetConfig::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(5);
    help->muiScreenName = GetHashValue32("kT_HELP200NetworkConfig");
    help->setDescription(0, GetHashValue32("kT_HELP200NetworkConfigMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), cFEStateNetHelpPopup::eHelpObjectType_HArrows);
    help->setOption(2, GetHashValue32("kT_HELPCmnSelectHighlight"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(3, GetHashValue32("kT_HELP200Refresh"), cFEStateNetHelpPopup::eHelpObjectType_Circle);
    help->setOption(4, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onVerifyPopupEvent__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::onVerifyPopupEvent(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x14:
        Unknown6D8 = 1;
        mpSettingsPair->setStatic(false);
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->disconnect();
        LobbyMan::mLobbyMan->disconnect();
        getConnMan()->disconnect(0);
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

INCLUDE_ASM("fe/festatenetconfig", onDisconnectPopupEvent__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::onDisconnectPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->disconnect();
        LobbyMan::mLobbyMan->disconnect();
        getConnMan()->disconnect(0);
        mpSettingsPair->setStatic(false);
        cFEStateNet::onPopupEvent(state, event);
    } else {
        cFEStateNet::onPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onAuthPopupEvent__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::onAuthPopupEvent(cUIState* state, unsigned int event)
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
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->disconnect();
        LobbyMan::mLobbyMan->disconnect();
        getConnMan()->disconnect(0);
        Unknown6D8 = 1;
        mpSettingsPair->setStatic(false);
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

#ifndef VERSION_US // PAL's readNetSettings adds the network adaptor entry by string ID: "kT_200NetworkAdapter"
INCLUDE_RODATA("fe/festatenetconfig", D_EU_00463BB8);
#endif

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

INCLUDE_ASM("fe/festatenetconfig", onLoginPopupEvent__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::onLoginPopupEvent(cUIState* state, unsigned int event)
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
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->disconnect();
        LobbyMan::mLobbyMan->disconnect();
        getConnMan()->disconnect(0);
        mpSettingsPair->setStatic(false);
        break;
    case 0x16:
        if (Unknown6DC) {
            gotoState(new ("cFEStateLogin", 0, 0) cFEStateLogin(mpEngine));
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

INCLUDE_ASM("fe/festatenetconfig", onNetGuiPopupEvent__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::onNetGuiPopupEvent(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0xF: {
        cFEStateNet::onPopupEvent(state, 0xF);
        cAudioInterface::bxAudio()->FrontEndPurge();
        launchNetGui();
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

INCLUDE_ASM("fe/festatenetconfig", onClosePopupEvent__17cFEStateNetConfigP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetConfig::onClosePopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0x16) {
        cFEStateNet::onPopupEvent(state, 0x16);
        mpSettingsPair->setStatic(false);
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
        onClosePopupEvent(state, event);
        break;
    case 0x80E:
        onVerifyPopupEvent(state, event);
        break;
    case 0x81B:
        onDisconnectPopupEvent(state, event);
        break;
    case 0x81A:
        onAuthPopupEvent(state, event);
        break;
    case 0x82C:
        onLoginPopupEvent(state, event);
        break;
    case 0x840:
    case 0x841:
    case 0x842:
        onRetryCardPopupEvent(state, event);
        break;
    case 0x843:
        onCardNotDetectedPopupEvent(state, event);
        break;
    case 0x844:
        onNetGuiPopupEvent(state, event);
        break;
    default:
        cFEStateNet::onPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onNetEvent__17cFEStateNetConfigiPv);
#ifdef SKIP_ASM
int cFEStateNetConfig::onNetEvent(int event, void* data)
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
            tUserReply* reply = static_cast<tUserReply*>(data);
            int code = *reinterpret_cast<int*>(&reply->Persona);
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
            if (mpErrorMessage) {
                delete[] mpErrorMessage;
                mpErrorMessage = 0;
            }
            const unsigned short* error = getErrorMessage(static_cast<tNetErrorReply*>(data));
            if (error) {
                mpErrorMessage = new ("disconnected_from_serverErrorString", 0x100, 0) unsigned short[USTR_length(error) + 1];
                USTR_copy(mpErrorMessage, error);
            } else {
                mpErrorMessage = new ("disconnected_from_serverErrorString", 0x100, 0) unsigned short[USTR_length(text) + 1];
                strcpy(mpErrorMessage, text);
            }
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_1Option);
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
            popup->info.setPopupMessage(mpErrorMessage);
            popup->info.miMiscData = 0x81C;
            showPopup(popup);
            break;
        }
        default:
            return cFEStateNet::onNetEvent(event, data);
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
        case cUIState::kONNEXT:
            switch (widget->getMiscData()) {
            case 0:
                mpSettingsPair->setStatic(true);
                func_001B4198();
                break;
            case 1: {
                cScreenPopup* popup = createPopup();
                popup->info.setPopupType(ePopupType_2Option);
                popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
                popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
                popup->info.mtMessage.Data = GetHashValue32("kT_POPUP200CreateEdit");
                popup->info.mtMessage.eType = ePopupStringType_ID;
                popup->info.miMiscData = 0x844;
                popup->info.setDefaultOption(1);
                showPopup(popup);
                break;
            }
            }
            break;
        case cUIState::kONCHANGE:
            if (widget->getHashName() == GetHashValue32("LBSettings")) {
                mCurrentSetting = static_cast<cUIListBox*>(widget)->mCurrentEntry;
                mpDeviceListBox->setCurrentEntryByIndex(mCurrentSetting);
            }
            break;
        case cUIState::kONMISC:
            recheckCard(0);
            break;
        case cUIState::kONPREV:
            setFEPath(0);
            gotoState(new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine));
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
    mpAuth = 0;
    mpTextAuth = 0;
    Unknown6E4 = 0;
    Unknown6FC = 0;
    int length = USTR_length(SSXApp->FELocale->getString("kT_205Authenticating"));
    if (Unknown6FC) {
        delete[] Unknown6FC;
        Unknown6FC = 0;
    }
    Unknown6FC = new ("cFEStateAuthDNAS", 0x100, 0) unsigned short[length + 5];
    CheckConnection = 0;
}
#endif

INCLUDE_ASM("fe/festatenetconfig", _$_16cFEStateAuthDNAS);
#ifdef SKIP_ASM
cFEStateAuthDNAS::~cFEStateAuthDNAS()
{
    if (mpAuth) {
        mpAuth->purge();
        delete mpAuth;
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
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        cUIThing* group = mpScreen->getObjectByHashName(GetHashValue32("dnasGroup"));
        if (group) {
            group->setVisible(false);
        }
    }
    mpAuth = new ("cFEStateAuthDNASCreate", 0x100, 0) tDNASAuth;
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
    mpAuth->loadOverlay(language);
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
            mpAuth->Unknown14 = 1;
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
        bool ready = mpAuth->State >= 3;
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
            mpAuth->start();
        }
        break;
    }
    case 2: {
        bool done = mpAuth->State == 5;
        if (done) {
            Unknown6E4 = 3;
        }
        break;
    }
    case 3: {
        tDNASAuth* auth = mpAuth;
        if (auth->Authenticated) {
            cFEStateNetConfig* config = static_cast<cFEStateNetConfig*>(mpParentState);
            const unsigned short* body = auth->Body;
            const unsigned short* footer = auth->Footer;
            const unsigned short* title = auth->Title;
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
        bool done = mpAuth->State == 5;
        if (done) {
            mpParentState->onPopupEvent(this, 0x14);
        }
        break;
    }
    }
    mpAuth->update();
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
    mpBodyString = body;
    mpFooterString = footer;
    mpTitleString = title;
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
        if (strlen(mpFooterString) == 0) {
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
            static_cast<cUIText*>(mpFooter)->setUnicodeStringWrap(mpFooterString);
        }
        if (strlen(mpBodyString) == 0) {
            mpBody->setVisible(false);
        } else {
            static_cast<cUIText*>(mpBody)->setUnicodeStringWrap(mpBodyString);
        }
        if (strlen(mpTitleString) == 0) {
            mpTitle->setVisible(false);
        } else {
            static_cast<cUIText*>(mpTitle)->setUnicodeStringWrap(mpTitleString);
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
    : cFEBlankPopup(engine, parentState)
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
        setStep(0);
        UnknownB0C = 0;
        break;
    case 1:
        setStep(5);
        UnknownB0C = 5;
        break;
    case 2:
        setStep(0xB);
        UnknownB0C = 0xB;
        break;
    case 3: {
        const char* account = AccountData.strAccountName;
        const char* accountPassword = account + 0x11;
        if (account) {
            strcpy(Unknown6E0, account);
        }
        if (accountPassword) {
            strcpy(Unknown6F1, accountPassword);
        }
        setStep(0x13);
        UnknownB0C = 0x13;
        break;
    }
    }
    createSharedLoginMan();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", _$_21cFEStateNetAccountMem);
#ifdef SKIP_ASM
cFEStateNetAccountMem::~cFEStateNetAccountMem()
{
    destroySharedLoginMan();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onCreateScreen__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::onCreateScreen()
{
    cFEBlankPopup::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/festatenetconfig", clearLoginDetails__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::clearLoginDetails()
{
    Unknown6E0[0] = 0;
    Unknown6F1[0] = 0;
    storeLoginDetails();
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

INCLUDE_ASM("fe/festatenetconfig", setStep__21cFEStateNetAccountMemi);
#ifdef SKIP_ASM
// Starts a step of the memory card sequence (mCardStep).
void cFEStateNetAccountMem::setStep(int arg)
{
    mCardStep = arg;
    const unsigned short* login = SSXApp->FELocale->getString("kT_POPUPCMNEABigLogin");
    unsigned short number[0x10];
    usprintf(number, "%d", 1);
    switch (arg) {
    case 1:
        sharedLoginClearCardChanged(SharedLoginMan);
        SharedLoginMan->requestLoad();
        sprintf(mPopupMessage, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
        showCardPopup(0, 0, 0, 0, 0, mPopupMessage);
        break;
    case 6:
        sharedLoginClearCardChanged(SharedLoginMan);
        SharedLoginMan->requestLoad();
        sprintf(mPopupMessage, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
        showCardPopup(0, 0, 0, 0, 0, mPopupMessage);
        break;
    case 7:
        Unknown6D8 = 0;
        UnknownB04 = 0;
        sharedLoginClearCardChanged(SharedLoginMan);
        sprintf(mPopupMessage, SSXApp->FELocale->getString("kT_MEMOVOverWriteFile"), login);
        showCardPopup(8, 1, GetHashValue32("kT_CMNYes"), GetHashValue32("kT_CMNNo"), 0, mPopupMessage);
        break;
    case 8:
        storeLoginDetails();
        UnknownB04 = 1;
        if (Unknown6D8) {
            setStep(9);
        } else {
            SharedLoginMan->requestSave();
            sprintf(mPopupMessage, SSXApp->FELocale->getString("kT_MEMOVSaveSavingPS2NGC"), number);
            showCardPopup(0, 0, 0, 0, 0, mPopupMessage);
        }
        break;
    case 0xC:
        sharedLoginClearCardChanged(SharedLoginMan);
        SharedLoginMan->requestLoad();
        sprintf(mPopupMessage, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
        showCardPopup(0, 0, 0, 0, 0, mPopupMessage);
        break;
    case 0xD:
        UnknownB04 = 0;
        Unknown6D8 = 0;
        sharedLoginClearCardChanged(SharedLoginMan);
        sprintf(mPopupMessage, SSXApp->FELocale->getString("kT_MEMFormatCardPS2"), number);
        showCardPopup(0xE, 1, GetHashValue32("kT_CMNYes"), GetHashValue32("kT_CMNNo"), 0, mPopupMessage);
        break;
    case 0xE:
        UnknownB04 = 1;
        SharedLoginMan->requestFormat();
        sprintf(mPopupMessage, SSXApp->FELocale->getString("kT_MEMFormattingPS2"), number);
        showCardPopup(0, 0, 0, 0, 0, mPopupMessage);
        break;
    case 0x10:
        UnknownB04 = 0;
        if (sharedLoginGetFreeSpace(SharedLoginMan) <= 0x10) {
            Unknown6D4 = 3;
            setStep(0x11);
        } else {
            UnknownB04 = 1;
            storeLoginDetails();
            SharedLoginMan->requestCreate();
            sprintf(mPopupMessage, SSXApp->FELocale->getString("kT_MEMOVSaveSavingPS2NGC"), number);
            showCardPopup(0, 0, 0, 0, 0, mPopupMessage);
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
        sharedLoginClearCardChanged(SharedLoginMan);
        SharedLoginMan->requestLoad();
        sprintf(mPopupMessage, SSXApp->FELocale->getString("kT_MEMFECheckingCardPS2"), number);
        showCardPopup(0, 0, 0, 0, 0, mPopupMessage);
        break;
    case 0x15:
        UnknownB04 = 0;
        Unknown6D8 = 0;
        sharedLoginClearCardChanged(SharedLoginMan);
        strcpy(mPopupMessage, SSXApp->FELocale->getString("kT_POPUPTITLEDeleteAccount"));
        showCardPopup(0x16, 1, GetHashValue32("kT_CMNYes"), GetHashValue32("kT_CMNNo"), 0, mPopupMessage);
        break;
    case 0x16:
        UnknownB04 = 1;
        if (Unknown6D8) {
            setStep(0x17);
        } else {
            SharedLoginMan->requestDelete();
            strcpy(mPopupMessage, SSXApp->FELocale->getString("kT_MEMDeletingPS2"));
            showCardPopup(0, 0, 0, 0, 0, mPopupMessage);
        }
        break;
    case 0x17:
        storeLoginDetails();
    case 3:
    case 9:
    case 0xF:
    case 0x11:
        showCardError(Unknown6D4);
        break;
    case 0x19:
        UnknownB04 = 0;
        Unknown6D8 = 0;
        sharedLoginClearCardChanged(SharedLoginMan);
        sprintf(mPopupMessage, SSXApp->FELocale->getString("kT_MEMOVDamagedDataPS2"), number);
        showCardPopup(0x1A, 1, GetHashValue32("kT_CMNYes"), GetHashValue32("kT_CMNNo"), 0, mPopupMessage);
        break;
    case 0x1A:
        UnknownB04 = 1;
        if (Unknown6D8) {
            setStep(0x1C);
        } else {
            SharedLoginMan->requestDelete();
            sprintf(mPopupMessage, SSXApp->FELocale->getString("kT_MEMOVSaveSavingPS2NGC"), number);
            showCardPopup(0, 0, 0, 0, 0, mPopupMessage);
        }
        break;
    case 0x1B:
        UnknownB04 = 1;
        storeLoginDetails();
        SharedLoginMan->requestCreate();
        sprintf(mPopupMessage, SSXApp->FELocale->getString("kT_MEMOVSaveSavingPS2NGC"), number);
        showCardPopup(0, 0, 0, 0, 0, mPopupMessage);
        break;
    case 4:
    case 0xA:
    case 0x12:
    case 0x18:
    case 0x1D:
        mpEngine->getStateStack()->pop(1);
        break;
    case 0x1C:
        showCardError(Unknown6D4);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", showCardPopup__21cFEStateNetAccountMemiiUiUiPCUsT5);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::showCardPopup(int id, int defaultOption, unsigned int option0,
                                             unsigned int option1, const unsigned short* title,
                                             const unsigned short* message)
{
    cScreenPopup* popup = createPopup();
    cPopupInfo* info = &popup->info;
    if (option0) {
        if (option1) {
            popup->info.setPopupType(ePopupType_2Option);
            info->setPopupOptionNames(0, option0);
            info->setPopupOptionNames(1, option1);
            popup->info.setDefaultOption(defaultOption);
        } else {
            popup->info.setPopupType(ePopupType_1Option);
            info->setPopupOptionNames(0, option0);
            popup->info.setDefaultOption(0);
        }
    } else {
        popup->info.setPopupType(ePopupType_NoButton);
        popup->info.setReceivePrevCommand(false);
        popup->info.setDefaultOption(0);
    }
    if (title) {
        info->mtTitle.eType = ePopupStringType_Unicode;
        info->mtTitle.Data = reinterpret_cast<int>(title);
    }
    if (message) {
        info->setPopupMessage(message);
    }
    info->miMiscData = id;
    info->setReceivePrevCommand(false);
    info->setPassUpdate(true);
    showPopup(popup);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", storeLoginDetails__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::storeLoginDetails()
{
    setLoginName(Unknown6E0);
    setLoginPassword(Unknown6F1);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", updateStart__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::updateStart()
{
    setStep(2);
}
#endif

INCLUDE_ASM("fe/festatenetconfig", updateLoad__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::updateLoad()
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
        setStep(4);
    } else {
        setStep(3);
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", updateLoadForSave__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::updateLoadForSave()
{
    int state = SharedLoginMan->State;
    bool done = state == 4;
    if (done) {
        setStep(7);
    } else {
        bool failed = state == 5;
        if (failed) {
            if (Unknown6D4 == 2 && sharedLoginIsUnformatted(SharedLoginMan)) {
                setStep(0xD);
            } else if (Unknown6D4 == 1) {
                setStep(0x10);
            } else if (Unknown6D4 == 5) {
                setStep(0x19);
            } else if (Unknown6D4 == 6) {
                setStep(0x19);
            } else {
                setStep(9);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", updateSave__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::updateSave()
{
    int state = SharedLoginMan->State;
    bool done = state == 0x8;
    if (done) {
        setStep(0xA);
    } else {
        bool failed = state == 0x9;
        if (failed) {
            setStep(0x9);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", updateLoadForCreate__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::updateLoadForCreate()
{
    int state = SharedLoginMan->State;
    bool done = state == 4;
    if (done) {
        setStep(7);
    } else {
        bool failed = state == 5;
        if (failed) {
            if (Unknown6D4 == 2 && sharedLoginIsUnformatted(SharedLoginMan)) {
                setStep(0xD);
            } else if (Unknown6D4 == 1) {
                setStep(0x10);
            } else if (Unknown6D4 == 5) {
                setStep(0x19);
            } else if (Unknown6D4 == 6) {
                setStep(0x19);
            } else {
                setStep(0x11);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", updateFormat__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::updateFormat()
{
    int state = SharedLoginMan->State;
    bool done = state == 0x15;
    if (done) {
        setStep(0x10);
    } else {
        bool failed = state == 0x16;
        if (failed) {
            setStep(0xF);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", updateCreate__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::updateCreate()
{
    int state = SharedLoginMan->State;
    bool done = state == 0xC;
    if (done) {
        setStep(0x12);
    } else {
        bool failed = state == 0xD;
        if (failed) {
            setStep(0x11);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", updateLoadForDelete__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::updateLoadForDelete()
{
    int state = SharedLoginMan->State;
    bool done = state == 4;
    if (done) {
        if (strcmp(AccountData.strAccountName, Unknown6E0) == 0 && strcmp(AccountData.strAccountPassword, Unknown6F1) == 0) {
            setStep(0x15);
        } else {
            Unknown6D4 = 0x18;
            UnknownB08 = 1;
            Unknown6D8 = 1;
            setStep(0x17);
        }
    } else {
        bool failed = state == 5;
        if (failed) {
            if (Unknown6D4 == 1) {
                UnknownB08 = 1;
                Unknown6D8 = 1;
                Unknown6D4 = 0x18;
                setStep(0x17);
            } else if (Unknown6D4 == 5) {
                setStep(0x15);
            } else if (Unknown6D4 == 6) {
                setStep(0x15);
            } else {
                if (Unknown6D4 == 2) {
                    if (sharedLoginIsUnformatted(SharedLoginMan)) {
                        UnknownB08 = 1;
                        Unknown6D4 = 0x18;
                    }
                    setStep(0x17);
                }
                setStep(0x17);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", updateDelete__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::updateDelete()
{
    int state = SharedLoginMan->State;
    bool done = state == 0x10;
    if (done) {
        clearLoginDetails();
        setStep(0x18);
    } else {
        bool failed = state == 0x11;
        if (failed) {
            setStep(0x17);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", updateDeleteForReplace__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::updateDeleteForReplace()
{
    int state = SharedLoginMan->State;
    bool done = state == 0x10;
    if (done) {
        setStep(0x1B);
    } else {
        bool failed = state == 0x11;
        if (failed) {
            setStep(0x1C);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", updateReplaceCreate__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::updateReplaceCreate()
{
    int state = SharedLoginMan->State;
    bool done = state == 0xC;
    if (done) {
        setStep(0x1D);
    } else {
        bool failed = state == 0xD;
        if (failed) {
            setStep(0x1C);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetconfig", onUpdate__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::onUpdate()
{
    sharedLoginUpdate(SharedLoginMan);
    Unknown6D4 = SharedLoginMan->Error;
    if (sharedLoginCardChanged(SharedLoginMan)) {
        Unknown6D8 = 1;
        if (Unknown6D4 == 0) {
            Unknown6D4 = 2;
        }
    }
    switch (mCardStep) {
    case 0:
        setStep(1);
        break;
    case 1:
        updateStart();
        break;
    case 2:
        updateLoad();
        break;
    case 5:
        setStep(6);
        break;
    case 6:
        updateLoadForSave();
        break;
    case 8:
        updateSave();
        break;
    case 0xB:
        setStep(0xC);
        break;
    case 0xC:
        updateLoadForCreate();
        break;
    case 0xE:
        updateFormat();
        break;
    case 0x10:
        updateCreate();
        break;
    case 0x13:
        setStep(0x14);
        break;
    case 0x14:
        updateLoadForDelete();
        break;
    case 0x16:
        updateDelete();
        break;
    case 7:
    case 0xD:
    case 0x15:
    case 0x19:
        sharedLoginCheckDevice(SharedLoginMan);
        break;
    case 0x1A:
        updateDeleteForReplace();
        break;
    case 0x1B:
        updateReplaceCreate();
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

