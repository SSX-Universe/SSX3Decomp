#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "replay/frameptr.h"
#include "main/ssxapp.h"
#include "scripter/ssxscriptengine.h"
#include "replay/replay.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "main/bxloadindicator.h"
#include "network/gamecomm.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "be/beintreward.h"
#include "camera/camera.h"
#include "camera/cameracontroller.h"
#include "main/gamemodeman.h"
#include "ai/ai.h"
#include "wscript/wscriptman.h"
#include "be/beintaggression.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "be/belibrary.h"
#include "be/beintnetwork.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "bx/hashname.h"
#include "main/sectionman.h"
#include "eamath.h"
#include "ui/uistate.h"
#include "ai/player.h"
#include "visualfx/transitionman.h"
#include "be/beintmission.h"
#include "visualfx/transitions.h"
#include "fe/ovstates.h"
#include "visualfx/cutscenetransitionman.h"
#include "fe/ovstatemap.h"

INCLUDE_ASM("main/gamestate", gotoNextState__10cGameState);
#ifdef SKIP_ASM

void cGameState::gotoNextState()
{
    if (mNextState != kGFSM_Null) {
        mpGame->setState(mNextState, mStartupFlag, false);
    }
}
#endif

INCLUDE_ASM("main/gamestate", preloadNextState__10cGameStatei);
#ifdef SKIP_ASM
void cGameState::preloadNextState(int nextState)
{
    mpGame->setPreloadState(nextState);
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__10cGameStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGameState::writeToReplayFrame(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<const char*>(&mNextState), sizeof(mNextState));
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__10cGameStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGameState::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&mNextState), sizeof(mNextState));
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__11cGFEndStatei);
#ifdef SKIP_ASM
void cGFEndState::gainFocus(int startupFlag)
{
    mpGame->setState(kGFSM_TrackStart, 0, false);
}
#endif

INCLUDE_ASM("main/gamestate", loseFocus__11cGFEndState);
#ifdef SKIP_ASM
void cGFEndState::loseFocus() {}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__11cGFEndStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEndState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__11cGFEndStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEndState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__15cGFEndWaitStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEndWaitState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__15cGFEndWaitStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEndWaitState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", __18cGFFinishlineState);
#ifdef SKIP_ASM
cGFFinishlineState::cGFFinishlineState()
{
    mNextState = kGFSM_PostEvent;
    mSubState = 2;
    mShowEventResultsDelay = 0;
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__18cGFFinishlineStatei);
#ifdef SKIP_ASM
void cGFFinishlineState::gainFocus(int startupFlag)
{
    mpGame->getReplay()->endReplay();
    mpGame->getUI()->getStateStack()->purgeNormalStates();
    ScriptEngine->ResetNISList(keNISList_Main);
    mSubState = 0;
    mShowEventResultsDelay = 180;
    SSXApp->getGame()->getLoadIndicator()->Show(cBXLoadIndicator::keLoadIndicator_FinishLine);
    if (cGameComm::mGameComm) {
        cGameComm::mGameComm->finishLine();
    }
}
#endif

INCLUDE_ASM("main/gamestate", update__18cGFFinishlineState);
#ifdef SKIP_ASM
// Shows the finish overlay after its delay, waits for the players to stop, then plays the end-of-event sequence
// and hides the overlay's results once it has loaded.
void cGFFinishlineState::update()
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (mShowEventResultsDelay != 0 && --mShowEventResultsDelay == 0) {
        if (!SSXApp->getGame()->getReplay()->isPlayback()) {
            cOVStateManager::triggerFinishOverlay();
            if (mSubState != 2) {
                cUIState* overlay = SSXApp->getGame()->getUI()->getStateStack()->findState(GetHashValue32("finishov"));
                if (overlay != 0) {
                    overlay->handleEvent(0, 0);
                }
            }
        }
    }
    switch (mSubState) {
    case 0: {
        cAI* pAI = SSXApp->getGame()->getAI();
        int numPlayers = pAI->getNumPlayers();
        cGameModeMan* pGameModeManager = SSXApp->getGameManager();
        if (!cGameModeMan::bDidNotFinish[0]) {
            for (int currPlayer = 0; currPlayer < numPlayers; currPlayer++) {
                static const float kVelocityStopThresholdCPS = kph2cps(10.0f);
                if (~pAI->getPlayer(currPlayer)->getVelocity() > kVelocityStopThresholdCPS) {
                    return;
                }
            }
        }
        bool isEvent = newRace->getGameMode() != kGAMEMODE_FREERIDE;
        bool waitForResults = isEvent && pGameModeManager->bIsLastHeat && !pGameModeManager->bAreResultsLocked;
        if (waitForResults) {
            return;
        }
        ScriptEngine->ResetNISList(keNISList_Main);
        ScriptEngine->AppendEndEventSequence();
        ScriptEngine->ReadyNISList(keNISList_Main);
        if (ScriptEngine->GetNISListLength(keNISList_Main) > 0) {
            mNextState = kGFSM_Podium;
        }
        if (newRace->getGameMode() == kGAMEMODE_RACE) {
            cBEAggressionInterface::getThis()->regressAggression();
        }
        mSubState = 1;
        break;
    }
    case 1: {
        if (ScriptEngine->GetNISListState(keNISList_Main) == keNISListState_Loading) {
            return;
        }
        cUIState* overlay = SSXApp->getGame()->getUI()->getStateStack()->findState(GetHashValue32("finishov"));
        if (overlay != 0) {
            overlay->handleEvent(1, 0);
        }
        SSXApp->getGame()->getLoadIndicator()->Hide(cBXLoadIndicator::keLoadIndicator_FinishLine);
        mSubState = 2;
        break;
    }
    case 2:
        if (newRace->getGamePath() == kGAMEPATH_WORLDCIRCUIT
            && newRace->getGameMode() == kGAMEMODE_FREERIDE) {
            gotoNextState();
        }
        break;
    }
}
#endif

INCLUDE_ASM("main/gamestate", loseFocus__18cGFFinishlineState);
#ifdef SKIP_ASM
// Switches every view's chase camera to its post-race mode and starts the main NIS list.
void cGFFinishlineState::loseFocus()
{
    int numViews = SSXApp->getGame()->getViewMan()->getNumView();
    for (int i = 0; i < numViews; i++) {
        SSXApp->getGame()->getViewMan()->getView(i)->ChaseController->switchCamera_EndPostRace();
    }
    mSubState = 2;
    ScriptEngine->PlayNISList(keNISList_Main, true, false);
    ScriptEngine->DisallowNISListSkip(1);
    mNextState = kGFSM_PostEvent;
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__18cGFFinishlineStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFFinishlineState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&mSubState), sizeof(mSubState));
    data->write(reinterpret_cast<const char*>(&mShowEventResultsDelay), sizeof(mShowEventResultsDelay));
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__18cGFFinishlineStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFFinishlineState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(&mSubState), sizeof(mSubState));
    data->read(reinterpret_cast<char*>(&mShowEventResultsDelay), sizeof(mShowEventResultsDelay));
}
#endif

