#include "common.h"
#include "bx/hashname.h"
#include "bx/memman.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "visualfx/cutscenetransitionman.h"
#include "fe/ovstates.h"
#include "be/beintscore.h"
#include "be/beintsavefile.h"
#include "fe/ovstatepause.h"
#include "fe/ovtemplatepausemenu.h"
#include "fe/ovstatepreevent.h"
#include "fe/ovstateeventresults.h"
#include "fe/ovstaterewardslist.h"
#include "fe/ovstatereplay.h"
#include "fe/ovstatemission.h"
#include "fe/ovstatelodge.h"
#include "fe/ovstatemapclass.h"
#include "fe/messagecenter.h"
#include "fe/ovstateprofile.h"
#include "fe/ovstateautosave.h"
#include "ui/uistatestack.h"
#include "ui/uiinput.h"
#include "ui/uisound.h"
#include "ui/uipair.h" // gUISoundNull, the silent default sound interface
#include "input/input.h"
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
#include "be/beintmission.h"
#include "ai/ai.h"
#include "ai/player.h"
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

// .sdata
tOVManagerStatus cOVStateManager::mStatus = kOVSTATUS_IDLE;
int cOVStateManager::mMiscData = 0;
bool cOVStateManager::mShowPeakPassOverlay = 0;
int cOVStateManager::mIsPauseDialog = 0;
cPDATemplate* cOVStateManager::mpPDATemplate = 0;

// The overlay menus' option label names, and the labels of a one-option menu (unnamed globals).
extern const char* kOverlayOptionLabelNames[];
// Declared with 2 entries although up to 5 may be indexed (only [0] is read in retail): an object of 8 bytes or
// less is small data, which gives retail's gp-relative access. The real size isn't known.
extern int kSimpleOverlayOptions[2];

// The text getTimeString returns (PSP name: a static of getTimeString there).
extern char strTime[];

