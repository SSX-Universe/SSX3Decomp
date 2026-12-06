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

INCLUDE_ASM("main/gamestate", gotoNextState__10cGameState);
#ifdef SKIP_ASM

void cGameState::gotoNextState()
{
    if (mNextState != 0) {
        mpGame->setState(mNextState, mStartupFlag, false);
    }
}
#endif

INCLUDE_ASM("main/gamestate", func_00233AD0);

INCLUDE_ASM("main/gamestate", writeToReplayFrame__10cGameStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGameState::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(&mNextState), sizeof(mNextState));
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__10cGameStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGameState::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&mNextState), sizeof(mNextState));
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__11cGFEndStatei);
#ifdef SKIP_ASM
void cGFEndState::gainFocus(int startupFlag)
{
    mpGame->setState(10, 0, false);
}
#endif

INCLUDE_ASM("main/gamestate", loseFocus__11cGFEndState);
#ifdef SKIP_ASM
void cGFEndState::loseFocus() {}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__11cGFEndStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEndState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__11cGFEndStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEndState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__15cGFEndWaitStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEndWaitState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__15cGFEndWaitStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEndWaitState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", __18cGFFinishlineState);
#ifdef SKIP_ASM
cGFFinishlineState::cGFFinishlineState()
{
    mNextState = 7;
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
    SSXApp->getGame()->getLoadIndicator()->Show(static_cast<cBXLoadIndicator::eLoadIndicator>(4));
    if (cGameComm::instance) {
        cGameComm::instance->finishLine();
    }
}
#endif

INCLUDE_ASM("main/gamestate", update__18cGFFinishlineState);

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
    mNextState = 7;
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__18cGFFinishlineStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFFinishlineState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(&mSubState), sizeof(mSubState));
    frame->write(reinterpret_cast<const char*>(&mShowEventResultsDelay), sizeof(mShowEventResultsDelay));
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__18cGFFinishlineStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFFinishlineState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
    frame->read(reinterpret_cast<char*>(&mSubState), sizeof(mSubState));
    frame->read(reinterpret_cast<char*>(&mShowEventResultsDelay), sizeof(mShowEventResultsDelay));
}
#endif

INCLUDE_ASM("main/gamestate", __18cGFEventStartState);
#ifdef SKIP_ASM
cGFEventStartState::cGFEventStartState()
{
    mNextState = 2;
    mSubState = 4;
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
    case 0:
        break;
    case 2:
        ScriptEngine->ResetNISList(keNISList_Main);
        ScriptEngine->AppendStartSequence(static_cast<eNISStartSituation>(1));
        ScriptEngine->ReadyNISList(keNISList_Main);
        break;
    case 1: {
        bool halfpipe = race->getGameMode() == kGAMEMODE_HALFPIPE;
        if (!halfpipe) {
            ScriptEngine->ResetNISList(keNISList_Main);
            ScriptEngine->AppendStartSequence(static_cast<eNISStartSituation>(0));
            ScriptEngine->ReadyNISList(keNISList_Main);
        }
        break;
    }
    }
    mSubState = 0;
}
#endif

INCLUDE_RODATA("main/gamestate", D_0047C010);

INCLUDE_ASM("main/gamestate", update__18cGFEventStartState);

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
    if (mode != kGAMEMODE_HALFPIPE) {
        mpGame->getAI()->restart(AIS_PreRace);
        mpGame->getAI()->ComputerRidersActive = true;
    }
    mpGame->getAI()->setRaceRankType(AI_RR_None);
    if (mode == kGAMEMODE_FREERIDE || mode == kGAMEMODE_RACE) {
        mpGame->getAI()->setRaceRankType(AI_RR_DistToFinish);
    } else if (mode != kGAMEMODE_HALFPIPE) {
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
            static_cast<eStreamFocusID>(static_cast<int>(views->getView(0)->StreamFocusID == 0)), false);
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
void cGFEventStartState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(&mPurgeCPURiders), sizeof(mPurgeCPURiders));
    frame->write(reinterpret_cast<const char*>(&mHasTransitionNIS), sizeof(mHasTransitionNIS));
    frame->write(reinterpret_cast<const char*>(&mSubState), sizeof(mSubState));
    frame->write(reinterpret_cast<const char*>(&mOverlayDone), sizeof(mOverlayDone));
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__18cGFEventStartStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFEventStartState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
    frame->read(reinterpret_cast<char*>(&mPurgeCPURiders), sizeof(mPurgeCPURiders));
    frame->read(reinterpret_cast<char*>(&mHasTransitionNIS), sizeof(mHasTransitionNIS));
    frame->read(reinterpret_cast<char*>(&mSubState), sizeof(mSubState));
    frame->read(reinterpret_cast<char*>(&mOverlayDone), sizeof(mOverlayDone));
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__12cGFGateStatei);
#ifdef SKIP_ASM