INCLUDE_ASM("main/gamestate", __18cGFEventStartState);
#ifdef SKIP_ASM
cGFEventStartState::cGFEventStartState()
{
    mNextState = kGFSM_PreEvent;
    mSubState = keEventStartSubState_Complete;
    mPurgeCPURiders = false;
    mHasTransitionNIS = false;
    mOverlayDone = false;
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__18cGFEventStartStatei);
#ifdef SKIP_ASM
// Sets up the event: the computer riders' characters, then (startup 2) the start sequence for a restart, or
// (startup 1) the normal one unless the event is a halfpipe.
void cGFEventStartState::gainFocus(int startupFlag)
{
    int i = 0;
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    mpGame->getAI()->setAIState(AIS_PreRace);
    SSXApp->getGame()->getLoadIndicator()->Hide(cBXLoadIndicator::keLoadIndicator_Section);
    cBE::setState(0);
    cGameModeMan* gameMode = SSXApp->GameModeMan;
    mpGame->getReplay()->reset();
    int numAI = gameMode->iNumberAI - gameMode->iSimAI;
    int first = mpGame->getAI()->NumberOfPlayersAllocated;
    race->setNumberAI(numAI);
    race->submit();
    for (; i < numAI; i++) {
        players->setRiderCharID(i + first, gameMode->iCharacters[i + first]);
        players->setRiderCheatCharID(i + first, gameMode->iCheatCharacters[i + first]);
    }
    players->submit();
    switch (startupFlag) {
    case keStartUpFlag_QuickEvent:
        break;
    case keStartUpFlag_Restart:
        ScriptEngine->ResetNISList(keNISList_Main);
        ScriptEngine->AppendStartSequence(keNISStartSituation_RestartEvent);
        ScriptEngine->ReadyNISList(keNISList_Main);
        break;
    case keStartUpFlag_WCEventEntry: {
        bool halfpipe = race->getGameMode() == kGAMEMODE_FREERIDE;
        if (!halfpipe) {
            ScriptEngine->ResetNISList(keNISList_Main);
            ScriptEngine->AppendStartSequence(keNISStartSituation_InitEvent);
            ScriptEngine->ReadyNISList(keNISList_Main);
        }
        break;
    }
    }
    mSubState = keEventStartSubState_WaitNISTransition;
}
#endif

INCLUDE_RODATA("main/gamestate", D_0047C010);

INCLUDE_ASM("main/gamestate", update__18cGFEventStartState);
#ifdef SKIP_ASM
// Sets up an event behind the loading indicator: readies it, picks the ranking, loads the riders, then waits
// for the start NIS before moving on.
void cGFEventStartState::update()
{
    if (mSubState < keEventStartSubState_WaitNIS) {
        SSXApp->getGame()->getLoadIndicator()->Show(cBXLoadIndicator::keLoadIndicator_Event);
        if (ScriptEngine->GetNISListPlayState(keNISList_Main) == keNISListStatePlay_GoingToNext) {
            ScriptEngine->PauseNISList(keNISList_Main, true);
        }
    } else {
        if (ScriptEngine->GetNISListPlayState(keNISList_Main) == keNISListStatePlay_Paused) {
            ScriptEngine->PauseNISList(keNISList_Main, false);
        }
        SSXApp->getGame()->getLoadIndicator()->Hide(cBXLoadIndicator::keLoadIndicator_Event);
    }
    switch (mSubState) {
    case keEventStartSubState_WaitNISTransition:
        if (!ScriptEngine->IsActiveNISInTransition()) {
            mSubState = keEventStartSubState_SetupEvent;
        }
        break;
    case keEventStartSubState_SetupEvent: {
        cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        ReadyEvent();
        int gameMode = newRace->getGameMode();
        int gamePath = newRace->getGamePath();
        int gameEvent = newRace->getGameEvent();
        if (gameMode == kGAMEMODE_FREERIDE || (gameMode == kGAMEMODE_TIMECHALLENGE && gameEvent != kGAMEEVENT_RIVALTIME)
            || (gameMode == kGAMEMODE_PNTSCHALLENGE && gameEvent != kGAMEEVENT_RIVALPOINTS)) {
            mpGame->getAI()->prepareToPurgeComputerRiders();
            mpGame->getAI()->prepareToPurgeComputerActors();
            mPurgeCPURiders = true;
        } else if (gamePath == kGAMEPATH_WORLDCIRCUIT) {
            mpGame->getAI()->initAIRiders();
            if (mpGame->getAI()->NumberOfComputersAllocated == 0) {
                if (gameMode == kGAMEMODE_RACE) {
                    mpGame->getAI()->initAIActors(0);
                } else {
                    mpGame->getAI()->initAIActors(2);
                }
            }
            mpGame->getAI()->ComputerActorsActive = false;
        }
        mpGame->getAI()->setRaceRankType(AI_RR_None);
        if (gameMode == kGAMEMODE_TIMECHALLENGE || gameMode == kGAMEMODE_RACE) {
            mpGame->getAI()->setRaceRankType(AI_RR_DistToFinish);
        } else if (gameMode != kGAMEMODE_FREERIDE) {
            mpGame->getAI()->setRaceRankType(AI_RR_TotalPoints);
        }
        mSubState = keEventStartSubState_WaitLoading;
        break;
    }
    case keEventStartSubState_WaitLoading:
        if (!mpGame->getAI()->isAILoadedAndReady()) {
            mpGame->getAI()->loadRiders();
            return;
        }
        mSubState = keEventStartSubState_WaitNIS;
        break;
    case keEventStartSubState_WaitNIS: {
        if (ScriptEngine->GetNISListPlayState(keNISList_AuxTransition) != keNISListStatePlay_Stopped) {
            return;
        }
        if (mpGame->getAI()->NumberOfActorsAllocated > 0) {
            mpGame->getAI()->ComputerActorsActive = true;
        }
        if (mpGame->getAI()->NumberOfComputersAllocated > 0) {
            mpGame->getAI()->ComputerRidersActive = true;
        }
        if (ScriptEngine->GetNISListState(keNISList_Main) == keNISListState_Ready) {
            ScriptEngine->PlayNISList(keNISList_Main, mHasTransitionNIS == false, true);
            return;
        }
        int playState = ScriptEngine->GetNISListPlayState(keNISList_Main);
        int category = ScriptEngine->GetNISListScriptCategory(keNISList_Main, 0);
        bool playing = playState != keNISListStatePlay_Stopped && category != keSSXScriptCategory_wcracestartframe;
        if (playing) {
            return;
        }
        cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (newRace->getGameMode() != kGAMEMODE_FREERIDE) {
            mpGame->getAI()->resolveRace();
            if (mpGame->getAI()->NumberOfComputersAllocated > 0) {
                mpGame->getAI()->ComputerRidersActive = true;
            }
        }
        if (mPurgeCPURiders) {
            if (!mpGame->getAI()->isReadyToPurgeComputerRiders()) {
                break;
            }
            if (!mpGame->getAI()->isReadyToPurgeComputerActors()) {
                break;
            }
            mpGame->getAI()->cleanupAfterRace();
            mpGame->getAI()->cleanupActors();
            mPurgeCPURiders = false;
        }
        mSubState = keEventStartSubState_Complete;
        gotoNextState();
        break;
    }
    case keEventStartSubState_Complete:
        break;
    }
}
#endif