INCLUDE_ASM("fe/ovstates", getTimeString__Fi);
#ifdef SKIP_ASM
// A time in seconds as text: minutes and seconds, punctuated for the language option (PSP name).
char* getTimeString(int time)
{
    cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    int minutes = time / 60;
    int seconds = time % 60;
    switch (option->getOptions().iLanguage) {
    case 0:
    case 2:
        sprintf(strTime, "%02.0f:%02.0f", static_cast<float>(minutes), static_cast<float>(seconds));
        break;
    case 1:
    case 3:
        sprintf(strTime, "%02.0f\x27%02.0f\"", static_cast<float>(minutes), static_cast<float>(seconds));
        break;
    }
    return strTime;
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

INCLUDE_ASM("fe/ovstates", onUpdate_HandleIncomingChat__8cOVState);
#ifdef SKIP_ASM
bool cOVState::onUpdate_HandleIncomingChat()
{
    bool added = false;
    cBENetworkInterface* network =
        static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
    if (network->getIsNetworkGame() && mpScreen && cGameComm::mGameComm && cGameComm::mGameComm->mConnected) {
        if (cGameComm::mGameComm->getQueuedChat(mszChatBuff, 0x41)) {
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
            keepScrollPosition(chat, 0x28, 4, lineSize, selected, linesOffset, empty, true);
            chat->setVisible(true);
        }
    }
    return added;
}
#endif

INCLUDE_ASM("fe/ovstates", onWidgetEvent__8cOVStateP8cUIThingUi);
#ifdef SKIP_ASM
// Passes the widget event on to the game's current state.
void cOVState::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    cGame* game = SSXApp->getGame();
    if (game) {
        cGameState* state = game->getCurrentStateInstance();
        if (state) {
            state->onWidgetEvent(pWidget, Event);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstates", triggerTextFade__8cOVStatePcT1);
#ifdef SKIP_ASM
// Plays the named animation once on the named screen object.
void cOVState::triggerTextFade(char* objName, char* animName)
{
    cUIThing* pThing = mpScreen->getObjectByHashName(GetHashValue32(objName));
    if (pThing) {
        cUIAnimation* pAnim = getEngine()->getAnimBank()->getAnimationByHashName(GetHashValue32(animName));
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

INCLUDE_ASM("fe/ovstates", gotoOverlay__15cOVStateManager8eGFState);
#ifdef SKIP_ASM
// Picks the overlay that follows a game-flow state: the pre-event overlays before an event, and the results,
// top times or rewards after one (the PS2's choices differ from the PSP build's). With none, the manager exits.
void cOVStateManager::gotoOverlay(eGFState state)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    int overlay = 0;
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int gameMode = race->getGameMode();
    int heat = SSXApp->getGameManager()->getCurrentHeat();
    int gamePath = race->getGamePath();
    int gameEvent = race->getGameEvent();
    switch (state) {
    case kGFSM_PreEvent:
        mShowPeakPassOverlay = false;
        if (cBESaveInterface::bDoReplay) {
            overlay = 0x11;
        } else if (gameMode == kGAMEMODE_FREERIDE) {
            setStatus(kOVSTATUS_EXIT);
        } else {
            setStatus(kOVSTATUS_IDLE);
            if (gameEvent == kGAMEEVENT_RACE) {
                overlay = 8;
            } else if (gamePath == kGAMEPATH_MULTIPLAYER) {
                overlay = 0x15;
            } else if (static_cast<unsigned int>(gameEvent - 4) <= 7) {
                overlay = 0x14;
            } else {
                overlay = 9;
            }
        }
        break;
    case kGFSM_PostEvent: {
        SSXApp->getBE()->getInterface(kInt_Network);
        if (gameMode == kGAMEMODE_FREERIDE) {
            setStatus(kOVSTATUS_GOTOMAP);
            return;
        }
        setStatus(kOVSTATUS_IDLE);
        cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
        cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
        bool newHighScore = score->mNewTrackHighScoreIndex[0] >= 0 || score->mNewTrackHighScoreIndex[1] >= 0;
        if (newHighScore) {
            if (cBENetworkInterface::networkOpt.bIsNetworkGame) {
                overlay = getResultsOverlay(gameEvent, heat);
            } else {
                mMiscData = 0;
                overlay = 0xF;
            }
        } else {
            if (reward->getTotalNumUserAwards() > 0 || reward->mLastEventCashReward != 0) {
                overlay = 0x10;
            } else {
                overlay = getResultsOverlay(gameEvent, heat);
            }
        }
        // Built up as values: retail tests each event with xori/beqz rather than a range check.
        bool autoReplay = false;
        bool peakEvent = gameEvent == kGAMEEVENT_TIME_PEAK1;
        if (!peakEvent) {
            peakEvent = gameEvent == kGAMEEVENT_TIME_PEAK2;
            if (!peakEvent) {
                peakEvent = gameEvent == kGAMEEVENT_TIME_PEAK3;
                if (!peakEvent) {
                    peakEvent = gameEvent == kGAMEEVENT_POINTS_PEAK1;
                    if (!peakEvent) {
                        peakEvent = gameEvent == kGAMEEVENT_POINTS_PEAK2;
                        if (!peakEvent) {
                            autoReplay = gameEvent != kGAMEEVENT_POINTS_PEAK3;
                        }
                    }
                }
            }
        }
        if (autoReplay) {
            SSXApp->getGame()->getReplay()->startAutoReplay();
        }
        if (cBENetworkInterface::networkOpt.bIsNetworkGame) {
            cGameComm::mGameComm->startOverlayTimeout(600);
        }
        break;
    }
    }
    if (!overlay) {
        setStatus(kOVSTATUS_EXIT);
    } else {
        triggerOverlay(static_cast<tOVStateEnum>(overlay));
    }
}
#endif

INCLUDE_ASM("fe/ovstates", triggerOverlay__15cOVStateManager12tOVStateEnum);
#ifdef SKIP_ASM
// Builds the overlay for the given id (the PS2 ids; each test is separate, as in the PSP build) and pushes it on
// the game UI's state stack.
void cOVStateManager::triggerOverlay(tOVStateEnum state)
{
    cUIEngine* ui = SSXApp->getGame()->getUI();
    cUIState* overlay = 0;
    if (state == kOVSTATE_PAUSE_COMPETE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_COMPETE(ui, state);
    }
    if (state == kOVSTATE_PAUSE_BIGCHAL) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_BIGCHAL(ui, state);
    }
    if (state == kOVSTATE_PAUSE_FREERIDE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_FREERIDE(ui, state);
    }
    if (state == kOVSTATE_PAUSE_SPOKE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_SPOKE(ui, state);
    }
    if (state == kOVSTATE_PAUSE_QUICKPLAY) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_QUICKPLAY(ui, state);
    }
    if (state == kOVSTATE_PAUSE_ONLINE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_ONLINE(ui, state);
    }
    if (state == kOVSTATE_PAUSE_OPTIONS) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_OPTIONS(ui, state);
    }
    if (state == kOVSTATE_HEAT_PREEVENT) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_HEAT_PREEVENT(ui, state);
    }
    if (state == kOVSTATE_Unknown472778) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_FREESTYLE_PREEVENT(ui, state);
    }
    if (state == kOVSTATE_HEAT_STANDINGS) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_HEAT_STANDINGS(ui, state);
    }
    if (state == kOVSTATE_FINAL_STANDINGS) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_FINAL_STANDINGS(ui, state);
    }
    if (state == kOVSTATE_Unknown473E00) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_RACE_FINISHOV(ui, state);
    }
    if (state == kOVSTATE_Unknown473D28) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_BASSSP_QUAL_FINISHOV(ui, state);
    }
    if (state == kOVSTATE_Unknown474B80) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_BASSSP_FINAL_FINISHOV(ui, state);
    }
    if (state == kOVSTATE_TOPTIMES) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_TOPTIMES(ui, state);
    }
    if (state == kOVSTATE_REWARDS) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_REWARDS(ui, state);
    }
    if (state == kOVSTATE_REPLAY) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_REPLAY(ui, state);
    }
    if (state == kOVSTATE_SAVEREPLAY) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_SAVEREPLAY(ui, state);
    }
    if (state == kOVSTATE_SAVEOPTIONS) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_SAVEOPTIONS(ui, state);
    }
    if (state == kOVSTATE_Unknown4725C8) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_RIVAL_PREEVENT(ui, state);
    }
    if (state == kOVSTATE_Unknown4726A0) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_MULTIFREESTYLE_PREEVENT(ui, state);
    }
    if (state == kOVSTATE_Unknown473ED8) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PEAKCHALLENGE_RESULTS(ui, state);
    }
    if (state == kOVSTATE_RESTART) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_RESTART(ui, state);
    }
    if (state == kOVSTATE_QUIT) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_QUIT(ui, state);
    }
    if (state == kOVSTATE_RESTARTCHALLENGE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_RESTARTCHALLENGE(ui, state);
    }
    if (state == kOVSTATE_QUITCHALLENGE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_QUITCHALLENGE(ui, state);
    }
    if (state == kOVSTATE_QUITCOMPETITION) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_QUITCOMPETITION(ui, state);
    }
    if (state == kOVSTATE_GIVEUP) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_GIVEUP(ui, state);
    }
    if (state == kOVSTATE_BIGCHALLENGE_START) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_BIGCHALLENGE_START(ui, state);
    }
    if (state == kOVSTATE_BIGCHALLENGE_FAIL) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_BIGCHALLENGE_FAIL(ui, state);
    }
    if (state == kOVSTATE_ENTERLODGE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_ENTERLODGE(ui, state);
    }
    if (state == kOVSTATE_MAP) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_MAP(ui, state);
    }
    if (state == kOVSTATE_TRANSPORT) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_TRANSPORT(ui, state);
    }
    if (state == kOVSTATE_MESSAGECENTER) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_MESSAGECENTER(ui, state);
    }
    if (state == kOVSTATE_Unknown473C50) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_MULTIPLAYER_STANDINGS(ui, state);
    }
    if (state == kOVSTATE_PROFILE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PROFILE(ui, state, static_cast<tOVStateEnum>(0x2A));
    }
    if (state == kOVSTATE_AUTOSAVE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_AUTOSAVE(ui, state);
    }
    if (state == kOVSTATE_SAVEPROMPT) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_SAVEPROMPT(ui, state);
    }
    if (state == kOVSTATE_PAUSE_ONLINE_ERROR) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_ONLINE_ERROR(ui, state);
    }
    if (state == kOVSTATE_Unknown473248) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_ONLINE_CHAT(ui, state);
    }
    overlay->setMode(cUIState::kPENDINGNEXT);
    ui->getStateStack()->pushSpecial(overlay, false, false);
}
#endif

