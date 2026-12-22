#include "common.h"
#include "eamath.h"
#include "camera/cameracontroller.h"
#include "scripter/ssxscriptengine.h"
#include "main/game.h"
#include "synctask.h"
#include "visualfx/renderstateman.h"
#include "visualfx/lensfx.h"
#include "visualfx/fogparticleman.h"
#include "camera/trigger/cameratriggerman.h"
#include "world/streamman.h"
#include "intersect/bxnash.h"
#include "sound/icepick/worldsound.h"
#include "util/surfprop.h"
#include "main/sectionman.h"
#include "object/skybox.h"
#include "bx/bigfile.h"
#include "bx/bxstring.h"
#include "be/belibrary.h"
#include "be/beintnewrace.h"
#include "main/loadscreens.h"
#include "network/gamecomm.h"
#include "bx/memman.h"
#include "main/ssxapp.h"
#include "main/gamemodeman.h"
#include "ai/rider.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "object/objnode.h"
#include "ai/ai.h"
#include "ai/focusbox.h"
#include "main/gamestate.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "world/wscriptcache.h"
#include "wscript/wscriptman.h"
#include "camera/camera.h"
#include "util/menu.h"
#include "replay/replay.h"
#include "replay/playbackman.h"
#include "visualfx/avalanche.h"
#include "fe/felocale.h"
#include "fe/ovstates.h"
#include "main/bxloadindicator.h"
#include "main/streampause.h"
#include "ui/uiengine.h"
#include "ui/uistate.h"
#include "ui/uistatestack.h"
#include "bx/hashname.h"
#include "argb.h"
#include "render/bezierman.h"
#include "render/graphicsman.h"
#include "sound/icepick/worldtriggermanager.h"
#include "render/depthfog.h"
#include "render/screentint.h"
#include "visualfx/lightglow.h"
#include "object/railmannode.h"
#include "object/particlenode.h"
#include "object/crowdman3d.h"
#include "movie/movieplayer.h"
#include "be/beintplayer.h"
#include "be/be.h"
#include "be/beintnetwork.h"
#include "object/flagnode.h"
#include "visualfx/snowfall.h"
#include "replay/frameptr.h"
#include "be/beintnetwork.h"
#include "input/input.h"
#include "ai/player.h"
#include "main/crowdman2d.h"
#include "render/irradiance.h"
#include "bx/appman.h"
#include "path/pathsys.h"
#include "fe/feasyncfile.h"
#include "main/inputsync.h"
#include "visualfx/cutscenetransitionman.h"
#include "visualfx/fxloader.h"
#include "visualfx/worldlightman.h"
#include "main/occlude.h"
#include "render/font.h"
#include "network/commsystem.h"
#include "netconn.h"
#include "input/padcache.h"
#include "ui/uiinput.h"
#include "main/gameobjnodes.h"
#include "visualfx/transitionman.h"
#include "visualfx/splashfx.h"
#include "fe/feinput.h"
#include "fe/fesound.h"
#include "fe/ovstatehud.h"
#include "be/beintbolt.h"
#include "be/beintsavefile.h"
#include "thread.h"
#include "filesys.h"
#include "shape.h"
#include "main/gamemode.h"
#include "bx/bxutil.h"
#include "vector.h"

// The order the object buckets are drawn in; the real name isn't known.
int gRenderBuckets[6] = { 1, 5, 6, 2, 3, 4 };
unsigned int cPauseState::FlagsTable[kPauseState_Num + 1] = {
    0, 0xFFFFFFDB, 0xFFFFFFDF, 0xFFFFFFDF, 9, 0xFFFFFFDF, 0, 9, 0, 1, 0xFFFFFFD7, 0, 0xFFFFFFDF, 0xFFFFFFFF,
};


#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2A58[] = "Nash";
char D_004A2A60[] = "World";
char D_004A2A68[] = "BigFile";
char D_004A2A70[] = "Replay";
char D_004A2A78[] = "AI";
char D_004A2A80[] = "MenuSys";
char D_004A2A88[] = "menu";
char D_004A2A90[] = ".big";
char D_004A2A98[] = "SkyBox";
char D_004A2AA0[] = "|";
char D_004A2AA8[] = ".cam";
#endif

tPauseState cPauseState::Stack[8];

INCLUDE_ASM("main/game", __12cGameViewManUi);
#ifdef SKIP_ASM
// Makes the players' cameras; split screen draws less far.
cGameViewMan::cGameViewMan(unsigned int uiNumPlayers)
{
    m_uiNumPlayers = uiNumPlayers;
    float farPlane = 30000.0f;
    if (uiNumPlayers >= 2) {
        farPlane = 20000.0f;
    }
    for (unsigned int i = 0; i < 2; i++) {
        if (i < m_uiNumPlayers) {
            PlayerCamera[i] = new ("GameCamera", 0x20000000, 0) cCamera(i);
            PlayerCamera[i]->init(EA::Math::kPi / 4.0f, 30.0f, farPlane, i);
            PlayerCamera[i]->setCurrentController(CAMERA_CONTROLLER_CHASE);
        } else {
            PlayerCamera[i] = 0;
        }
    }
    m_GFState = kGFSM_Null;
    m_uiNumView = 1;
    m_uiCurrentView = 0;
    float width = cGraphicsMan::TheGraphicsMan->GetScreenWidth();
    float height = cGraphicsMan::TheGraphicsMan->GetScreenHeight();
    m_ViewRect[0].W = width;
    m_ViewRect[0].H = height;
    m_ViewRect[0].X = 0.0f;
    m_ViewRect[0].Y = 0.0f;
}
#endif

