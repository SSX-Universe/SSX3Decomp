#include "common.h"
#include "ai/ai.h"
#include "argb.h"
#include <stdio.h>
#include "ui/uithread.h"
#include "fe/ovtemplatepausemenu.h"
#include "fe/ovstatepause.h"
#include "ui/uithing.h"
#include "ui/uimenu.h"
#include "bx/hashname.h"
#include "network/gamecomm.h"
#include "fe/festatebigradio.h"
#include "fe/ovstatemap.h"
#include "ui/uisound.h"
#include "ui/uipair.h"
#include "online/lobbyman.h"
#include "bx/appman.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uitext.h"
#include "ui/uistatestack.h"
#include "main/ssxapp.h"
#include "fe/messagecenter.h"
#include "main/game.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintnetwork.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "be/beintoption.h"
#include "fe/ovstateprofile.h"
#include "ui/uilistbox.h"
#include "ui/uislider.h"
#include "camera/camera.h"
#include "camera/cameracontroller.h"
#include "online/voipman.h"
#include "bx/memman.h"
#include "fe/felocale.h"
#include "util/bxustr.h"
#include <string.h>

unsigned char cOVTemplate_PauseMenu::mSelectedMenuIndex = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2470[] = "Menu";
char D_004A2478[] = "NewMail";
char D_004A2480[] = "help0";
char D_004A2488[] = "%s_S";
char D_004A2490[] = "%s_R";
char D_004A2498[] = "0lb";
char D_004A24A0[] = "1lb";
char D_004A24A8[] = "2lb";
char D_004A24B0[] = "4sl";
char D_004A24B8[] = "5sl";
char D_004A24C0[] = "6sl";
char D_004A24C8[] = "7lb";
char D_004A24D0[] = "8lb";
char D_004A24D8[] = "EATalk";
char D_004A24E0[] = "2";
char D_004A24E8[] = "save";
#endif

extern char D_004A2448[];
extern const char D_0046F598[];
extern const char D_0046F5B8[];
extern const char D_0046F5D0[];
extern const char D_0046F5E0[];
extern const char D_0046F5F0[];
extern const char D_0046F608[];
extern const char D_0046F618[];
extern const char D_0046F630[];
extern const char D_0046F648[];
extern const char D_0046F660[];
extern const char D_0046F670[];
extern const char D_0046F688[];
extern const char D_0046F6A0[];
extern const char D_0046F6B8[];
extern const char D_0046F6D0[];
extern const char D_0046F6E8[];
extern const char D_0046F700[];
extern const char D_0046F718[];
extern const char D_0046F730[];
extern const char D_0046F748[];
extern const char D_0046F760[];
extern const char D_0046F770[];
extern const char D_0046F788[];
extern const char D_0046F7A0[];
extern const char D_0046F7B8[];
extern const char D_0046F7C8[];
extern const char D_0046F7D8[];
extern char D_004A2450[];
extern const char D_0046F7E8[];
extern char D_004A2458[];
extern const char D_0046F7F8[];
extern char D_004A2460[];
extern const char D_0046F808[];
const char* gPauseOptionStrings[14] = {D_004A2448, D_0046F598, D_0046F5B8, D_0046F5D0, D_0046F5E0, D_0046F5F0, D_0046F608, D_0046F618, D_0046F630, D_0046F648, D_0046F660, D_0046F670, D_0046F688, D_0046F5F0};
const char* gPauseHelpStrings[14] = {D_004A2448, D_0046F6A0, D_0046F6B8, D_0046F6D0, D_0046F6E8, D_0046F700, D_0046F608, D_0046F718, D_0046F730, D_0046F748, D_0046F760, D_0046F770, D_0046F788, D_0046F7A0};
const char* gMenuItemIcons[14] = {D_0046F7B8, D_0046F7C8, D_0046F7D8, D_004A2450, D_0046F7E8, D_004A2458, D_004A2458, D_0046F7D8, D_004A2458, D_004A2458, D_0046F7F8, D_004A2460, D_0046F808, D_004A2458};

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__21cOVTemplate_PauseMenu);
#ifdef SKIP_ASM
// The menu entry texts by option, and the entry the menu was last on (both unnamed).