INCLUDE_ASM("fe/ovstates", pushOverlay__15cOVStateManager12tOVStateEnum);
#ifdef SKIP_ASM
// Builds the overlay for the given id, as triggerOverlay does, and pushes it as a popup of the current state.
void cOVStateManager::pushOverlay(tOVStateEnum state)
{
    cUIState* overlay = 0;
    cUIEngine* ui = SSXApp->getGame()->getUI();
    cUIState* current = ui->getStateStack()->getCurrentState();
    if (state == kOVSTATE_PAUSE_COMPETE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_COMPETE(ui, state);
    }
    if (state == kOVSTATE_PAUSE_BIGCHAL) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_BIGCHAL(ui, state);
    }
    if (state == kOVSTATE_PAUSE_FREERIDE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_FREERIDE(ui, state);
    }
    if (state == kOVSTATE_PAUSE_SPOKE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_SPOKE(ui, state);
    }
    if (state == kOVSTATE_PAUSE_QUICKPLAY) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_QUICKPLAY(ui, state);
    }
    if (state == kOVSTATE_PAUSE_ONLINE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_ONLINE(ui, state);
    }
    if (state == kOVSTATE_PAUSE_OPTIONS) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_OPTIONS(ui, state);
    }
    if (state == kOVSTATE_HEAT_PREEVENT) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_HEAT_PREEVENT(ui, state);
    }
    if (state == kOVSTATE_Unknown472778) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_FREESTYLE_PREEVENT(ui, state);
    }
    if (state == kOVSTATE_HEAT_STANDINGS) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_HEAT_STANDINGS(ui, state);
    }
    if (state == kOVSTATE_FINAL_STANDINGS) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_FINAL_STANDINGS(ui, state);
    }
    if (state == kOVSTATE_Unknown473E00) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_RACE_FINISHOV(ui, state);
    }
    if (state == kOVSTATE_Unknown473D28) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_BASSSP_QUAL_FINISHOV(ui, state);
    }
    if (state == kOVSTATE_Unknown474B80) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_BASSSP_FINAL_FINISHOV(ui, state);
    }
    if (state == kOVSTATE_TOPTIMES) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_TOPTIMES(ui, state);
    }
    if (state == kOVSTATE_REWARDS) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_REWARDS(ui, state);
    }
    if (state == kOVSTATE_REPLAY) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_REPLAY(ui, state);
    }
    if (state == kOVSTATE_SAVEREPLAY) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_SAVEREPLAY(ui, state);
    }
    if (state == kOVSTATE_SAVEOPTIONS) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_SAVEOPTIONS(ui, state);
    }
    if (state == kOVSTATE_Unknown4725C8) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_RIVAL_PREEVENT(ui, state);
    }
    if (state == kOVSTATE_Unknown4726A0) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_MULTIFREESTYLE_PREEVENT(ui, state);
    }
    if (state == kOVSTATE_Unknown473ED8) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PEAKCHALLENGE_RESULTS(ui, state);
    }
    if (state == kOVSTATE_RESTART) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_RESTART(ui, state);
    }
    if (state == kOVSTATE_QUIT) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_QUIT(ui, state);
    }
    if (state == kOVSTATE_RESTARTCHALLENGE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_RESTARTCHALLENGE(ui, state);
    }
    if (state == kOVSTATE_QUITCHALLENGE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_QUITCHALLENGE(ui, state);
    }
    if (state == kOVSTATE_QUITCOMPETITION) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_QUITCOMPETITION(ui, state);
    }
    if (state == kOVSTATE_GIVEUP) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_GIVEUP(ui, state);
    }
    if (state == kOVSTATE_BIGCHALLENGE_START) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_BIGCHALLENGE_START(ui, state);
    }
    if (state == kOVSTATE_BIGCHALLENGE_FAIL) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_BIGCHALLENGE_FAIL(ui, state);
    }
    if (state == kOVSTATE_ENTERLODGE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_ENTERLODGE(ui, state);
    }
    if (state == kOVSTATE_MAP) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_MAP(ui, state);
    }
    if (state == kOVSTATE_TRANSPORT) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_TRANSPORT(ui, state);
    }
    if (state == kOVSTATE_MESSAGECENTER) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_MESSAGECENTER(ui, state);
    }
    if (state == kOVSTATE_Unknown473C50) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_MULTIPLAYER_STANDINGS(ui, state);
    }
    if (state == kOVSTATE_PROFILE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PROFILE(ui, state, static_cast<tOVStateEnum>(0x2A));
    }
    if (state == kOVSTATE_AUTOSAVE) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_AUTOSAVE(ui, state);
    }
    if (state == kOVSTATE_SAVEPROMPT) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_SAVEPROMPT(ui, state);
    }
    if (state == kOVSTATE_PAUSE_ONLINE_ERROR) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_PAUSE_ONLINE_ERROR(ui, state);
    }
    if (state == kOVSTATE_Unknown473248) {
        overlay = new ("cOVStateOverlay", 0, 0) cOVState_ONLINE_CHAT(ui, state);
    }
    overlay->mpParentState = current;
    ui->getStateStack()->pushPopup(overlay);
}
#endif