INCLUDE_ASM("main/gamestate", loseFocus__18cGFEventStartState);
#ifdef SKIP_ASM
// Starts the event proper: the AI riders (races) or freeride, how riders are ranked, the missions, and the
// aggression regression on the world circuit; in one view the other stream focus is switched off.
void cGFEventStartState::loseFocus()
{
    ScriptEngine->ResetNISList(keNISList_AuxTransition);
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    eBEGameMode mode = race->getGameMode();
    if (mode == kGAMEMODE_RACE) {
        mpGame->getAI()->initAIRiders();
        mpGame->getAI()->resolveRace();
    } else {
        mpGame->getAI()->initFreeride();
        mpGame->getReplay()->startRace();
    }
    if (mode != kGAMEMODE_FREERIDE) {
        mpGame->getAI()->restart(AIS_PreRace);
        mpGame->getAI()->ComputerRidersActive = true;
    }
    mpGame->getAI()->setRaceRankType(AI_RR_None);
    if (mode == kGAMEMODE_TIMECHALLENGE || mode == kGAMEMODE_RACE) {
        mpGame->getAI()->setRaceRankType(AI_RR_DistToFinish);
    } else if (mode != kGAMEMODE_FREERIDE) {
        mpGame->getAI()->setRaceRankType(AI_RR_TotalPoints);
    }
    cWScriptMan::TheWScriptMan->purgeMissions();
    cWScriptMan::TheWScriptMan->setupMissions();
    mpGame->getAI()->ComputerActorsActive = false;
    mpGame->getAI()->setAIState(AIS_PreRace);
    cBE::setState(1);
    mpGame->getAI()->updateAnimation();
    if (cBENewRaceInterface::newRace.cGamePath != kGAMEPATH_WORLDCIRCUIT) {
        cBEAggressionInterface::getThis()->regressAggression();
    }
    mHasTransitionNIS = false;
    cGameViewMan* views = SSXApp->getGame()->getViewMan();
    if (views->getNumView() == 1) {
        SSXApp->getGame()->getWorld()->enableStreamFocus(
            static_cast<eStreamFocusID>(static_cast<int>(views->getView(0)->StreamFocusID == kStreamFocus_0)), false);
    }
}
#endif

INCLUDE_ASM("main/gamestate", ReadyEvent__18cGFEventStartState);
#ifdef SKIP_ASM
// Starts the transition NIS list if the script engine is waiting on it, then the main one.
void cGFEventStartState::ReadyEvent()
{
    bool waiting = ScriptEngine->mPlayingNISList == keNISList_Num;
    if (waiting) {
        ScriptEngine->PlayNISList(keNISList_AuxTransition, true, true);
    }
    waiting = ScriptEngine->mPlayingNISList == keNISList_Num;
    if (waiting) {
        ScriptEngine->PlayNISList(keNISList_Main, true, true);
    }
    mHasTransitionNIS = false;
    if (ScriptEngine->mPlayingNISList == keNISList_AuxTransition) {
        mHasTransitionNIS = true;
    }
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__18cGFEventStartStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEventStartState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&mPurgeCPURiders), sizeof(mPurgeCPURiders));
    data->write(reinterpret_cast<const char*>(&mHasTransitionNIS), sizeof(mHasTransitionNIS));
    data->write(reinterpret_cast<const char*>(&mSubState), sizeof(mSubState));
    data->write(reinterpret_cast<const char*>(&mOverlayDone), sizeof(mOverlayDone));
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__18cGFEventStartStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEventStartState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(&mPurgeCPURiders), sizeof(mPurgeCPURiders));
    data->read(reinterpret_cast<char*>(&mHasTransitionNIS), sizeof(mHasTransitionNIS));
    data->read(reinterpret_cast<char*>(&mSubState), sizeof(mSubState));
    data->read(reinterpret_cast<char*>(&mOverlayDone), sizeof(mOverlayDone));
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__12cGFGateStatei);
#ifdef SKIP_ASM

// Sets up the race at the start gate, then counts it down (some game modes skip the countdown).
void cGFGateState::gainFocus(int)
{
    mpGame->getAI()->ComputerActorsActive = false;
    if (cGameComm::mGameComm != 0) {
        cGameComm::mGameComm->gameStartGate();
    }
    cBE::setState(0);
    SSXApp->getBE()->getInterface(kInt_Network);
    if (cBENetworkInterface::networkOpt.bIsNetworkGame) {
        mpGame->resetWorld();
    }
    mpGame->getReplay()->reset();
    mpGame->getReplay()->startRace();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    eBEGameMode mode = race->getGameMode();
    if (mode == kGAMEMODE_FREERIDE || mode == kGAMEMODE_TIMECHALLENGE || mode == kGAMEMODE_PNTSCHALLENGE) {
        gotoNextState();
    } else {
        mpGame->getAI()->setAIState(AIS_Countdown);
        cAudioInterface::bxAudio()->CountdownStart();
        cAudioInterface::bxAudio()->CountdownBeep(3);
        runScript(GetHashValue32("StartlightBegin"));
        mpGame->getUI()->getStateStack()->purgeNormalStates();
    }
}
#endif

INCLUDE_ASM("main/gamestate", runScript__12cGFGateStateUi);
#ifdef SKIP_ASM
void cGFGateState::runScript(unsigned int HashID)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cSectionMan* sectionMan = SSXApp->getGame()->getSectionMan();
    int section = sectionMan->getWorldSectionIDFromBELocationID(race->getLocation()->locationID);
    if (cWScriptMan::TheWScriptMan->isFunc(section, HashID)) {
        cWScriptMan::TheWScriptMan->runFunc(section, HashID);
    }
}
#endif

