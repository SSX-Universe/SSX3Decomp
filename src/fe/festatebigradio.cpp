#include "common.h"
#include "fe/festatecharequip.h"
#include "ui/uitext.h"
#include "ui/uithing.h"
#include "ui/uiicon.h"
#include "fe/festatebigradio.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uimenu.h"
#include "main/ssxapp.h"
#include "be/be.h"
#include "be/beintreward.h"
#include "be/beintnewrace.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "fe/felocale.h"
#include "bx/memman.h"
#include "fe/fepopup.h"
#include "ustr.h"
#include "fe/fecustom.h"
#include "be/beintplayer.h"
#include "util/bxustr.h"
#include "be/beintecon.h"
#include "sound/musicsys.h"
#include "realmem.h"
#include <string.h>
#include "fe/fepopup.h"
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1830[] = "0box";
char D_004A1838[] = "1box";
char D_004A1840[] = "2box";
char D_004A1848[] = "3box";
char D_004A1850[] = "4box";
char D_004A1858[] = "5box";
char D_004A1860[] = "6box";
char D_004A1868[] = "7box";
char D_004A1870[] = "0free";
char D_004A1878[] = "1free";
char D_004A1880[] = "2free";
char D_004A1888[] = "3free";
char D_004A1890[] = "4free";
char D_004A1898[] = "5free";
#endif
#ifdef SKIP_ASM
const char* gSelectButtonIconName = "ps2x";
const char* gPreviewButtonIconName = "ps2sq";
#else
// The asm build has "ps2x" and "ps2sq" in other front-end units' small data.
extern char D_004A13A0[];
extern char D_004A15E0[];
const char* gSelectButtonIconName = D_004A15E0;
const char* gPreviewButtonIconName = D_004A13A0 + 0xC0;
#endif
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A18A8[] = "hud";
char D_004A18B0[] = "16radio";
char D_004A18B8[] = "arr_up";
char D_004A18C0[] = "singer";
char D_004A18C8[] = "song by";
char D_004A18D0[] = "cost";
#endif

#ifdef SKIP_ASM
const char* gSongWidgetNames[8] = {"songs0", "songs1", "songs2", "songs3", "songs4", "songs5", "songs6", "songs7"};
// gCheckMarkWidgetNames is the PSP name (the same "0box".."7box" table cFEStateRequestLine::onWidgetCreate reads).
const char* gCheckMarkWidgetNames[16] = {
    "0box", "1box", "2box", "3box", "4box", "5box", "6box", "7box",
    "0box", "1box", "2box", "3box", "4box", "5box", "6box", "7box",
};
const char* gFreeSongMarkerNames[6] = {"0free", "1free", "2free", "3free", "4free", "5free"};
#else
// The asm build has the strings in small data: the guarded blocks above and the unplaced piece before them.
extern char D_004A17F0[];
extern char D_004A17F8[];
extern char D_004A1800[];
extern char D_004A1808[];
extern char D_004A1810[];
extern char D_004A1818[];
extern char D_004A1820[];
extern char D_004A1828[];
extern char D_004A1830[];
extern char D_004A1838[];
extern char D_004A1840[];
extern char D_004A1848[];
extern char D_004A1850[];
extern char D_004A1858[];
extern char D_004A1860[];
extern char D_004A1868[];
extern char D_004A1870[];
extern char D_004A1878[];
extern char D_004A1880[];
extern char D_004A1888[];
extern char D_004A1890[];
extern char D_004A1898[];
const char* gSongWidgetNames[8] = {D_004A17F0, D_004A17F8, D_004A1800, D_004A1808, D_004A1810, D_004A1818, D_004A1820, D_004A1828};
// gCheckMarkWidgetNames is the PSP name (the same "0box".."7box" table cFEStateRequestLine::onWidgetCreate reads).
const char* gCheckMarkWidgetNames[16] = {D_004A1830, D_004A1838, D_004A1840, D_004A1848, D_004A1850, D_004A1858, D_004A1860, D_004A1868, D_004A1830, D_004A1838, D_004A1840, D_004A1848, D_004A1850, D_004A1858, D_004A1860, D_004A1868};
const char* gFreeSongMarkerNames[6] = {D_004A1870, D_004A1878, D_004A1880, D_004A1888, D_004A1890, D_004A1898};
#endif

INCLUDE_ASM("fe/festatebigradio", __20cFEStateAudioOptionsP9cUIEnginecb);
#ifdef SKIP_ASM
cFEStateAudioOptions::cFEStateAudioOptions(cUIEngine* pEngine, char userNum, bool inStore)
    : cFEState(pEngine)
{
    mHashName = 16;
    mUserNum = userNum;
    cFECustom* custom = static_cast<cFECustom*>(getEngine()->getCustomInterface());
    if (custom != 0) {
        mCtrlBits = custom->getPlayerCtrlMask(userNum);
    }
    mpHelpText = 0;
    mpEditRequestOption = 0;
    mpRequestLineOption = 0;
    mpPlaylistOption = 0;
    for (int i = 0; i < 4; i++) {
        mpChecks[i] = 0;
    }
    mInStore = inStore;
    mpCheckBox = getEngine()->getElement(GetHashValue32("checkbox"));
    mpEmptyBox = getEngine()->getElement(GetHashValue32("empty box"));
    mCharID = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                  ->getPlayerCharID(mUserNum);
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    mRadioMode = reward->getRadioMode(mUserNum, mCharID);
    mCreatedRequestList = reward->getNumSongsInPlayList(mUserNum, mCharID) > 0;
}
#endif

