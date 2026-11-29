#ifdef SKIP_ASM
#pragma implementation "game.h"
#pragma implementation "memcard.h"
#endif
#include "common.h"
#include "main/gamemodeman.h"
#include "visualfx/aivisualeffectsman.h"
#include "object/objnode.h"
#include "main/game.h"
#include "util/ssxstatsman.h"
#include "main/memcard.h"
#include "util/bxustr.h"
#include "input/input.h"
#include "visualfx/visualeffectsman.h"

// The object node that updates and renders the SSX stats manager. Size 0x14.

class cSSXStatsObjNode : public cObjNode {
public:
    ~cSSXStatsObjNode();
    void update();
    void render();

    /* 0x10 */ cSSXStatsMan* SSXStatsMan;
};

// The object node that updates and renders the visual effects manager (cGame's VisualEffectsMan). Size 0x14.
class cVisualEffectsObjNode : public cObjNode {
public:
    ~cVisualEffectsObjNode();
    void update();
    void render();

    /* 0x10 */ cVisualEffectsMan* VisualEffectsMan;
};

// An unnamed class (vtable 0x0047D0E8; see docs/unnamed_symbols.md): its slots 2 and 3.
struct tUnknownVtable47D0E8 {
    int func_002443F0(int value);
    int func_002443F8();
};

// The object node that updates and renders the AI visual effects. Size 0x14.
class cAIVisualEffectsObjNode : public cObjNode {
public:
    ~cAIVisualEffectsObjNode();
    void update();
    void render();

    /* 0x10 */ cAIVisualEffectsMan* AIVisualEffectsMan;
};

INCLUDE_ASM("main/gamerender", set__11cPauseState11tPauseState);
#ifdef SKIP_ASM
// Replaces the state on top of the stack.
void cPauseState::set(tPauseState state)
{
    Flags = FlagsTable[state];
    Stack[StackIdx] = state;
}
#endif

INCLUDE_ASM("main/gamerender", getCurrentState__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getPreviousState__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getCurrentStateInstance__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getNash__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getWorld__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getDebugFont__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getMenuSys__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getAI__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getUI__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getReplay__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getFXLoader__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getSurfPropCache__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getWorldSound__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getAIVisualEffectsObjNode__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getVisualEffectsObjNode__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getCutSceneTransitionman__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getFlagManager__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getSnowFall__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getPlaybackMan__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getSectionMan__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getInputSync__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getSkyBox__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", func_00244328__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", func_00244330__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getMultiParticleMan__C5cGame);
#ifdef SKIP_ASM
cMultiParticleMan* cGame::getMultiParticleMan() const
{
    return MultiParticleMan;
}
#endif

INCLUDE_ASM("main/gamerender", getInstanceMan__C5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getOcclusionMan__C5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getWorldLightMan__C5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getLoadIndicator__C5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getControllerUnplugged__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getViewMan__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getGameView__5cGameUi);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getNumGameView__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getCurrentRenderView__5cGame);
#ifdef SKIP_ASM
cCamera* cGame::getCurrentRenderView()
{
    return ViewMan->getCurrentView();
}
#endif