INCLUDE_ASM("main/gamestate", update__12cGFGateState);
#ifdef SKIP_ASM
void cGFGateState::update()
{
    if (mpGame->getReplay()->isPauseAI()) {
        return;
    }
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGameMode() != kGAMEMODE_FREERIDE) {
        if (mpGame->getAI()->getCountdownTicksLeft() <= 0) {
            runScript(GetHashValue32("StartgateOpen"));
            cUIState* hud = mpGame->getUI()->getStateStack()->findState(GetHashValue32("hud"));
            if (hud != 0) {
                hud->handleEvent(6, 0);
            }
            cAudioInterface::bxAudio()->CountdownGateDrop();
            cAudioInterface::bxAudio()->func_0028C8C0(120);
            gotoNextState();
        }
        float seconds = mpGame->getAI()->getCountdownTicksLeft() / 60;
        if (mpGame->getAI()->getCountdownTicksLeft() % 60 == 0) {
            cAudioInterface::bxAudio()->CountdownBeep(static_cast<int>(EA::Math::fFloor(seconds)));
        }
    }
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__12cGFGateStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFGateState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__12cGFGateStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFGateState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__14cGFRidingStatei);
#ifdef SKIP_ASM
void cGFRidingState::gainFocus(int startupFlag)
{
    mpGame->getAI()->setAIState(AIS_Race);
    if (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGameMode()
        != kGAMEMODE_FREERIDE) {
        mpGame->getAI()->ComputerRidersActive = true;
        mpGame->getAI()->ComputerActorsActive = false;
    }
    cBE::setState(1);
    tReplayState state = mpGame->getReplay()->State;
    bool playingBack = state != kGameRecording && state < kPreRace;
    if (!playingBack) {
        mpGame->getUI()->getStateStack()->purgeNormalStates();
    }
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__14cGFRidingStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFRidingState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__14cGFRidingStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFRidingState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", __18cGFTrackStartState);
#ifdef SKIP_ASM
cGFTrackStartState::cGFTrackStartState()
{
    mNextState = kGFSM_Riding;
    mPreLoadState = 5;
    mPlayFirstTimeBCVideo = false;
    mPreLoadTicks = 0;
    mCheckTransportEnd = false;
}
#endif

INCLUDE_ASM("main/gamestate", preloadInit__18cGFTrackStartState);
#ifdef SKIP_ASM
// Starts loading the track's scripts and readies the computer riders to be purged. On the world circuit, the
// first visit to one of the three big challenge peaks (locations 14-16) plays the first-time video instead of a
// start sequence.
void cGFTrackStartState::preloadInit()
{
    mPreLoadTicks = 0;
    mpGame->getReplay()->reset();
    ScriptEngine->ResetNISList(keNISList_Main);
    ScriptEngine->PurgeTrack();
    ScriptEngine->AsyncLoadTrack();
    cBE::getBE()->getInterface(kInt_Newrace);
    mPlayFirstTimeBCVideo = false;
    char path = cBENewRaceInterface::newRace.cGamePath;
    mpGame->getAI()->prepareToPurgeComputerRiders();
    mpGame->getAI()->prepareToPurgeComputerActors();
    if (path == kGAMEPATH_WORLDCIRCUIT) {
        eBELocationID location = SSXApp->getGame()->getSectionMan()->mBELocationID;
        if (static_cast<unsigned int>(location - 14) < 3) {
            cBENewPlayerInterface* players =
                static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
            if (players->isFirstTimeOnTrack(mpGame->getAI()->getPlayer(0)->getAIIndex(), location)) {
                cSSXAudio* audio = cAudioInterface::bxAudio();
                audio->mFirstTimeOnPeak = 0;
                audio->Unknown578C = 1;
                audio->Unknown6254 = 1;
                mPlayFirstTimeBCVideo = true;
            }
        }
    } else {
        ScriptEngine->AppendStartSequence(keNISStartSituation_InitEvent);
    }
    mPreLoadState = 0;
}
#endif

INCLUDE_RODATA("main/gamestate", D_0047C038);

INCLUDE_RODATA("main/gamestate", D_0047C048);

INCLUDE_ASM("main/gamestate", preloadUpdate__18cGFTrackStartState);
#ifdef SKIP_ASM
// True while a NIS list is still loading (state 1).
static inline int isListLoading(int state)
{
    return state == keNISListState_Loading;
}

// Preloads a track in steps: queues the arrival sequences once the track has loaded, waits for the NIS lists,
// swaps the computer riders for the next event's, loads them and resolves the race.
// 98.96%: ScriptEngine loads before the video category constant 31. See docs/problematic_functions.md.
void cGFTrackStartState::preloadUpdate()
{
    mPreLoadTicks++;
    switch (mPreLoadState) {
    case 0: {
        if (!ScriptEngine->IsLoadTrackComplete()) {
            break;
        }
        ScriptEngine->ReadyNISList(keNISList_Main);
        cSectionMan* sections = SSXApp->getGame()->getSectionMan();
        int location = sections->mBELocationID;
        bool isBackCountry = static_cast<unsigned int>(location - kLOCATION_ABC1) < 3;
        if (mPlayFirstTimeBCVideo) {
            if (location == kLOCATION_ABC1) {
                ScriptEngine->AddToNISListByVideoCategory(keNISList_AuxTransition, 29, 3);
                cAudioInterface::bxAudio()->PlayPeakTransition();
                cAudioInterface::bxAudio()->GetMusicSys()->MUSIC_Pause();
                ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wcentryfirsttimearrive,
                                                          3, false, -1, -1, -1);
                ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wcentryfirsttimeunload,
                                                          3, false, -1, -1, -1);
            } else {
                ScriptEngine->AddToNISListByVideoCategory(keNISList_AuxTransition, location == kLOCATION_DBC2 ? 30 : 31, 3);
                ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransporthelibcarrive,
                                                          3, false, -1, -1, -1);
                ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransporthelibcunload,
                                                          3, false, -1, -1, -1);
            }
            ScriptEngine->ReadyNISList(keNISList_AuxTransition);
        } else if (sections->mWaitTransport && isBackCountry) {
            ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransporthelibcarrive, 3,
                                                      false, -1, -1, -1);
            ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransporthelibcunload, 3,
                                                      false, -1, -1, -1);
        }
        mPreLoadState = 1;
        break;
    }
    case 1: {
        long listsLoaded = 0;
        if (!isListLoading(ScriptEngine->GetNISListState(keNISList_Main))) {
            if (!isListLoading(ScriptEngine->GetNISListState(keNISList_AuxTransition))) {
                listsLoaded = 1;
            }
        }
        if (listsLoaded) {
            mPreLoadState = 2;
        }
        break;
    }
    case 2: {
        int first = kGAMEEVENT_TIME_PEAK1;
        int last = kGAMEEVENT_POINTS_PEAK3;
        if (!mpGame->getAI()->isReadyToPurgeComputerRiders()) {
            break;
        }
        if (!mpGame->getAI()->isReadyToPurgeComputerActors()) {
            break;
        }
        cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        cBENewPlayerInterface* newPlayer =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        cGameModeMan* pGameModeManager = SSXApp->getGameManager();
        if (newRace->getGameEvent() < first || newRace->getGameEvent() > last) {
            pGameModeManager->initGameMode(newRace->getGameEvent());
        }
        int numAI = pGameModeManager->iNumberAI - pGameModeManager->iSimAI;
        int numPlayers = mpGame->getAI()->getNumPlayers();
        newRace->setNumberAI(numAI);
        newRace->submit();
        for (int i = 0; i < numAI; i++) {
            int iRider = i + numPlayers;
            newPlayer->setRiderCharID(iRider, pGameModeManager->iCharacters[iRider]);
            newPlayer->setRiderCheatCharID(iRider, pGameModeManager->iCheatCharacters[iRider]);
        }
        newPlayer->submit();
        mpGame->getAI()->cleanupAfterRace();
        mpGame->getAI()->cleanupActors();
        bool isCircuitRace = false;
        if (newRace->getGameMode() == kGAMEMODE_RACE && newRace->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
            isCircuitRace = true;
        }
        mpGame->getAI()->initAIRiders();
        if (numAI == 0 && isCircuitRace) {
            if (newRace->getGameMode() == kGAMEMODE_RACE) {
                mpGame->getAI()->initAIActors(0);
            } else {
                mpGame->getAI()->initAIActors(2);
            }
        }
        mPreLoadState = 3;
        break;
    }
    case 3:
        if (mpGame->getAI()->isAILoadedAndReady()) {
            cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
            int gameMode = newRace->getGameMode();
            if (gameMode == kGAMEMODE_RACE) {
                mpGame->getAI()->resolveRace();
                if (mpGame->getAI()->NumberOfComputersAllocated > 0) {
                    mpGame->getAI()->ComputerRidersActive = true;
                }
                if (mpGame->getAI()->NumberOfActorsAllocated > 0) {
                    mpGame->getAI()->ComputerActorsActive = true;
                }
            }
            if (gameMode == kGAMEMODE_TIMECHALLENGE && newRace->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
                mpGame->getAI()->initFreeride();
            }
            mPreLoadState = 4;
        } else {
            mpGame->getAI()->loadRiders();
        }
        break;
    case 4:
        if (mPlayFirstTimeBCVideo && mPreLoadTicks < 180) {
            return;
        }
        mPreLoadState = 5;
        break;
    case 5:
        break;
    }
}
#endif