// Sets up the race at the start gate, then counts it down (some game modes skip the countdown).
void cGFGateState::gainFocus(int)
{
    mpGame->getAI()->ComputerActorsActive = false;
    if (cGameComm::instance != 0) {
        cGameComm::instance->gameStartGate();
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
    if (mode == kGAMEMODE_HALFPIPE || mode == kGAMEMODE_FREERIDE || mode == kGAMEMODE_TIMECHALLENGE) {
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
void cGFGateState::runScript(unsigned int funcId)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cSectionMan* sectionMan = SSXApp->getGame()->getSectionMan();
    int section = sectionMan->getWorldSectionIDFromBELocationID(race->getLocation()->locationID);
    if (cWScriptMan::TheWScriptMan->isFunc(section, funcId)) {
        cWScriptMan::TheWScriptMan->runFunc(section, funcId);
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
    if (race->getGameMode() != 4) {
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
void cGFGateState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__12cGFGateStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFGateState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__14cGFRidingStatei);
#ifdef SKIP_ASM
void cGFRidingState::gainFocus(int startupFlag)
{
    mpGame->getAI()->setAIState(AIS_Race);
    if (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGameMode()
        != kGAMEMODE_HALFPIPE) {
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
void cGFRidingState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__14cGFRidingStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFRidingState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", __18cGFTrackStartState);
#ifdef SKIP_ASM
cGFTrackStartState::cGFTrackStartState()
{
    mNextState = 4;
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
                audio->Unknown5790 = 0;
                audio->Unknown578C = 1;
                audio->Unknown6254 = 1;
                mPlayFirstTimeBCVideo = true;
            }
        }
    } else {
        ScriptEngine->AppendStartSequence(static_cast<eNISStartSituation>(0));
    }
    mPreLoadState = 0;
}
#endif

INCLUDE_RODATA("main/gamestate", D_0047C038);

INCLUDE_RODATA("main/gamestate", D_0047C048);

INCLUDE_ASM("main/gamestate", preloadUpdate__18cGFTrackStartState);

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
    if (race->getGamePath() == 0) {
        cBENewPlayerInterface* player =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        player->setFirstTimeOnTrack(false, 0, race->getLocation()->locationID);
    }
    if (race->getGameMode() == 5 || race->getGameMode() == 6) {
        SSXApp->getGameManager()->riderCheckpointHit(0, 0);
    }
    // With one view, the stream focus that view's camera doesn't use is turned off.
    cGame* game = SSXApp->getGame();
    cGameViewMan* viewMan = game->getViewMan();
    if (viewMan->getNumView() == 1) {
        cCamera* camera = viewMan->getView(0);
        game->getWorld()->enableStreamFocus(static_cast<eStreamFocusID>(static_cast<int>(camera->StreamFocusID == 0)), false);
    }
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__18cGFTrackStartStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFTrackStartState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(&mPreLoadState), sizeof(mPreLoadState));
    frame->write(reinterpret_cast<const char*>(&mPlayFirstTimeBCVideo), sizeof(mPlayFirstTimeBCVideo));
    frame->write(reinterpret_cast<const char*>(&mPreLoadTicks), sizeof(mPreLoadTicks));
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__18cGFTrackStartStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFTrackStartState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
    frame->read(reinterpret_cast<char*>(&mPreLoadState), sizeof(mPreLoadState));
    frame->read(reinterpret_cast<char*>(&mPlayFirstTimeBCVideo), sizeof(mPlayFirstTimeBCVideo));
    frame->read(reinterpret_cast<char*>(&mPreLoadTicks), sizeof(mPreLoadTicks));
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
    if (race->getGameMode() == 5 || race->getGameMode() == 6 || race->getGamePath() != 0) {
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
    if (race->getGameMode() == 0) {
        PlayTransport = true;
        ScriptEngine->PlayTransportSequence(true, false);
    }
    ScriptEngine->ResetNISList(static_cast<eNISList>(0));
    ScriptEngine->AppendStartSequence(static_cast<eNISStartSituation>(modes->bIsLastHeat ? 3 : 2));
    ScriptEngine->ReadyNISList(static_cast<eNISList>(0));
    SSXApp->getGame()->getLoadIndicator()->Show(cBXLoadIndicator::keLoadIndicator_NextHeat);
    WaitTicks = 0;
    CurrentNextHeatState = 0;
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
        static_cast<eStreamFocusID>(static_cast<int>(game->getViewMan()->getView(0)->StreamFocusID == 0));
    switch (CurrentNextHeatState) {
    case 0:
        if (game->getAI()->isReadyToPurgeComputerRiders()) {
            SSXApp->getGame()->getAI()->cleanupAfterRace();
            if (race->getAIRiders_Num() >= 2) {
                SSXApp->getGame()->getAI()->cleanupActors();
            }
            SSXApp->getGame()->getAI()->initAIRiders();
            CurrentNextHeatState = 1;
        }
        break;
    case 1:
        if (game->getAI()->isAILoadedAndReady()) {
            SSXApp->getGame()->getAI()->resolveRace();
            mpGame->getAI()->ComputerRidersActive = true;
            world->enableStreamFocus(focus, true);
            t4Vector pos = SSXApp->getGame()->getAI()->getPlayer(0)->getEventStartPos();
            world->setStreamFocus(focus, pos, 45000.0f);
            CurrentNextHeatState = 2;
        } else {
            SSXApp->getGame()->getAI()->loadRiders();
        }
        break;
    case 2:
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
            if (ScriptEngine->GetNISListState(static_cast<eNISList>(0)) == 1) {
                break;
            }
            cTransitionMan* transitions = SSXApp->getGame()->getTransitionMan(0);
            if (ScriptEngine->IsActiveNISInTransition()) {
                break;
            }
            if (transitions->unknownSlot8() || transitions->IsTransitionActive()) {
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
void cGFNextHeatState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(&CurrentNextHeatState), sizeof(CurrentNextHeatState));
    frame->write(reinterpret_cast<const char*>(&WaitTicks), sizeof(WaitTicks));
    frame->write(reinterpret_cast<const char*>(&PlayTransport), sizeof(PlayTransport));
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__16cGFNextHeatStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFNextHeatState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
    frame->read(reinterpret_cast<char*>(&CurrentNextHeatState), sizeof(CurrentNextHeatState));
    frame->read(reinterpret_cast<char*>(&WaitTicks), sizeof(WaitTicks));
    frame->read(reinterpret_cast<char*>(&PlayTransport), sizeof(PlayTransport));
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__23cGFSessionTeleportStatei);
#ifdef SKIP_ASM
// Fails the running mission, restarts the session and puts the player at its start point behind a white fade.
void cGFSessionTeleportState::gainFocus(int startupFlag)
{
    cGameModeMan* gameMode = SSXApp->GameModeMan;
    cWScriptMan::TheWScriptMan->failActiveLocalMission();
    gameMode->initGameMode(12);
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    SSXApp->getGame()->partialRestart();
    SSXApp->getGame()->getAI()->getPlayer(0)->putAtStartpoint(mission->Unknown10, kPATH_START_Session);
    SSXApp->getGame()->getAI()->getPlayer(0)->cleanupAfterPutAt(true);
    cTransitionMan* transitions = SSXApp->getGame()->getTransitionMan(0);
    transitions->StartTransition(eTransitionInitiator_Rider, 0, new cFade_TObj(tARGB(1.0f, 1.0f, 1.0f, 1.0f)), 0.0f,
                                 0.0f, 1.0f, false, 0);
}
#endif

INCLUDE_ASM("main/gamestate", update__23cGFSessionTeleportState);
#ifdef SKIP_ASM
void cGFSessionTeleportState::update()
{
    SSXApp->getGame()->setState(1, 0, false);
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__23cGFSessionTeleportStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFSessionTeleportState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__23cGFSessionTeleportStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFSessionTeleportState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", __18cGFUserSelectState);
#ifdef SKIP_ASM
cGFUserSelectState::cGFUserSelectState()
{
    mNextState = 4;
    mNextLocation = 23;
    mOverlayDone = false;
    mMode = 0;
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__18cGFUserSelectStatei);
#ifdef SKIP_ASM
// 93.5%: same behaviour; retail keeps startupFlag (not a constant 1) for the mOverlayDone store
// (docs/problematic_functions.md).
// Mode 0 plays the lodge arrive and leave sequences; modes 1-3 the world circuit transport (mode 1 without the
// transport start sequence). Staying at the same location restarts it.
void cGFUserSelectState::gainFocus(int startupFlag)
{
    cWScriptMan::TheWScriptMan->failActiveLocalMission();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    mpGame->getAI()->setAIState(AIS_PreRace);
    mpGame->getAI()->getPlayer(0)->BoostPowerBar = 0.0f;
    mNextLocation = 0x17;
    mCurrState = 0;
    mMode = startupFlag;
    mOverlayDone = false;
    mWaitingForOverlay = false;
    if (mMode == 1) {
        mOverlayDone = true;
        cBE::getBE()->getInterface(kInt_Newrace);
        mNextLocation = cBENewRaceInterface::mNextLocation;
    }
    if (mNextLocation == race->getLocation()->locationID) {
        SSXApp->getGame()->partialRestart();
    }
    switch (mMode) {
    case 0:
        ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wclodgearrive, 3, false,
                                                  -1, -1, -1);
        ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wclodgeleave, 1, false,
                                                  -1, -1, -1);
        ScriptEngine->ReadyNISList(keNISList_AuxTransition);
        ScriptEngine->PlayNISList(keNISList_AuxTransition, true, false);
        break;
    case 1:
    case 2:
    case 3:
        if (mMode != 1) {
            ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransportstart,
                                                      3, false, -1, -1, -1);
        }
        ScriptEngine->ReadyNISList(keNISList_AuxTransition);
        SSXApp->getGame()->getAI()->getPlayer(0)->initAlways();
        ScriptEngine->PlayNISList(keNISList_AuxTransition, mMode == 2, false);
        break;
    }
}
#endif

INCLUDE_ASM("main/gamestate", update__18cGFUserSelectState);

INCLUDE_ASM("main/gamestate", writeToReplayFrame__18cGFUserSelectStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFUserSelectState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(&mCurrState), sizeof(mCurrState));
    frame->write(reinterpret_cast<const char*>(&mMode), sizeof(mMode));
    frame->write(reinterpret_cast<const char*>(&mOverlayDone), sizeof(mOverlayDone));
    frame->write(reinterpret_cast<const char*>(&mNextLocation), sizeof(mNextLocation));
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__18cGFUserSelectStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFUserSelectState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
    frame->read(reinterpret_cast<char*>(&mCurrState), sizeof(mCurrState));
    frame->read(reinterpret_cast<char*>(&mMode), sizeof(mMode));
    frame->read(reinterpret_cast<char*>(&mOverlayDone), sizeof(mOverlayDone));
    frame->read(reinterpret_cast<char*>(&mNextLocation), sizeof(mNextLocation));
}
#endif

