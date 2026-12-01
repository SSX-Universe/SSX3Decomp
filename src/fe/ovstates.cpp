#include "common.h"
#include "bx/hashname.h"
#include "bx/memman.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "visualfx/cutscenetransitionman.h"
#include "fe/ovstates.h"
#include "replay/replay.h"
#include "main/game.h"
#include "main/gamestate.h"
#include "main/ssxapp.h"
#include "fe/felocale.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintnetwork.h"
#include "be/beintoption.h"
#include "be/beintreward.h"
#include "main/gamemodeman.h"
#include "fe/ovstatemap.h"
#include "bx/bxstring.h"
#include "ui/uitextscroll.h"
#include "fe/festatenetaccount.h"
#include "wscript/wscriptman.h"
#include "network/gamecomm.h"
#include "ui/uitext.h"
#include "ui/uimenu.h"
#include "ui/uithing.h"
#include "ui/uithread.h"
#include "util/bxustr.h"
#include <stdio.h>
#include <string.h>

// The overlay menus' option label names, and the labels of a one-option menu (unnamed globals).
extern const char* D_00441D10[];
// Declared with 2 entries although up to 5 may be indexed (only [0] is read in retail): an object of 8 bytes or
// less is small data, which gives retail's gp-relative access. The real size isn't known.
extern int D_004A2860[2];

// The text func_0020A1A8 returns, and a flag the pause menu clears (unnamed globals).
extern char D_004C6848[];
extern char D_004A2468;
// Cleared before overlay 0x17 is shown (unnamed global).
extern int D_004A2708;

INCLUDE_ASM("fe/ovstates", func_0020A1A8__Fi);
#ifdef SKIP_ASM
// A time in seconds as text: minutes and seconds, punctuated for the language option.
char* func_0020A1A8(int time)
{
    cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(static_cast<eBE_Interface>(4)));
    int minutes = time / 60;
    int seconds = time % 60;
    switch (option->getOptions().iLanguage) {
    case 0:
    case 2:
        sprintf(D_004C6848, "%02.0f:%02.0f", static_cast<float>(minutes), static_cast<float>(seconds));
        break;
    case 1:
    case 3:
        sprintf(D_004C6848, "%02.0f\x27%02.0f\"", static_cast<float>(minutes), static_cast<float>(seconds));
        break;
    }
    return D_004C6848;
}
#endif