INCLUDE_ASM("fe/ovstates", openPauseMenu__15cOVStateManager);
#ifdef SKIP_ASM
void cOVStateManager::openPauseMenu()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENetworkInterface* network =
        static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
    if (network->getIsNetworkGame()) {
        if (cGameComm::mGameComm) {
            if (SSXApp->Game && SSXApp->Game->ControllerUnplugged) {
                cGameComm::mGameComm->sendControllerUnpluggedCmd();
            }
            cGameComm::mGameComm->sendPauseCmd(true);
            cGameComm::mGameComm->mPauseTimeout = 0xE10;
            cGameComm::mGameComm->mOverlayTimeout = 0x708;
        }
        triggerOverlay(kOVSTATE_PAUSE_ONLINE);
    } else if (cWScriptMan::TheWScriptMan->isLocalMissionActive()) {
        triggerOverlay(kOVSTATE_PAUSE_BIGCHAL);
    } else if (!race->getGamePath() && (race->getGameMode() ^ 4) != 0) {
        triggerOverlay(kOVSTATE_PAUSE_COMPETE);
    } else if (SSXApp->Game->mCurrentStateID == kGFSM_SectionLoad) {
        triggerOverlay(kOVSTATE_PAUSE_SPOKE);
    } else if (race->getGameMode() == kGAMEMODE_FREERIDE) {
        triggerOverlay(kOVSTATE_PAUSE_FREERIDE);
    } else {
        triggerOverlay(kOVSTATE_PAUSE_QUICKPLAY);
    }
    cOVTemplate_PauseMenu::mSelectedMenuIndex = 0;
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
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    eBEGameMode mode = race->getGameMode();
    eBEGamePath path = race->getGamePath();
    if (mode == kGAMEMODE_RACE || path == kGAMEPATH_MULTIPLAYER) {
        triggerOverlay(kOVSTATE_Unknown473E00);
    } else if ((mode >= 1 && mode <= 3) || mode == kGAMEMODE_PNTSCHALLENGE) {
        triggerOverlay(kOVSTATE_Unknown473D28);
    } else if (mode == kGAMEMODE_FREERIDE) {
        setStatus(kOVSTATUS_EXIT);
    } else {
        triggerOverlay(kOVSTATE_Unknown473E00);
    }
}
#endif

INCLUDE_RODATA("fe/ovstates", D_004719F0);

INCLUDE_RODATA("fe/ovstates", D_00471A00);

INCLUDE_RODATA("fe/ovstates", D_00471A10);

INCLUDE_RODATA("fe/ovstates", D_00471A20);

