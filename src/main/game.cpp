#include "common.h"
#include "eamath.h"
#include "camera/cameracontroller.h"
#include "scripter/ssxscriptengine.h"
#include "main/game.h"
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
#include "visualfx/depthfog.h"
#include "render/screentint.h"
#include "visualfx/lightglow.h"
#include "object/railmannode.h"
#include "object/particlenode.h"

// Unnamed section-unload functions of main/crowdman2d and object/crowdman3d, and the objects they take
// (see docs/unnamed_symbols.md).
extern void* D_004A2A00;
extern void* D_004A3FF0;
void func_00229408(void* crowd, unsigned int section);
void func_00343C08(void* crowd, unsigned int section);
// Their restart functions, called by cGame::partialRestart with the same crowd objects (Unknown38/Unknown3C).
void func_00229498(void* crowd);
void func_00343BC0(void* crowd);

INCLUDE_ASM("main/game", __12cGameViewManUi);
#ifdef SKIP_ASM
// Makes the players' cameras; split screen draws less far.
cGameViewMan::cGameViewMan(unsigned int numPlayers)
{
    m_uiNumPlayers = numPlayers;
    float farPlane = 30000.0f;
    if (numPlayers >= 2) {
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
    m_GFState = 0;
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
    case 3:
    case 4:
    case 5: {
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

INCLUDE_ASM("main/game", load__5cGame);

INCLUDE_ASM("main/game", loadTrack__5cGame);

INCLUDE_ASM("main/game", purge__5cGame);

INCLUDE_ASM("main/game", gainFocus__5cGame);
#ifdef SKIP_ASM
// Brings the game back to the front: drops the front end's strings, then restarts the in-game systems.
void cGame::gainFocus()
{
    SSXApp->getFELocale()->unloadFE();
    cOVStateManager::mpPDATemplate = 0;
    LoadIndicator->Init();
    ScriptEngine->Init();
    cBezierMan::getBezierMan()->unknownSlot17();
    cBezierMan::getBezierMan()->unknownSlot4();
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
    cBucketMan& buckets = TheBucketMan;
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
    cBucketMan* buckets = &TheBucketMan;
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
    func_00229498(Unknown38);
    func_00343BC0(Unknown3C);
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
    setState(1, 2, true);
    cAudioInterface::bxAudio()->RestartEvent();
}
#endif

INCLUDE_ASM("main/game", sectionLoaded__5cGameUi);
#ifdef SKIP_ASM
void cGame::sectionLoaded(unsigned int section)
{
    if (AI != 0 && AI->getFocusMan() != 0) {
        AI->getFocusMan()->forceupdate();
    }
}
#endif

INCLUDE_ASM("main/game", sectionUnloading__5cGameUi);
#ifdef SKIP_ASM
// Drops everything that belongs to a world section that is being unloaded.
void cGame::sectionUnloading(unsigned int section)
{
    cRailManNode::unloadSection(section);
    cBucketMan& buckets = TheBucketMan; // retail takes the address before the other calls
    func_00229408(D_004A2A00, section);
    func_00343C08(D_004A3FF0, section);
    cMultiParticleMan::TheMultiParticleMan->unloadSection(section);
    buckets.mergeBucket(1);
    buckets.purgeBucket(1, section);
    buckets.purgeBucket(8, section);
    if (AI != 0 && AI->getFocusMan() != 0) {
        AI->getFocusMan()->purgesection(section);
        AI->getFocusMan()->purgesection(0x80);
    }
    WScriptMan->unloadSection(section);
}
#endif

INCLUDE_ASM("main/game", loadWScriptManSection__5cGameUi);
#ifdef SKIP_ASM
// Starts the section's world scripts once their data is in the cache.
void cGame::loadWScriptManSection(unsigned int section)
{
    if (cWorld::getTheWorld()->getWScriptCache()->hasScriptData(section)) {
        cWScriptMan::TheWScriptMan->loadSection(section);
    }
}
#endif

INCLUDE_ASM("main/game", exit__5cGameb);
#ifdef SKIP_ASM
// Leaves the race, loading either the race again or the front end.
void cGame::exit(bool restart)
{
    getReplay()->stopAutoReplay();
    setState(6, 0, false);
    if (cGameComm::instance) {
        cGameComm::instance->gameExit();
    }
    if (D_004A33F4) {
        func_00266DF8(D_004A33F4);
    }
    if (restart) {
        SSXApp->setNextModule(new ("PreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
    } else {
        SSXApp->setNextModule(new ("PreFELoad", 0x100, 0) cPreFELoadScreen);
    }
}
#endif

INCLUDE_ASM("main/game", func_00230558);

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
// The order the object buckets are drawn in; the real name isn't known.
extern const int D_004428D8[6];

void cGame::renderBuckets()
{
    cBucketMan& buckets = TheBucketMan;
    for (int i = 0; i < 6; i++) {
        buckets.renderBucket(D_004428D8[i]);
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
cSplashManager* cGame::getSplashManager(int player)
{
    return SplashManager[player];
}
#endif

INCLUDE_ASM("main/game", update__5cGame);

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

INCLUDE_ASM("main/game", updateState__5cGame);

INCLUDE_ASM("main/game", setState__5cGameiib);
#ifdef SKIP_ASM
void cGame::setState(int state, int startupFlag, bool update)
{
    mPendingStateID = state;
    mPendingStateStartupFlag = startupFlag;
    if (update)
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

INCLUDE_ASM("main/game", func_00231280);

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

INCLUDE_ASM("main/game", readFromReplayFrame__5cGameP15cReplayFramePtr);

INCLUDE_ASM("main/game", activatePauseMenu__5cGameb);

INCLUDE_ASM("main/game", canUserActivatePauseMenu__5cGame);
#ifdef SKIP_ASM
// Not during (or while switching to) states 1, 5, 10 or 14, nor while a script forbids it.
bool cGame::canUserActivatePauseMenu()
{
    int pending = mPendingStateID;
    if (pending != 0) {
        if (pending == 5 || pending == 14 || pending == 1 || pending == 10) {
            return false;
        }
    }
    bool allowed = false;
    if (ScriptEngine->IsPauseMenuAllowed()) {
        int current = mCurrentStateID;
        allowed = current != 5 && current != 14 && current != 1 && current != 10;
    }
    return allowed;
}
#endif