INCLUDE_ASM("fe/festatebigradio", onCreateScreen__20cFEStateAudioOptions);
#ifdef SKIP_ASM
// In game, sends the HUD event 3 and uses the PDA version of the screen; in the front end it changes the
// music state instead.
void cFEStateAudioOptions::onCreateScreen()
{
    const char* screenName;
    if (SSXApp->getGame() != 0) {
        screenName = "142audio_pda";
        cUIState* hud = getEngine()->mStateStack.findState(GetHashValue32("hud"));
        if (hud != 0) {
            hud->handleEvent(3, 0);
        }
    } else {
        screenName = "140audio";
        cAudioInterface::bxAudio()->SetFrontEndMusicState(4);
    }
    cUIScreen* screen = getEngine()->addScreenByHashName(this, GetHashValue32(screenName), 0);
    mpScreen = screen;
    if (screen != 0) {
        screen->playFrame(0, cUIThread::tType(0));
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", onDestroyScreen__20cFEStateAudioOptions);
#ifdef SKIP_ASM
// In game, sends the HUD event 4 (as cOVState::onDestroyScreen does).
void cFEStateAudioOptions::onDestroyScreen()
{
    if (SSXApp->Game != 0) {
        cUIState* hud = getEngine()->mStateStack.findState(GetHashValue32("hud"));
        if (hud != 0) {
            hud->handleEvent(4, 0);
        }
    }
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/festatebigradio", onGainTransition__20cFEStateAudioOptionsb);
#ifdef SKIP_ASM
// Without a request list, hides the options that need one (the last also in the store).
bool cFEStateAudioOptions::onGainTransition(bool bFirstTime)
{
    if (bFirstTime && !mCreatedRequestList) {
        mpRequestLineOption->setVisible(false);
        mpPlaylistOption->setVisible(false);
        mpChecks[1]->setVisible(false);
        mpChecks[3]->setVisible(false);
        if (!isInStore()) {
            mpEditRequestOption->setVisible(false);
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatebigradio", onGainFocus__20cFEStateAudioOptionsP8cUIState);
#ifdef SKIP_ASM
// The grey for the disabled mode boxes (PSP name).
extern const tARGB gDisableColour;

// Without a request list yet, the request line and playlist options are greyed out, and outside the store the
// list editor too.
void cFEStateAudioOptions::onGainFocus(cUIState* pPrevState)
{
    if (!mCreatedRequestList) {
        mpRequestLineOption->setVisible(true);
        mpChecks[1]->setVisible(true);
        mpEditRequestOption->setVisible(true);
        mpPlaylistOption->setVisible(true);
        mpChecks[3]->setVisible(true);
        static_cast<cUIText*>(mpRequestLineOption)->setUseDisabledColour(true);
        mpRequestLineOption->setEnabled(false);
        mpChecks[1]->setColour(gDisableColour);
        static_cast<cUIText*>(mpPlaylistOption)->setUseDisabledColour(true);
        mpPlaylistOption->setEnabled(false);
        mpChecks[3]->setColour(gDisableColour);
        if (!mInStore) {
            static_cast<cUIText*>(mpEditRequestOption)->setUseDisabledColour(true);
            mpEditRequestOption->setEnabled(false);
        }
    }
    cFEState::onGainFocus(pPrevState);
}
#endif

INCLUDE_ASM("fe/festatebigradio", onWidgetCreate__20cFEStateAudioOptionsP8cUIThing);
#ifdef SKIP_ASM
// The four radio mode boxes (ticked for the mode in use) and the menu options.
void cFEStateAudioOptions::onWidgetCreate(cUIThing* pWidget)
{
    unsigned int hashName = pWidget->getHashName();
    if (hashName == GetHashValue32("0box")) {
        mpChecks[0] = pWidget;
        if (mRadioMode == kRADIOMODE_RADIO) {
            static_cast<cUIIcon*>(pWidget)->setElement(mpCheckBox);
        } else {
            static_cast<cUIIcon*>(pWidget)->setElement(mpEmptyBox);
        }
    } else if (hashName == GetHashValue32("1box")) {
        mpChecks[2] = pWidget;
        if (mRadioMode == kRADIOMODE_MOUNTAIN) {
            static_cast<cUIIcon*>(pWidget)->setElement(mpCheckBox);
        } else {
            static_cast<cUIIcon*>(pWidget)->setElement(mpEmptyBox);
        }
    } else if (hashName == GetHashValue32("2box")) {
        mpChecks[1] = pWidget;
        if (mRadioMode == kRADIOMODE_REQUESTLINE) {
            static_cast<cUIIcon*>(pWidget)->setElement(mpCheckBox);
        } else {
            static_cast<cUIIcon*>(pWidget)->setElement(mpEmptyBox);
        }
    } else if (hashName == GetHashValue32("2box")) {
        // retail tests "2box" twice; this branch never runs
        mpChecks[1] = pWidget;
        if (mRadioMode == kRADIOMODE_REQUESTLINE) {
            static_cast<cUIIcon*>(pWidget)->setElement(mpCheckBox);
        } else {
            static_cast<cUIIcon*>(pWidget)->setElement(mpEmptyBox);
        }
    } else if (hashName == GetHashValue32("3box")) {
        mpChecks[3] = pWidget;
        if (mRadioMode == kRADIOMODE_PLAYLIST) {
            static_cast<cUIIcon*>(pWidget)->setElement(mpCheckBox);
        } else {
            static_cast<cUIIcon*>(pWidget)->setElement(mpEmptyBox);
        }
    } else if (hashName == GetHashValue32("radio big")) {
        pWidget->mMiscData = 0;
    } else if (hashName == GetHashValue32("big mountain")) {
        pWidget->mMiscData = 2;
    } else if (hashName == GetHashValue32("request line")) {
        mpRequestLineOption = pWidget;
        pWidget->mMiscData = 1;
    } else if (hashName == GetHashValue32("edit req")) {
        mpEditRequestOption = pWidget;
        pWidget->mMiscData = 4;
    } else if (hashName == GetHashValue32("playlist")) {
        mpPlaylistOption = pWidget;
        pWidget->mMiscData = 3;
    }
}
#endif

INCLUDE_RODATA("fe/festatebigradio", D_00460400);

INCLUDE_RODATA("fe/festatebigradio", D_00460410);

INCLUDE_RODATA("fe/festatebigradio", D_00460420);

INCLUDE_RODATA("fe/festatebigradio", D_00460430);

INCLUDE_RODATA("fe/festatebigradio", D_00460440);

INCLUDE_RODATA("fe/festatebigradio", D_00460450);

INCLUDE_RODATA("fe/festatebigradio", D_00460460);

INCLUDE_RODATA("fe/festatebigradio", D_00460470);

INCLUDE_RODATA("fe/festatebigradio", D_00460488);

INCLUDE_RODATA("fe/festatebigradio", D_00460498);

INCLUDE_RODATA("fe/festatebigradio", D_004604B0);

INCLUDE_RODATA("fe/festatebigradio", D_004604C0);

INCLUDE_RODATA("fe/festatebigradio", D_004604E0);

INCLUDE_RODATA("fe/festatebigradio", D_004604F8);

INCLUDE_RODATA("fe/festatebigradio", D_00460510);

INCLUDE_RODATA("fe/festatebigradio", D_00460528);

INCLUDE_RODATA("fe/festatebigradio", D_00460540);

INCLUDE_ASM("fe/festatebigradio", onWidgetEvent__20cFEStateAudioOptionsP8cUIThingUi);
#ifdef SKIP_ASM
// Event 5 picks a radio mode (the request line and playlist modes only once a request list exists) or opens
// the request list editor; event 6 keeps the mode and leaves; event 1 shows the highlighted option's help.
// The event numbers have no PSP names.
void cFEStateAudioOptions::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget == 0) {
        return;
    }
    switch (Event) {
    case cUIState::kONNEXT: {
        // The PSP build repeats the selection code in both branches.
        if (pWidget->getMiscData() == 0 || pWidget->getMiscData() == 2) {
        static_cast<cUIIcon*>(mpChecks[mRadioMode])->setElement(mpEmptyBox);
            mRadioMode = pWidget->getMiscData();
            static_cast<cUIIcon*>(mpChecks[mRadioMode])->setElement(mpCheckBox);
            static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))
                ->setRadioMode(mUserNum, mCharID, mRadioMode);
            cAudioInterface::bxAudio()->SetMusicMode(mRadioMode);
        } else if (pWidget->getMiscData() == 1 || pWidget->getMiscData() == 3) {
            if (mCreatedRequestList) {
            static_cast<cUIIcon*>(mpChecks[mRadioMode])->setElement(mpEmptyBox);
                mRadioMode = pWidget->getMiscData();
                static_cast<cUIIcon*>(mpChecks[mRadioMode])->setElement(mpCheckBox);
                static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))
                    ->setRadioMode(mUserNum, mCharID, mRadioMode);
                cAudioInterface::bxAudio()->SetMusicMode(mRadioMode);
            }
        } else if (pWidget->getMiscData() == 4) {
            if (mInStore || mCreatedRequestList) {
                cFEStateRequestLine* state =
                    new ("cFEStateRequestLine", 0, 0) cFEStateRequestLine(getEngine(), mUserNum, mInStore);
                if (SSXApp->InGame()) {
                    state->setMode(cUIState::kPENDINGNEXT);
                    getEngine()->getStateStack()->pushSpecial(state, false, false);
                } else {
                    getEngine()->getStateStack()->push(state);
                }
            }
        }
        break;
    }
    case cUIState::kONPREV: {
        static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))
            ->setRadioMode(mUserNum, mCharID, mRadioMode);
        cAudioInterface::bxAudio()->SetMusicMode(mRadioMode);
        if (SSXApp->InGame()) {
            getEngine()->getStateStack()->pop(1);
        } else {
            cUIState* next = getEngine()->getCustomInterface()->getPrevState(this, pWidget->getMiscData());
            if (next != 0) {
                getEngine()->getStateStack()->push(next);
            }
        }
        break;
    }
    case cUIState::kONGAINFOCUS: {
        cUIText* help = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("helptext")));
        if (help == 0) {
            return;
        }
        bool editRequestOn = false;
        bool playlistOn = false;
        bool requestLineOn = false;
        switch (pWidget->getMiscData()) {
        case 0:
            help->setUnicodeStringByID(GetHashValue32("kT_HELPAUDIORadioBig"));
            break;
        case 2:
            help->setUnicodeStringByID(GetHashValue32("kT_HELPAUDIOBMA"));
            break;
        case 1:
            if (!mCreatedRequestList) {
                requestLineOn = SSXApp->InGame();
                if (SSXApp->getGame() != 0) {
                    help->setUnicodeStringByID(GetHashValue32("kT_HELPAUDIOCreateInLodge"));
                } else if (!mInStore) {
                    help->setUnicodeStringByID(GetHashValue32("kT_HELPAUDIOCreateInCTM"));
                } else {
                    help->setUnicodeStringByID(GetHashValue32("kT_HELPAUDIOCreate"));
                }
            } else {
                help->setUnicodeStringByID(GetHashValue32("kT_FEHELPCustPlayDJ"));
            }
            break;
        case 3:
            if (!mCreatedRequestList) {
                playlistOn = SSXApp->InGame();
                if (SSXApp->getGame() != 0) {
                    help->setUnicodeStringByID(GetHashValue32("kT_HELPAUDIOCreateInLodge"));
                } else if (!mInStore) {
                    help->setUnicodeStringByID(GetHashValue32("kT_HELPAUDIOCreateInCTM"));
                } else {
                    help->setUnicodeStringByID(GetHashValue32("kT_HELPAUDIOCreate"));
                }
            } else {
                help->setUnicodeStringByID(GetHashValue32("kT_FEHELPCustPlayNoDJ"));
            }
            break;
        case 4:
            if (!mInStore && !mCreatedRequestList) {
                editRequestOn = SSXApp->InGame();
                if (SSXApp->getGame() != 0) {
                    help->setUnicodeStringByID(GetHashValue32("kT_HELPAUDIOCreateInLodge"));
                } else {
                    help->setUnicodeStringByID(GetHashValue32("kT_HELPAUDIOCreateInCTM"));
                }
            } else {
                help->setUnicodeStringByID(GetHashValue32("kT_HELPAUDIOEditReq"));
            }
            break;
        }
        if (SSXApp->InGame()) {
            mpEditRequestOption->setEnabled(editRequestOn);
            mpRequestLineOption->setEnabled(requestLineOn);
            mpPlaylistOption->setEnabled(playlistOn);
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", onWidgetMenu__20cFEStateAudioOptionsP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Menu events 6 on entries 2 to 4 return 0x10 while no request list has been made (entry 4 is allowed in
// the store); events 8 and 9 return 0.
int cFEStateAudioOptions::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    if (Event == cUIMenu::kONNEXT && (index == 2 || index == 3 || index == 4)) {
        if (index == 2 && !mCreatedRequestList) {
            return cUIThing::kERRORSOUND;
        }
        if (index == 3 && !mCreatedRequestList) {
            return cUIThing::kERRORSOUND;
        }
        if (index == 4 && !isInStore() && !mCreatedRequestList) {
            return cUIThing::kERRORSOUND;
        }
    } else if (Event == cUIMenu::kONOPTION || Event == cUIMenu::kONMISC) {
        return cUIThing::kDONOTHING;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festatebigradio", __19cFEStateRequestLineP9cUIEnginecb);
#ifdef SKIP_ASM
cFEStateRequestLine::cFEStateRequestLine(cUIEngine* pEngine, char userNum, bool inStore)
    : cFEState(pEngine)
{
    mHashName = 17;
    mUserNum = userNum;
    cFECustom* custom = static_cast<cFECustom*>(getEngine()->getCustomInterface());
    if (custom != 0) {
        mCtrlBits = custom->getPlayerCtrlMask(userNum);
    }
    MEM_fill(mSongOrder, 0, sizeof(mSongOrder));
    mNumSongs = 0;
    mFirstVisibleSong = 0;
    mpRadioMenu = 0;
    for (int i = 0; i < 8; i++) {
        mpSongTitles[i] = 0;
        mpCheckMarks[i] = 0;
    }
    mpCurSongTitle = 0;
    mpCurSongArtist = 0;
    for (int j = 5; j >= 0; j--) {
        mpFreeSongMarker[j] = 0;
    }
    mInStore = inStore;
    mpArtist = 0;
    mpCostText = 0;
    mpCost = 0;
    mpCash = 0;
    mpNumSongs = 0;
    mpHelpText = 0;
    mpArrowUp = 0;
    mpArrowDown = 0;
    mpSelectButtonText = 0;
    mpSelectButtonIcon = 0;
    mpPreviewButtonText = 0;
    mpPreviewButtonIcon = 0;
    mPlaylist = 0;
    mpCheckBox = getEngine()->getElement(GetHashValue32("checkbox"));
    mpEmptyBox = getEngine()->getElement(GetHashValue32("empty box"));
    mpDollarSign = getEngine()->getElement(GetHashValue32("yell_dollar sign"));
    mCharID = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                  ->getPlayerCharID(mUserNum);
    mMoney = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy))
                 ->getMoney(mUserNum, static_cast<eBECharacters>(mCharID));
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    mOwnedSong = reward->getOwnedSongList(mUserNum, mCharID);
    mPlaylist = reward->getPlayList(mUserNum, mCharID);
    mNumSongs = cAudioInterface::bxAudio()->GetMusicSys()->mNumFESongs;
    generatePlayList();
}
#endif