INCLUDE_ASM("main/gamestate", __19cGFSectionLoadState);
#ifdef SKIP_ASM
cGFSectionLoadState::cGFSectionLoadState()
{
    mNextState = 10;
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
        static_cast<eStreamFocusID>(static_cast<int>(game->getViewMan()->getView(0)->StreamFocusID == 0));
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
        if (transitions->unknownSlot8() || transitions->IsTransitionActive()) {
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
void cGFSectionLoadState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__19cGFSectionLoadStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFSectionLoadState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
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
void cGFTransportWaitState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__21cGFTransportWaitStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFTransportWaitState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__16cGFPreEventStatei);
#ifdef SKIP_ASM
void cGFPreEventState::gainFocus(int startupFlag)
{
    mOverlayDone = false;
    if (cGameComm::instance && cGameComm::instance->mError) {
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
    if (cGameComm::instance == 0 || !cGameComm::instance->mError) {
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
                      == kGAMEMODE_HALFPIPE;
    if (!isHalfpipe) {
        mpGame->getAI()->restart(AIS_PreRace);
        mpGame->getAI()->ComputerRidersActive = true;
    }
    cAudioInterface::bxAudio()->ResetAudioVariables();
}
#endif

INCLUDE_ASM("main/gamestate", writeToReplayFrame__16cGFPreEventStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPreEventState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__16cGFPreEventStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPreEventState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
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
        SSXApp->getGame()->setState(14, 2, false);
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
void cGFPostEventState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__17cGFPostEventStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPostEventState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", gainFocus__14cGFPodiumStatei);
#ifdef SKIP_ASM
void cGFPodiumState::gainFocus(int startupFlag)
{
    cAudioInterface::bxAudio()->func_0028CDF8();
    SSXApp->getGame()->getAI()->ComputerActorsActive = true;
}
#endif

INCLUDE_ASM("main/gamestate", update__14cGFPodiumState);
#ifdef SKIP_ASM
// Moves on once the main NIS list has stopped (or is in state 5).
void cGFPodiumState::update()
{
    int state = ScriptEngine->GetNISListPlayState(keNISList_Main);
    bool playing = state != 0 && state != 5;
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
void cGFPodiumState::writeToReplayFrame(cReplayFramePtr* frame)
{
    cGameState::writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("main/gamestate", readFromReplayFrame__14cGFPodiumStateP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGFPodiumState::readFromReplayFrame(cReplayFramePtr* frame)
{
    cGameState::readFromReplayFrame(frame);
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
    cOVStateManager::triggerOverlay(static_cast<tOVStateEnum>(17));
}
#endif

INCLUDE_ASM("main/gamestate", update__19cGFReplayStartState);
#ifdef SKIP_ASM
void func_00237030() {}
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