INCLUDE_RODATA("fe/ovstates", D_00471A30);

INCLUDE_RODATA("fe/ovstates", D_00471A40);

INCLUDE_ASM("fe/ovstates", gotoNextOverlay__15cOVStateManager);
#ifdef SKIP_ASM
void cOVStateManager::gotoNextOverlay()
{
    mStatus = kOVSTATUS_IDLE;
    cOVState* state = static_cast<cOVState*>(SSXApp->Game->getUI()->mStateStack.getCurrentState());
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int gameEvent = race->getGameEvent();
    int heat = SSXApp->getGameManager()->iHeatNum;
    switch (state->mOVID) {
    case kOVSTATE_HEAT_STANDINGS:
    case kOVSTATE_FINAL_STANDINGS:
        switch (mMiscData) {
        case 3:
            SSXApp->Game->getReplay()->stopAutoReplay();
            cUITemplate_MAP::mMapStyle = kMAPSTYLE_BE_SELECTPEAKEVENT;
            triggerOverlay(kOVSTATE_TRANSPORT);
            break;
        case 1:
            SSXApp->Game->getReplay()->stopAutoReplay();
            SSXApp->Game->setState(0xD, 0, true);
            break;
        case 4:
            triggerOverlay(kOVSTATE_Unknown473C50);
            break;
        case 6:
            SSXApp->Game->getReplay()->stopAutoReplay();
            triggerOverlay(kOVSTATE_REPLAY);
            SSXApp->Game->getReplay()->startReplay(0, false, false);
            break;
        case 7:
            mMiscData = 1;
            triggerOverlay(kOVSTATE_TOPTIMES);
            break;
        case 8: {
            cBENetworkInterface* network =
                static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
            if (network->getIsNetworkGame()) {
                if (cGameComm::mGameComm) {
                    cGameComm::mGameComm->localDisconnected(false);
                }
                SSXApp->Game->exit(false);
            } else {
                triggerOverlay(kOVSTATE_QUIT);
            }
            break;
        }
        case 2:
            SSXApp->Game->getReplay()->stopAutoReplay();
            mStatus = kOVSTATUS_GOTOMAP;
            break;
        case 5:
            cOVStateManager::mIsPauseDialog = 0;
            triggerOverlay(kOVSTATE_RESTART);
            break;
        }
        break;
    case kOVSTATE_TOPTIMES:
        if (mMiscData == 0x13) {
            triggerOverlay(kOVSTATE_SAVEOPTIONS);
        } else {
            cBERewardInterface* reward =
                static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
            if (reward->getTotalNumUserAwards() > 0 || reward->mLastEventCashReward) {
                triggerOverlay(kOVSTATE_REWARDS);
            } else {
                triggerOverlay(static_cast<tOVStateEnum>(getResultsOverlay(gameEvent, heat)));
            }
        }
        break;
    case kOVSTATE_REWARDS:
        triggerOverlay(static_cast<tOVStateEnum>(getResultsOverlay(gameEvent, heat)));
        break;
    case kOVSTATE_HEAT_PREEVENT:
    case kOVSTATE_Unknown472778:
    case kOVSTATE_Unknown4725C8:
    case kOVSTATE_Unknown4726A0:
        mStatus = kOVSTATUS_EXIT;
        break;
    case kOVSTATE_Unknown473C50: // listed so the jump table reaches it, as retail's does
        break;
    case kOVSTATE_Unknown473ED8:
        switch (mMiscData) {
        case 2:
            SSXApp->Game->getReplay()->stopAutoReplay();
            mStatus = kOVSTATUS_GOTOMAP;
            break;
        case 5:
            cOVStateManager::mIsPauseDialog = 0;
            triggerOverlay(kOVSTATE_RESTART);
            break;
        case 8:
            triggerOverlay(kOVSTATE_QUIT);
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
        if (state && SSXApp->Game->mCurrentStateID == kGFSM_PreEvent && static_cast<cOVState*>(state)->mOVID == kOVSTATE_HEAT_PREEVENT) {
            cBENetworkInterface* network =
                static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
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
                int id = kSimpleOverlayOptions[i];
                static_cast<cUIText*>(option)->setUnicodeStringByID(GetHashValue32(kOverlayOptionLabelNames[id]));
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
    return event == cUIMenu::kONNEXT ? cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND : 0;
}
#endif

INCLUDE_ASM("fe/ovstates", onWidgetEvent__18cOVTemplate_SimpleP8cUIThingUi);
#ifdef SKIP_ASM
void cOVTemplate_Simple::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget != 0 && event == cUIState::kONNEXT) {
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
    }
}
#endif

INCLUDE_RODATA("fe/ovstates", D_00471AF8);

INCLUDE_RODATA("fe/ovstates", D_00471B08);

INCLUDE_RODATA("fe/ovstates", D_00471B18);

INCLUDE_RODATA("fe/ovstates", D_00471B30);

INCLUDE_RODATA("fe/ovstates", D_00471B48);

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
void cOVTemplate_Dialog::onWidgetCreate(cUIThing* pWidget)
{
    unsigned int hashName = pWidget->mHashName;
    if (hashName == GetHashValue32("Menu0000")) {
        if (mDialogType == 6) {
            static_cast<cUIMenu*>(pWidget)->setSelectedByIndex(0);
        } else {
            static_cast<cUIMenu*>(pWidget)->setSelectedByIndex(1);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onWidgetMenu__18cOVTemplate_DialogP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Events 8 and 9 are handled (0x100); the others get cUIState::onWidgetMenu's result (inline).
int cOVTemplate_Dialog::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    switch (Event) {
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/ovstates", onWidgetEvent__18cOVTemplate_DialogP8cUIThingUi);
#ifdef SKIP_ASM
// Carries out the dialog's answer. Yes (misc data 0) does what the dialog type asks: 0 restarts the event (for
// game events 6-11 it goes back through the front end to a new race), 1 quits to the front end, 2 opens overlay
// 0x1D, 3 quits the local mission, 4 switches to free ride at the start point, 5 makes the rider quit the event
// and 6 opens the profile save. No (misc data 1) closes the dialog, or quits without saving for type 6; back
// closes it unless it is type 6.
void cOVTemplate_Dialog::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    cBE::getBE()->getInterface(kInt_Newrace);
    if (pWidget == 0) {
        return;
    }
    switch (Event) {
    case cUIState::kONNEXT: {
        int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
        switch (pWidget->getMiscData()) {
        case 0:
            mRemovePDA = true;
            switch (mDialogType) {
            case 0: {
                int gameEvent = cBENewRaceInterface::newRace.cGameEvent;
                if (gameEvent >= kGAMEEVENT_TIME_PEAK1 && gameEvent <= kGAMEEVENT_POINTS_PEAK3) {
                    if (cOVStateManager::mIsPauseDialog) {
                        cPauseState::pop();
                        cOVStateManager::setStatus(kOVSTATUS_PURGENORMAL);
                    } else {
                        SSXApp->getGame()->getReplay()->stopAutoReplay();
                        cOVStateManager::setStatus(kOVSTATUS_PURGENORMAL);
                    }
                    int location = kLOCATION_ABC1;
                    if (gameEvent == kGAMEEVENT_TIME_PEAK2 || gameEvent == kGAMEEVENT_POINTS_PEAK2) {
                        location = kLOCATION_DBC2;
                    } else if (gameEvent == kGAMEEVENT_TIME_PEAK3 || gameEvent == kGAMEEVENT_POINTS_PEAK3) {
                        location = kLOCATION_EBC3;
                    }
                    cBENewRaceInterface* race =
                        static_cast<cBENewRaceInterface*>(SSXApp->getBE()->getInterface(kInt_Newrace));
                    cGameModeMan* gameModeMan = SSXApp->getGameManager();
                    cBE::setState(0);
                    race->setGameMode(static_cast<eBEGameMode>(cBENewRaceInterface::newRace.cGameMode));
                    race->setGameEvent(static_cast<eBEGameEvent>(gameEvent));
                    cBENewRaceInterface::mNextLocation = location;
                    race->setLocationID(location);
                    race->submit();
                    gameModeMan->initGameMode(cBENewRaceInterface::newRace.cGameEvent);
                    SSXApp->getGame()->exit(true);
                } else if (cOVStateManager::mIsPauseDialog) {
                    cPauseState::pop();
                    cOVStateManager::setStatus(kOVSTATUS_PURGENORMAL);
                    SSXApp->getGame()->restart();
                } else {
                    SSXApp->getGame()->getReplay()->stopAutoReplay();
                    SSXApp->getGameManager()->restorePreviousHeat();
                    SSXApp->getGame()->setState(kGFSM_NextHeat, 0, true);
                    cOVStateManager::setStatus(kOVSTATUS_PURGENORMAL);
                }
                break;
            }
            case 1: {
                SSXApp->getGame()->getReplay()->stopAutoReplay();
                mRemovePDA = false;
                cBE::getBE()->getInterface(kInt_Option); // the PSP build asserts this and asks it getUseAutoLoad()
                if (cGameComm::mGameComm) {
                    cGameComm::mGameComm->localDisconnected(false);
                }
                bool autoLoad = false; // retail has no getUseAutoLoad() call, so the auto-save branch is dead
                cBENetworkInterface* network =
                    static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
                if (network->getIsNetworkGame()) {
                    autoLoad = false;
                }
                cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
                if (race->getGamePath() != kGAMEPATH_WORLDCIRCUIT) {
                    SSXApp->getGame()->exit(false);
                } else if (autoLoad) {
                    cUIEngine* ui = SSXApp->getGame()->getUI();
                    cOVState_AUTOSAVE* save = new ("Save Profile", 0x100, 0) cOVState_AUTOSAVE(getEngine(), 1);
                    save->setMode(cUIState::kPENDINGNEXT);
                    ui->mStateStack.pushSpecial(save, false, false);
                } else {
                    cOVStateManager::triggerOverlay(kOVSTATE_SAVEPROMPT);
                    cOVStateManager::addPDATemplate();
                }
                break;
            }
            case 2:
                cOVStateManager::triggerOverlay(kOVSTATE_BIGCHALLENGE_START);
                break;
            case 3:
                cPauseState::pop();
                cOVStateManager::setStatus(kOVSTATUS_PURGENORMAL);
                cWScriptMan::TheWScriptMan->quitLocalMission();
                break;
            case 4: {
                SSXApp->getGame()->getReplay()->stopAutoReplay();
                cOVStateManager::setStatus(kOVSTATUS_PURGENORMAL);
                cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
                cBEMissionInterface* missions =
                    static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
                cBE::setState(0);
                race->setGameEvent(kGAMEEVENT_FREERIDE);
                race->setGameMode(kGAMEMODE_FREERIDE);
                race->submit();
                SSXApp->getGameManager()->initGameMode(0xC);
                SSXApp->getGame()->getAI()->initFreeride();
                missions->nextSessionID = 1;
                SSXApp->getGame()->setState(kGFSM_EventStart, 1, false);
                SSXApp->getGame()->partialRestart();
                SSXApp->getGame()->getAI()->getPlayer(0)->putAtStartpoint(1, kPATH_START_Session);
                SSXApp->getGame()->getAI()->getPlayer(0)->cleanupAfterPutAt(true);
                break;
            }
            case 5:
                cPauseState::pop();
                cOVStateManager::setStatus(kOVSTATUS_PURGENORMAL);
                SSXApp->getGame()->getAI()->getPlayer(0)->quitEvent();
                break;
            case 6: {
                mRemovePDA = false;
                cUIEngine* ui = SSXApp->getGame()->getUI();
                cOVState_PROFILE* profile = new ("Save Profile", 0x100, 0)
                    cOVState_PROFILE(getEngine(), mCurrentCtrl, kOVSTATE_QUIT);
                profile->setMode(cUIState::kPENDINGNEXT);
                ui->mStateStack.pushSpecial(profile, false, false);
                break;
            }
            }
            break;
        case 1:
            if (mDialogType != 6) {
                getEngine()->mStateStack.pop(1);
            } else {
                mRemovePDA = true;
                SSXApp->getGame()->exit(false);
            }
            break;
        }
        break;
    }
    case cUIState::kONPREV:
        if (mDialogType != Event) {
            int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
            getEngine()->mStateStack.pop(1);
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onUpdate__13cOVState_QUIT);
#ifdef SKIP_ASM
// Closes the quit dialog when the online game's pause or overlay timer has run out.
void cOVState_QUIT::onUpdate()
{
    cOVState::onUpdate();
    if (cGameComm::mGameComm != 0 && cGameComm::mGameComm->isPauseTimeout()) {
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
void cOVState_REPLAY::onWidgetCreate(cUIThing* pWidget)
{
    if (pWidget->getHashName() == GetHashValue32("option_savereplay")) {
        pWidget->setMiscData(0);
        if (SSXApp->getGame()->getReplay()->Loaded) {
            pWidget->setEnabled(false);
            pWidget->setStatic(true);
            pWidget->setVisible(false);
        }
    } else if (pWidget->getHashName() == GetHashValue32("option_exitreplay")) {
        pWidget->setMiscData(1);
    } else if (pWidget->getHashName() == GetHashValue32("option_continue")) {
        pWidget->setMiscData(2);
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onWidgetMenu__15cOVState_REPLAYP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Menu events 2-5 get cUIState::onWidgetMenu's result while the popup menu is up. The PSP build calls it;
// retail has it inlined (it only returns 0x101).
int cOVState_REPLAY::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    if (mShowPopupMenu) {
        if (Event >= 2 && Event <= 5) {
            return defaultWidgetMenuResult();
        }
    }
    return cUIThing::kDONOTHING;
}
#endif

INCLUDE_ASM("fe/ovstates", onInputBegin__15cOVState_REPLAYP8cUIInput);
#ifdef SKIP_ASM
// Replay input before the menu sees it; input from a pad other than the replay's is swallowed. With the popup
// menu closed: menu up/down slide the bottom bar (a sound when it starts from an end or turns round), the time
// line button shows or hides the time line, and Start opens the popup menu. With it open, Cross runs the selected
// entry (0 save the replay, 1 exit, 2 continue) and Triangle closes it. A loaded replay's menu can't reach the
// (hidden) save entry. Returns true when handled here, false while the menu is open, else the replay's input.
bool cOVState_REPLAY::onInputBegin(cUIInput* pInput)
{
    cUISoundInterface* sound = &gUISoundNull;
    cUISoundInterface* engineSound = getEngine()->mpSound;
    if (engineSound) {
        sound = engineSound;
    }
    if (pInput->getPadNum() != SSXApp->getGame()->getReplay()->PadNum) {
        return true;
    }
    if (!mShowPopupMenu && SSXApp->getInput(pInput->getPadNum())->getState(kIS_ReplayMenuUp)) {
        if (mBottom_y == mMaxBottom_y || mBottom_ydiff == 4) {
            sound->playSound(2);
        }
        mBottom_ydiff = -4;
        return true;
    }
    if (!mShowPopupMenu && SSXApp->getInput(pInput->getPadNum())->getState(kIS_ReplayMenuDown)) {
        if (mBottom_y == mMinBottom_y || mBottom_ydiff == -4) {
            sound->playSound(2);
        }
        mBottom_ydiff = 4;
        return true;
    }
    if (pInput->isStart() && !mShowPopupMenu) {
        sound->playSound(6);
        cPauseState::push(kPauseState_Menu);
        mShowPopupMenu = true;
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("ReplayMenu")));
        menu->mDisableDirSound = false;
        return true;
    }
    if (mShowPopupMenu && pInput->isNext()) {
        sound->playSound(6);
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("ReplayMenu")));
        switch (menu->getSelected()->getMiscData()) {
        case 0:
            SSXApp->getGame()->getReplay()->stopReplay();
            cOVStateManager::triggerOverlay(kOVSTATE_SAVEREPLAY);
            cPauseState::pop();
            break;
        case 1: {
            getEngine()->mStateStack.pop(1);
            unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
            SSXApp->getGame()->getReplay()->stopReplay();
            if (!mLoaded) {
                SSXApp->getGame()->getReplay()->startAutoReplay();
            }
            if (SSXApp->getGame()->getReplay()->Loaded) {
                SSXApp->getGame()->exit(false);
            }
            cPauseState::pop();
            break;
        }
        case 2:
            mShowPopupMenu = false;
            cPauseState::pop();
            break;
        }
        return true;
    }
    if (mShowPopupMenu && pInput->isPrevious()) {
        sound->playSound(3);
        cPauseState::pop();
        mShowPopupMenu = false;
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("ReplayMenu")));
        menu->mDisableDirSound = true;
        return true;
    }
    if (!mShowPopupMenu && SSXApp->getInput(pInput->getPadNum())->getState(kIS_ReplayTimeLine)) {
        sound->playSound(6);
        mTimeLineHidden = !mTimeLineHidden;
        if (mTimeLineHidden) {
            hideObjSafe("top");
            hideObjSafe("hidetimeline");
            showObjSafe("showtimeline");
        } else {
            showObjSafe("top");
            showObjSafe("hidetimeline");
            hideObjSafe("showtimeline");
        }
        return true;
    }
    if (pInput->isUp()) {
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("ReplayMenu")));
        if (menu && mLoaded && menu->mScrollItemCurrent == 1) {
            return true;
        }
    } else if (pInput->isDown()) {
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("ReplayMenu")));
        if (menu && mLoaded && menu->mScrollItemCurrent == 2) {
            return true;
        }
    }
    if (mShowPopupMenu) {
        return false;
    }
    return SSXApp->getGame()->getReplay()->updateInput(false);
}
#endif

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
    position.Vector.Y = mBottom_y;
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