INCLUDE_ASM("fe/ovstates", onCreateScreen__8cOVState);
#ifdef SKIP_ASM
// Overlays show in regular mode: a cut scene is cut short and put back when the overlay closes. The HUD is
// told an overlay opened (event 3).
void cOVState::onCreateScreen()
{
    mRestoreCutSceneMode = false;
    if (SSXApp->Game != 0) {
        cCutSceneTransitionMan* cutScene = SSXApp->Game->CutSceneTransitionMan;
        cCutSceneTransitionMan::eCurrentState state = cutScene->mCurrentState;
        if (state != cCutSceneTransitionMan::kRegularMode) {
            cutScene->ForceToRegularMode();
            if (state == cCutSceneTransitionMan::kCutSceneMode || state == cCutSceneTransitionMan::kTransitionToCutSceneMode) {
                mRestoreCutSceneMode = true;
            }
        }
    }
    cUIState* hud = getEngine()->mStateStack.findState(GetHashValue32("hud"));
    if (hud != 0) {
        hud->handleEvent(3, 0);
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onDestroyScreen__8cOVState);
#ifdef SKIP_ASM
void cOVState::onDestroyScreen()
{
    if (mRestoreCutSceneMode && SSXApp->Game != 0) {
        SSXApp->Game->CutSceneTransitionMan->ForceToCutSceneMode();
        mRestoreCutSceneMode = false;
    }
    cUIState* hud = getEngine()->mStateStack.findState(GetHashValue32("hud"));
    if (hud != 0) {
        hud->handleEvent(4, 0);
    }
    if (mRemovePDA) {
        cOVStateManager::removePDATemplate();
    }
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/ovstates", func_0020A4E0__8cOVState);
#ifdef SKIP_ASM
bool cOVState::func_0020A4E0()
{
    bool added = false;
    cBENetworkInterface* network =
        static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(static_cast<eBE_Interface>(7)));
    if (network->getIsNetworkGame() && mpScreen && cGameComm::instance && cGameComm::instance->mConnected) {
        if (cGameComm::instance->func_00258160(mszChatBuff, 0x41)) {
            cUIThing* help = mpScreen->getObjectByHashName(GetHashValue32("helptext"));
            if (help) {
                help->setVisible(false);
            }
            cUIThing* helps = mpScreen->getObjectByHashName(GetHashValue32("helptexts"));
            if (helps) {
                helps->setVisible(false);
            }
            added = true;
            cUITextScroll* chat =
                static_cast<cUITextScroll*>(mpScreen->getObjectByHashName(GetHashValue32("textScrollChat")));
            unsigned short lineSize = chat->mLineSize;
            unsigned short selected = chat->mSelectedIndex;
            unsigned short linesOffset = chat->mLinesOffset;
            bool empty = lineSize == 0;
            cBXString line(cBENetworkInterface::networkOpt.Unknown498);
            line += ": ";
            line += mszChatBuff;
            chat->addAsciiString(line);
            func_001A83D8(chat, 0x28, 4, lineSize, selected, linesOffset, empty, true);
            chat->setVisible(true);
        }
    }
    return added;
}
#endif

INCLUDE_ASM("fe/ovstates", onWidgetEvent__8cOVStateP8cUIThingUi);
#ifdef SKIP_ASM
// Passes the widget event on to the game's current state.
void cOVState::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    cGame* game = SSXApp->getGame();
    if (game) {
        cGameState* state = game->getCurrentStateInstance();
        if (state) {
            state->onWidgetEvent(widget, event);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstates", triggerTextFade__8cOVStatePcT1);
#ifdef SKIP_ASM
// Plays the named animation once on the named screen object.
void cOVState::triggerTextFade(char* pTextName, char* pAnimName)
{
    cUIThing* pThing = mpScreen->getObjectByHashName(GetHashValue32(pTextName));
    if (pThing) {
        cUIAnimation* pAnim = getEngine()->getAnimBank()->getAnimationByHashName(GetHashValue32(pAnimName));
        if (pAnim) {
            pThing->playAnimation(pAnim, 3, 0, false);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onCreateScreen__12cPDATemplate);
#ifdef SKIP_ASM
void cPDATemplate::onCreateScreen()
{
    setHashName(0x29);
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("PDATemplate"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIScreen* background = getEngine()->addScreenByHashName(this, GetHashValue32("bganim1"), 0);
    if (background) {
        background->playFrame(0, cUIThread::kTHREAD_NORMAL);
    }
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("temperature")));
    if (text) {
        unsigned short* format = SSXApp->getFELocale()->getStringByHash(text->mStringID);
        if (format) {
            // The made-up temperature drops by a degree each minute, from -10 to -24 Celsius.
            unsigned short temperature[24];
            sprintf(temperature, format, -10 - (SSXApp->getTick() / 3600) % 15, 'C');
            text->setUnicodeString(temperature);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstates", getResultsOverlay__15cOVStateManagerii);
#ifdef SKIP_ASM
int cOVStateManager::getResultsOverlay(int unknown, int unknown2)
{
    if (unknown >= 6 && unknown <= 11) {
        return 0x16;
    }
    if ((unknown >= 4 && unknown <= 5) || unknown == 0 || unknown2 == 3) {
        return 0xB;
    }
    return 0xA;
}
#endif

INCLUDE_ASM("fe/ovstates", func_0020A8F8);

INCLUDE_ASM("fe/ovstates", triggerOverlay__15cOVStateManager12tOVStateEnum);

INCLUDE_ASM("fe/ovstates", func_0020BAB8);

INCLUDE_ASM("fe/ovstates", func_0020CA10__15cOVStateManager);
#ifdef SKIP_ASM
void cOVStateManager::func_0020CA10()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(static_cast<eBE_Interface>(0)));
    cBENetworkInterface* network =
        static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(static_cast<eBE_Interface>(7)));
    if (network->getIsNetworkGame()) {
        if (cGameComm::instance) {
            if (SSXApp->Game && SSXApp->Game->ControllerUnplugged) {
                cGameComm::instance->func_00258C00();
            }
            cGameComm::instance->sendPauseCmd(true);
            cGameComm::instance->mPauseTimeout = 0xE10;
            cGameComm::instance->mOverlayTimeout = 0x708;
        }
        triggerOverlay(static_cast<tOVStateEnum>(6));
    } else if (cWScriptMan::TheWScriptMan->isLocalMissionActive()) {
        triggerOverlay(static_cast<tOVStateEnum>(2));
    } else if (!race->getGamePath() && (race->getGameMode() ^ 4) != 0) {
        triggerOverlay(static_cast<tOVStateEnum>(1));
    } else if (SSXApp->Game->mCurrentStateID == 0xB) {
        triggerOverlay(static_cast<tOVStateEnum>(4));
    } else if (race->getGameMode() == 4) {
        triggerOverlay(static_cast<tOVStateEnum>(3));
    } else {
        triggerOverlay(static_cast<tOVStateEnum>(5));
    }
    D_004A2468 = 0;
}
#endif

INCLUDE_ASM("fe/ovstates", replayOverlayActive__15cOVStateManager);
#ifdef SKIP_ASM
bool cOVStateManager::replayOverlayActive()
{
    return SSXApp->getGame()->getUI()->mStateStack.findState(GetHashValue32("64replay")) != 0;
}
#endif

INCLUDE_ASM("fe/ovstates", pauseOverlayActive__15cOVStateManager);
#ifdef SKIP_ASM
bool cOVStateManager::pauseOverlayActive()
{
    return SSXApp->getGame()->getUI()->mStateStack.findState(GetHashValue32("cOVTemplate_PauseMenu")) != 0;
}
#endif

INCLUDE_ASM("fe/ovstates", allowPauseMenu__15cOVStateManager);
#ifdef SKIP_ASM
bool cOVStateManager::allowPauseMenu()
{
    cUIEngine* ui = SSXApp->getGame()->getUI();
    if (pauseOverlayActive()) {
        return false;
    }
    cUIState* state = ui->mStateStack.getCurrentState();
    if (state != 0) {
        if (state->isPopup()) {
            return false;
        }
        return static_cast<cOVState*>(state)->allowPauseMenu();
    }
    return true;
}
#endif

INCLUDE_ASM("fe/ovstates", triggerFinishOverlay__15cOVStateManager);
#ifdef SKIP_ASM
void cOVStateManager::triggerFinishOverlay()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(static_cast<eBE_Interface>(0)));
    eBEGameMode mode = race->getGameMode();
    eBEGamePath path = race->getGamePath();
    if (mode == 0 || path == 2) {
        triggerOverlay(static_cast<tOVStateEnum>(0xC));
    } else if ((mode >= 1 && mode <= 3) || mode == 6) {
        triggerOverlay(static_cast<tOVStateEnum>(0xD));
    } else if (mode == 4) {
        setStatus(kOVSTATUS_EXIT);
    } else {
        triggerOverlay(static_cast<tOVStateEnum>(0xC));
    }
}
#endif

INCLUDE_ASM("fe/ovstates", gotoNextOverlay__15cOVStateManager);
#ifdef SKIP_ASM
void cOVStateManager::gotoNextOverlay()
{
    mStatus = kOVSTATUS_IDLE;
    cOVState* state = static_cast<cOVState*>(SSXApp->Game->getUI()->mStateStack.getCurrentState());
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(static_cast<eBE_Interface>(0)));
    int gameEvent = race->getGameEvent();
    int heat = SSXApp->getGameManager()->iHeatNum;
    switch (state->mOVID) {
    case 10:
    case 11:
        switch (mMiscData) {
        case 3:
            SSXApp->Game->getReplay()->stopAutoReplay();
            cUITemplate_MAP::mMapStyle = kMAPSTYLE_BE_SELECTPEAKEVENT;
            triggerOverlay(static_cast<tOVStateEnum>(0x21));
            break;
        case 1:
            SSXApp->Game->getReplay()->stopAutoReplay();
            SSXApp->Game->setState(0xD, 0, true);
            break;
        case 4:
            triggerOverlay(static_cast<tOVStateEnum>(0x23));
            break;
        case 6:
            SSXApp->Game->getReplay()->stopAutoReplay();
            triggerOverlay(static_cast<tOVStateEnum>(0x11));
            SSXApp->Game->getReplay()->startReplay(0, false, false);
            break;
        case 7:
            mMiscData = 1;
            triggerOverlay(static_cast<tOVStateEnum>(0xF));
            break;
        case 8: {
            cBENetworkInterface* network =
                static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(static_cast<eBE_Interface>(7)));
            if (network->getIsNetworkGame()) {
                if (cGameComm::instance) {
                    cGameComm::instance->localDisconnected(false);
                }
                SSXApp->Game->exit(false);
            } else {
                triggerOverlay(static_cast<tOVStateEnum>(0x18));
            }
            break;
        }
        case 2:
            SSXApp->Game->getReplay()->stopAutoReplay();
            mStatus = kOVSTATUS_GOTOMAP;
            break;
        case 5:
            D_004A2708 = 0;
            triggerOverlay(static_cast<tOVStateEnum>(0x17));
            break;
        }
        break;
    case 15:
        if (mMiscData == 0x13) {
            triggerOverlay(static_cast<tOVStateEnum>(0x13));
        } else {
            cBERewardInterface* reward =
                static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(static_cast<eBE_Interface>(0xD)));
            if (reward->getTotalNumUserAwards() > 0 || reward->mLastEventCashReward) {
                triggerOverlay(static_cast<tOVStateEnum>(0x10));
            } else {
                triggerOverlay(static_cast<tOVStateEnum>(getResultsOverlay(gameEvent, heat)));
            }
        }
        break;
    case 16:
        triggerOverlay(static_cast<tOVStateEnum>(getResultsOverlay(gameEvent, heat)));
        break;
    case 8:
    case 9:
    case 20:
    case 21:
        mStatus = kOVSTATUS_EXIT;
        break;
    case 35: // listed so the jump table reaches it, as retail's does
        break;
    case 22:
        switch (mMiscData) {
        case 2:
            SSXApp->Game->getReplay()->stopAutoReplay();
            mStatus = kOVSTATUS_GOTOMAP;
            break;
        case 5:
            D_004A2708 = 0;
            triggerOverlay(static_cast<tOVStateEnum>(0x17));
            break;
        case 8:
            triggerOverlay(static_cast<tOVStateEnum>(0x18));
            break;
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstates", update__15cOVStateManager);
#ifdef SKIP_ASM
void cOVStateManager::update()
{
    cUIEngine* ui = SSXApp->getGame()->getUI();
    cUIState* state = 0;
    if (&ui->mStateStack) {
        state = ui->mStateStack.getCurrentState();
    }
    switch (mStatus) {
    case kOVSTATUS_IDLE:
        break;
    case kOVSTATUS_GOTONEXT:
        gotoNextOverlay();
        break;
    case kOVSTATUS_EXIT:
        mStatus = kOVSTATUS_IDLE;
        SSXApp->Game->getReplay()->stopAutoReplay();
        SSXApp->Game->mCurrentState->overlayDone();
        if (state && SSXApp->Game->mCurrentStateID == 2 && static_cast<cOVState*>(state)->mOVID == 8) {
            cBENetworkInterface* network =
                static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(static_cast<eBE_Interface>(7)));
            if (network->getIsNetworkGame()) {
                ui->mStateStack.purgeNormalStates();
            }
        }
        break;
    case kOVSTATUS_PURGENORMAL:
        mStatus = kOVSTATUS_IDLE;
        removePDATemplate();
        SSXApp->getGame()->getUI()->mStateStack.purgeNormalStates();
        break;
    case kOVSTATUS_GOTOMAP:
        mStatus = kOVSTATUS_IDLE;
        SSXApp->Game->setState(0xE, 2, false);
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstates", addPDATemplate__15cOVStateManager);
#ifdef SKIP_ASM
// Creates the PDA's state on top of the game's UI, if it isn't there yet.
void cOVStateManager::addPDATemplate()
{
    if (mpPDATemplate == 0) {
        cUIEngine* ui = SSXApp->getGame()->getUI();
        mpPDATemplate = new ("PDATemplate", 0x100, 0) cPDATemplate(ui);
        ui->mStateStack.pushExplicit(mpPDATemplate);
    }
}
#endif

INCLUDE_ASM("fe/ovstates", removePDATemplate__15cOVStateManager);
#ifdef SKIP_ASM
void cOVStateManager::removePDATemplate()
{
    if (mpPDATemplate) {
        mpPDATemplate->removeFromList();
        delete mpPDATemplate;
    }
    mpPDATemplate = 0;
}
#endif

INCLUDE_ASM("fe/ovstates", onCreateScreen__18cOVTemplate_Simple);
#ifdef SKIP_ASM
// One option in the overlay menu; the other four are hidden.
void cOVTemplate_Simple::onCreateScreen()
{
    cOVState::onCreateScreen();
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("overlayMenu")));
    menu->mDisableDirSound = 1;
    for (int i = 0; i < 5; i++) {
        char name[0x20];
        sprintf(name, "overlayOpt%d", i);
        cUIThing* option = mpScreen->getObjectByHashName(GetHashValue32(name));
        if (option) {
            if (i <= 0) {
                int id = D_004A2860[i];
                static_cast<cUIText*>(option)->setUnicodeStringByID(GetHashValue32(D_00441D10[id]));
                option->mMiscData = id;
            } else {
                option->setVisible(false);
                option->setStatic(true);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onWidgetMenu__18cOVTemplate_SimpleP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVTemplate_Simple::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value)
{
    return event == 6 ? 0x101 : 0;
}
#endif

INCLUDE_ASM("fe/ovstates", onWidgetEvent__18cOVTemplate_SimpleP8cUIThingUi);
#ifdef SKIP_ASM
void cOVTemplate_Simple::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget != 0 && event == 5) {
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onCreateScreen__18cOVTemplate_Dialog);
#ifdef SKIP_ASM
// Builds the yes/no dialog and picks its question from the dialog type.
void cOVTemplate_Dialog::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("87yndialog"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
    mpScreen->getObjectByHashName(GetHashValue32("yes"))->setMiscData(0);
    mpScreen->getObjectByHashName(GetHashValue32("no"))->setMiscData(1);
    cUIText* title = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title_quit")));
    switch (mDialogType) {
    case 1:
        title->setUnicodeStringByID(GetHashValue32("kT_OVRCMNQuitGame"));
        mpScreen->getObjectByHashName(GetHashValue32("title_quitchallenge"))->setVisible(false);
        break;
    case 0:
        title->setUnicodeStringByID(GetHashValue32("kT_OVRCMNRestartEvent"));
        break;
    case 3:
        title->setUnicodeStringByID(GetHashValue32("kT_OVRCMNQuitChal"));
        break;
    case 2:
        title->setUnicodeStringByID(GetHashValue32("kT_OVRCMNRestartChal"));
        break;
    case 4:
        title->setUnicodeStringByID(GetHashValue32("kT_CMNQuitEventQues"));
        break;
    case 5:
        title->setUnicodeStringByID(GetHashValue32("kT_CMNGiveUp"));
        break;
    case 6:
        title->setUnicodeStringByID(GetHashValue32("kT_CMNSaveBeforeQuit"));
        mpScreen->getObjectByHashName(GetHashValue32("title_quitchallenge"))->setVisible(false);
        break;
    default:
        title->setUnicodeStringByID(GetHashValue32("kT_OVRCMNQuitComp"));
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onWidgetCreate__18cOVTemplate_DialogP8cUIThing);
#ifdef SKIP_ASM
// Selects the second choice of the dialog's menu, or the first for dialog type 6.
void cOVTemplate_Dialog::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->mHashName;
    if (hashName == GetHashValue32("Menu0000")) {
        if (mDialogType == 6) {
            static_cast<cUIMenu*>(widget)->setSelectedByIndex(0);
        } else {
            static_cast<cUIMenu*>(widget)->setSelectedByIndex(1);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onWidgetMenu__18cOVTemplate_DialogP7cUIMenuUiUi);
#ifdef SKIP_ASM
// 57.3%: same result; retail tests event < 10, then event < 8 with movn. See docs/problematic_functions.md.
int cOVTemplate_Dialog::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value)
{
    // Events 8 and 9 are handled (0x100); the others aren't.
    switch (event) {
    case 8:
    case 9:
        return 0x100;
    }
    return 0x101;
}
#endif

INCLUDE_ASM("fe/ovstates", onWidgetEvent__18cOVTemplate_DialogP8cUIThingUi);

INCLUDE_ASM("fe/ovstates", onUpdate__18cOVTemplate_Dialog);
#ifdef SKIP_ASM
// Closes the dialog when the online game's pause or overlay timer has run out.
void cOVTemplate_Dialog::onUpdate()
{
    cOVState::onUpdate();
    if (cGameComm::instance != 0 && cGameComm::instance->isPauseTimeout()) {
        int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
        getEngine()->mStateStack.pop(1);
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onCreateScreen__15cOVState_REPLAY);
#ifdef SKIP_ASM
// Builds the replay overlay. A loaded replay starts on the third menu entry and has no save option.
void cOVState_REPLAY::onCreateScreen()
{
    setHashName(GetHashValue32("64replay"));
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("64replay"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
    mTimeLineHidden = false;
    mShowPopupMenu = false;
    hideObjSafe("ReplayMenuPopup");
    hideObjSafe("showhelp");
    if (mTimeLineHidden) {
        hideObjSafe("hidetimeline");
        showObjSafe("showtimeline");
    } else {
        showObjSafe("hidetimeline");
        hideObjSafe("showtimeline");
    }
    mBottom_y = 245;
    mMinBottom_y = 245;
    mMaxBottom_y = 480;
    mBottom_ydiff = 0;
    setupCameraName();
    if (SSXApp->getGame()->getReplay()->Loaded) {
        mLoaded = true;
    } else {
        mLoaded = false;
    }
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("ReplayMenu")));
    menu->mDisableDirSound = 1;
    if (mLoaded) {
        if (menu) {
            menu->setSelectedByIndex(2);
        }
        cUIThing* save = mpScreen->getObjectByHashName(GetHashValue32("option_savereplay"));
        if (save) {
            save->setVisible(false);
            save->setStatic(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onWidgetCreate__15cOVState_REPLAYP8cUIThing);
#ifdef SKIP_ASM
// Tags the three replay widgets; a loaded replay's first one is also turned off and hidden.
void cOVState_REPLAY::onWidgetCreate(cUIThing* thing)
{
    if (thing->getHashName() == GetHashValue32("option_savereplay")) {
        thing->setMiscData(0);
        if (SSXApp->getGame()->getReplay()->Loaded) {
            thing->setEnabled(false);
            thing->setStatic(true);
            thing->setVisible(false);
        }
    } else if (thing->getHashName() == GetHashValue32("option_exitreplay")) {
        thing->setMiscData(1);
    } else if (thing->getHashName() == GetHashValue32("option_continue")) {
        thing->setMiscData(2);
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onWidgetMenu__15cOVState_REPLAYP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Menu events 2-5 get cUIState::onWidgetMenu's result while the popup menu is up. The PSP build calls it;
// retail has it inlined (it only returns 0x101).
// Same behaviour, 88.5%: only register allocation differs (see docs/problematic_functions.md).
int cOVState_REPLAY::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value)
{
    int result = 0;
    if (mShowPopupMenu) {
        result = (event - 2 > 3) ? 0 : 0x101;
    }
    return result;
}
#endif

INCLUDE_ASM("fe/ovstates", onInputBegin__15cOVState_REPLAYP8cUIInput);

INCLUDE_ASM("fe/ovstates", onUpdate__15cOVState_REPLAY);
#ifdef SKIP_ASM
// Slides the bottom bar between its limits and shows the help text that fits where it stops.
void cOVState_REPLAY::onUpdate()
{
    cOVState::onUpdate();
    mBottom_y += mBottom_ydiff;
    if (mBottom_y <= mMinBottom_y) {
        mBottom_y = mMinBottom_y;
        mBottom_ydiff = 0;
    } else if (mBottom_y >= mMaxBottom_y) {
        mBottom_y = mMaxBottom_y;
        mBottom_ydiff = 0;
    }
    if (mBottom_y == mMinBottom_y) {
        showObjSafe("hidehelp");
        hideObjSafe("showhelp");
    } else if (mBottom_y == mMaxBottom_y) {
        hideObjSafe("hidehelp");
        showObjSafe("showhelp");
    } else {
        hideObjSafe("hidehelp");
        hideObjSafe("showhelp");
    }
    cUIThing* bottom = mpScreen->getObjectByHashName(GetHashValue32("bottom"));
    t3Vector position;
    bottom->getPosition(position);
    position.y = mBottom_y;
    bottom->setPosition(position);
    if (mShowPopupMenu) {
        showObjSafe("ReplayMenuPopup");
    } else {
        hideObjSafe("ReplayMenuPopup");
    }
    if (!mShowPopupMenu) {
        SSXApp->getGame()->getReplay()->updateCameraSelect();
    }
    setupCameraName();
    setupTicker();
}
#endif

INCLUDE_ASM("fe/ovstates", setupCameraName__15cOVState_REPLAY);
#ifdef SKIP_ASM
// Labels the replay camera in use.
void cOVState_REPLAY::setupCameraName()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("camera")));
    if (text != 0) {
        char name[16];
        switch (SSXApp->getGame()->getReplay()->CurrentReplayCamIndex) {
        case 0:
            strcpy(name, "-  Web-cam");
            break;
        case 1:
            strcpy(name, "-  Manual-cam");
            break;
        case 2:
            strcpy(name, "-  Near-cam");
            break;
        case 3:
            strcpy(name, "-  Mid-cam");
            break;
        case 4:
            strcpy(name, "-  Far-cam");
            break;
        case 5:
            strcpy(name, "-  2:00");
            break;
        case 6:
            strcpy(name, "-  10:00");
            break;
        case 7:
            strcpy(name, "-  4:00");
            break;
        case 8:
            strcpy(name, "-  8:00");
            break;
        default:
            sprintf(name, "%d", SSXApp->getGame()->getReplay()->CurrentReplayCamIndex + 1);
            break;
        }
        text->setAsciiString(name);
    }
}
#endif

INCLUDE_ASM("fe/ovstates", setupTicker__15cOVState_REPLAY);
#ifdef SKIP_ASM
// Slides the "percentcomplete" marker along with replay playback.
void cOVState_REPLAY::setupTicker()
{
    cUIThing* ticker = mpScreen->getObjectByHashName(GetHashValue32("percentcomplete"));
    if (ticker != 0) {
        t3Vector pos;
        ticker->getPosition(pos);
        pos.x = SSXApp->getGame()->getReplay()->getPlaybackPercent() * 315.0f + 170.0f;
        ticker->setPosition(pos);
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onRender2D__8cOVState);
#ifdef SKIP_ASM
void cOVState::onRender2D()
{
    cUIState::onRender2D();
}
#endif

INCLUDE_ASM("fe/ovstates", onUpdate__8cOVState);
#ifdef SKIP_ASM
void cOVState::onUpdate()
{
    SSXApp->Game->activatePauseMenu(true);
    cUIState::onUpdate();
}
#endif