void cOVTemplate_PauseMenu::onCreateScreen()
{
    mHashName = GetHashValue32("cOVTemplate_PauseMenu");
    UnknownC0 = getEngine()->addScreenByHashName(this, GetHashValue32("31paus_freeride"), 0);
    if (UnknownC0) {
        UnknownC0->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVStateManager::addPDATemplate();
    cOVState::onCreateScreen();

    char name[2];
    memset(name, 0, sizeof(name));
    for (int i = 0; i < 8; i++) {
        name[0] = '0' + i;
        cUIThing* entry = UnknownC0->getObjectByHashName(GetHashValue32(name));
        if (entry) {
            if (i < mPauseMenuNumOptions) {
                unsigned int hash = GetHashValue32(gPauseOptionStrings[mPauseMenuOptions[i]]);
                if (getEngine()->getLocaleInterface()->getStringByHash(hash)) {
                    static_cast<cUIText*>(entry)->setUnicodeStringByID(hash);
                } else {
                    static_cast<cUIText*>(entry)->setAsciiString(gPauseOptionStrings[mPauseMenuOptions[i]]);
                }
                entry->setMiscData(mPauseMenuOptions[i]);
            } else {
                entry->setVisible(false);
                entry->setStatic(true);
            }
        }
    }

    mMoveIcons = true;
    mNewMailAlphaDiff = 0.05f;
    mNewMailAlpha = 0.0f;
    mScreenExiting = false;
    for (int i = 0; i < 14; i++) {
        mPauseOptionUnlocked[i] = true;
    }
    if (SSXApp->getGame()->getCurrentState() == 0xB) {
        mPauseOptionUnlocked[6] = false;
    }
    SSXApp->getBE()->getInterface(kInt_Network);
    if (!cBENetworkInterface::networkOpt.bIsNetworkGame
        && (!SSXApp->getGame()->canUserActivatePauseMenu() || SSXApp->getGame()->getControllerUnplugged())) {
        for (int i = 0; i < 14; i++) {
            mPauseOptionUnlocked[i] = false;
            if (i == 1) {
                mPauseOptionUnlocked[1] = true;
            }
        }
    }
    cUIThing* menu = UnknownC0->getObjectByHashName(GetHashValue32("Menu"));
    if (menu) {
        static_cast<cUIMenu*>(menu)->setSelectedByIndex(cOVTemplate_PauseMenu::mSelectedMenuIndex);
    }
    cAudioInterface::bxAudio()->PauseAudio();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onGainTransition__21cOVTemplate_PauseMenub);
#ifdef SKIP_ASM

// Once per screen, shows only the icons of the menu's options and stacks them 40 units apart.
bool cOVTemplate_PauseMenu::onGainTransition(bool bFirstTime)
{
    if (mMoveIcons) {
        mMoveIcons = false;
        char name[64];
        for (int i = 0; i < 14; i++) {
            sprintf(name, "%s group", gMenuItemIcons[i]);
            cUIThing* icon = UnknownC0->getObjectByHashName(GetHashValue32(name));
            if (icon) {
                icon->setVisible(false);
            }
        }
        for (int i = 0; i < 8; i++) {
            if (i < mPauseMenuNumOptions) {
                sprintf(name, "%s group", gMenuItemIcons[mPauseMenuOptions[i]]);
                cUIThing* icon = UnknownC0->getObjectByHashName(GetHashValue32(name));
                if (icon) {
                    icon->setVisible(true);
                    t3Vector position;
                    position.Vector.X = 0.0f;
                    position.Vector.Y = i * 40.0f;
                    position.Vector.Z = 0.0f;
                    icon->setPosition(position);
                }
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatepause", onGainFocus__21cOVTemplate_PauseMenuP8cUIState);
#ifdef SKIP_ASM
// The pause menu's text colours (PSP names), and the byte holding the highlighted line.
extern const tARGB kTEXTCOLOR_HIGHLIGHTED_LOCKED;
extern const tARGB kTEXTCOLOR_HIGHLIGHTED;
extern const tARGB kTEXTCOLOR_REGULAR_LOCKED;
extern const tARGB kTEXTCOLOR_REGULAR;

// PSP free functions, inline on the PS2.
static inline void setWidgetHiliteColor(cUIText* pText, bool unlocked)
{
    if (unlocked) {
        pText->setColour(kTEXTCOLOR_HIGHLIGHTED);
    } else {
        pText->setColour(kTEXTCOLOR_HIGHLIGHTED_LOCKED);
    }
}

static inline void setWidgetUnHiliteColor(cUIText* pText, bool unlocked)
{
    if (unlocked) {
        pText->setColour(kTEXTCOLOR_REGULAR);
    } else {
        pText->setColour(kTEXTCOLOR_REGULAR_LOCKED);
    }
}

void cOVTemplate_PauseMenu::onGainFocus(cUIState* pPrevState)
{
    for (int i = 0; i < 8; i++) {
        char name[32];
        sprintf(name, "%d", i);
        cUIText* text = static_cast<cUIText*>(UnknownC0->getObjectByHashName(GetHashValue32(name)));
        if (i >= mPauseMenuNumOptions) {
            break;
        }
        if (text) {
            if (i == cOVTemplate_PauseMenu::mSelectedMenuIndex) {
                setWidgetHiliteColor(text, mPauseOptionUnlocked[mPauseMenuOptions[i]]);
            } else {
                setWidgetUnHiliteColor(text, mPauseOptionUnlocked[mPauseMenuOptions[i]]);
            }
        }
    }
    cUIState::onGainFocus(pPrevState);
}
#endif

INCLUDE_ASM("fe/ovstatepause", onLoseFocus__21cOVTemplate_PauseMenuP8cUIState);
#ifdef SKIP_ASM
void cOVTemplate_PauseMenu::onLoseFocus(cUIState *) {}
#endif

INCLUDE_ASM("fe/ovstatepause", onUpdate__21cOVTemplate_PauseMenu);
#ifdef SKIP_ASM
void cOVTemplate_PauseMenu::onUpdate()
{
    if (mPauseMenuType == kOVSTATE_PAUSE_COMPETE || mPauseMenuType == kOVSTATE_PAUSE_BIGCHAL || mPauseMenuType == kOVSTATE_PAUSE_SPOKE) {
        if (getNumUnreadMessages() > 0) {
            mNewMailAlpha += mNewMailAlphaDiff;
            if (mNewMailAlpha >= 1.0f) {
                mNewMailAlpha = 1.0f;
                mNewMailAlphaDiff = -mNewMailAlphaDiff;
            } else if (mNewMailAlpha < 0.0f) {
                mNewMailAlpha = 0.0f;
                mNewMailAlphaDiff = -mNewMailAlphaDiff;
            }
            cUIThing* newMail = UnknownC0->getObjectByHashName(GetHashValue32("NewMail"));
            if (newMail != 0) {
                tARGB colour = newMail->mColour;
                colour.A = mNewMailAlpha;
                newMail->setColour(colour);
            }
        }
    }
    cOVState::onUpdate();
    if (cGameComm::mGameComm != 0 && cGameComm::mGameComm->isPauseTimeout()) {
        cGameComm::mGameComm->sendPauseCmd(false);
        cGameComm::mGameComm->stopPauseTimeout();
        int frame = UnknownC0->getFrameByLabel(GetHashValue32("trans_out"));
        UnknownC0->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        mScreenExiting = true;
        cOVStateManager::removePDATemplate();
        getEngine()->getStateStack()->pop(1);
        cPauseState::pop();
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", onDestroyScreen__21cOVTemplate_PauseMenu);
#ifdef SKIP_ASM
void cOVTemplate_PauseMenu::onDestroyScreen()
{
    mpThread = 0;
    cOVState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onWidgetMenu__21cOVTemplate_PauseMenuP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVTemplate_PauseMenu::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    switch (Event) {
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    case cUIMenu::kONNEXT:
        return cUIThing::kDONOTHING;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_RODATA("fe/ovstatepause", D_0046F830);

INCLUDE_RODATA("fe/ovstatepause", D_0046F840);

INCLUDE_RODATA("fe/ovstatepause", D_0046F850);

INCLUDE_RODATA("fe/ovstatepause", D_0046F860);

INCLUDE_ASM("fe/ovstatepause", onWidgetEvent__21cOVTemplate_PauseMenuP8cUIThingUi);
#ifdef SKIP_ASM
// The pause menu's help text names by option (unnamed).

// Runs the chosen option, resumes on back, and updates the colours, icon and help text on highlight changes.
void cOVTemplate_PauseMenu::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget == 0) {
        return;
    }
    switch (Event) {
    case cUIState::kONNEXT: {
        cUISoundInterface* sound = &gUISoundNull;
        cUISoundInterface* engineSound = getEngine()->mpSound;
        if (engineSound) {
            sound = engineSound;
        }
        cUIMenu* menu = static_cast<cUIMenu*>(UnknownC0->getObjectByHashName(GetHashValue32("Menu")));
        if (!mPauseOptionUnlocked[pWidget->mMiscData]) {
            sound->playSound(4);
            return;
        }
        sound->playSound(6);
        cOVTemplate_PauseMenu::mSelectedMenuIndex = menu->getSelectedIndex();
        int frame = UnknownC0->getFrameByLabel(GetHashValue32("trans_out"));
        UnknownC0->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        mScreenExiting = true;
        switch (pWidget->mMiscData) {
        case 1:
            if (cGameComm::mGameComm) {
                cGameComm::mGameComm->sendPauseCmd(false);
                cGameComm::mGameComm->stopPauseTimeout();
            }
            cOVStateManager::removePDATemplate();
            getEngine()->getStateStack()->pop(1);
            cPauseState::pop();
            cAudioInterface::bxAudio()->ResumeAudio();
            break;
        case 2:
            cOVStateManager::mIsPauseDialog = 1;
            cOVStateManager::triggerOverlay(kOVSTATE_RESTART);
            break;
        case 3:
            cOVStateManager::triggerOverlay(kOVSTATE_PAUSE_OPTIONS);
            break;
        case 4: {
            cUIEngine* engine = SSXApp->getGame()->getUI();
            cFEStateAudioOptions* options = new ("cFEStateAudioOptions", 0, 0) cFEStateAudioOptions(engine, 0, false);
            options->mAttrState.mMode = 1;
            engine->getStateStack()->pushSpecial(options, false, false);
            break;
        }
        case 5:
        case 13:
            cOVStateManager::triggerOverlay(kOVSTATE_QUIT);
            break;
        case 6:
            cOVStateManager::triggerOverlay(kOVSTATE_GIVEUP);
            break;
        case 7:
            cOVStateManager::triggerOverlay(kOVSTATE_RESTARTCHALLENGE);
            break;
        case 8:
            cOVStateManager::triggerOverlay(kOVSTATE_QUITCHALLENGE);
            break;
        case 9:
            cOVStateManager::triggerOverlay(kOVSTATE_QUITCOMPETITION);
            break;
        case 10:
            cOVStateManager::triggerOverlay(kOVSTATE_MAP);
            break;
        case 11:
            cUITemplate_MAP::mMapStyle = kMAPSTYLE_PAUSE_MAP;
            cOVStateManager::triggerOverlay(kOVSTATE_TRANSPORT);
            break;
        case 12:
            cOVStateManager::triggerOverlay(kOVSTATE_MESSAGECENTER);
            break;
        }
        break;
    }
    case cUIState::kONPREV:
        if (cGameComm::mGameComm) {
            cGameComm::mGameComm->sendPauseCmd(false);
            cGameComm::mGameComm->stopPauseTimeout();
        }
        cOVStateManager::removePDATemplate();
        cPauseState::pop();
        getEngine()->getStateStack()->pop(1);
        cAudioInterface::bxAudio()->ResumeAudio();
        break;
    case cUIState::kONGAINFOCUS:
        if (!mScreenExiting) {
            setWidgetHiliteColor(static_cast<cUIText*>(pWidget), mPauseOptionUnlocked[pWidget->mMiscData]);
            if (!mScreenExiting) {
                setPDAIconColor(pWidget->mMiscData, true);
            }
        }
        {
            cUIText* help = static_cast<cUIText*>(UnknownC0->getObjectByHashName(GetHashValue32("help0")));
            if (help) {
                help->setUnicodeStringByID(GetHashValue32(gPauseHelpStrings[pWidget->mMiscData]));
            }
        }
        break;
    case cUIState::kONLOSEFOCUS:
        if (mScreenExiting) {
            return;
        }
        setWidgetUnHiliteColor(static_cast<cUIText*>(pWidget), mPauseOptionUnlocked[pWidget->mMiscData]);
        if (!mScreenExiting) {
            setPDAIconColor(pWidget->mMiscData, false);
        }
        break;
    case cUIState::kONSTART:
    case cUIState::kONSELECT:
    case cUIState::kONOPTION:
    case cUIState::kONMISC:
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", onInputBegin__21cOVTemplate_PauseMenuP8cUIInput);
#ifdef SKIP_ASM
bool cOVTemplate_PauseMenu::onInputBegin(cUIInput* pInput)
{
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatepause", setPDAIconColor__21cOVTemplate_PauseMenuib);
#ifdef SKIP_ASM
// The pause menu icons' names (see docs/unnamed_symbols.md).

// Plays an icon's selected frame, or puts the playing thread back on its resting frame.
void cOVTemplate_PauseMenu::setPDAIconColor(int type, bool focus)
{
    if (focus) {
        char label[64];
        sprintf(label, "%s_S", gMenuItemIcons[type]);
        unsigned short frame = UnknownC0->getFrameByLabel(GetHashValue32(label));
        if (frame != 0xFFFF && mpThread == 0) {
            mpThread = UnknownC0->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
    } else {
        char label[64];
        sprintf(label, "%s_R", gMenuItemIcons[type]);
        unsigned short frame = UnknownC0->getFrameByLabel(GetHashValue32(label));
        if (frame != 0xFFFF) {
            mpThread->setCurrentFrameNumber(frame);
            mpThread->setLastFrameNumber(0xFFFF);
            mpThread = 0;
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__22cOVState_PAUSE_COMPETE);
#ifdef SKIP_ASM
extern const int gPauseCompeteMenu[]; // { 1, 2, 12, 4, 3, 6 } (PSP name; the menu's options)
void cOVState_PAUSE_COMPETE::onCreateScreen()
{
    mPauseMenuNumOptions = 6;
    for (int i = 0; i < mPauseMenuNumOptions; i++) {
        mPauseMenuOptions[i] = gPauseCompeteMenu[i];
    }
    mPauseMenuType = kOVSTATE_PAUSE_COMPETE;
    cOVTemplate_PauseMenu::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__22cOVState_PAUSE_BIGCHAL);
#ifdef SKIP_ASM
extern const int gPauseBigChallengeMenu[]; // { 1, 7, 12, 4, 3, 8 } (PSP name; the menu's options)
void cOVState_PAUSE_BIGCHAL::onCreateScreen()
{
    mPauseMenuNumOptions = 6;
    for (int i = 0; i < mPauseMenuNumOptions; i++) {
        mPauseMenuOptions[i] = gPauseBigChallengeMenu[i];
    }
    mPauseMenuType = kOVSTATE_PAUSE_BIGCHAL;
    cOVTemplate_PauseMenu::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__23cOVState_PAUSE_FREERIDE);
#ifdef SKIP_ASM
extern const int gPauseFreerideMenu[]; // { 1, 11, 10, 12, 4, 3, 5 } (PSP name; the menu's options)
void cOVState_PAUSE_FREERIDE::onCreateScreen()
{
    mPauseMenuNumOptions = 7;
    for (int i = 0; i < mPauseMenuNumOptions; i++) {
        mPauseMenuOptions[i] = gPauseFreerideMenu[i];
    }
    mPauseMenuType = kOVSTATE_PAUSE_FREERIDE;
    cOVTemplate_PauseMenu::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__20cOVState_PAUSE_SPOKE);
#ifdef SKIP_ASM
extern const int gPauseSpokeMenu[]; // { 1, 12, 4, 3, 5 } (PSP name; the menu's options)
void cOVState_PAUSE_SPOKE::onCreateScreen()
{
    mPauseMenuNumOptions = 5;
    for (int i = 0; i < mPauseMenuNumOptions; i++) {
        mPauseMenuOptions[i] = gPauseSpokeMenu[i];
    }
    mPauseMenuType = kOVSTATE_PAUSE_SPOKE;
    cOVTemplate_PauseMenu::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__24cOVState_PAUSE_QUICKPLAY);
#ifdef SKIP_ASM
extern const int gQuickPlayMenu[]; // { 1, 2, 4, 3, 5 } (PSP name; the menu's options)
void cOVState_PAUSE_QUICKPLAY::onCreateScreen()
{
    mPauseMenuNumOptions = 5;
    for (int i = 0; i < mPauseMenuNumOptions; i++) {
        mPauseMenuOptions[i] = gQuickPlayMenu[i];
    }
    mPauseMenuType = kOVSTATE_PAUSE_QUICKPLAY;
    cOVTemplate_PauseMenu::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__21cOVState_PAUSE_ONLINE);
#ifdef SKIP_ASM
extern const int gOnlinePauseMenu[]; // { 1, 3, 13 } (PSP name; the menu's options)
// { 1, 13 }: the options while the user may not open the pause menu (PSP name; .sdata, defined in fe/all_in_one_fe2).
extern const int gSystemInitiatedPauseMenu[2];
void cOVState_PAUSE_ONLINE::onCreateScreen()
{
    const int* list = gOnlinePauseMenu;
    mPauseMenuNumOptions = 3;
    if (!SSXApp->getGame()->canUserActivatePauseMenu()) {
        list = gSystemInitiatedPauseMenu;
        mPauseMenuNumOptions = 2;
    }
    for (int i = 0; i < mPauseMenuNumOptions; i++) {
        mPauseMenuOptions[i] = list[i];
    }
    mPauseMenuType = kOVSTATE_PAUSE_ONLINE;
    cOVTemplate_PauseMenu::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__22cOVState_PAUSE_OPTIONS);
#ifdef SKIP_ASM
// Builds the in-game options screen and loads each widget from the current options: HUD detail, both players'
// cameras (near, mid or far), the music, effects and character volume sliders (12 steps) and the DJ speech and
// arcade sound switches, applying the sound settings again. The voice (EA Talk) widgets are only shown in a network
// game, where the voice slider (10 steps) starts at the VoIP level; elsewhere its label is greyed out and hidden.
void cOVState_PAUSE_OPTIONS::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("37beoptions"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
    cBEOptionInterface* options = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    unsigned char index;
    cUIListBox* listBox = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("0lb")));
    if (listBox) {
        listBox->addEntryByStringID(GetHashValue32("kT_CMNHUDFull"), reinterpret_cast<void*>(0));
        listBox->addEntryByStringID(GetHashValue32("kT_CMNHUDMinimal"), reinterpret_cast<void*>(1));
        listBox->addEntryByStringID(GetHashValue32("kT_CMNHUDNone"), reinterpret_cast<void*>(2));
        if (listBox->getEntryByData(reinterpret_cast<void*>(options->getOptions().iHUDDetail), &index)) {
            listBox->setCurrentEntryByIndex(index);
        }
    }
    listBox = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("1lb")));
    if (listBox) {
        listBox->addEntryByStringID(GetHashValue32("kT_OVRCMNNear"), reinterpret_cast<void*>(0x3C));
        listBox->addEntryByStringID(GetHashValue32("kT_OVRCMNMid"), reinterpret_cast<void*>(0x3D));
        listBox->addEntryByStringID(GetHashValue32("kT_OVRCMNFar"), reinterpret_cast<void*>(0x3E));
        if (listBox->getEntryByData(
                reinterpret_cast<void*>(SSXApp->getGame()->ViewMan->getView(0)->getChaseController()->getLatestAlgoType()),
                &index)) {
            listBox->setCurrentEntryByIndex(index);
        }
        cUIText* label = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("camera select")));
        if (label) {
            const unsigned short* format = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_CMNCameraVar"));
            if (format) {
                unsigned short text[320];
                sprintf(text, format, 1);
                label->setUnicodeString(text);
            }
        }
    }
    listBox = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("2lb")));
    if (listBox) {
        listBox->addEntryByStringID(GetHashValue32("kT_OVRCMNNear"), reinterpret_cast<void*>(0x3C));
        listBox->addEntryByStringID(GetHashValue32("kT_OVRCMNMid"), reinterpret_cast<void*>(0x3D));
        listBox->addEntryByStringID(GetHashValue32("kT_OVRCMNFar"), reinterpret_cast<void*>(0x3E));
        cGameViewMan* views = SSXApp->getGame()->ViewMan;
        if (views->getNumView() >= 2) {
            if (listBox->getEntryByData(reinterpret_cast<void*>(views->getView(1)->getChaseController()->getLatestAlgoType()),
                                        &index)) {
                listBox->setCurrentEntryByIndex(index);
            }
        }
        cUIText* label = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("camera 2 select")));
        if (label) {
            const unsigned short* format = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_CMNCameraVar"));
            if (format) {
                unsigned short text[320];
                sprintf(text, format, 2);
                label->setUnicodeString(text);
            }
        }
    }
    cUISlider* slider = static_cast<cUISlider*>(mpScreen->getObjectByHashName(GetHashValue32("4sl")));
    if (slider) {
        slider->setNumValues(12);
        slider->setValue(options->getOptions().iRadioBigVolume);
        cAudioInterface::bxAudio()->SetMusicVolume(options->getOptions().iRadioBigVolume);
    }
    slider = static_cast<cUISlider*>(mpScreen->getObjectByHashName(GetHashValue32("5sl")));
    if (slider) {
        slider->setNumValues(12);
        slider->setValue(options->getOptions().iSFXVolume);
        cAudioInterface::bxAudio()->SetSFXVolume(options->getOptions().iSFXVolume);
    }
    slider = static_cast<cUISlider*>(mpScreen->getObjectByHashName(GetHashValue32("6sl")));
    if (slider) {
        slider->setNumValues(12);
        slider->setValue(options->getOptions().iCharVolume);
        cAudioInterface::bxAudio()->SetCharacterVolume(options->getOptions().iCharVolume);
    }
    listBox = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("7lb")));
    if (listBox) {
        listBox->addEntryByStringID(GetHashValue32("kT_CMNOff"), reinterpret_cast<void*>(0));
        listBox->addEntryByStringID(GetHashValue32("kT_CMNOn"), reinterpret_cast<void*>(1));
        unsigned char entry;
        if (listBox->getEntryByData(reinterpret_cast<void*>(options->getOptions().iUseDJSpeech), &entry)) {
            listBox->setCurrentEntryByIndex(entry);
        }
        cAudioInterface::bxAudio()->SetUseDJSpeech(options->getOptions().iUseDJSpeech);
    }
    listBox = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("8lb")));
    if (listBox) {
        listBox->addEntryByStringID(GetHashValue32("kT_CMNOff"), reinterpret_cast<void*>(0));
        listBox->addEntryByStringID(GetHashValue32("kT_CMNOn"), reinterpret_cast<void*>(1));
        unsigned char entry;
        if (listBox->getEntryByData(reinterpret_cast<void*>(options->getOptions().iUseArcadeSFX), &entry)) {
            listBox->setCurrentEntryByIndex(entry);
        }
        cAudioInterface::bxAudio()->SetArcadeSFX(options->getOptions().iUseArcadeSFX);
    }
    cUIThing* talkPair = mpScreen->getObjectByHashName(GetHashValue32("EATalkPair"));
    if (talkPair) {
        talkPair->setVisible(false);
        talkPair->setStatic(true);
    }
    SSXApp->getBE()->getInterface(kInt_Network);
    if (cBENetworkInterface::networkOpt.bIsNetworkGame) {
        cUIThing* pair = mpScreen->getObjectByHashName(GetHashValue32("EATalkPair"));
        cUIThing* talk = mpScreen->getObjectByHashName(GetHashValue32("EATalk"));
        cUISlider* talkSlider = static_cast<cUISlider*>(mpScreen->getObjectByHashName(GetHashValue32("EATalksl")));
        if (pair && talk && talkSlider) {
            pair->setVisible(true);
            pair->setStatic(false);
            talk->setVisible(true);
            talk->setStatic(false);
            talkSlider->setVisible(true);
            talkSlider->setStatic(false);
            talkSlider->setNumValues(10);
            int level;
            int unknown;
            voipGetLevel(VoipMan, &level, &unknown);
            talkSlider->setValue(level / 10);
            if (level < 10) {
                voipStopSession(VoipMan);
            } else {
                voipStartSession(VoipMan);
            }
        }
    } else {
        cUIText* talk = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EATalk")));
        if (talk) {
            talk->setUseStaticColour(true);
            talk->mStaticColour = gStaticColour;
            talk->setStatic(true);
            talk->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", onPreRender2D__22cOVState_PAUSE_OPTIONS);
#ifdef SKIP_ASM
// Outside a local multiplayer game the second camera setting is turned off, and "save" is only left on in the
// halfpipe mode.
void cOVState_PAUSE_OPTIONS::onPreRender2D()
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENetworkInterface* network =
        static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
    // Retail only matches when both comparisons are kept as bools before they are tested.
    bool isMultiplayer;
    if (network->networkOpt.bIsNetworkGame || !(isMultiplayer = newRace->getGamePath() == kGAMEPATH_MULTIPLAYER)) {
        cUIThing* camera = mpScreen->getObjectByHashName(GetHashValue32("2"));
        if (camera) {
            camera->setStatic(true);
        }
        cUIThing* select = mpScreen->getObjectByHashName(GetHashValue32("camera 2 select"));
        if (select) {
            DisableTextWidget(select);
        }
        cUIThing* label = mpScreen->getObjectByHashName(GetHashValue32("2lb"));
        if (label) {
            DisableTextWidget(label);
        }
    }
    bool isHalfpipe = newRace->getGameMode() == kGAMEMODE_FREERIDE;
    if (!isHalfpipe) {
        cUIThing* widget = mpScreen->getObjectByHashName(GetHashValue32("save"));
        if (widget) {
            DisableTextWidget(widget);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", onWidgetEvent__22cOVState_PAUSE_OPTIONSP8cUIThingUi);
#ifdef SKIP_ASM
// Cross on "save" opens the profile save and back closes the screen. A changed widget stores its value in the
// options and applies it at once: HUD detail, either player's camera, the music, effects and character volumes,
// DJ speech and arcade sounds. In a network game the voice slider sets the VoIP level (ten per step), which turns
// VoIP off below 10. The options are then submitted.
void cOVState_PAUSE_OPTIONS::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget == 0) {
        return;
    }
    cBEOptionInterface* pBEOption = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    switch (Event) {
    case cUIState::kONNEXT:
        if (pWidget->getHashName() == GetHashValue32("save")) {
            cUIEngine* ui = SSXApp->getGame()->getUI();
            cOVState_PROFILE* profile = new ("Save Profile", 0x100, 0)
                cOVState_PROFILE(getEngine(), mCurrentCtrl, static_cast<tOVStateEnum>(0x2A));
            profile->setMode(cUIState::kPENDINGNEXT);
            ui->mStateStack.pushSpecial(profile, false, false);
        }
        break;
    case cUIState::kONPREV:
        getEngine()->mStateStack.pop(1);
        break;
    case cUIState::kONCHANGE:
        // The option stores are the PSP's cBEOptionInterface setters (setHUDDetail, setRadioBigVolume...), inline here.
        if (pWidget->getHashName() == GetHashValue32("0lb")) {
            cBEOptionInterface::mOption.iHUDDetail = static_cast<cUIListBox*>(pWidget)->mCurrentEntry;
        } else if (pWidget->getHashName() == GetHashValue32("1lb")) {
            eCamAlgoType type =
                static_cast<eCamAlgoType>(reinterpret_cast<int>(static_cast<cUIListBox*>(pWidget)->getCurrentEntryData()));
            SSXApp->getGame()->ViewMan->getView(0)->getChaseController()->switchCamera_UserChange(type);
        } else if (pWidget->getHashName() == GetHashValue32("2lb")) {
            eCamAlgoType type =
                static_cast<eCamAlgoType>(reinterpret_cast<int>(static_cast<cUIListBox*>(pWidget)->getCurrentEntryData()));
            SSXApp->getGame()->ViewMan->getView(1)->getChaseController()->switchCamera_UserChange(type);
        } else if (pWidget->getHashName() == GetHashValue32("4sl")) {
            cBEOptionInterface::mOption.iRadioBigVolume = static_cast<unsigned char>(static_cast<cUISlider*>(pWidget)->getValue());
            cAudioInterface::bxAudio()->SetMusicVolume(pBEOption->getOptions().iRadioBigVolume);
        } else if (pWidget->getHashName() == GetHashValue32("5sl")) {
            unsigned char volume = static_cast<cUISlider*>(pWidget)->getValue();
            cBEOptionInterface::mOption.iSFXVolume = volume;
            cAudioInterface::bxAudio()->SetSFXVolume(pBEOption->getOptions().iSFXVolume);
        } else if (pWidget->getHashName() == GetHashValue32("6sl")) {
            unsigned char volume = static_cast<cUISlider*>(pWidget)->getValue();
            cBEOptionInterface::mOption.iCharVolume = volume;
            cAudioInterface::bxAudio()->SetCharacterVolume(pBEOption->getOptions().iCharVolume);
        } else if (pWidget->getHashName() == GetHashValue32("7lb")) {
            cBEOptionInterface::mOption.iUseDJSpeech = static_cast<cUIListBox*>(pWidget)->getCurrentEntryData() != 0;
            cAudioInterface::bxAudio()->SetUseDJSpeech(pBEOption->getOptions().iUseDJSpeech);
        } else if (pWidget->getHashName() == GetHashValue32("8lb")) {
            cBEOptionInterface::mOption.iUseArcadeSFX = static_cast<cUIListBox*>(pWidget)->getCurrentEntryData() != 0;
            cAudioInterface::bxAudio()->SetArcadeSFX(pBEOption->getOptions().iUseArcadeSFX);
        }
        SSXApp->getBE()->getInterface(kInt_Network);
        if (cBENetworkInterface::networkOpt.bIsNetworkGame && pWidget->getHashName() == GetHashValue32("EATalksl")) {
            int level;
            int unknown;
            voipGetLevel(VoipMan, &level, &unknown);
            level = static_cast<cUISlider*>(pWidget)->getValue() * 10;
            voipSetLevel(VoipMan, level, unknown);
            if (level < 10) {
                voipStopSession(VoipMan);
            } else {
                voipStartSession(VoipMan);
            }
        }
        pBEOption->submit();
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", onUpdate__22cOVState_PAUSE_OPTIONS);
#ifdef SKIP_ASM
// Leaves the options screen once the online pause has timed out.
void cOVState_PAUSE_OPTIONS::onUpdate()
{
    cOVState::onUpdate();
    if (cGameComm::mGameComm && cGameComm::mGameComm->isPauseTimeout()) {
        int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
        getEngine()->mStateStack.pop(1);
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", onWidgetMenu__22cOVState_PAUSE_OPTIONSP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Events 8 and 9, and event 6 on any item but "save", give 0x100.
int cOVState_PAUSE_OPTIONS::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    switch (Event) {
    case cUIMenu::kONNEXT:
        if (static_cast<cUIThing*>(pMenu->mList.getByIndex(index))->getHashName() == GetHashValue32("save")) {
            break;
        }
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onWidgetListBox__22cOVState_PAUSE_OPTIONSP10cUIListBoxUi);
#ifdef SKIP_ASM
int cOVState_PAUSE_OPTIONS::onWidgetListBox(cUIListBox* pListBox, unsigned int Event)
{
    return Event != 4 ? cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND : cUIThing::kDEFAULTFRAMEJUMP;
}
#endif

INCLUDE_ASM("fe/ovstatepause", onWidgetPair__22cOVState_PAUSE_OPTIONSP7cUIPairUi);
#ifdef SKIP_ASM
int cOVState_PAUSE_OPTIONS::onWidgetPair(cUIPair* pPair, unsigned int Event)
{
    return Event ? cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND : cUIThing::kDEFAULTFRAMEJUMP;
}
#endif

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__27cOVState_PAUSE_ONLINE_ERROR);
#ifdef SKIP_ASM
// Builds the online error screen, picks the text for the cGameComm error and starts checking the server.
void cOVState_PAUSE_ONLINE_ERROR::onCreateScreen()
{
    cUIEngine* engine = getEngine();
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("265InGameError"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
    cUIText* subTitle = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SubTitle")));
    if (subTitle) {
        subTitle->setUnicodeStringByID(GetHashValue32("kT_OVROnlineError"));
    }
    cUIText* errorText = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextError")));
    if (errorText) {
        errorText->setVisible(true);
        errorText->setWrap(true);
        cGameComm* comm = cGameComm::mGameComm;
        int localCheating = comm->mCheating[0];
        int one = 1;
        if (localCheating) {
            if (localCheating == one) {
                errorText->setUnicodeStringByID(GetHashValue32("kT_POPUPCMNExcessiveDelay"));
            } else if (localCheating == 2) {
                errorText->setUnicodeStringByID(GetHashValue32("kT_POPUPCMNExcessiveDelay"));
            } else if (localCheating == 3) {
                errorText->setUnicodeStringByID(GetHashValue32("kT_POPUPCMNExcessiveDelay"));
            } else {
                errorText->setUnicodeStringByID(GetHashValue32("kT_POPUPCMNCheatDetected"));
            }
        } else if (comm->mCheating[1]) {
            mbShouldDisplayAuxInfo = false;
            int peerCheating = comm->mCheating[1];
            if (peerCheating == one) {
                errorText->setUnicodeStringByID(GetHashValue32("kT_POPUPCMNConnectionLost"));
            } else if (peerCheating == 2) {
                errorText->setUnicodeStringByID(GetHashValue32("kT_POPUPCMNConnectionLost"));
            } else if (peerCheating == 3) {
                errorText->setUnicodeStringByID(GetHashValue32("kT_POPUPCMNConnectionLost"));
            } else {
                errorText->setUnicodeStringByID(GetHashValue32("kT_POPUPCMNConnectionLost"));
            }
        } else if (comm->mRemoteEndGame) {
            errorText->setUnicodeStringByID(GetHashValue32("kT_POPUPCMNOpponentQuit"));
            mbShouldDisplayAuxInfo = false;
        } else if (comm->mRemoteDisconnected) {
            mbShouldDisplayAuxInfo = false;
            errorText->setUnicodeStringByID(GetHashValue32("kT_POPUPCMNOpponentQuit"));
        } else {
            mbShouldDisplayAuxInfo = false;
            errorText->setUnicodeStringByID(GetHashValue32("kT_POPUPCMNConnectionLost"));
        }
        cUIText* widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Text_CancelGame")));
        if (widget) {
            if (cGameComm::mGameComm->mLocalFinishedRace) {
                widget->setUnicodeStringByID(GetHashValue32("kT_BTNOK"));
            } else {
                widget->setUnicodeStringByID(GetHashValue32("kT_OVRCancelEvent"));
            }
            widget->setVisible(false);
            widget->setMiscData(0);
        }
        widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Cancelps2X")));
        if (widget) {
            widget->setVisible(false);
        }
        widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Continueps2X")));
        if (widget) {
            widget->setVisible(false);
        }
        widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("CancelButtonBack")));
        if (widget) {
            widget->setVisible(false);
        }
        widget = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("ContinueButtonBack")));
        if (widget) {
            widget->setVisible(false);
        }
        setContinueOptionVisible(false);
    }
    if (cGameComm::mGameComm) {
        cGameComm::mGameComm->pingServer(LobbyMan::mLobbyMan->serveraddr, 3);
        miStartPingTick = cAppMan::TheAppMan->TimerTick;
        enableCancelButton(false);
        cUIText* info = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextInfo")));
        if (info) {
            info->setUnicodeStringByID(GetHashValue32("kT_PauseErrorCheckingServer"));
        }
    } else {
        enableCancelButton(true);
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", onGainTransition__27cOVState_PAUSE_ONLINE_ERRORb);
#ifdef SKIP_ASM
bool cOVState_PAUSE_ONLINE_ERROR::onGainTransition(bool bFirstTime)
{
    return true;
}
#endif

INCLUDE_ASM("fe/ovstatepause", onUpdate__27cOVState_PAUSE_ONLINE_ERROR);
#ifdef SKIP_ASM
// Reports the result of the connection ping once it is known.
void cOVState_PAUSE_ONLINE_ERROR::onUpdate()
{
    cOVState::onUpdate();
    cGameComm* comm = cGameComm::mGameComm;
    if (comm && miStartPingTick) {
        bool timedOut = comm->mPingTimer <= 0 && comm->mPingReplied == 0;
        if (timedOut) {
            comm->mPingResult = 0;
            displayPingTimedOut();
        } else {
            if (comm->mPingReplied == 0) {
                return;
            }
            bool received = comm->mRaceInProgress && !comm->mLocalFinishedRace && !comm->mCheating[0];
            if (received) {
                displayPingReceived();
            } else {
                mpScreen->getObjectByHashName(GetHashValue32("TextInfo"))->setVisible(false);
            }
        }
        enableCancelButton(true);
        miStartPingTick = 0;
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", enableCancelButton__27cOVState_PAUSE_ONLINE_ERRORb);
#ifdef SKIP_ASM
// Shows or hides the cancel option; when shown, the menu takes the focus with it selected.
void cOVState_PAUSE_ONLINE_ERROR::enableCancelButton(bool bSetEnabled)
{
    cUIThing* cancel = mpScreen->getObjectByHashName(GetHashValue32("Text_CancelGame"));
    cancel->setVisible(bSetEnabled);
    cancel->setStatic(!bSetEnabled);
    if (bSetEnabled) {
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu")));
        menu->setFocus(true);
        menu->setSelectedByIndex(1);
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", onWidgetEvent__27cOVState_PAUSE_ONLINE_ERRORP8cUIThingUi);
#ifdef SKIP_ASM
// Focus highlights the Cancel or Continue text; event 5 acts on the choice.
void cOVState_PAUSE_ONLINE_ERROR::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget) {
        switch (Event) {
        case cUIState::kONNEXT:
            doContinueCancel(pWidget, Event);
            break;
        case cUIState::kONGAINFOCUS:
            if (pWidget->getHashName() == GetHashValue32("Text_CancelGame")) {
                setCancelHighLight(true);
                setContinueHighLight(false);
            } else if (pWidget->getHashName() == GetHashValue32("Text_ContinueGame")) {
                setContinueHighLight(true);
                setCancelHighLight(false);
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", displayPingTimedOut__27cOVState_PAUSE_ONLINE_ERROR);
#ifdef SKIP_ASM
// Shows the "server check timed out" text.
void cOVState_PAUSE_ONLINE_ERROR::displayPingTimedOut()
{
    if (mpScreen) {
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextInfo")));
        if (text && mbShouldDisplayAuxInfo) {
            text->setUnicodeStringByID(GetHashValue32("kT_PauseErrorServerCheckTimedOut"));
        }
        text->setVisible(mbShouldDisplayAuxInfo);
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", displayPingReceived__27cOVState_PAUSE_ONLINE_ERROR);
#ifdef SKIP_ASM
// Shows the "opponent disconnected" text and offers to continue.
void cOVState_PAUSE_ONLINE_ERROR::displayPingReceived()
{
    if (mpScreen) {
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextInfo")));
        if (text && mbShouldDisplayAuxInfo) {
            text->setUnicodeStringByID(GetHashValue32("kT_PauseErrorOpponentDisconnected"));
        }
        text->setVisible(mbShouldDisplayAuxInfo);
        setContinueOptionVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", doContinueCancel__27cOVState_PAUSE_ONLINE_ERRORP8cUIThingUi);
#ifdef SKIP_ASM
// Closes the error popup; choice 4 finishes the remote player and carries on, otherwise the game exits.
void cOVState_PAUSE_ONLINE_ERROR::doContinueCancel(cUIThing* pWidget, unsigned int Event)
{
    getEngine()->getStateStack()->pop(1);
    setMode(cUIState::kLOSEFOCUS);
    setPendingDelete(true);
    switch (pWidget->getMiscData()) {
    case 4:
        SSXApp->getGame()->getAI()->finishRemotePlayer();
        cPauseState::pop();
        break;
    case 0:
    default:
        SSXApp->getGame()->exit(false);
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", setContinueOptionVisible__27cOVState_PAUSE_ONLINE_ERRORb);
#ifdef SKIP_ASM
// Shows or hides the "continue racing" option (choice 4); the menu goes back to its first item when shown.
void cOVState_PAUSE_ONLINE_ERROR::setContinueOptionVisible(bool bVisible)
{
    cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("Text_ContinueGame"));
    if (thing) {
        cUIText* text = static_cast<cUIText*>(thing);
        text->setUnicodeStringByID(GetHashValue32("kT_OVRContinueRacing"));
        text->setStatic(!bVisible);
        text->setVisible(bVisible);
        text->setMiscData(4);
    }

    thing = mpScreen->getObjectByHashName(GetHashValue32("Menu"));
    if (thing) {
        if (bVisible) {
            static_cast<cUIMenu*>(thing)->setSelectedByIndex(0);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatepause", setContinueHighLight__27cOVState_PAUSE_ONLINE_ERRORb);
#ifdef SKIP_ASM
// White text and its button prompt when highlighted, otherwise black with the prompt hidden.
void cOVState_PAUSE_ONLINE_ERROR::setContinueHighLight(bool bHiLite)
{
    cUIThing* text = mpScreen->getObjectByHashName(GetHashValue32("Text_ContinueGame"));
    cUIThing* button = mpScreen->getObjectByHashName(GetHashValue32("Continueps2X"));
    cUIThing* back = mpScreen->getObjectByHashName(GetHashValue32("ContinueButtonBack"));

    // The black goes through set() inside the call: only this fetches the virtual before the stores.
    if (bHiLite) {
        text->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    } else {
        tARGB colour;
        text->setColour((colour.set(1.0f, 0.0f, 0.0f, 0.0f), colour));
    }
    button->setVisible(bHiLite);
    back->setVisible(bHiLite);
}
#endif

INCLUDE_ASM("fe/ovstatepause", setCancelHighLight__27cOVState_PAUSE_ONLINE_ERRORb);
#ifdef SKIP_ASM
// The highlighted "Cancel Game" row: white text with its button prompt and backing, otherwise black.
void cOVState_PAUSE_ONLINE_ERROR::setCancelHighLight(bool bHiLite)
{
    cUIThing* text = mpScreen->getObjectByHashName(GetHashValue32("Text_CancelGame"));
    cUIThing* button = mpScreen->getObjectByHashName(GetHashValue32("Cancelps2X"));
    cUIThing* back = mpScreen->getObjectByHashName(GetHashValue32("CancelButtonBack"));
    // The black goes through set() inside the call, as in setContinueHighLight.
    if (bHiLite) {
        text->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    } else {
        tARGB colour;
        text->setColour((colour.set(1.0f, 0.0f, 0.0f, 0.0f), colour));
    }
    button->setVisible(bHiLite);
    back->setVisible(bHiLite);
}
#endif

INCLUDE_RODATA("fe/ovstatepause", D_0046F8D8);

INCLUDE_RODATA("fe/ovstatepause", D_0046F8E8);

INCLUDE_RODATA("fe/ovstatepause", D_0046F8F8);

INCLUDE_RODATA("fe/ovstatepause", D_0046F910);

INCLUDE_RODATA("fe/ovstatepause", D_0046F920);

INCLUDE_RODATA("fe/ovstatepause", D_0046F930);

INCLUDE_RODATA("fe/ovstatepause", D_0046F940);

INCLUDE_RODATA("fe/ovstatepause", D_0046F950);

INCLUDE_RODATA("fe/ovstatepause", D_0046F960);

INCLUDE_RODATA("fe/ovstatepause", D_0046F970);

INCLUDE_RODATA("fe/ovstatepause", D_0046F980);

INCLUDE_RODATA("fe/ovstatepause", D_0046F990);

INCLUDE_RODATA("fe/ovstatepause", D_0046F9A0);

INCLUDE_RODATA("fe/ovstatepause", D_0046F9B0);

INCLUDE_RODATA("fe/ovstatepause", D_0046F9C0);

INCLUDE_RODATA("fe/ovstatepause", D_0046F9D0);

INCLUDE_RODATA("fe/ovstatepause", D_0046F9E0);

INCLUDE_RODATA("fe/ovstatepause", D_0046F9F0);

INCLUDE_RODATA("fe/ovstatepause", D_0046FA08);

INCLUDE_RODATA("fe/ovstatepause", D_0046FA18);

INCLUDE_RODATA("fe/ovstatepause", D_0046FA38);

INCLUDE_RODATA("fe/ovstatepause", D_0046FA58);

INCLUDE_RODATA("fe/ovstatepause", D_0046FA78);

INCLUDE_RODATA("fe/ovstatepause", D_0046FA90);

INCLUDE_RODATA("fe/ovstatepause", D_0046FAA0);

INCLUDE_RODATA("fe/ovstatepause", D_0046FAB0);

INCLUDE_RODATA("fe/ovstatepause", D_0046FAC8);

INCLUDE_RODATA("fe/ovstatepause", D_0046FAD8);

INCLUDE_RODATA("fe/ovstatepause", D_0046FAE8);

INCLUDE_RODATA("fe/ovstatepause", D_0046FB00);

INCLUDE_RODATA("fe/ovstatepause", D_0046FB18);

INCLUDE_RODATA("fe/ovstatepause", D_0046FB28);

INCLUDE_RODATA("fe/ovstatepause", D_0046FB48);

INCLUDE_RODATA("fe/ovstatepause", D_0046FB60);

INCLUDE_RODATA("fe/ovstatepause", D_0046FB88);

INCLUDE_RODATA("fe/ovstatepause", D_0046FBB0);