INCLUDE_RODATA("fe/ovstates", D_00471BA0);

INCLUDE_RODATA("fe/ovstates", D_00471BB0);

INCLUDE_RODATA("fe/ovstates", D_00471BC0);

INCLUDE_RODATA("fe/ovstates", D_00471BD0);

INCLUDE_RODATA("fe/ovstates", D_00471BE0);

INCLUDE_RODATA("fe/ovstates", D_00471BF0);

INCLUDE_RODATA("fe/ovstates", D_00471C08);

INCLUDE_RODATA("fe/ovstates", D_00471C20);

INCLUDE_RODATA("fe/ovstates", D_00471C30);

INCLUDE_RODATA("fe/ovstates", D_00471C40);

INCLUDE_RODATA("fe/ovstates", D_00471C50);

INCLUDE_RODATA("fe/ovstates", D_00471C60);

INCLUDE_RODATA("fe/ovstates", D_00471C70);

INCLUDE_RODATA("fe/ovstates", D_00471C80);

INCLUDE_RODATA("fe/ovstates", D_00471C90);

INCLUDE_ASM("fe/ovstates", setupCameraName__15cOVState_REPLAY);
#ifdef SKIP_ASM
// Labels the replay camera in use.
void cOVState_REPLAY::setupCameraName()
{
    cUIText* pText = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("camera")));
    if (pText != 0) {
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
        pText->setAsciiString(name);
    }
}
#endif

INCLUDE_ASM("fe/ovstates", setupTicker__15cOVState_REPLAY);
#ifdef SKIP_ASM
// Slides the "percentcomplete" marker along with replay playback.
void cOVState_REPLAY::setupTicker()
{
    cUIThing* pThing = mpScreen->getObjectByHashName(GetHashValue32("percentcomplete"));
    if (pThing != 0) {
        t3Vector pos;
        pThing->getPosition(pos);
        pos.Vector.X = SSXApp->getGame()->getReplay()->getPlaybackPercent() * 315.0f + 170.0f;
        pThing->setPosition(pos);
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

INCLUDE_RODATA("fe/ovstates", D_00471CC8);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
const char* kOverlayOptionLabelNames[] = {"kT_CMNContinue", "kT_OVRCMNextHeat", "kT_OVRCMNGoToMap", "kT_OVRCMNNextevnt", "kT_CMNContinue", "kT_BTNRestart", "kT_BTNReplay", "kT_BTNRecords", "kT_BTNQuit", 0};
#endif