INCLUDE_ASM("main/gamestate", preloadCancel__18cGFTrackStartState);
#ifdef SKIP_ASM
void cGFTrackStartState::preloadCancel()
{
    ScriptEngine->PurgeTrack();
    ScriptEngine->ResetNISList(keNISList_AuxTransition);
    mPreLoadState = 5;
}
#endif

INCLUDE_ASM("main/gamestate", isPreloadComplete__18cGFTrackStartState);
#ifdef SKIP_ASM
bool cGFTrackStartState::isPreloadComplete()
{
    return mPreLoadState == 5;
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__18cGFTrackStartStatei);
#ifdef SKIP_ASM
// Picks the state that follows (the event start, or riding for a world circuit course), starts the mission and
// global scripts, records the hub and plays the arrival sequences.
void cGFTrackStartState::gainFocus(int startupFlag)
{
    mCheckTransportEnd = false;
    if (ScriptEngine->IsInTransportSequence()) {
        mCheckTransportEnd = true;
    }
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBERewardInterface* pRewardInt = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    pRewardInt->clearUserAwards();
    int gameMode = newRace->getGameMode();
    int gamePath = newRace->getGamePath();
    if (gamePath == kGAMEPATH_WORLDCIRCUIT &&
        !(static_cast<unsigned int>(SSXApp->getGame()->getSectionMan()->mBELocationID - 14) < 3)) {
        mNextState = kGFSM_Riding;
        mStartupFlag = 0;
    } else {
        mNextState = kGFSM_EventStart;
        mStartupFlag = gamePath == kGAMEPATH_WORLDCIRCUIT;
    }
    if (gameMode == kGAMEMODE_FREERIDE) {
        mpGame->getAI()->setAIState(AIS_PreRace);
    }
    cBE::setState(0);
    cWScriptMan::TheWScriptMan->initMissions();
    cWScriptMan::TheWScriptMan->runGlobalScripts();
    if (newRace->getLocationType(newRace->getLocationID()) == kLOCATIONTYPE_HUB) {
        cBENewPlayerInterface* newPlayer =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        newPlayer->setLastHub(0, static_cast<eBELocationID>(newRace->getLocationID()));
        newPlayer->submit();
    }
    mpGame->getAI()->ComputerRidersActive = gameMode != kGAMEMODE_FREERIDE;
    SSXApp->getGame()->getLoadIndicator()->Hide(cBXLoadIndicator::keLoadIndicator_Section);
    if (gamePath != kGAMEPATH_WORLDCIRCUIT) {
        mNextState = kGFSM_EventStart;
        mStartupFlag = cGFEventStartState::keStartUpFlag_QuickEvent;
        if (!ScriptEngine->IsNISActive()) {
            ScriptEngine->PlayNISList(keNISList_AuxTransition, false, true);
            if (!ScriptEngine->IsNISActive()) {
                ScriptEngine->PlayNISList(keNISList_Main, false, true);
            }
        }
    } else if (mPlayFirstTimeBCVideo) {
        ScriptEngine->PlayNISList(keNISList_AuxTransition, true, false);
    }
    MUSIC_Resume(cAudioInterface::bxAudio()->GetMusicSys());
    cAudioInterface::bxAudio()->StopTrackStartSpeech();
}
#endif

INCLUDE_ASM("main/gamestate", update__18cGFTrackStartState);
#ifdef SKIP_ASM
// Triggers the sky swap once the transport sequence is over, and moves on when the second NIS list stops.
void cGFTrackStartState::update()
{
    if (mCheckTransportEnd && !ScriptEngine->IsInTransportSequence()) {
        SSXApp->getGame()->getSectionMan()->tiggerskyswap();
        mCheckTransportEnd = false;
    }
    if (!ScriptEngine->GetNISListPlayState(keNISList_AuxTransition)) {
        gotoNextState();
    }
}
#endif

INCLUDE_ASM("main/gamestate", loseFocus__18cGFTrackStartState);
#ifdef SKIP_ASM

void cGFTrackStartState::loseFocus()
{
    cWScriptMan::TheWScriptMan->purgeMissions();
    cWScriptMan::TheWScriptMan->setupMissions();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    mpGame->getReplay()->reset();
    mpGame->getReplay()->startRace();
    mPlayFirstTimeBCVideo = false;
    if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
        cBENewPlayerInterface* player =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        player->setFirstTimeOnTrack(false, 0, race->getLocation()->locationID);
    }
    if (race->getGameMode() == kGAMEMODE_TIMECHALLENGE || race->getGameMode() == kGAMEMODE_PNTSCHALLENGE) {
        SSXApp->getGameManager()->riderCheckpointHit(0, 0);
    }
    // With one view, the stream focus that view's camera doesn't use is turned off.
    cGame* game = SSXApp->getGame();
    cGameViewMan* viewMan = game->getViewMan();
    if (viewMan->getNumView() == 1) {
        cCamera* camera = viewMan->getView(0);
        game->getWorld()->enableStreamFocus(static_cast<eStreamFocusID>(static_cast<int>(camera->StreamFocusID == kStreamFocus_0)), false);
    }
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__18cGFTrackStartStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFTrackStartState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&mPreLoadState), sizeof(mPreLoadState));
    data->write(reinterpret_cast<const char*>(&mPlayFirstTimeBCVideo), sizeof(mPlayFirstTimeBCVideo));
    data->write(reinterpret_cast<const char*>(&mPreLoadTicks), sizeof(mPreLoadTicks));
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__18cGFTrackStartStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFTrackStartState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(&mPreLoadState), sizeof(mPreLoadState));
    data->read(reinterpret_cast<char*>(&mPlayFirstTimeBCVideo), sizeof(mPlayFirstTimeBCVideo));
    data->read(reinterpret_cast<char*>(&mPreLoadTicks), sizeof(mPreLoadTicks));
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__16cGFNextHeatStatei);
#ifdef SKIP_ASM
// Restarts the heat. Modes with no next heat (game modes 5 and 6, or any game path but the first) go straight to
// state 3; otherwise the AI riders of the next heat are set up and its start sequence is queued.
void cGFNextHeatState::gainFocus(int startupFlag)
{
    cBE::setState(0);
    cWScriptMan::TheWScriptMan->failActiveLocalMission();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cGameModeMan* modes = SSXApp->getGameManager();
    modes->restartHeat();
    SSXApp->getGame()->partialRestart();
    if (race->getGameMode() == kGAMEMODE_TIMECHALLENGE || race->getGameMode() == kGAMEMODE_PNTSCHALLENGE ||
        race->getGamePath() != kGAMEPATH_WORLDCIRCUIT) {
        CurrentNextHeatState = 3;
        return;
    }
    int numAI = modes->iNumberAI - modes->iSimAI;
    int numPlayers = mpGame->getAI()->getNumPlayers();
    race->setNumberAI(numAI);
    race->submit();
    for (int i = 0; i < numAI; i++) {
        players->setRiderCharID(i + numPlayers, modes->iCharacters[i + numPlayers]);
        players->setRiderCheatCharID(i + numPlayers, modes->iCheatCharacters[i + numPlayers]);
    }
    players->submit();
    SSXApp->getGame()->getAI()->prepareToPurgeComputerRiders();
    if (numAI >= 2) {
        SSXApp->getGame()->getAI()->prepareToPurgeComputerActors();
    }
    PlayTransport = false;
    if (race->getGameMode() == kGAMEMODE_RACE) {
        PlayTransport = true;
        ScriptEngine->PlayTransportSequence(true, false);
    }
    ScriptEngine->ResetNISList(keNISList_Main);
    ScriptEngine->AppendStartSequence(modes->bIsLastHeat ? keNISStartSituation_LastHeat : keNISStartSituation_NextHeat);
    ScriptEngine->ReadyNISList(keNISList_Main);
    SSXApp->getGame()->getLoadIndicator()->Show(cBXLoadIndicator::keLoadIndicator_NextHeat);
    WaitTicks = 0;
    CurrentNextHeatState = NH_PURGING;
}
#endif