INCLUDE_ASM("main/game", updateViewState__12cGameViewMan);
#ifdef SKIP_ASM
// Two players get side by side views while the game is in states 3 to 5 (not during a replay's playback).
void cGameViewMan::updateViewState()
{
    int state = SSXApp->getGame()->getCurrentState();
    if (m_GFState == state || SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    m_GFState = state;
    if (m_uiNumPlayers == 1) {
        return;
    }
    float width = cGraphicsMan::TheGraphicsMan->GetScreenWidth();
    float height = cGraphicsMan::TheGraphicsMan->GetScreenHeight();
    switch (m_GFState) {
    case kGFSM_Gate:
    case kGFSM_Riding:
    case kGFSM_Finishline: {
        float halfWidth = width * 0.5f;
        m_uiNumView = 2;
        m_uiCurrentView = 0;
        m_ViewRect[0].X = 0.0f;
        m_ViewRect[0].Y = 0.0f;
        m_ViewRect[0].W = halfWidth;
        m_ViewRect[0].H = height;
        m_ViewRect[1].X = halfWidth;
        m_ViewRect[1].Y = 0.0f;
        m_ViewRect[1].W = halfWidth;
        m_ViewRect[1].H = height;
        PlayerCamera[0]->setMaxFar(20000.0f);
        PlayerCamera[1]->setMaxFar(20000.0f);
        break;
    }
    default:
        m_uiNumView = 1;
        m_uiCurrentView = 0;
        m_ViewRect[0].X = 0.0f;
        m_ViewRect[0].Y = 0.0f;
        m_ViewRect[0].W = width;
        m_ViewRect[0].H = height;
        PlayerCamera[0]->setMaxFar(30000.0f);
        break;
    }
    if (m_uiNumView == 1) {
        SSXApp->getGame()->getWorld()->enableStreamFocus(
            static_cast<eStreamFocusID>(PlayerCamera[1]->StreamFocusID), false);
    } else {
        SSXApp->getGame()->getWorld()->enableStreamFocus(kStreamFocus_0, false);
        SSXApp->getGame()->getWorld()->enableStreamFocus(kStreamFocus_1, false);
    }
}
#endif

INCLUDE_ASM("main/game", _$_12cGameViewMan);
#ifdef SKIP_ASM
cGameViewMan::~cGameViewMan()
{
    for (unsigned int i = 0; i < m_uiNumPlayers; i++) {
        if (PlayerCamera[i]) {
            delete PlayerCamera[i];
        }
    }
    m_uiNumView = 0;
}
#endif

INCLUDE_ASM("main/game", snapAll__12cGameViewMan);
#ifdef SKIP_ASM
void cGameViewMan::snapAll()
{
    for (unsigned int i = 0; i < m_uiNumView; i++) {
        PlayerCamera[i]->Controller->snapCurrent();
    }
}
#endif

INCLUDE_ASM("main/game", updateAll__12cGameViewMan);
#ifdef SKIP_ASM
void cGameViewMan::updateAll()
{
    for (unsigned int i = 0; i < m_uiNumView; i++) {
        PlayerCamera[i]->update();
    }
}
#endif

INCLUDE_ASM("main/game", updateStreamFocus__12cGameViewMan);
#ifdef SKIP_ASM
void cGameViewMan::updateStreamFocus()
{
    for (unsigned int i = 0; i < m_uiNumView; i++) {
        PlayerCamera[i]->updateStreamFocus();
    }
}
#endif

INCLUDE_ASM("main/game", isStreamReady__12cGameViewMan);
#ifdef SKIP_ASM
bool cGameViewMan::isStreamReady()
{
    for (unsigned int i = 0; i < m_uiNumView; i++) {
        if (!PlayerCamera[i]->isStreamReady()) {
            return false;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("main/game", __5cGame);
#ifdef SKIP_ASM
cGame::cGame()
    : AI(0), DebugFont(0), UI(0), InputSync(0), ViewMan(0)
{
    ControllerUnplugged = 0;
    PauseOwner = -1;
    for (int i = 0; i < 2; i++) {
        TransitionMan[i] = 0;
        SplashManager[i] = 0;
    }
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
unsigned int cPauseState::Flags = 0;
int cPauseState::StackIdx = 0;
#endif

INCLUDE_ASM("main/game", load__5cGame);
#ifdef SKIP_ASM
// Loads a race: creates the game's managers, loads the track, the AI and the in-game UI, restores a saved
// replay when one is to be played, and enters the first game state.
void cGame::load()
{
    // The per-player transition and splash managers made near the end (retail keeps both array addresses from
    // the start).
    cTransitionMan** transitions = TransitionMan;
    cSplashManager** splashes = SplashManager;
    cAppMan::TheAppMan->LoadTimer.startload(13.2f);
    cAppMan::TheAppMan->LoadTimer.setnextpercent(43.5f);
    SSXApp->FELocale->loadOV();
    cGraphicsMan::TheGraphicsMan->InitTextures(0);
    IsStreamPaused = 0;
    m_bFlushStreamer = 0;
    ScriptEngine->Load();
    BXNash = new ("Nash", 0, 0) cBXNash;
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    DebugFont = new ("DebugFont", 0, 0) cFont("data/fonts/debugfnt.sfn", 0);
    if (cGameComm::mGameComm) {
        cGameComm::mGameComm->syncGame();
    }
    static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9))->equipFlaggedBolts();
    gBucketMan.init(9);
    gBucketMan.setsortflag(1);
    gCamTriggerMan.init();
    StreamPause = cStreamPause::construct();
    OcclusionMan = new ("OcclusionMan", 0x20000000, 0) cOcclusionMan;
    World = new ("World", 0, 0) cWorld;
    WorldLightMan = new ("WorldLightMan", 0x20000000, 0) cWorldLightMan(BXNash);
    WScriptMan = new ("WScriptMan", 0x20000000, 0) cWScriptMan;
    CrowdMan2d = new ("CrowdMan2d", 0x20000000, 0) cCrowdMan2d;
    CrowdMan3d = new ("CrowdMan3d", 0x20000000, 0) cCrowdMan3d;
    MultiParticleMan = new ("MultiParticleMan", 0x20000000, 0) cMultiParticleMan;
    InstanceMan = new ("InstancesMan", 0x20000000, 0) cInstanceMan(0x80, 0x40);
    cIrradianceDataBase::GetTheDataBase().Load();
    LoadIndicator = new ("LoadIndicator", 0x20000000, 0) cBXLoadIndicator;
    mpTrackBigFile = new ("BigFile", 0, 0) cBigFile;
    loadTrack();
    Replay = new ("Replay", 0, 0) cReplay;
    FXLoader = new ("FXLoader", 0, 0) cFXLoader(false);

    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
    if (network->getIsNetworkGame()) {
        // Enough queued ticks to cover the latency and the samples in flight.
        int bufferTicks = static_cast<int>((cBENetworkInterface::networkOpt.fLatency +
                                            cGameComm::mGameComm->mNumSamples * SSXApp->TimerPeriod) /
                                           SSXApp->TimerPeriod) + 2;
        InputSync = new ("InputSync", 0, 0) cInputSync(bufferTicks, cGameComm::mGameComm->mNumSamples);
    } else {
        GMsrand(BXrand());
    }
    AI = new ("AI", 0, 0) cAI;
    AI->init();
    cAppMan::TheAppMan->LoadTimer.setnextpercent(55.0f);
    PlaybackMan = new ("PlaybackMan", 0x20000000, 0) cPlaybackMan(40);
    Replay->init();

    cBESaveInterface* save = static_cast<cBESaveInterface*>(SSXApp->BE->getInterface(kInt_Save));
    bool replay = cBESaveInterface::bDoReplay;
    if (replay) {
        AI->initAIRiders();
        SSXApp->GameModeMan->initGameMode(race->getGameEvent());
        AI->setPodiumActorList(reinterpret_cast<tReplayManSaveHeader*>(save->getGameReplayBuffer())->PodiumActorList);
        int mode = race->getGameMode();
        int event = race->getGameEvent();
        if (mode != kGAMEMODE_FREERIDE && (mode != kGAMEMODE_TIMECHALLENGE || event == kGAMEEVENT_RIVALTIME) && (mode != kGAMEMODE_PNTSCHALLENGE || event == kGAMEEVENT_RIVALPOINTS)) {
            if (AI->NumberOfComputersAllocated == 0) {
                if (mode == kGAMEMODE_RACE) {
                    AI->initAIActors(0);
                } else {
                    AI->initAIActors(2);
                }
                AI->ComputerActorsActive = false;
            }
        }
        while (!AI->isAILoadedAndReady()) {
            AI->loadRiders();
            THREAD_yieldticks(1);
        }
        Replay->initLoad();
        Replay->load(save->getGameReplayBuffer());
        Replay->purgeLoad();
        save->releaseReplayBuffer();
    }

    if (network->getIsNetworkGame()) {
        ViewMan = new ("GameViewMan", 0x20000000, 0) cGameViewMan(1);
    } else {
        ViewMan = new ("GameViewMan", 0x20000000, 0) cGameViewMan(cBENewRaceInterface::newRace.iNumberHumans);
    }
    if (network->getIsNetworkGame() && !network->getIsHost()) {
        // The client's camera follows the second player.
        cRider* rider = AI->Players[1];
        ViewMan->getView(0)->switchChaseControllerTargetRider(rider);
    }

    MenuSys = new ("MenuSys", 0, 0) cMenuSys;
    MenuSys->Font = DebugFont;
    MenuSys->Input = SSXApp->Inputs[0];
    char* menuShapes = FILE_load("data/fonts/menu.ssh", 0x100);
    int boxTexture = cGraphicsMan::TheGraphicsMan->AddTexture(
        static_cast<SHAPE*>(INLINESHAPE_pointer(menuShapes, 0)), "menu", GM_TEXTYPE_DYNAMIC, true,
        -1);
    mBoxTextureID = boxTexture;
    MenuSys->BoxTexture = boxTexture;
    delete[] menuShapes;
    cAppMan::TheAppMan->LoadTimer.setnextpercent(93.0f);

    for (unsigned int i = 0; i < 2; i++) {
        transitions[i] = new ("cTransitionMan", 0, 0) cTransitionMan(3, i);
        splashes[i] = new ("cSplashManager", 0, 0) cSplashManager(2, i);
    }
    CutSceneTransitionMan = new ("cCutSceneTransitionMan", 0, 0) cCutSceneTransitionMan(3);
    FlagManager = new ("cFlagManager", 0, 0) cFlagManager(2);
    SnowFall = new ("SnowFall", 0, 0) cSnowFall(2);
    mUpdateTick = 0;
    gSSXAudio->InGameLoad();
    cAppMan::TheAppMan->LoadTimer.setnextpercent(99.0f);

    UI = new ("UIEngine", 0, 0) cUIEngine;
    UI->setLocaleInterface(SSXApp->FELocale);
    const char uiFile[] = "data/ui/ov";
    UI->loadFile(uiFile);
    UI->setInput(new ("OVUIInput", 0, 0) cFEInput);
    UI->setSoundInterface(new ("OVUISound", 0, 0) cOVSound);
    UI->setFontInterface(SSXApp->FontInterface);
    cOVStateHUD1P* hud = new ("cOVStateHUD1P", 0, 0) cOVStateHUD1P(UI, 0);
    hud->mAttrState.mMode = 5;
    UI->getStateStack()->pushExplicit(hud);

    mPreloadingState = 0;
    mPrevState = 0;
    mCurrentState = 0;
    mPreloadStateID = 0;
    mPendingPreloadStateID = 0;
    mPrevStateID = 0;
    mCurrentStateID = 0;
    mPendingStateID = 0;
    mPendingStateStartupFlag = 0;
    cGameState::mpGame = this;
    if (replay) {
        Replay->setReplayPadNum(gReplayPadNum);
        setState(kGFSM_ReplayStart, 0, false);
    } else {
        setPreloadState(kGFSM_TrackStart);
        do {
            updateState();
            THREAD_yield(0);
        } while (!isPreloadedStateReady());
        if (cGameComm::mGameComm) {
            cGameComm::mGameComm->syncWait();
        }
        if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
            setState(kGFSM_TrackStart, 0, false);
        } else {
            setState(kGFSM_TrackStart, 0, false);
        }
    }

    aivisualEffectsMan = new ("AIVisualEffectsMan", 0, 0) cAIVisualEffectsObjNode;
    VisualEffectsMan = new ("VisualEffectsMan", 0, 0) cVisualEffectsObjNode;
    SSXStatsMan = new ("SSXStatsMan", 0, 0) cSSXStatsObjNode;
}
#endif

INCLUDE_ASM("main/game", loadTrack__5cGame);
#ifdef SKIP_ASM
// Opens the track's big file and world, creates the per-track managers and waits until the start location is
// streamed in.
void cGame::loadTrack()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBXString trackName;
    if (cBENewRaceInterface::bIsBamLocation) {
        trackName = "data/worlds/" + cBXString(race->getLocation()->bigfileName);
    } else {
        trackName = "data/worlds/" + cBXString(race->getLocation()->fileName);
    }
    mpTrackBigFile->open(trackName + ".big", 0);
    World->load(trackName, BXNash);
    SkyBox = new ("SkyBox", 0, 0) cSkyBox;
    SectionMan = new ("SectionMan", 0, 0) cSectionMan(this);
    SurfPropCache = new ("SurfPropCache", 0, 0) cSurfPropCache;
    SurfPropCache->init();
    WorldSound = new ("cWorldSound", 0, 0) cWorldSound(false);
    BXNash->initTheAIFwdDiffCache();

    cBXString worldName;
    World->m_pWorldCache->m_StreamMan.limitBandWidth(false);
    worldName = "data/worlds/" + cBXString(race->getLocation()->fileName);
    eBELocationID location = race->getLocation()->locationID;
    SectionMan->activate(location, kSMMode_None);
    SectionMan->tiggerskyswap();
    while (!SectionMan->isLoaded(location)) {
        SectionMan->update();
        World->update();
        THREAD_yield(0);
    }
    World->m_pWorldCache->m_StreamMan.limitBandWidth(true);
    gCamTriggerMan.loadTriggersIfNotStreaming("|" + worldName + ".cam");

    FogMan = new ("cPS2FogParticleMan", 0, 0) cPS2FogParticleMan;
    LensFxMan = cLensFxMan::construct();
    cRenderStateMan::init();
}
#endif

INCLUDE_ASM("main/game", purge__5cGame);
#ifdef SKIP_ASM
// Tears down the game: saves the ranked network game's totals, then deletes every manager loadTrack made.
void cGame::purge()
{
    cBE::setState(0);
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
    if (network->getIsNetworkGame() && network->getIsRankedGame()) {
        // The two records are the riders' totals (same 0xAC layout as tRiderStats).
        int other = network->getIsHost() == 0;
        int local = network->getIsHost() != 0;
        cBENetworkInterface::networkOpt.Unknown330 = reinterpret_cast<const tNetworkRecord&>(
            SSXApp->Game->AI->Riders[other]->RiderMetrix->getTotals());
        cBENetworkInterface::networkOpt.Unknown3DC = reinterpret_cast<const tNetworkRecord&>(
            SSXApp->Game->AI->Riders[local]->RiderMetrix->getTotals());
        network->submit();
    }
    gCamTriggerMan.cleanupOnExit();
    cGraphicsMan::TheGraphicsMan->FlushRenderer();
    SSXApp->FEAsyncManager->FlushFEAsyncTextures();
    ScriptEngine->ForceEndScriptsAll();
    delete UI;
    delete InputSync;
    CutSceneTransitionMan->ForceToRegularMode();
    SurfPropCache->purge();
    delete SurfPropCache;
    delete SkyBox;
    delete FogMan;
    delete LensFxMan;
    gPaths.purgePaths();
    BXNash->purgeTheAIFwdDiffCache();
    delete MenuSys;
    gBucketMan.mergeBucket(1);
    gBucketMan.purge();
    delete WScriptMan;
    delete CrowdMan2d;
    delete CrowdMan3d;
    delete MultiParticleMan;
    delete PlaybackMan;
    delete InstanceMan;
    gCamTriggerMan.purge();
    cRenderStateMan::purge();
    delete ViewMan;
    delete AI;
    delete Replay;
    delete StreamPause;
    delete SectionMan;
    delete FXLoader;
    delete WorldLightMan;
    delete World;
    delete OcclusionMan;
    delete mpTrackBigFile;
    delete LoadIndicator;
    delete DebugFont;
    delete BXNash;
    cGraphicsMan::TheGraphicsMan->PurgeCharModels(); // PurgeCharModels in the PSP's purge
    cGraphicsMan::TheGraphicsMan->RemoveTexture(mBoxTextureID);
    cGraphicsMan::TheGraphicsMan->PurgeTextures();
    cIrradianceDataBase::GetTheDataBase().Purge();
    SSXApp->Game = 0;
    delete WorldSound;
    gWorldTriggerManager->Reset();
    gSSXAudio->InGameDeInit();
    gSSXAudio->InGamePurge();
    ScriptEngine->Purge();
    cGarbageMan::Purge();
    cPauseState::clear();
    cAppMan::getAppMan()->mLock30Fps = false;
}
#endif

INCLUDE_ASM("main/game", gainFocus__5cGame);
#ifdef SKIP_ASM
// Brings the game back to the front: drops the front end's strings, then restarts the in-game systems.
void cGame::gainFocus()
{
    SSXApp->getFELocale()->unloadFE();
    cOVStateManager::mpPDATemplate = 0;
    LoadIndicator->Init();
    ScriptEngine->Init();
    cBezierMan::getBezierMan()->ClearPatches();
    cBezierMan::getBezierMan()->Reset();
    cGraphicsMan::TheGraphicsMan->UploadTextures();
    World->init();
    gWorldTriggerManager->Reset();
    gSSXAudio->InGameInit();
    cDepthFog::Enable() = true;
    cScreenTint::Enable() = true;
    cLightGlow::Enable() = true;
}
#endif

INCLUDE_ASM("main/game", resetWorld__5cGame);
#ifdef SKIP_ASM
// Puts the world back to its starting state for a new run.
void cGame::resetWorld()
{
    getPlaybackMan()->restart();
    WScriptMan->initMissions();
    cBucketMan& buckets = gBucketMan;
    buckets.mergeBucket(1);
    buckets.purgeBucket(1);
    buckets.purgeBucket(8);
    getAI()->getFocusMan()->reset();
    cAvalanche::reset();
    getWorld()->resetMap();
    cWScriptMan::TheWScriptMan->runGlobalScripts();
    WScriptMan->setupMissions();
}
#endif

INCLUDE_ASM("main/game", partialRestart__5cGame);
#ifdef SKIP_ASM
// Restarts the run in place, keeping the loaded world.
void cGame::partialRestart()
{
    cBucketMan* buckets = &gBucketMan;
    PlaybackMan->restart();
    WScriptMan->initMissions();
    buckets->mergeBucket(1);
    buckets->purgeBucket(1);
    buckets->purgeBucket(8);
    AI->restart(AIS_PreRace);
    cAvalanche::reset();
    ViewMan->snapAll();
    World->resetMap();
    Replay->reset();
    ScriptEngine->Restart();
    cCamera::onRestart();
    CrowdMan2d->clear();
    CrowdMan3d->reset();
    MultiParticleMan->reset();
    cUIState* hud = UI->getStateStack()->findState(GetHashValue32("hud"));
    if (hud) {
        hud->handleEvent(7, 0);
    }
    cWScriptMan::TheWScriptMan->runGlobalScripts();
    WScriptMan->setupMissions();
    cAudioInterface::bxAudio()->PartialRestart();
}
#endif

INCLUDE_ASM("main/game", restart__5cGame);
#ifdef SKIP_ASM
// Restarts the heat: the riders start again with no boost.
void cGame::restart()
{
    partialRestart();
    SSXApp->getGameManager()->restartHeat();
    for (int i = 0; i < getAI()->getNumRiders(); i++) {
        getAI()->getRider(i)->BoostPowerBar = 0.0f;
    }
    setState(kGFSM_EventStart, 2, true);
    cAudioInterface::bxAudio()->RestartEvent();
}
#endif

INCLUDE_ASM("main/game", sectionLoaded__5cGameUi);
#ifdef SKIP_ASM
void cGame::sectionLoaded(unsigned int sectionId)
{
    if (AI != 0 && AI->getFocusMan() != 0) {
        AI->getFocusMan()->forceupdate();
    }
}
#endif

INCLUDE_ASM("main/game", sectionUnloading__5cGameUi);
#ifdef SKIP_ASM
// Drops everything that belongs to a world section that is being unloaded.
void cGame::sectionUnloading(unsigned int sectionId)
{
    cRailManNode::unloadSection(sectionId);
    cBucketMan& buckets = gBucketMan; // retail takes the address before the other calls
    TheCrowdMan2d->removeSection(sectionId);
    TheCrowdMan3d->removeSection(sectionId);
    cMultiParticleMan::TheMultiParticleMan->unloadSection(sectionId);
    buckets.mergeBucket(1);
    buckets.purgeBucket(1, sectionId);
    buckets.purgeBucket(8, sectionId);
    if (AI != 0 && AI->getFocusMan() != 0) {
        AI->getFocusMan()->purgesection(sectionId);
        AI->getFocusMan()->purgesection(0x80);
    }
    WScriptMan->unloadSection(sectionId);
}
#endif

INCLUDE_ASM("main/game", loadWScriptManSection__5cGameUi);
#ifdef SKIP_ASM
// Starts the section's world scripts once their data is in the cache.
void cGame::loadWScriptManSection(unsigned int sectionId)
{
    if (cWorld::getTheWorld()->getWScriptCache()->hasScriptData(sectionId)) {
        cWScriptMan::TheWScriptMan->loadSection(sectionId);
    }
}
#endif

INCLUDE_ASM("main/game", exit__5cGameb);
#ifdef SKIP_ASM
// Leaves the race, loading either the race again or the front end.
void cGame::exit(bool reEntry)
{
    getReplay()->stopAutoReplay();
    setState(kGFSM_End, 0, false);
    if (cGameComm::mGameComm) {
        cGameComm::mGameComm->gameExit();
    }
    if (VoipMan) {
        voipStop(VoipMan);
    }
    if (reEntry) {
        SSXApp->setNextModule(new ("PreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
    } else {
        SSXApp->setNextModule(new ("PreFELoad", 0x100, 0) cPreFELoadScreen);
    }
}
#endif

INCLUDE_ASM("main/game", startReplay__5cGame);
#ifdef SKIP_ASM
// Unnamed (not in the PSP build): pauses the game for a replay and starts playing it.
void cGame::startReplay()
{
    cPauseState::push(kPauseState_Replay);
    getReplay()->startReplay(0, false, false);
    getMenuSys()->activate(0);
}
#endif

INCLUDE_ASM("main/game", stopReplay__5cGame);
#ifdef SKIP_ASM
void cGame::stopReplay()
{
    getReplay()->stopReplay();
    getMenuSys()->activate(1);
    getMenuSys()->popMenu();
    cPauseState::pop();
}
#endif

INCLUDE_ASM("main/game", renderBuckets__5cGame);
#ifdef SKIP_ASM
void cGame::renderBuckets()
{
    cBucketMan& buckets = gBucketMan;
    for (int i = 0; i < 6; i++) {
        buckets.renderBucket(gRenderBuckets[i]);
    }
}
#endif

INCLUDE_ASM("main/game", getTransitionMan__5cGamei);
#ifdef SKIP_ASM
cTransitionMan* cGame::getTransitionMan(int viewIndex)
{
    return TransitionMan[viewIndex];
}
#endif

INCLUDE_ASM("main/game", getSplashManager__5cGamei);
#ifdef SKIP_ASM
cSplashManager* cGame::getSplashManager(int viewIndex)
{
    return SplashManager[viewIndex];
}
#endif

INCLUDE_ASM("main/game", update__5cGame);
#ifdef SKIP_ASM
// The PSP's update steps. update inlines them; the PS2's out-of-line copies (0x00244A40 on) come from the
// game.h implementation unit.
inline void cGame::preUpdateOnline()
{
    if (cGameComm::mGameComm) {
        cGameComm::mGameComm->update();
    }
}

// Keeps the stream going; false while the views or the section manager are still waiting for data.
inline bool cGame::updateStreamLoading()
{
    if (!ViewMan->isStreamReady() || !SectionMan->m_bStreamReady) {
        World->m_pWorldCache->m_StreamMan.m_bLimitBandWidth = false;
        World->update();
        ViewMan->updateAll();
        if (!SectionMan->m_bStreamReady) {
            updateState();
            SectionMan->update();
        }
        if (!IsStreamPaused && !ViewMan->isStreamReady()) {
            m_bFlushStreamer = 1;
        }
        IsStreamPaused = 1;
        if (m_bFlushStreamer) {
            cGraphicsMan::TheGraphicsMan->FlushRenderer(); // FlushRenderer in the PSP
            ViewMan->updateStreamFocus();
            World->m_pWorldCache->flushInActivePages();
            m_bFlushStreamer = 0;
        }
        return false;
    }
    World->m_pWorldCache->m_StreamMan.m_bLimitBandWidth = true;
    IsStreamPaused = 0;
    m_bFlushStreamer = 0;
    World->update();
    SectionMan->update();
    return true;
}

// The overlays, mission menu commands, debug menu and pause menu; false when one of them takes the frame.
inline bool cGame::updateUI()
{
    cOVStateManager::update();
    if (!MenuSys->isActive()) {
        cWScriptMan* scriptMan = WScriptMan;
        if (scriptMan->MissionMenuQueue.Current != scriptMan->MissionMenuQueue.Next) {
            tMissionMenuQueueEntry* entry = scriptMan->MissionMenuQueue.getEntry();
            if (entry->Cmd == 8) {
                cOVStateManager::triggerOverlay(kOVSTATE_BIGCHALLENGE_START);
                cPauseState::push(kPauseState_Mission);
                cAudioInterface::bxAudio()->PlayIconSound(keIcon_Mission, 0, 1.0f);
                return false;
            }
            if (entry->Cmd == 9) {
                WScriptMan->doMissionCmd(entry->MissionId, 5, entry->Being);
                if (!UI->mStateStack.findState(GetHashValue32("90bc_fail"))) {
                    cOVStateManager::triggerOverlay(kOVSTATE_BIGCHALLENGE_FAIL);
                    cPauseState::push(kPauseState_Mission);
                    UI->update();
                } else {
                    cWScriptMan::TheWScriptMan->MissionMenuQueue.getNextEntry();
                }
                return false;
            }
        }
    }
    if (~gNetworkErrorMessage) {
        cOVStateManager::triggerOverlay(kOVSTATE_MESSAGECENTER);
        cPauseState::push(kPauseState_NetworkError);
        gNetworkErrorMessage = 0xFFFFFFFF;
        cAudioInterface::bxAudio()->StopRiderSounds();
        return false;
    }
    if (MenuSys->isActive()) {
        UI->update();
        MenuSys->input();
        return false;
    }
    if (activatePauseMenu(false) && !Replay->isPlayback() && !PlaybackMan->isPreview()
        && cOVStateManager::allowPauseMenu()) {
        PadCache->clearAllVibrations();
        cOVStateManager::openPauseMenu();
        cPauseState::push(kPauseState_Menu);
        UI->mpInput->setPadNum(PauseOwner);
        cAudioInterface::bxAudio()->PauseAudio();
        cAudioInterface::bxAudio()->PlayPauseSound();
        return false;
    }
    bool wasPaused = cPauseState::isPaused(1);
    UI->update();
    if (cOVStateManager::pauseOverlayActive()) {
        return false;
    }
    PlaybackMan->update();
    if (MenuSys->isActive()) {
        return false;
    }
    if (wasPaused && !cPauseState::isPaused(1)) {
        return false;
    }
    return true;
}

// The game state, the replay, the scripts, the update buckets, the AI, the cameras and the world audio.
inline void cGame::updateAI()
{
    if (!InputSync || InputSync->aiinputready()) {
        if (mCurrentStateID == kGFSM_Gate) {
            updateState();
            gBucketMan.mergeBucket(1);
        } else {
            updateState();
        }
        if (!cPauseState::isPaused(1)) {
            Replay->update();
        }
        if (!Replay->isPauseAI() && !cPauseState::isPaused(8)) {
            ScriptEngine->Update();
        }
    }
    bool paused = false;
    if (cPauseState::isPaused(1) || Replay->isPauseAI()) {
        paused = true;
    }
    if (!paused) {
        if ((InputSync && !InputSync->aiupdate()) || PlaybackMan->isPauseAI()) {
            paused = true;
        }
    }
    if (!paused) {
        if (!cPauseState::isPaused(2)) {
            gBucketMan.updateBucket(1);
        }
        gBucketMan.updateBucket(5);
        gBucketMan.updateBucket(6);
        if (!cPauseState::isPaused(2)) {
            gBucketMan.applyBucket(1);
        }
        AI->update();
        if (!cPauseState::isPaused(0x10)) {
            gBucketMan.updateBucket(2);
        }
        if (!cPauseState::isPaused(4)) {
            gBucketMan.updateBucket(3);
        }
        WScriptMan->update();
        CrowdMan2d->update();
        CrowdMan3d->update();
        MultiParticleMan->update();
        gBucketMan.mergeBucket(1);
    } else {
        gBucketMan.updateBucket(5);
        if (!cPauseState::isPaused(4)) {
            gBucketMan.updateBucket(3);
        }
    }
    gBucketMan.updateBucket(4);
    if (!Replay->isPlayback() || !Replay->isPlaybackInput()) {
        ViewMan->updateAll();
    }
    mUpdateTick++;
    for (unsigned int i = 0; i < ViewMan->getNumView(); i++) {
        WorldSound->TriggerWorldAudio(ViewMan->getView(i)->getPosition(), i);
    }
}

// One game frame.
void cGame::update()
{
    if (ViewMan->getNumView() >= 2) {
        cAppMan::getAppMan()->mLock30Fps = true;
    } else {
        float rotation = cRenderStateMan::SkyBoxRotation(eRSCamera0);
        cAppMan* appMan = cAppMan::getAppMan();
        appMan->mLock30Fps = rotation > 0.9f;
    }
    preUpdateOnline();
    ScriptEngine->UpdateLoad();
    cFadeScreen::update();
    bool canUpdate;
    if (SSXApp->LoadingModule) {
        IsEnding = 1;
        canUpdate = false;
    } else {
        canUpdate = true;
    }
    if (canUpdate && updateStreamLoading()) {
        if (InputSync) {
            InputSync->preupdate();
        }
        if (updateUI()) {
            updateAI();
            // updateVibration in the PSP build
            for (int i = 0; i < AI->getNumRiders(); i++) {
                AI->getRider(i)->vibrationUpdate();
            }
        }
        if (InputSync) {
            InputSync->postupdate();
        }
    }
    // postUpdateOnline in the PSP build
    if (cCommSystem::mCommSystem) {
        NetConnIdle();
    }
    if (SSXApp->FEAsyncManager) {
        SSXApp->FEAsyncManager->Update();
    }
    updateMessages();
    LoadIndicator->Update();
}
#endif

INCLUDE_ASM("main/game", func_00230E90__Fv);
#ifdef SKIP_ASM
void func_00230E90() {}
#endif

INCLUDE_ASM("main/game", loseFocus__5cGame);
#ifdef SKIP_ASM
// Once the streamer is flushed and the fade is over, clears the screen to black and shuts the in-game
// systems down.
bool cGame::loseFocus()
{
    if (!StreamPause->Flush()) {
        return false;
    }
    if (!cFadeScreen::loseFocus()) {
        return false;
    }
    cGraphicsMan::TheGraphicsMan->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    cGraphicsMan::TheGraphicsMan->mNumViews = 1;
    cDepthFog::Enable() = false;
    cScreenTint::Enable() = false;
    cLightGlow::Enable() = false;
    ScriptEngine->DeInit();
    LoadIndicator->DeInit();
    return true;
}
#endif

INCLUDE_RODATA("main/game", D_0047B538);

INCLUDE_RODATA("main/game", D_0047B548);

INCLUDE_RODATA("main/game", D_0047B558);

INCLUDE_RODATA("main/game", D_0047B570);

INCLUDE_RODATA("main/game", D_0047B580);

INCLUDE_RODATA("main/game", D_0047B590);

INCLUDE_RODATA("main/game", D_0047B5A0);

INCLUDE_RODATA("main/game", D_0047B5B0);

INCLUDE_RODATA("main/game", D_0047B5C0);

INCLUDE_RODATA("main/game", D_0047B5D8);

INCLUDE_RODATA("main/game", D_0047B5E8);

INCLUDE_RODATA("main/game", D_0047B5F8);

INCLUDE_RODATA("main/game", D_0047B608);

INCLUDE_RODATA("main/game", D_0047B618);

INCLUDE_RODATA("main/game", D_0047B628);

INCLUDE_RODATA("main/game", D_0047B640);

INCLUDE_RODATA("main/game", D_0047B650);

INCLUDE_RODATA("main/game", D_0047B660);

INCLUDE_RODATA("main/game", D_0047B678);

INCLUDE_RODATA("main/game", D_0047B688);

INCLUDE_RODATA("main/game", D_0047B698);

INCLUDE_RODATA("main/game", D_0047B6A8);

INCLUDE_RODATA("main/game", D_0047B6B8);

INCLUDE_RODATA("main/game", D_0047B6C8);

INCLUDE_RODATA("main/game", D_0047B6D8);

INCLUDE_RODATA("main/game", D_0047B6E8);

INCLUDE_RODATA("main/game", D_0047B700);

INCLUDE_RODATA("main/game", D_0047B718);

INCLUDE_RODATA("main/game", D_0047B728);

INCLUDE_RODATA("main/game", D_0047B738);

INCLUDE_RODATA("main/game", D_0047B748);

INCLUDE_RODATA("main/game", D_0047B758);

INCLUDE_RODATA("main/game", D_0047B770);

INCLUDE_RODATA("main/game", D_0047B788);

INCLUDE_RODATA("main/game", D_0047B798);

INCLUDE_ASM("main/game", updateState__5cGame);
#ifdef SKIP_ASM
// State IDs (eGFState in the PSP build) count the embedded states in member order from 1; 0 is no state.
void cGame::updateState()
{
    SSXApp->getBE()->getInterface(kInt_Network);
    if (!cBENetworkInterface::networkOpt.bIsNetworkGame && ControllerUnplugged) {
        return;
    }
    if (cPauseState::isPaused(0x20)) {
        return;
    }
    if (mCurrentState != 0) {
        if (mCurrentStateID != kGFSM_Gate || mPendingStateID == 0) {
            mCurrentState->update();
        }
    }
    if (mPendingPreloadStateID != 0) {
        switch (mPendingPreloadStateID) {
        case kGFSM_EventStart:
            mPreloadingState = &mEventStartState;
            break;
        case kGFSM_PreEvent:
            mPreloadingState = &mPreEventState;
            break;
        case kGFSM_Gate:
            mPreloadingState = &mGateState;
            break;
        case kGFSM_Riding:
            mPreloadingState = &mRidingState;
            break;
        case kGFSM_Finishline:
            mPreloadingState = &mFinishlineState;
            break;
        case kGFSM_End:
            mPreloadingState = &mEndState;
            break;
        case kGFSM_PostEvent:
            mPreloadingState = &mPostEventState;
            break;
        case kGFSM_EndWait:
            mPreloadingState = &mEndWaitState;
            break;
        case kGFSM_TransportWait:
            mPreloadingState = &mTransportWaitState;
            break;
        case kGFSM_TrackStart:
            mPreloadingState = &mTrackStartState;
            break;
        case kGFSM_SectionLoad:
            mPreloadingState = &mSectionLoadState;
            break;
        case kGFSM_Podium:
            mPreloadingState = &mPodiumState;
            break;
        case kGFSM_NextHeat:
            mPreloadingState = &mNextHeatState;
            break;
        case kGFSM_UserSelect:
            mPreloadingState = &mUserSelectState;
            break;
        case kGFSM_SessionTeleport:
            mPreloadingState = &mSessionTeleportState;
            break;
        case kGFSM_ReplayStart:
            mPreloadingState = &mReplayStartState;
            break;
        }
        mPreloadStateID = mPendingPreloadStateID;
        mPendingPreloadStateID = 0;
        mPreloadingState->preloadInit();
    }
    if (mPreloadingState != 0) {
        mPreloadingState->preloadUpdate();
    }
    int nextState = mPendingStateID;
    if (nextState == 0) {
        return;
    }
    int startupFlag = mPendingStateStartupFlag;
    if (mCurrentState != 0) {
        mCurrentState->loseFocus();
    }
    mPrevStateID = mCurrentStateID;
    mPrevState = mCurrentState;
    switch (nextState) {
    case kGFSM_EventStart:
        mCurrentState = &mEventStartState;
        mCurrentStateID = kGFSM_EventStart;
        break;
    case kGFSM_PreEvent:
        mCurrentState = &mPreEventState;
        mCurrentStateID = kGFSM_PreEvent;
        break;
    case kGFSM_Gate:
        mCurrentState = &mGateState;
        mCurrentStateID = kGFSM_Gate;
        break;
    case kGFSM_Riding:
        mCurrentState = &mRidingState;
        mCurrentStateID = kGFSM_Riding;
        break;
    case kGFSM_Finishline:
        mCurrentState = &mFinishlineState;
        mCurrentStateID = kGFSM_Finishline;
        break;
    case kGFSM_End:
        mCurrentState = &mEndState;
        mCurrentStateID = kGFSM_End;
        break;
    case kGFSM_PostEvent:
        mCurrentState = &mPostEventState;
        mCurrentStateID = kGFSM_PostEvent;
        break;
    case kGFSM_EndWait:
        mCurrentState = &mEndWaitState;
        mCurrentStateID = kGFSM_EndWait;
        break;
    case kGFSM_TransportWait:
        mCurrentState = &mTransportWaitState;
        mCurrentStateID = kGFSM_TransportWait;
        break;
    case kGFSM_TrackStart:
        mCurrentState = &mTrackStartState;
        mCurrentStateID = kGFSM_TrackStart;
        break;
    case kGFSM_SectionLoad:
        mCurrentState = &mSectionLoadState;
        mCurrentStateID = kGFSM_SectionLoad;
        break;
    case kGFSM_Podium:
        mCurrentState = &mPodiumState;
        mCurrentStateID = kGFSM_Podium;
        break;
    case kGFSM_NextHeat:
        mCurrentState = &mNextHeatState;
        mCurrentStateID = kGFSM_NextHeat;
        break;
    case kGFSM_UserSelect:
        mCurrentState = &mUserSelectState;
        mCurrentStateID = kGFSM_UserSelect;
        break;
    case kGFSM_SessionTeleport:
        mCurrentState = &mSessionTeleportState;
        mCurrentStateID = kGFSM_SessionTeleport;
        break;
    case kGFSM_ReplayStart:
        mCurrentState = &mReplayStartState;
        mCurrentStateID = kGFSM_ReplayStart;
        break;
    }
    mPendingStateID = 0;
    mPendingStateStartupFlag = 0;
    if (mPreloadStateID == mCurrentStateID) {
        mPreloadStateID = 0;
        mPreloadingState = 0;
    }
    if (mCurrentState != 0) {
        ViewMan->updateViewState();
        mCurrentState->gainFocus(startupFlag);
    }
}
#endif

INCLUDE_ASM("main/game", setState__5cGameiib);
#ifdef SKIP_ASM
void cGame::setState(int iNextState, int startupFlag, bool bForce)
{
    mPendingStateID = iNextState;
    mPendingStateStartupFlag = startupFlag;
    if (bForce)
    {
        updateState();
    }
}
#endif

INCLUDE_ASM("main/game", setPreloadState__5cGamei);
#ifdef SKIP_ASM
void cGame::setPreloadState(int iNextState)
{
    mPendingPreloadStateID = iNextState;
}
#endif

INCLUDE_ASM("main/game", cancelPreloadingState__5cGame);
#ifdef SKIP_ASM
// Unnamed (not in the PSP build): drops a pending preload and cancels the one in progress.
void cGame::cancelPreloadingState()
{
    if (mPendingPreloadStateID != 0) {
        mPendingPreloadStateID = 0;
    }
    if (mPreloadStateID != 0) {
        mPreloadingState->preloadCancel();
        mPreloadStateID = 0;
        mPreloadingState = 0;
    }
}
#endif

INCLUDE_ASM("main/game", isPreloadedStateReady__5cGame);
#ifdef SKIP_ASM
bool cGame::isPreloadedStateReady()
{
    if (mPendingPreloadStateID != 0) {
        return false;
    }
    if (!mPreloadingState) {
        return true;
    }
    return mPreloadingState->isPreloadComplete();
}
#endif

INCLUDE_ASM("main/game", doNextState__5cGame);
#ifdef SKIP_ASM
void cGame::doNextState()
{
    if (mCurrentState) {
        mCurrentState->gotoNextState();
    }
}
#endif

INCLUDE_ASM("main/game", writeToReplayFrame__5cGameP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGame::writeToReplayFrame(cReplayFramePtr* data)
{
    FlagManager->writeToReplayFrame(data);
    SnowFall->writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&mCurrentStateID), sizeof(mCurrentStateID));
    data->write(reinterpret_cast<const char*>(&mPrevStateID), sizeof(mPrevStateID));
    data->write(reinterpret_cast<const char*>(&mPendingStateID), sizeof(mPendingStateID));
    data->write(reinterpret_cast<const char*>(&mPendingStateStartupFlag), sizeof(mPendingStateStartupFlag));
    mEventStartState.writeToReplayFrame(data);
    mPreEventState.writeToReplayFrame(data);
    mGateState.writeToReplayFrame(data);
    mRidingState.writeToReplayFrame(data);
    mFinishlineState.writeToReplayFrame(data);
    mEndState.writeToReplayFrame(data);
    mPostEventState.writeToReplayFrame(data);
    mEndWaitState.writeToReplayFrame(data);
    mTransportWaitState.writeToReplayFrame(data);
    mTrackStartState.writeToReplayFrame(data);
    mSectionLoadState.writeToReplayFrame(data);
    mPodiumState.writeToReplayFrame(data);
    mNextHeatState.writeToReplayFrame(data);
    mUserSelectState.writeToReplayFrame(data);
    mSessionTeleportState.writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("main/game", readFromReplayFrame__5cGameP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGame::readFromReplayFrame(cReplayFramePtr* data)
{
    FlagManager->readFromReplayFrame(data);
    SnowFall->readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(&mCurrentStateID), sizeof(mCurrentStateID));
    data->read(reinterpret_cast<char*>(&mPrevStateID), sizeof(mPrevStateID));
    data->read(reinterpret_cast<char*>(&mPendingStateID), sizeof(mPendingStateID));
    data->read(reinterpret_cast<char*>(&mPendingStateStartupFlag), sizeof(mPendingStateStartupFlag));
    mEventStartState.readFromReplayFrame(data);
    mPreEventState.readFromReplayFrame(data);
    mGateState.readFromReplayFrame(data);
    mRidingState.readFromReplayFrame(data);
    mFinishlineState.readFromReplayFrame(data);
    mEndState.readFromReplayFrame(data);
    mPostEventState.readFromReplayFrame(data);
    mEndWaitState.readFromReplayFrame(data);
    mTransportWaitState.readFromReplayFrame(data);
    mTrackStartState.readFromReplayFrame(data);
    mSectionLoadState.readFromReplayFrame(data);
    mPodiumState.readFromReplayFrame(data);
    mNextHeatState.readFromReplayFrame(data);
    mUserSelectState.readFromReplayFrame(data);
    mSessionTeleportState.readFromReplayFrame(data);
    switch (mCurrentStateID) {
    case kGFSM_Null:
        mCurrentState = 0;
        break;
    case kGFSM_EventStart:
        mCurrentState = &mEventStartState;
        break;
    case kGFSM_PreEvent:
        mCurrentState = &mPreEventState;
        break;
    case kGFSM_Gate:
        mCurrentState = &mGateState;
        break;
    case kGFSM_Riding:
        mCurrentState = &mRidingState;
        break;
    case kGFSM_Finishline:
        mCurrentState = &mFinishlineState;
        break;
    case kGFSM_End:
        mCurrentState = &mEndState;
        break;
    case kGFSM_PostEvent:
        mCurrentState = &mPostEventState;
        break;
    case kGFSM_EndWait:
        mCurrentState = &mEndWaitState;
        break;
    case kGFSM_TransportWait:
        mCurrentState = &mTransportWaitState;
        break;
    case kGFSM_TrackStart:
        mCurrentState = &mTrackStartState;
        break;
    case kGFSM_SectionLoad:
        mCurrentState = &mSectionLoadState;
        break;
    case kGFSM_Podium:
        mCurrentState = &mPodiumState;
        break;
    case kGFSM_NextHeat:
        mCurrentState = &mNextHeatState;
        break;
    case kGFSM_UserSelect:
        mCurrentState = &mUserSelectState;
        break;
    case kGFSM_SessionTeleport:
        mCurrentState = &mSessionTeleportState;
        break;
    case kGFSM_ReplayStart:
        mCurrentState = &mReplayStartState;
        break;
    default:
        mCurrentState = 0;
        mCurrentStateID = 0;
        break;
    }
    switch (mPrevStateID) {
    case kGFSM_Null:
        mPrevState = 0;
        break;
    case kGFSM_EventStart:
        mPrevState = &mEventStartState;
        break;
    case kGFSM_PreEvent:
        mPrevState = &mPreEventState;
        break;
    case kGFSM_Gate:
        mPrevState = &mGateState;
        break;
    case kGFSM_Riding:
        mPrevState = &mRidingState;
        break;
    case kGFSM_Finishline:
        mPrevState = &mFinishlineState;
        break;
    case kGFSM_End:
        mPrevState = &mEndState;
        break;
    case kGFSM_PostEvent:
        mPrevState = &mPostEventState;
        break;
    case kGFSM_EndWait:
        mPrevState = &mEndWaitState;
        break;
    case kGFSM_TransportWait:
        mPrevState = &mTransportWaitState;
        break;
    case kGFSM_TrackStart:
        mPrevState = &mTrackStartState;
        break;
    case kGFSM_SectionLoad:
        mPrevState = &mSectionLoadState;
        break;
    case kGFSM_Podium:
        mPrevState = &mPodiumState;
        break;
    case kGFSM_NextHeat:
        mPrevState = &mNextHeatState;
        break;
    case kGFSM_UserSelect:
        mPrevState = &mUserSelectState;
        break;
    case kGFSM_SessionTeleport:
        mPrevState = &mSessionTeleportState;
        break;
    case kGFSM_ReplayStart:
        mPrevState = &mReplayStartState;
        break;
    default:
        mPrevState = 0;
        mPrevStateID = 0;
        break;
    }
}
#endif

INCLUDE_ASM("main/game", activatePauseMenu__5cGameb);
#ifdef SKIP_ASM
// Works out who may pause: an unplugged controller of a local player pauses at once (and its player owns the
// pause menu); otherwise the first local player holding the menu button does, if pausing is allowed now.
// Never during an online race. Returns whether the pause menu should open.
bool cGame::activatePauseMenu(bool inOverlay)
{
    if (cGameComm::mGameComm && cGameComm::mGameComm->mDisplayError > 0) {
        return false;
    }
    unsigned int unplugged = 0;
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int owner = -1;
    if (Replay->Loaded) {
        int pad = Replay->PadNum;
        if (!SSXApp->getInput(pad)->isActive()) {
            unplugged = 1 << pad;
        } else if (!cMoviePlayer::m_isPlaying && SSXApp->getInput(pad)->getState(kIS_MenuButton)) {
            owner = pad;
        }
    } else {
        for (int i = 0; i < AI->getNumPlayers(); i++) {
            if (AI->Players[i]->Local) {
                int pad = players->getRiderCtrlID(i);
                if (!SSXApp->getInput(pad)->isActive()) {
                    unplugged |= 1 << pad;
                } else if (owner < 0 && !cMoviePlayer::m_isPlaying && SSXApp->getInput(pad)->getState(kIS_MenuButton)) {
                    owner = pad;
                }
            }
        }
    }
    ControllerUnplugged = unplugged;
    if (unplugged) {
        if (owner < 0) {
            owner = 0;
            for (int i = 0; i < AI->NumberOfPlayersAllocated; i++) {
                if (AI->Players[i]->Local) {
                    int pad = players->getRiderCtrlID(i);
                    if (SSXApp->getInput(pad)->isActive()) {
                        owner = pad;
                        break;
                    }
                }
            }
        }
        PauseOwner = owner;
        return true;
    }
    if (owner < 0) {
        return false;
    }
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(cBE::getBE()->getInterface(kInt_Network));
    if (network->getIsNetworkGame() || canUserActivatePauseMenu()) {
        PauseOwner = owner;
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("main/game", canUserActivatePauseMenu__5cGame);
#ifdef SKIP_ASM
// Not during (or while switching to) states 1, 5, 10 or 14, nor while a script forbids it.
bool cGame::canUserActivatePauseMenu()
{
    int pending = mPendingStateID;
    if (pending != kGFSM_Null) {
        if (pending == kGFSM_Finishline || pending == kGFSM_UserSelect || pending == kGFSM_EventStart || pending == kGFSM_TrackStart) {
            return false;
        }
    }
    bool allowed = false;
    if (ScriptEngine->IsPauseMenuAllowed()) {
        int current = mCurrentStateID;
        allowed = current != kGFSM_Finishline && current != kGFSM_UserSelect && current != kGFSM_EventStart && current != kGFSM_TrackStart;
    }
    return allowed;
}
#endif

// A vertex of the unit quad (the layout of tBxVertex, with an empty constructor: retail runs a constructor loop
// over the four of them). Size 0x30. (The real name isn't known.)
struct tSplashVertex {
    tSplashVertex() {}

    /* 0x00 */ float u;
    /* 0x04 */ float v;
    /* 0x08 */ float one;
    /* 0x0C */ float pad;
    /* 0x10 */ int r;
    /* 0x14 */ int g;
    /* 0x18 */ int b;
    /* 0x1C */ int a;
    /* 0x20 */ t4Vector p;
};

void drawSplash(void* unused, int texture);

INCLUDE_ASM("main/game", drawSplash__FPvi);
#ifdef SKIP_ASM
// Draws the unit square with texture texture (cLoadScreen::drawSplash in DevvyDont's decomp; name kept func_): four
// neutral-coloured vertices from (0, 0) to (1, 1) through the triangle-strip slot. The first argument is unused.
void drawSplash(void*, int texture)
{
    tSplashVertex verts[4];
    t4Vector corner;

    for (int i = 0; i < 4; i++) {
        verts[i].a = 0x80;
        verts[i].r = 0x80;
        verts[i].g = 0x80;
        verts[i].b = 0x80;
        verts[i].one = 1.0f;
    }
    corner.Vector.X = 0.0f;
    corner.Vector.Y = 0.0f;
    corner.Vector.Z = 0.0f;
    corner.Vector.W = 1.0f;
    verts[0].p = corner;
    corner.Vector.X = 1.0f;
    corner.Vector.Y = 0.0f;
    corner.Vector.Z = 0.0f;
    verts[1].p = corner;
    corner.Vector.X = 0.0f;
    corner.Vector.Y = 1.0f;
    corner.Vector.Z = 0.0f;
    verts[2].p = corner;
    corner.Vector.X = 1.0f;
    corner.Vector.Y = 1.0f;
    corner.Vector.Z = 0.0f;
    verts[3].p = corner;
    verts[0].u = 0.0f;
    verts[0].v = 0.0f;
    verts[1].u = 1.0f;
    verts[1].v = 0.0f;
    verts[2].u = 0.0f;
    verts[2].v = 1.0f;
    verts[3].u = 1.0f;
    verts[3].v = 1.0f;
    cGraphicsMan::TheGraphicsMan->SetTexture(texture, 0);
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, reinterpret_cast<const tBxVertex*>(verts), 0);
}
#endif
