#include "common.h"
#include "replay/replay.h"
#include "replay/frame.h"
#include "replay/replaycache.h"
#include "bx/memman.h"
#include "ai/ai.h"
#include "main/game.h"
#include "main/ssxapp.h"

INCLUDE_ASM("replay/replay", func_0026ED98);

INCLUDE_ASM("replay/replay", func_0026EDD8);

INCLUDE_ASM("replay/replay", func_0026EE68);

INCLUDE_ASM("replay/replay", func_0026EEA0);

INCLUDE_ASM("replay/replay", func_0026EF30);

INCLUDE_ASM("replay/replay", func_0026EF80);

INCLUDE_ASM("replay/replay", __7cReplay);

INCLUDE_ASM("replay/replay", _$_7cReplay);

INCLUDE_ASM("replay/replay", init__7cReplay);

INCLUDE_ASM("replay/replay", reset__7cReplay);

INCLUDE_ASM("replay/replay", purge__7cReplay);
#ifdef SKIP_ASM
void cReplay::purge()
{
    for (int i = 0; i < MaxFrames; i++) {
        Frames[i].purgeBlock();
    }
    FrameList.reset();
    FreeFrameList.reset();
}
#endif

INCLUDE_ASM("replay/replay", frameSync__7cReplay);
#ifdef SKIP_ASM
void cReplay::frameSync() {}
#endif

INCLUDE_ASM("replay/replay", setReplayState__7cReplay12tReplayState);
#ifdef SKIP_ASM
void cReplay::setReplayState(tReplayState state)
{
    State = state;
}
#endif

INCLUDE_ASM("replay/replay", func_0026F4A8);

INCLUDE_ASM("replay/replay", startRace__7cReplay);
#ifdef SKIP_ASM
void cReplay::startRace()
{
    if (isActive())
    {
        if (State == kPreRace)
        {
            setReplayState(kStartRace);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_0026F7F8);

INCLUDE_ASM("replay/replay", func_0026F850);

INCLUDE_ASM("replay/replay", func_0026F898);

INCLUDE_ASM("replay/replay", func_0026F8A0);

INCLUDE_ASM("replay/replay", stopReplay__7cReplay);

INCLUDE_ASM("replay/replay", func_0026FA50);

INCLUDE_ASM("replay/replay", updateCameraSelect__7cReplay);

INCLUDE_ASM("replay/replay", func_0026FB88);

INCLUDE_ASM("replay/replay", func_0026FE50);

INCLUDE_ASM("replay/replay", addCache__7cReplay);
#ifdef SKIP_ASM
// Builds an input cache in the first free slot; returns 0 if both are taken.
cReplayCache* cReplay::addCache()
{
    for (int i = 0; i < 2; i++) {
        if (InputCache[i] == 0) {
            InputCache[i] = new ("ReplayCache", 0, 0) cReplayCache;
            return InputCache[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_002700D8);

INCLUDE_ASM("replay/replay", allocReplayFrame__7cReplay);

INCLUDE_ASM("replay/replay", freeOneReplayFrame__7cReplay);

INCLUDE_ASM("replay/replay", func_00270238);

INCLUDE_ASM("replay/replay", isPauseAI__C7cReplay);
#ifdef SKIP_ASM
// Whether the AI should hold still for the current replay state.
bool cReplay::isPauseAI() const
{
    bool pause = false;
    switch (State) {
    case kGamePlayback:
    case kPlaybackStart:
        if (!NextFrame) {
            pause = true;
        }
        if (!(PlaybackTick < EndRecordTick)) {
            pause = true;
        }
        break;
    case kPlaybackStep:
        if (!(PlaybackTick < EndRecordTick)) {
            pause = true;
        }
        break;
    case kPlaybackInput:
    case kPlaybackUpdate:
    case kPlaybackStepUpdate:
    case kPlaybackLoad:
    case kStartAutoReplay:
        pause = true;
        break;
    case kGameRecording:
    case kReplayInit:
        break;
    }
    return pause;
}
#endif

INCLUDE_ASM("replay/replay", func_002702F8);

INCLUDE_ASM("replay/replay", func_00270378);

INCLUDE_ASM("replay/replay", func_002703F0);

INCLUDE_ASM("replay/replay", func_00270538);

INCLUDE_ASM("replay/replay", func_002705A8__Fv);
#ifdef SKIP_ASM
void func_002705A8() {}
#endif

INCLUDE_ASM("replay/replay", func_002705B0);

INCLUDE_ASM("replay/replay", cancelMarkInstantReplay__7cReplay);
#ifdef SKIP_ASM
// 97.83% (same behaviour, register numbers differ): see docs/problematic_functions.md.
// Drops a marked instant replay, in single player only.
void cReplay::cancelMarkInstantReplay()
{
    if (InstantReplayFrame == 0) {
        return;
    }
    if (SSXApp->getGame()->getAI()->getNumPlayers() == 1) {
        InstantReplayFrame->resetInstantReplay();
        InstantReplayFrame = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00270658);

INCLUDE_ASM("replay/replay", func_00270670);

INCLUDE_ASM("replay/replay", func_002706B8);

INCLUDE_ASM("replay/replay", stopAutoReplay__7cReplay);
#ifdef SKIP_ASM
// stopReplay picks a state of its own; the auto replay always ends in kReplayEnd.
void cReplay::stopAutoReplay()
{
    if (AutoReplay) {
        stopReplay();
    }
    setReplayState(kReplayEnd);
}
#endif

INCLUDE_ASM("replay/replay", findPlayerId__Fi);

INCLUDE_ASM("replay/replay", func_002707E0);

INCLUDE_ASM("replay/replay", func_00270870);

INCLUDE_ASM("replay/replay", func_002708F0);

INCLUDE_ASM("replay/replay", eventReset__7cReplayi);
#ifdef SKIP_ASM
// A rider reset while recording drops that rider's pending highlight and the instant replay.
void cReplay::eventReset(int index)
{
    if (!AutoReplay && !InstantReplay && isRecording()) {
        int playerId = findPlayerId(index);
        if (playerId >= 0) {
            cancelMarkHighlight(playerId);
            cancelMarkInstantReplay();
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_002709D8);

INCLUDE_ASM("replay/replay", func_00270AB0);

INCLUDE_ASM("replay/replay", func_00270B88);

INCLUDE_ASM("replay/replay", func_00270BD8);

INCLUDE_ASM("replay/replay", func_00270C40);

INCLUDE_ASM("replay/replay", func_00270C58);

INCLUDE_ASM("replay/replay", func_00270CE8);

INCLUDE_ASM("replay/replay", cancelMarkHighlight__7cReplayi);
#ifdef SKIP_ASM
// Only while recording a game.
void cReplay::cancelMarkHighlight(int playerId)
{
    if (State == kGameRecording) {
        Highlight[playerId].cancel();
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00270E18);