INCLUDE_ASM("fe/festatebigradio", onCreateScreen__19cFEStateRequestLine);
#ifdef SKIP_ASM
// In game, sends the HUD event 3 and uses the PDA version of the screen.
void cFEStateRequestLine::onCreateScreen()
{
    const char* screenName = "16radio";
    if (SSXApp->getGame() != 0) {
        screenName = "143radio_pda";
        cUIState* hud = getEngine()->mStateStack.findState(GetHashValue32("hud"));
        if (hud != 0) {
            hud->handleEvent(3, 0);
        }
    }
    cUIScreen* screen = getEngine()->addScreenByHashName(this, GetHashValue32(screenName), 0);
    if (screen != 0) {
        screen->playFrame(0, cUIThread::tType(0));
    }
    mpRadioMenu->setScrollableMenu(mNumSongs);
}
#endif

INCLUDE_ASM("fe/festatebigradio", onDestroyScreen__19cFEStateRequestLine);
#ifdef SKIP_ASM
// In game, sends the HUD event 4, like cFEStateAudioOptions::onDestroyScreen.
void cFEStateRequestLine::onDestroyScreen()
{
    if (SSXApp->Game != 0) {
        cUIState* hud = getEngine()->mStateStack.findState(GetHashValue32("hud"));
        if (hud != 0) {
            hud->handleEvent(4, 0);
        }
    }
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/festatebigradio", onGainFocus__19cFEStateRequestLineP8cUIState);
#ifdef SKIP_ASM
void cFEStateRequestLine::onGainFocus(cUIState* pPrevState)
{
    cFEState::onGainFocus(pPrevState);
    mFirstVisibleSong = 0;
    updatePlayList();
    updateCurrentlyPlaying();
    updateButtonsText(0);
    updateHelpText(0);
}
#endif

INCLUDE_ASM("fe/festatebigradio", onGainTransition__19cFEStateRequestLineb);
#ifdef SKIP_ASM
bool cFEStateRequestLine::onGainTransition(bool bFirstTime)
{
    if (bFirstTime) {
        updatePlayListArrows();
        updateButtonsText(0);
        updateHelpText(0);
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatebigradio", onWidgetCreate__19cFEStateRequestLineP8cUIThing);
#ifdef SKIP_ASM
// The widget names of the eight song rows ("songs0".."songs7"), their check boxes ("0box".."7box") and the six
// free song markers ("0free".."5free"), and of the two button icons ("ps2x", "ps2sq"). Unnamed.
extern const char* gSelectButtonIconName;
extern const char* gPreviewButtonIconName;

// Keeps the named widgets and sets what they show first: the cost and cash lines only in the store.
void cFEStateRequestLine::onWidgetCreate(cUIThing* pWidget)
{
    unsigned int hashName = pWidget->getHashName();
    if (hashName == GetHashValue32("CurrentSong")) {
        mpCurSongTitle = static_cast<cUIText*>(pWidget);
        static_cast<cUIText*>(pWidget)->setAsciiString("");
    } else if (hashName == GetHashValue32("CurrentArtist")) {
        mpCurSongArtist = static_cast<cUIText*>(pWidget);
        static_cast<cUIText*>(pWidget)->setAsciiString("");
    } else if (hashName == GetHashValue32("helptext")) {
        mpHelpText = static_cast<cUIText*>(pWidget);
    } else if (hashName == GetHashValue32("arr_up")) {
        mpArrowUp = pWidget;
    } else if (hashName == GetHashValue32("arr_down")) {
        mpArrowDown = pWidget;
    } else if (hashName == GetHashValue32("num_songs")) {
        pWidget->setVisible(false);
    } else if (hashName == GetHashValue32("song list")) {
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_OVRCMNSongsInList"));
        unsigned short* text = new ("cFEStateRequestLine", 0x100, 0) unsigned short[USTR_length(format) + 5];
        sprintf(text, format, getNumSongsInPlaylist());
        mpNumSongs = static_cast<cUIText*>(pWidget);
        static_cast<cUIText*>(pWidget)->setUnicodeString(text);
        if (text != 0) {
            delete[] text;
        }
    } else if (hashName == GetHashValue32("singer")) {
        pWidget->setVisible(false);
    } else if (hashName == GetHashValue32("song by")) {
        mpArtist = static_cast<cUIText*>(pWidget);
        pWidget->setVisible(false);
    } else if (hashName == GetHashValue32("cost")) {
        if (!mInStore) {
            pWidget->setVisible(false);
        }
        mpCostText = static_cast<cUIText*>(pWidget);
    } else if (hashName == GetHashValue32("cost_answer")) {
        mpCost = static_cast<cUIText*>(pWidget);
        static_cast<cUIText*>(pWidget)->setAsciiString("");
        if (!mInStore) {
            pWidget->setVisible(false);
        }
    } else if (hashName == GetHashValue32("you have")) {
        if (!mInStore) {
            pWidget->setVisible(false);
        }
    } else if (hashName == GetHashValue32("you have_answer")) {
        mpCash = static_cast<cUIText*>(pWidget);
        mpCash->setAsciiString(getDollarString(mMoney));
        if (!mInStore) {
            pWidget->setVisible(false);
        }
    } else if (hashName == GetHashValue32("free songs")) {
        if (!mInStore || getNumOwnedSongs() >= 6) {
            pWidget->setVisible(false);
        }
    } else if (hashName == GetHashValue32("Menu0000")) {
        mpRadioMenu = static_cast<cUIMenu*>(pWidget);
    } else if (hashName == GetHashValue32("btext_select")) {
        mpSelectButtonText = static_cast<cUIText*>(pWidget);
        pWidget->setVisible(false);
    } else if (hashName == GetHashValue32("btext_preview")) {
        mpPreviewButtonText = static_cast<cUIText*>(pWidget);
        pWidget->setVisible(true);
    } else if (hashName == GetHashValue32(gSelectButtonIconName)) {
        mpSelectButtonIcon = pWidget;
        mpSelectButtonText->setVisible(false);
    } else if (hashName == GetHashValue32(gPreviewButtonIconName)) {
        mpPreviewButtonIcon = pWidget;
        pWidget->setVisible(true);
    } else {
        int i;
        for (i = 0; i < 8; i++) {
            if (hashName == GetHashValue32(gSongWidgetNames[i])) {
                mpSongTitles[i] = static_cast<cUIText*>(pWidget);
                pWidget->setVisible(false);
                break;
            }
            if (hashName == GetHashValue32(gCheckMarkWidgetNames[i])) {
                mpCheckMarks[i] = static_cast<cUIIcon*>(pWidget);
                pWidget->setVisible(false);
                break;
            }
        }
        if (i < 8) {
            pWidget->setMiscData(i);
            return;
        }
        for (i = 0; i < 6; i++) {
            if (hashName == GetHashValue32(gFreeSongMarkerNames[i])) {
                mpFreeSongMarker[i] = pWidget;
                if (mInStore && 6 - i > getNumOwnedSongs()) {
                    pWidget->setVisible(true);
                } else {
                    pWidget->setVisible(false);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", onWidgetEvent__19cFEStateRequestLineP8cUIThingUi);
#ifdef SKIP_ASM
// Event 5 toggles an owned song in the playlist (never removing the last one) or offers to buy one in the
// store; event 6 saves the lists and leaves; event 1 updates the highlighted song's details.
void cFEStateRequestLine::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget == 0) {
        return;
    }
    switch (Event) {
    case cUIState::kONNEXT: {
        if (mFirstVisibleSong + pWidget->getMiscData() >= mNumSongs) {
            return;
        }
        int song = mSongOrder[mFirstVisibleSong + pWidget->getMiscData()];
        if (!isSongOwned(song)) {
            if (mInStore) {
                if (mMoney >= getSongCost(song) || getNumOwnedSongs() < 6) {
                    showBuyPopup(song);
                }
            }
        } else if (isEmptyPlaylist() || !isOnlySongInPlaylist(song)) {
            if (isSongSelected(song)) {
                mPlaylist &= ~(1UL << song); // unselectSong, inlined here
            } else {
                selectSong(song);
            }
            updatePlayListCheckMarks();
            updatePlayListCounter();
        }
        updateButtonsText(song);
        break;
    }
    case cUIState::kONPREV: {
        cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
        reward->setPlayList(mUserNum, mCharID, mPlaylist);
        reward->setOwnedSongList(mUserNum, mCharID, mOwnedSong);
        cAudioInterface::bxAudio()->SetPlaylist(mPlaylist);
        if (mInStore) {
            cAudioInterface::bxAudio()->GetMusicSys()->MUSIC_Event(10);
        }
        if (SSXApp->InGame()) {
            getEngine()->getStateStack()->pop(1);
        } else {
            cUIState* state =
                new ("cFEStateAudioOptions", 0, 0) cFEStateAudioOptions(getEngine(), mUserNum, mInStore);
            if (state != 0) {
                getEngine()->getStateStack()->push(state);
            }
        }
        break;
    }
    case cUIState::kONGAINFOCUS: {
        int song = mSongOrder[mFirstVisibleSong + pWidget->getMiscData()];
        updateHilightedSongInfo(song);
        updateHelpText(song);
        updateButtonsText(song);
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", onWidgetMenu__19cFEStateRequestLineP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Returns 0x10 when a song's check mark may not be toggled; 0x101 is cUIState::onWidgetMenu's result.
int cFEStateRequestLine::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    switch (Event) {
    case cUIMenu::kONNEXT: {
        int song = mSongOrder[mFirstVisibleSong + index];
        if (isOnlySongInPlaylist(song)) {
            if (mInStore && !isSongOwned(song)) {
                return cUIThing::kDODEFAULT;
            }
            return cUIThing::kERRORSOUND;
        }
        if ((!mInStore && !isSongOwned(song))
            || (mInStore && mMoney < getSongCost(song) && getNumOwnedSongs() >= 6)) {
            return cUIThing::kERRORSOUND;
        }
        return cUIThing::kDODEFAULT;
    }
    case cUIMenu::kONMISC:
        return cUIThing::kDONOTHING;
    case cUIMenu::kONOPTION:
        if (mFirstVisibleSong + static_cast<int>(index) < mNumSongs) {
            int song = mSongOrder[mFirstVisibleSong + index];
            if (SSXApp->InGame()) {
                if (!isSongOwned(song)) {
                    return cUIThing::kERRORSOUND;
                }
                cAudioInterface::bxAudio()->CurrentSong = song;
                cAudioInterface::bxAudio()->StartEventMusic(0, 0, -1, 1);
                updateCurrentlyPlaying();
            } else {
                MUSIC_PlayPreview(cAudioInterface::bxAudio()->GetMusicSys(), song);
            }
        }
        break;
    case cUIMenu::kSCROLLUPDATE:
        mFirstVisibleSong = index;
        updatePlayList();
        break;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festatebigradio", onPopupEvent__19cFEStateRequestLineP8cUIStateUi);
#ifdef SKIP_ASM
// Hides behind other popups. When the buy popup (hash 7) closes with a yes, buys the selected song. The event
// numbers have no PSP names.
void cFEStateRequestLine::onPopupEvent(cUIState* pPopup, unsigned int Event)
{
    switch (Event) {
    case 0x15:
        if (pPopup->getHashName() != 7) {
            setVisible(false);
        }
        break;
    case 0x16:
        if (!isVisible()) {
            setVisible(true);
        }
        if (pPopup->getHashName() == 7 && static_cast<cUIStateBuyPopup*>(pPopup)->mAccept) {
            int song = mSongOrder[mFirstVisibleSong + mpRadioMenu->getSelected()->getMiscData()];
            buySong(song);
            updatePlayList();
            updateHilightedSongInfo(song);
            updateCash();
            updateFreeSongMarkers();
            updateButtonsText(song);
            updateHelpText(song);
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", generatePlayList__19cFEStateRequestLine);
#ifdef SKIP_ASM
// Lists the owned songs first, then the others.
void cFEStateRequestLine::generatePlayList()
{
    int index = 0;
    for (int i = 0; i < mNumSongs; i++) {
        if (isSongOwned(i)) {
            mSongOrder[index++] = i;
        }
    }
    for (int j = 0; j < mNumSongs; j++) {
        if (!isSongOwned(j)) {
            mSongOrder[index++] = j;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", updatePlayList__19cFEStateRequestLine);
#ifdef SKIP_ASM
void cFEStateRequestLine::updatePlayList()
{
    updatePlayListSongTitles();
    updatePlayListCheckMarks();
    updatePlayListArrows();
    updatePlayListCounter();
}
#endif

INCLUDE_ASM("fe/festatebigradio", updatePlayListSongTitles__19cFEStateRequestLine);
#ifdef SKIP_ASM
// Fills the eight visible rows; rows past the end of the song list are hidden.
void cFEStateRequestLine::updatePlayListSongTitles()
{
    for (int i = 0; i < 8; i++) {
        if (mFirstVisibleSong + i < mNumSongs) {
            int song = mSongOrder[mFirstVisibleSong + i];
            mpSongTitles[i]->setVisible(true);
            mpSongTitles[i]->setAsciiString(getSongTitle(song));
        } else {
            mpSongTitles[i]->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", updatePlayListCheckMarks__19cFEStateRequestLine);
#ifdef SKIP_ASM
// Each visible row shows a ticked box for a song in the playlist, an empty one for an owned song, and a
// dollar sign for one that still has to be bought.
void cFEStateRequestLine::updatePlayListCheckMarks()
{
    for (int i = 0; i < 8; i++) {
        getCheckMark(i)->setVisible(false);
        int index = mFirstVisibleSong + i;
        if (index < mNumSongs) {
            int song = mSongOrder[index];
            getCheckMark(i)->setVisible(true);
            if (isSongSelected(song)) {
                getCheckMark(i)->setElement(mpCheckBox);
            } else if (isSongOwned(song)) {
                getCheckMark(i)->setElement(mpEmptyBox);
            } else {
                getCheckMark(i)->setElement(mpDollarSign);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", updatePlayListArrows__19cFEStateRequestLine);
#ifdef SKIP_ASM
// Eight songs are shown at a time.
void cFEStateRequestLine::updatePlayListArrows()
{
    if (mFirstVisibleSong == 0) {
        mpArrowUp->setVisible(false);
    } else {
        mpArrowUp->setVisible(true);
    }
    if (mFirstVisibleSong + 8 >= mNumSongs) {
        mpArrowDown->setVisible(false);
    } else {
        mpArrowDown->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", updateCurrentlyPlaying__19cFEStateRequestLine);
#ifdef SKIP_ASM
// Shows the title and artist of the song playing; either line is hidden when it has no text.
void cFEStateRequestLine::updateCurrentlyPlaying()
{
    if (mpCurSongTitle == 0 || mpCurSongArtist == 0) {
        return;
    }
    int song = cAudioInterface::bxAudio()->GetMusicSys()->CurrentSong;
    if (song < cAudioInterface::bxAudio()->GetMusicSys()->mNumFESongs) {
        const char* title = cAudioInterface::bxAudio()->GetMusicSys()->GetSongName(song);
        const char* artist = cAudioInterface::bxAudio()->GetMusicSys()->GetSongArtist(song);
        if (strlen(title) != 0) {
            mpCurSongTitle->setVisible(true);
            const unsigned short* format =
                SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_16NowPlaying"));
            unsigned short* text = new ("cFEStateRequestLine", 0x100, 0)
                unsigned short[USTR_length(format) + strlen(title) + 1];
            sprintf(text, format, title);
            mpCurSongTitle->setUnicodeString(text);
            if (text != 0) {
                delete[] text;
            }
        } else {
            mpCurSongTitle->setVisible(false);
        }
        if (strlen(artist) != 0) {
            mpCurSongArtist->setVisible(true);
            const unsigned short* format = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_16Artist"));
            unsigned short* text = new ("cFEStateRequestLine", 0x100, 0)
                unsigned short[USTR_length(format) + strlen(artist) + 1];
            sprintf(text, format, artist);
            mpCurSongArtist->setUnicodeString(text);
            if (text != 0) {
                delete[] text;
            }
        } else {
            mpCurSongArtist->setVisible(false);
        }
    } else {
        mpCurSongTitle->setVisible(false);
        mpCurSongArtist->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", updatePlayListCounter__19cFEStateRequestLine);
#ifdef SKIP_ASM
void cFEStateRequestLine::updatePlayListCounter()
{
    const unsigned short* format = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_OVRCMNSongsInList"));
    unsigned short* text = new ("disconnected_from_serverErrorString", 0x100, 0)
        unsigned short[USTR_length(format) + 5];
    sprintf(text, format, getNumSongsInPlaylist());
    mpNumSongs->setUnicodeString(text);
    if (text != 0) {
        delete[] text;
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", updateHelpText__19cFEStateRequestLinei);
#ifdef SKIP_ASM
// Describes what the button does for the highlighted song.
void cFEStateRequestLine::updateHelpText(int songIndex)
{
    if (mpHelpText) {
        if (isSongOwned(songIndex)) {
            if (isOnlySongInPlaylist(songIndex)) {
                mpHelpText->setUnicodeStringByID(GetHashValue32("kT_HELPAudio1SongMin"));
            } else {
                mpHelpText->setUnicodeStringByID(GetHashValue32("kT_HELPAUDIOAddRem"));
            }
        } else if (mInStore) {
            if (mMoney >= getSongCost(songIndex) || getNumOwnedSongs() < 6) {
                mpHelpText->setUnicodeStringByID(GetHashValue32("kT_HELPAUDIOAvailBuy"));
            } else {
                mpHelpText->setUnicodeStringByID(GetHashValue32("kT_16SaveMoreCarsh"));
            }
        } else {
            cBENewRaceInterface* race =
                static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
            if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
                mpHelpText->setUnicodeStringByID(GetHashValue32("kT_FAQRADIOBA"));
            } else {
                mpHelpText->setUnicodeStringByID(GetHashValue32("kT_CMNHELPBuySongCTM"));
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", updateButtonsText__19cFEStateRequestLinei);
#ifdef SKIP_ASM
// Sets the select button's prompt for the highlighted song, and hides the preview button for songs that
// can't be previewed in a game.
void cFEStateRequestLine::updateButtonsText(int songIndex)
{
    if (mpSelectButtonText) {
        bool show = false;
        mpSelectButtonText->setAsciiString(" ");
        mpSelectButtonText->setVisible(false);
        mpSelectButtonIcon->setVisible(false);
        if (isSongOwned(songIndex)) {
            // isOnlySongInPlaylist written out, the mask cleared in place (DevvyDont's form): the inline gives 97.53%.
            unsigned long rest = mPlaylist;
            rest &= ~(1UL << songIndex);
            int only = rest == 0;
            if (!only) {
                if (isSongSelected(songIndex)) {
                    show = true;
                    mpSelectButtonText->setUnicodeStringByID(GetHashValue32("kT_BTNRemSong"));
                } else {
                    show = true;
                    mpSelectButtonText->setUnicodeStringByID(GetHashValue32("kT_BTNAddSong"));
                }
            } else if (!isSongSelected(songIndex)) {
                show = true;
                mpSelectButtonText->setUnicodeStringByID(GetHashValue32("kT_BTNAddSong"));
            }
        } else if (mInStore && (mMoney >= getSongCost(songIndex) || getNumOwnedSongs() < 6)) {
            show = true;
            mpSelectButtonText->setUnicodeStringByID(GetHashValue32("kT_16BuyMusicTracks"));
        }
        if (show) {
            mpSelectButtonText->setVisible(true);
            mpSelectButtonIcon->setVisible(true);
        }
    }
    if (SSXApp->InGame() && !isSongOwned(songIndex)) {
        mpPreviewButtonText->setVisible(false);
        mpPreviewButtonIcon->setVisible(false);
    } else {
        mpPreviewButtonText->setVisible(true);
        mpPreviewButtonIcon->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", updateCash__19cFEStateRequestLine);
#ifdef SKIP_ASM
void cFEStateRequestLine::updateCash()
{
    if (mpCash != 0) {
        mpCash->setAsciiString(getDollarString(mMoney));
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", updateFreeSongMarkers__19cFEStateRequestLine);
#ifdef SKIP_ASM
// In the store, one marker shows for each of the first six songs still to be bought.
void cFEStateRequestLine::updateFreeSongMarkers()
{
    int numOwnedSongs = getNumOwnedSongs();
    for (int i = 0; i < 6; i++) {
        if (mpFreeSongMarker[i]) {
            if (mInStore && numOwnedSongs < 6 - i) {
                mpFreeSongMarker[i]->setVisible(true);
            } else {
                mpFreeSongMarker[i]->setVisible(false);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", updateHilightedSongInfo__19cFEStateRequestLinei);
#ifdef SKIP_ASM
// Shows the highlighted song's artist and its price: nothing for an owned song, "free" while fewer than six
// songs are owned, otherwise the cost (the cost caption only in the store).
void cFEStateRequestLine::updateHilightedSongInfo(int songIndex)
{
    if (mpArtist) {
        const unsigned short* format = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_OVRCMNSongBy"));
        const char* artist = getSongArtist(songIndex);
        unsigned short* text = new ("disconnected_from_serverErrorString", 0x100, 0)
            unsigned short[USTR_length(format) + strlen(artist) + 1];
        sprintf(text, format, artist);
        mpArtist->setVisible(true);
        mpArtist->setUnicodeString(text);
        if (text != 0) {
            delete[] text;
        }
    }
    if (mpCost) {
        if (isSongOwned(songIndex)) {
            mpCost->setAsciiString("");
            mpCostText->setVisible(false);
        } else if (getNumOwnedSongs() < 6) {
            mpCost->setUnicodeStringByID(GetHashValue32("kT_OVRCMNFree"));
            if (mInStore) {
                mpCostText->setVisible(true);
            }
        } else {
            mpCost->setAsciiString(getDollarString(getSongCost(songIndex)));
            if (mInStore) {
                mpCostText->setVisible(true);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatebigradio", buySong__19cFEStateRequestLinei);
#ifdef SKIP_ASM
// Buys the song: the first six songs owned are free.
void cFEStateRequestLine::buySong(int songIndex)
{
    bool free = getNumOwnedSongs() >= 6;
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    mMoney = reward->buySong(mUserNum, mCharID, songIndex, free);
    ownSong(songIndex);
    selectSong(songIndex);
}
#endif

INCLUDE_ASM("fe/festatebigradio", showBuyPopup__19cFEStateRequestLinei);
#ifdef SKIP_ASM
void cFEStateRequestLine::showBuyPopup(int songIndex)
{
    cUIStateBuyPopup* popup = new ("cUIStateBuyPopup", 0, 0) cUIStateBuyPopup(getEngine(), this, mUserNum);
    int numOwned = getNumOwnedSongs();
    const char* title = getSongTitle(songIndex);
    if (numOwned >= 6) {
        popup->initBuySong(title, getSongCost(songIndex), mMoney);
    } else {
        popup->initBuySongByCredit(title, 6 - numOwned);
    }
    getEngine()->getStateStack()->pushPopup(popup);
}
#endif

INCLUDE_ASM("fe/festatebigradio", getSongTitle__19cFEStateRequestLinei);
#ifdef SKIP_ASM
const char* cFEStateRequestLine::getSongTitle(int songIndex)
{
    return cAudioInterface::bxAudio()->GetMusicSys()->GetSongName(songIndex);
}
#endif

INCLUDE_ASM("fe/festatebigradio", getSongArtist__19cFEStateRequestLinei);
#ifdef SKIP_ASM
const char* cFEStateRequestLine::getSongArtist(int songIndex)
{
    return cAudioInterface::bxAudio()->GetMusicSys()->GetSongArtist(songIndex);
}
#endif

INCLUDE_ASM("fe/festatebigradio", getSongCost__19cFEStateRequestLinei);
#ifdef SKIP_ASM
int cFEStateRequestLine::getSongCost(int songIndex)
{
    return 5000;
}
#endif

INCLUDE_RODATA("fe/festatebigradio", D_00460578);

INCLUDE_RODATA("fe/festatebigradio", D_00460588);

INCLUDE_RODATA("fe/festatebigradio", D_00460598);

INCLUDE_RODATA("fe/festatebigradio", D_004605A8);

INCLUDE_RODATA("fe/festatebigradio", D_004605B8);

INCLUDE_RODATA("fe/festatebigradio", D_004605C8);

INCLUDE_RODATA("fe/festatebigradio", D_004605D8);

INCLUDE_RODATA("fe/festatebigradio", D_004605F0);

INCLUDE_RODATA("fe/festatebigradio", D_00460600);

INCLUDE_RODATA("fe/festatebigradio", D_00460610);

INCLUDE_RODATA("fe/festatebigradio", D_00460620);

INCLUDE_RODATA("fe/festatebigradio", D_00460630);

INCLUDE_RODATA("fe/festatebigradio", D_00460640);

INCLUDE_RODATA("fe/festatebigradio", D_00460650);

INCLUDE_RODATA("fe/festatebigradio", D_00460668);

INCLUDE_RODATA("fe/festatebigradio", D_00460678);

INCLUDE_RODATA("fe/festatebigradio", D_00460688);

INCLUDE_RODATA("fe/festatebigradio", D_004606B0);

INCLUDE_RODATA("fe/festatebigradio", D_004606C8);

INCLUDE_RODATA("fe/festatebigradio", D_004606E0);

INCLUDE_RODATA("fe/festatebigradio", D_004606F8);

INCLUDE_RODATA("fe/festatebigradio", D_00460710);

INCLUDE_RODATA("fe/festatebigradio", D_00460720);

INCLUDE_RODATA("fe/festatebigradio", D_00460738);

INCLUDE_RODATA("fe/festatebigradio", D_00460748);

INCLUDE_RODATA("fe/festatebigradio", D_00460758);

INCLUDE_RODATA("fe/festatebigradio", D_00460770);

INCLUDE_RODATA("fe/festatebigradio", D_00460780);