INCLUDE_ASM("main/gamestate", update__16cGFNextHeatState);
#ifdef SKIP_ASM
// 0: once the last heat's computer riders can go, sets up the next heat's; 1: loads them, then streams in the
// start (the other stream focus); 2: with the transport sequence playing, waits for that area to stream in and
// the transport to finish; 3: next state.
void cGFNextHeatState::update()
{
    WaitTicks++;
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cGame* game = SSXApp->getGame();
    cWorld* world = game->getWorld();
    eStreamFocusID focus =
        static_cast<eStreamFocusID>(static_cast<int>(game->getViewMan()->getView(0)->StreamFocusID == kStreamFocus_0));
    switch (CurrentNextHeatState) {
    case NH_PURGING:
        if (game->getAI()->isReadyToPurgeComputerRiders()) {
            SSXApp->getGame()->getAI()->cleanupAfterRace();
            if (race->getAIRiders_Num() >= 2) {
                SSXApp->getGame()->getAI()->cleanupActors();
            }
            SSXApp->getGame()->getAI()->initAIRiders();
            CurrentNextHeatState = NH_LOADINGAI;
        }
        break;
    case NH_LOADINGAI:
        if (game->getAI()->isAILoadedAndReady()) {
            SSXApp->getGame()->getAI()->resolveRace();
            mpGame->getAI()->ComputerRidersActive = true;
            world->enableStreamFocus(focus, true);
            t4Vector pos = SSXApp->getGame()->getAI()->getPlayer(0)->getEventStartPos();
            world->setStreamFocus(focus, pos, 45000.0f);
            CurrentNextHeatState = NH_READY;
        } else {
            SSXApp->getGame()->getAI()->loadRiders();
        }
        break;
    case NH_READY:
        if (PlayTransport) {
            t4Vector pos;
            float radius;
            world->m_pWorldCache->m_WorldView.getTestFocus(focus, pos, radius);
            if (radius < 20000.0f) {
                break;
            }
            if (WaitTicks < 120) {
                break;
            }
            if (ScriptEngine->GetNISListState(keNISList_Main) == keNISListState_Loading) {
                break;
            }
            cTransitionMan* transitions = SSXApp->getGame()->getTransitionMan(0);
            if (ScriptEngine->IsActiveNISInTransition()) {
                break;
            }
            if (transitions->IsTransitionPending() || transitions->IsTransitionActive()) {
                break;
            }
            ScriptEngine->EndTransportSequence();
        }
        CurrentNextHeatState = 3;
        break;
    case 3:
        gotoNextState();
        break;
    }
}
#endif

INCLUDE_ASM("main/gamestate", loseFocus__16cGFNextHeatState);
#ifdef SKIP_ASM
void cGFNextHeatState::loseFocus()
{
    SSXApp->Game->LoadIndicator->Hide(cBXLoadIndicator::keLoadIndicator_NextHeat);
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__16cGFNextHeatStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFNextHeatState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&CurrentNextHeatState), sizeof(CurrentNextHeatState));
    data->write(reinterpret_cast<const char*>(&WaitTicks), sizeof(WaitTicks));
    data->write(reinterpret_cast<const char*>(&PlayTransport), sizeof(PlayTransport));
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__16cGFNextHeatStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFNextHeatState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(&CurrentNextHeatState), sizeof(CurrentNextHeatState));
    data->read(reinterpret_cast<char*>(&WaitTicks), sizeof(WaitTicks));
    data->read(reinterpret_cast<char*>(&PlayTransport), sizeof(PlayTransport));
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__23cGFSessionTeleportStatei);
#ifdef SKIP_ASM
// Fails the running mission, restarts the session and puts the player at its start point behind a white fade.
void cGFSessionTeleportState::gainFocus(int startupFlag)
{
    cGameModeMan* pGM = SSXApp->GameModeMan;
    cWScriptMan::TheWScriptMan->failActiveLocalMission();
    pGM->initGameMode(12);
    cBEMissionInterface* MissionInterface = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    SSXApp->getGame()->partialRestart();
    SSXApp->getGame()->getAI()->getPlayer(0)->putAtStartpoint(MissionInterface->nextSessionID, kPATH_START_Session);
    SSXApp->getGame()->getAI()->getPlayer(0)->cleanupAfterPutAt(true);
    cTransitionMan* pTransitionMan = SSXApp->getGame()->getTransitionMan(0);
    pTransitionMan->StartTransition(eTransitionInitiator_Rider, 0, new cFade_TObj(tARGB(1.0f, 1.0f, 1.0f, 1.0f)), 0.0f,
                                 0.0f, 1.0f, false, 0);
}
#endif

INCLUDE_ASM("main/gamestate", update__23cGFSessionTeleportState);
#ifdef SKIP_ASM
void cGFSessionTeleportState::update()
{
    SSXApp->getGame()->setState(kGFSM_EventStart, 0, false);
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__23cGFSessionTeleportStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFSessionTeleportState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__23cGFSessionTeleportStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFSessionTeleportState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", __18cGFUserSelectState);
#ifdef SKIP_ASM
cGFUserSelectState::cGFUserSelectState()
{
    mNextState = kGFSM_Riding;
    mNextLocation = 23;
    mOverlayDone = false;
    mMode = keUserSelectMode_Lodge;
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__18cGFUserSelectStatei);
#ifdef SKIP_ASM
// The pause menu test, shared by update and gainFocus. Taking the mode by reference makes update read mMode
// again after the test, and in gainFocus it stops GCC holding the constant 1 across calls.
static inline bool func_unknownIsPauseTransport(const cGFUserSelectState::eUserSelectMode& mode)
{
    return mode == cGFUserSelectState::keUserSelectMode_TransportPauseMenu;
}

// Mode 0 plays the lodge arrive and leave sequences; modes 1-3 the world circuit transport (mode 1 without the
// transport start sequence). Staying at the same location restarts it.
void cGFUserSelectState::gainFocus(int startupFlag)
{
    cWScriptMan::TheWScriptMan->failActiveLocalMission();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    mpGame->getAI()->setAIState(AIS_PreRace);
    mpGame->getAI()->getPlayer(0)->BoostPowerBar = 0.0f;
    mNextLocation = 0x17;
    mCurrState = US_WAITSTARTNIS;
    mMode = static_cast<eUserSelectMode>(startupFlag);
    mOverlayDone = false;
    mWaitingForOverlay = false;
    if (startupFlag == keUserSelectMode_TransportPauseMenu) {
        mOverlayDone = true;
        cBE::getBE()->getInterface(kInt_Newrace);
        mNextLocation = cBENewRaceInterface::mNextLocation;
    }
    if (mNextLocation == race->getLocation()->locationID) {
        SSXApp->getGame()->partialRestart();
    }
    switch (mMode) {
    case keUserSelectMode_Lodge:
        ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wclodgearrive, 3, false,
                                                  -1, -1, -1);
        ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wclodgeleave, 1, false,
                                                  -1, -1, -1);
        ScriptEngine->ReadyNISList(keNISList_AuxTransition);
        ScriptEngine->PlayNISList(keNISList_AuxTransition, true, false);
        break;
    case keUserSelectMode_TransportPauseMenu:
    case keUserSelectMode_Transport:
    case keUserSelectMode_TransportNoTransitionIn:
        if (!func_unknownIsPauseTransport(mMode)) {
            ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransportstart,
                                                      3, false, -1, -1, -1);
        }
        ScriptEngine->ReadyNISList(keNISList_AuxTransition);
        SSXApp->getGame()->getAI()->getPlayer(0)->initAlways();
        ScriptEngine->PlayNISList(keNISList_AuxTransition, mMode == keUserSelectMode_Transport, false);
        break;
    }
}
#endif

