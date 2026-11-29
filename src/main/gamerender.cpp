#ifdef SKIP_ASM
#pragma implementation "game.h"
#endif
#include "common.h"
#include "main/gamemodeman.h"
#include "visualfx/aivisualeffectsman.h"
#include "object/objnode.h"
#include "main/game.h"

// The SSX stats manager (members not decompiled yet). update and render are empty on the PS2.
class cSSXStatsMan {
public:
    void update();
    void render();

    char Unknown0[4];
};

// The object node that updates and renders the SSX stats manager. Size 0x14.

class cSSXStatsObjNode : public cObjNode {
public:
    ~cSSXStatsObjNode();
    void update();
    void render();

    /* 0x10 */ cSSXStatsMan* SSXStatsMan;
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

INCLUDE_ASM("main/gamerender", func_00244280);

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

INCLUDE_ASM("main/gamerender", func_002442C8);

INCLUDE_ASM("main/gamerender", getSurfPropCache__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getWorldSound__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", func_002442E0);

INCLUDE_ASM("main/gamerender", func_002442E8);

INCLUDE_ASM("main/gamerender", getCutSceneTransitionman__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", getFlagManager__5cGame);
#ifdef SKIP_ASM
// Inline in main/game.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("main/gamerender", func_00244300);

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

INCLUDE_ASM("main/gamerender", func_00244328);

INCLUDE_ASM("main/gamerender", func_00244330);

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

INCLUDE_ASM("main/gamerender", func_002443F0);

INCLUDE_ASM("main/gamerender", func_002443F8);

INCLUDE_ASM("main/gamerender", func_00244400__6cInputP9cInputPad);

INCLUDE_ASM("main/gamerender", func_00244408__6cInputP9cInputMap);

INCLUDE_ASM("main/gamerender", func_00244410);

INCLUDE_ASM("main/gamerender", func_00244478);

INCLUDE_ASM("main/gamerender", func_002444A8);

INCLUDE_ASM("main/gamerender", func_002444D8);

INCLUDE_ASM("main/gamerender", func_002444F0);

INCLUDE_ASM("main/gamerender", func_00244520);

INCLUDE_ASM("main/gamerender", func_00244528__Fv);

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

INCLUDE_ASM("main/gamerender", func_002445C0);

INCLUDE_ASM("main/gamerender", func_002445F0);

INCLUDE_ASM("main/gamerender", func_00244620__Fv);

INCLUDE_ASM("main/gamerender", func_00244628__Fv);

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

INCLUDE_ASM("main/gamerender", func_00244720);

INCLUDE_ASM("main/gamerender", func_00244750);

INCLUDE_ASM("main/gamerender", func_00244758);

INCLUDE_ASM("main/gamerender", func_00244760);

INCLUDE_ASM("main/gamerender", func_00244768);

INCLUDE_ASM("main/gamerender", func_00244770);

INCLUDE_ASM("main/gamerender", func_00244790);

INCLUDE_ASM("main/gamerender", func_002447B0);

INCLUDE_ASM("main/gamerender", func_002447C0);

INCLUDE_ASM("main/gamerender", func_002447C8);

INCLUDE_ASM("main/gamerender", func_002447D8);

INCLUDE_ASM("main/gamerender", func_002447F0);

INCLUDE_ASM("main/gamerender", func_00244810);

INCLUDE_ASM("main/gamerender", func_00244830);

INCLUDE_ASM("main/gamerender", func_00244838);

INCLUDE_ASM("main/gamerender", func_00244840);

INCLUDE_ASM("main/gamerender", func_00244848);

INCLUDE_ASM("main/gamerender", func_00244850);

INCLUDE_ASM("main/gamerender", func_00244858);

INCLUDE_ASM("main/gamerender", CallbackMemcard__17cMCOverlayManager);

INCLUDE_ASM("main/gamerender", CallbackFalse__17cMCOverlayManager);

INCLUDE_ASM("main/gamerender", CallbackTrue__17cMCOverlayManager);

INCLUDE_ASM("main/gamerender", Callbackpdate__17cMCOverlayManageri);

INCLUDE_ASM("main/gamerender", func_00244880);

INCLUDE_ASM("main/gamerender", func_00244888);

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