INCLUDE_ASM("main/gamerender", getCurrentRenderViewNum__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", func_002443C0);

INCLUDE_ASM("main/gamerender", func_002443F0__20tUnknownVtable47D0E8i);
#ifdef SKIP_ASM
int tUnknownVtable47D0E8::func_002443F0(int value)
{
    return value;
}
#endif

INCLUDE_ASM("main/gamerender", func_002443F8__20tUnknownVtable47D0E8);
#ifdef SKIP_ASM
int tUnknownVtable47D0E8::func_002443F8()
{
    return 1;
}
#endif

INCLUDE_ASM("main/gamerender", func_00244400__6cInputP9cInputPad);
#ifdef SKIP_ASM
void cInput::func_00244400(cInputPad* pad)
{
    Pad = pad;
}
#endif

INCLUDE_ASM("main/gamerender", func_00244408__6cInputP9cInputMap);
#ifdef SKIP_ASM
void cInput::func_00244408(cInputMap* map)
{
    Map = map;
}
#endif

INCLUDE_ASM("main/gamerender", _$_21cVisualEffectsObjNode);
#ifdef SKIP_ASM
cVisualEffectsObjNode::~cVisualEffectsObjNode()
{
    delete VisualEffectsMan;
}
#endif

INCLUDE_ASM("main/gamerender", update__21cVisualEffectsObjNode);
#ifdef SKIP_ASM
void cVisualEffectsObjNode::update()
{
    VisualEffectsMan->update();
}
#endif

INCLUDE_ASM("main/gamerender", render__21cVisualEffectsObjNode);
#ifdef SKIP_ASM
void cVisualEffectsObjNode::render()
{
    VisualEffectsMan->render();
}
#endif

INCLUDE_ASM("main/gamerender", func_002444D8);

INCLUDE_ASM("main/gamerender", func_002444F0);

INCLUDE_ASM("main/gamerender", func_00244520__FP12cGameModeMan);
#ifdef SKIP_ASM
void func_00244520(cGameModeMan* manager)
{
    D_004A2C70 = manager;
}
#endif

INCLUDE_ASM("main/gamerender", init__16cGameModeHandler);
#ifdef SKIP_ASM
void cGameModeHandler::init()
{
}
#endif

INCLUDE_ASM("main/gamerender", riderCheckpointHit__16cGameModeHandlerii);
#ifdef SKIP_ASM
bool cGameModeHandler::riderCheckpointHit(int aiIndex, int checkpoint)
{
    return true;
}
#endif

INCLUDE_ASM("main/gamerender", riderGateHit__16cGameModeHandlerii);
#ifdef SKIP_ASM
void cGameModeHandler::riderGateHit(int aiIndex, int gate)
{
}
#endif

INCLUDE_ASM("main/gamerender", raceFinish__16cGameModeHandleri);
#ifdef SKIP_ASM
void cGameModeHandler::raceFinish(int aiIndex)
{
}
#endif

INCLUDE_ASM("main/gamerender", getHeatScore__16cGameModeHandlerii);
#ifdef SKIP_ASM
int cGameModeHandler::getHeatScore(int aiIndex, int heat)
{
    return 0;
}
#endif

INCLUDE_ASM("main/gamerender", writeToReplayFrame__16cGameModeHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGameModeHandler::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("main/gamerender", readFromReplayFrame__16cGameModeHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGameModeHandler::readFromReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("main/gamerender", _$_19cGMFreestyleHandler);
#ifdef SKIP_ASM
cGMFreestyleHandler::~cGMFreestyleHandler() {}
#endif

INCLUDE_ASM("main/gamerender", _$_14cGMRaceHandler);
#ifdef SKIP_ASM
cGMRaceHandler::~cGMRaceHandler() {}
#endif

INCLUDE_ASM("main/gamerender", _$_16cGMMPRaceHandler);
#ifdef SKIP_ASM
cGMMPRaceHandler::~cGMMPRaceHandler() {}
#endif

INCLUDE_ASM("main/gamerender", _$_17cGMMPSlopeHandler);
#ifdef SKIP_ASM
cGMMPSlopeHandler::~cGMMPSlopeHandler() {}
#endif

INCLUDE_ASM("main/gamerender", writeToReplayFrame__17cGMMPSlopeHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGMMPSlopeHandler::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("main/gamerender", readFromReplayFrame__17cGMMPSlopeHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGMMPSlopeHandler::readFromReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("main/gamerender", _$_18cGMFreerideHandler);
#ifdef SKIP_ASM
cGMFreerideHandler::~cGMFreerideHandler() {}
#endif

INCLUDE_ASM("main/gamerender", _$_14cGMTimeHandler);
#ifdef SKIP_ASM
cGMTimeHandler::~cGMTimeHandler()
{
}
#endif

INCLUDE_ASM("main/gamerender", _$_19cGMRivalTimeHandler);
#ifdef SKIP_ASM
cGMRivalTimeHandler::~cGMRivalTimeHandler() {}
#endif

INCLUDE_ASM("main/gamerender", _$_20cGMRivalPointHandler);
#ifdef SKIP_ASM
cGMRivalPointHandler::~cGMRivalPointHandler() {}
#endif

INCLUDE_ASM("main/gamerender", _$_15cGMPointHandler);
#ifdef SKIP_ASM
cGMPointHandler::~cGMPointHandler() {}
#endif

INCLUDE_ASM("main/gamerender", _$_15cGMDebugHandler);
#ifdef SKIP_ASM
cGMDebugHandler::~cGMDebugHandler() {}
#endif

INCLUDE_ASM("main/gamerender", getMemCard__C17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", GetState__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", isInSaveOperation__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", isInDeleteOperation__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", isInLoadOperation__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", func_00244790__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", func_002447B0__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", func_002447C0__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", forceCardStatusAck__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", func_002447D8__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", setNewFileName__17cMCOverlayManagerPCUs);
#ifdef SKIP_ASM
void cMCOverlayManager::setNewFileName(const unsigned short* name)
{
    strcpy(mNewFileName, name);
}
#endif

INCLUDE_ASM("main/gamerender", setNewFileName__17cMCOverlayManagerPCc);
#ifdef SKIP_ASM
void cMCOverlayManager::setNewFileName(const char* name)
{
    strcpy(mNewFileName, name);
}
#endif

INCLUDE_ASM("main/gamerender", getNewFileName__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", PollForFullCard__17cMCOverlayManagerb);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", func_00244840__17cMCOverlayManagerb);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", func_00244848__17cMCOverlayManagerb);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", func_00244850__17cMCOverlayManagerb);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", func_00244858__17cMCOverlayManagerb);
#ifdef SKIP_ASM
// Inline in main/memcard.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", CallbackMemcard__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::CallbackMemcard()
{
}
#endif

INCLUDE_ASM("main/gamerender", CallbackFalse__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::CallbackFalse()
{
    return false;
}
#endif

INCLUDE_ASM("main/gamerender", CallbackTrue__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::CallbackTrue()
{
    return true;
}
#endif

INCLUDE_ASM("main/gamerender", Callbackpdate__17cMCOverlayManageri);
#ifdef SKIP_ASM
bool cMCOverlayManager::Callbackpdate(int)
{
    return false;
}
#endif

INCLUDE_ASM("main/gamerender", func_00244880);

INCLUDE_ASM("main/gamerender", func_00244888__5cGame);
#ifdef SKIP_ASM
bool cGame::func_00244888()
{
    ViewMan->updateStreamFocus();
    if (Unknown9C) {
        return false;
    }
    if (!ViewMan->isStreamReady()) {
        Unknown9C = 1;
        UnknownA0 = 1;
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("main/gamerender", _$_23cAIVisualEffectsObjNode);
#ifdef SKIP_ASM
cAIVisualEffectsObjNode::~cAIVisualEffectsObjNode()
{
    delete AIVisualEffectsMan;
}
#endif

INCLUDE_ASM("main/gamerender", update__23cAIVisualEffectsObjNode);
#ifdef SKIP_ASM
void cAIVisualEffectsObjNode::update()
{
    AIVisualEffectsMan->update();
}
#endif

INCLUDE_ASM("main/gamerender", render__23cAIVisualEffectsObjNode);
#ifdef SKIP_ASM
void cAIVisualEffectsObjNode::render()
{
    AIVisualEffectsMan->render();
}
#endif

INCLUDE_ASM("main/gamerender", _$_16cSSXStatsObjNode);
#ifdef SKIP_ASM
cSSXStatsObjNode::~cSSXStatsObjNode()
{
    delete SSXStatsMan;
}
#endif

INCLUDE_RODATA("main/gamerender", D_0047D008);

INCLUDE_ASM("main/gamerender", update__16cSSXStatsObjNode);
#ifdef SKIP_ASM
void cSSXStatsObjNode::update()
{
    SSXStatsMan->update();
}
#endif

INCLUDE_ASM("main/gamerender", render__16cSSXStatsObjNode);
#ifdef SKIP_ASM
void cSSXStatsObjNode::render()
{
    SSXStatsMan->render();
}
#endif