INCLUDE_ASM("main/gamestate", update__18cGFUserSelectState);
#ifdef SKIP_ASM
// Runs the lodge or transport choice: waits for the transition NIS, shows the overlay, then plays the
// transport sequence and loads the next location while it loops.
void cGFUserSelectState::update()
{
    switch (mCurrState) {
    case US_WAITSTARTNIS: {
        int playState = ScriptEngine->GetNISListPlayState(keNISList_AuxTransition);
        if (playState != keNISListStatePlay_GoingToNext && playState != keNISListStatePlay_GoingToStop
            && playState != keNISListStatePlay_Stopped) {
            return;
        }
        if (mMode == keUserSelectMode_Lodge) {
            cOVStateManager::triggerOverlay(kOVSTATE_ENTERLODGE);
            cPauseState::push(kPauseState_Menu);
            mOverlayDone = false;
        } else if (mMode == keUserSelectMode_Transport) {
            bool isFreeride = false;
            cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
            bool isPeakLocation = race->getLocation()->locationID > kLOCATION_EBC3;
            if (isPeakLocation && race->getGameMode() == kGAMEMODE_FREERIDE) {
                isFreeride = true;
            }
            if (isFreeride) {
                cUITemplate_MAP::setMapStyle(kMAPSTYLE_TRANSPORT);
            } else {
                cUITemplate_MAP::setMapStyle(kMAPSTYLE_EOE_TRANSPORT);
            }
            cOVStateManager::triggerOverlay(kOVSTATE_TRANSPORT);
            cPauseState::push(kPauseState_Menu);
            mOverlayDone = false;
        }
        mCurrState = US_WAITOVERLAY;
        break;
    }
    case US_WAITOVERLAY: {
        if (!mOverlayDone) {
            return;
        }
        ScriptEngine->DisallowNISListSkip(30);
        if (!func_unknownIsPauseTransport(mMode)) {
            cPauseState::pop();
        }
        if (mMode != keUserSelectMode_Lodge) {
            cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
            int currLocation = race->getLocation()->locationID;
            bool isDestBackCountry = static_cast<unsigned int>(mNextLocation - 14) < 3;
            bool isSourceBackCountry = static_cast<unsigned int>(currLocation - 14) < 3;
            if (mNextLocation == currLocation && !isDestBackCountry) {
                mCurrState = US_WAITEND;
                cBEMissionInterface* mission =
                    static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
                mission->setNextSessionID(1);
                SSXApp->getGame()->setState(kGFSM_SessionTeleport, 0, false);
                return;
            }
            if (isDestBackCountry && race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
                mOverlayDone = false;
            }
            ScriptEngine->PlayTransportSequence(!isDestBackCountry && !isSourceBackCountry, true);
        }
        mCurrState = US_WAITLEAVE;
        break;
    }
    case US_WAITLEAVE:
        if (mMode != keUserSelectMode_Lodge) {
            int category = ScriptEngine->GetNISListScriptCategory(keNISList_AuxTransition, 0);
            if (category == keSSXScriptCategory_wctransportheliintransitloop
                || category == keSSXScriptCategory_wctransportgondolaintransitloop) {
                if (!mOverlayDone) {
                    if (!mWaitingForOverlay) {
                        mWaitingForOverlay = true;
                        mOverlayDone = true;
                    }
                    return;
                }
                mWaitingForOverlay = false;
                SSXApp->getGame()->getSectionMan()->mWaitTransport = true;
                SSXApp->getGame()->getSectionMan()->load(static_cast<eBELocationID>(mNextLocation), kSMMode_Default);
            } else {
                if (category == keSSXScriptCategory_wctransportheliintransitstart
                    || category == keSSXScriptCategory_wctransportgondolaintransitstart) {
                    SSXApp->getGame()->getLoadIndicator()->Show(cBXLoadIndicator::keLoadIndicator_Section);
                }
                return;
            }
        } else {
            gotoNextState();
        }
        mCurrState = US_WAITEND;
        break;
    }
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__18cGFUserSelectStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFUserSelectState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&mCurrState), sizeof(mCurrState));
    data->write(reinterpret_cast<const char*>(&mMode), sizeof(mMode));
    data->write(reinterpret_cast<const char*>(&mOverlayDone), sizeof(mOverlayDone));
    data->write(reinterpret_cast<const char*>(&mNextLocation), sizeof(mNextLocation));
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__18cGFUserSelectStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFUserSelectState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(&mCurrState), sizeof(mCurrState));
    data->read(reinterpret_cast<char*>(&mMode), sizeof(mMode));
    data->read(reinterpret_cast<char*>(&mOverlayDone), sizeof(mOverlayDone));
    data->read(reinterpret_cast<char*>(&mNextLocation), sizeof(mNextLocation));
}
#endif

INCLUDE_ASM("main/gamestate", __19cGFSectionLoadState);
#ifdef SKIP_ASM
cGFSectionLoadState::cGFSectionLoadState()
{
    mNextState = kGFSM_TrackStart;
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__19cGFSectionLoadStatei);
#ifdef SKIP_ASM
void cGFSectionLoadState::gainFocus(int startupFlag)
{
    cBE::setState(0);
    mpGame->getReplay()->reset();
    cBE::getBE()->getInterface(kInt_Newrace);
    if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_WORLDCIRCUIT) {
        cBENewPlayerInterface* player
            = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        for (int i = 0; i < cBENewRaceInterface::newRace.iNumberRiders; i++) {
            player->setIsFirstTimeWC(i, false);
        }
    }
    mSubState = 0;
}
#endif

INCLUDE_ASM("main/gamestate", update__19cGFSectionLoadState);
#ifdef SKIP_ASM
// After a transport: once the new location is loaded, streams around where the rider ends up (on the view's
// other stream focus); once that area is streamed in and no transition or transition NIS is running, ends the
// transport sequence and activates the location.
void cGFSectionLoadState::update()
{
    cSectionMan* sections = SSXApp->getGame()->getSectionMan();
    if (!sections->mWaitTransport) {
        return;
    }
    cGame* game = SSXApp->getGame();
    cWorld* world = game->getWorld();
    eStreamFocusID focus =
        static_cast<eStreamFocusID>(static_cast<int>(game->getViewMan()->getView(0)->StreamFocusID == kStreamFocus_0));
    switch (mSubState) {
    case 0:
        if (sections->isLoaded(sections->mBELocationID)) {
            t4Vector pos = SSXApp->getGame()->getAI()->getPlayer(0)->GetNISEndPosition();
            world->enableStreamFocus(focus, true);
            world->setStreamFocus(focus, pos, 45000.0f);
            mSubState = 1;
        }
        break;
    case 1: {
        t4Vector pos;
        float radius;
        world->m_pWorldCache->m_WorldView.getTestFocus(focus, pos, radius);
        if (radius < 20000.0f) {
            break;
        }
        cTransitionMan* transitions = SSXApp->getGame()->getTransitionMan(0);
        if (transitions->IsTransitionPending() || transitions->IsTransitionActive()) {
            break;
        }
        if (ScriptEngine->IsActiveNISInTransition()) {
            break;
        }
        ScriptEngine->EndTransportSequence();
        sections->mWaitTransport = false;
        sections->activate(sections->mBELocationID, kSMMode_Default);
        mSubState = 2;
        break;
    }
    case 2:
        break;
    }
}
#endif

INCLUDE_ASM("main/gamestate", loseFocus__19cGFSectionLoadState);
#ifdef SKIP_ASM
void cGFSectionLoadState::loseFocus() {}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__19cGFSectionLoadStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFSectionLoadState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__19cGFSectionLoadStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFSectionLoadState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", loseFocus__21cGFTransportWaitState);
#ifdef SKIP_ASM
void cGFTransportWaitState::loseFocus()
{
    mpGame->getAI()->restart(AIS_PreRace);
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__21cGFTransportWaitStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFTransportWaitState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__21cGFTransportWaitStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFTransportWaitState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__16cGFPreEventStatei);
#ifdef SKIP_ASM
void cGFPreEventState::gainFocus(int startupFlag)
{
    mOverlayDone = false;
    if (cGameComm::mGameComm && cGameComm::mGameComm->mError) {
        SSXApp->getGame()->getCutSceneTransitionman()->ForceToRegularMode();
        cBE::setState(0);
        return;
    }
    cOVStateManager::gotoOverlay(kGFSM_PreEvent);
    cPauseState::push(kPauseState_EventOverlay);
    SSXApp->getGame()->getCutSceneTransitionman()->ForceToRegularMode();
    cBE::setState(0);
}
#endif

INCLUDE_ASM("main/gamestate", update__16cGFPreEventState);
#ifdef SKIP_ASM
// Moves on once the overlay is done, unless the network game has an error.
void cGFPreEventState::update()
{
    if (cGameComm::mGameComm == 0 || !cGameComm::mGameComm->mError) {
        if (mOverlayDone == true) {
            gotoNextState();
        }
    }
}
#endif

INCLUDE_ASM("main/gamestate", loseFocus__16cGFPreEventState);
#ifdef SKIP_ASM
void cGFPreEventState::loseFocus()
{
    cPauseState::pop();
    ResetGameState();
}
#endif

INCLUDE_ASM("main/gamestate", ResetGameState__16cGFPreEventState);
#ifdef SKIP_ASM
void cGFPreEventState::ResetGameState()
{
    ScriptEngine->ResetNISList(keNISList_Main);
    bool isHalfpipe = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGameMode()
                      == kGAMEMODE_FREERIDE;
    if (!isHalfpipe) {
        mpGame->getAI()->restart(AIS_PreRace);
        mpGame->getAI()->ComputerRidersActive = true;
    }
    cAudioInterface::bxAudio()->ResetAudioVariables();
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__16cGFPreEventStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPreEventState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__16cGFPreEventStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPreEventState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__17cGFPostEventStatei);
#ifdef SKIP_ASM
void cGFPostEventState::gainFocus(int startupFlag)
{
    cBE::getBE()->getInterface(kInt_Newrace);
    if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_WORLDCIRCUIT) {
        cBENewPlayerInterface* player
            = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        for (int i = 0; i < cBENewRaceInterface::newRace.iNumberRiders; i++) {
            player->setIsFirstTimeWC(i, false);
        }
    }
    ScriptEngine->ResetNISList(keNISList_Main);
    mOverlayDone = false;
    cOVStateManager::gotoOverlay(kGFSM_PostEvent);
}
#endif

INCLUDE_ASM("main/gamestate", update__17cGFPostEventState);
#ifdef SKIP_ASM
// Once the post-event overlay is done, on to the next heat (state 14).
void cGFPostEventState::update()
{
    if (mOverlayDone == true) {
        SSXApp->getGame()->setState(kGFSM_UserSelect, 2, false);
    }
}
#endif

INCLUDE_ASM("main/gamestate", loseFocus__17cGFPostEventState);
#ifdef SKIP_ASM
void cGFPostEventState::loseFocus()
{
    mpGame->getUI()->getStateStack()->purgeNormalStates();
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__17cGFPostEventStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPostEventState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__17cGFPostEventStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPostEventState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__14cGFPodiumStatei);
#ifdef SKIP_ASM
void cGFPodiumState::gainFocus(int startupFlag)
{
    cAudioInterface::bxAudio()->PlayPodiumTheme();
    SSXApp->getGame()->getAI()->ComputerActorsActive = true;
}
#endif

INCLUDE_ASM("main/gamestate", update__14cGFPodiumState);
#ifdef SKIP_ASM
// Moves on once the main NIS list has stopped (or is in state 5).
void cGFPodiumState::update()
{
    int state = ScriptEngine->GetNISListPlayState(keNISList_Main);
    bool playing = state != keNISListStatePlay_Stopped && state != keNISListStatePlay_GoingToStop;
    if (!playing) {
        gotoNextState();
    }
}
#endif

INCLUDE_ASM("main/gamestate", loseFocus__14cGFPodiumState);
#ifdef SKIP_ASM
void cGFPodiumState::loseFocus()
{
    SSXApp->getGame()->getAI()->ComputerActorsActive = false;
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__14cGFPodiumStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPodiumState::writeToReplayFrame(cReplayFramePtr* data)
{
    cGameState::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__14cGFPodiumStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPodiumState::readFromReplayFrame(cReplayFramePtr* data)
{
    cGameState::readFromReplayFrame(data);
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__19cGFReplayStartStatei);
#ifdef SKIP_ASM
// The replay starts with the missions and global scripts set up again, then shows the replay overlay (17).
void cGFReplayStartState::gainFocus(int startupFlag)
{
    cWScriptMan::TheWScriptMan->initMissions();
    cWScriptMan::TheWScriptMan->runGlobalScripts();
    SSXApp->getGame()->getLoadIndicator()->Hide(cBXLoadIndicator::keLoadIndicator_Section);
    cOVStateManager::triggerOverlay(kOVSTATE_REPLAY);
}
#endif

INCLUDE_ASM("main/gamestate", update__19cGFReplayStartState);
#ifdef SKIP_ASM
void cGFReplayStartState::update()
{
}
#endif

INCLUDE_ASM("main/gamestate", loseFocus__19cGFReplayStartState);
#ifdef SKIP_ASM
// Missions are rebuilt from scratch for the replay.
void cGFReplayStartState::loseFocus()
{
    cWScriptMan::TheWScriptMan->purgeMissions();
    cWScriptMan::TheWScriptMan->setupMissions();
}
#endif
