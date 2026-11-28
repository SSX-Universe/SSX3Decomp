#include "common.h"
#include "replay/replay.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "replay/frame.h"
#include "replay/replaycache.h"
#include "bx/memman.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/ridermetrix.h"
#include "ai/player.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "camera/trigger/cameratriggerman.h"
#include "camera/camera.h"
#include "camera/cameracontroller.h"

// The chase camera algorithms a replay cycles through.
extern eCamAlgoType camSubset[9];

INCLUDE_ASM("replay/replay", cycleReplayCameraAlgorithm__7cReplay);
#ifdef SKIP_ASM
void cReplay::cycleReplayCameraAlgorithm()
{
    CurrentReplayCamIndex = (CurrentReplayCamIndex + 1) % 9;
    setCurrentReplayCamera();
}
#endif

INCLUDE_ASM("replay/replay", setCurrentReplayCamera__7cReplay);
#ifdef SKIP_ASM
// Switches every player's chase camera to the replay's current camera.
void cReplay::setCurrentReplayCamera()
{
    cGameViewMan* viewMan = SSXApp->getGame()->getViewMan();
    int numPlayers = viewMan->getNumPlayers();
    for (int i = 0; i < numPlayers; i++) {
        viewMan->getView(i)->getChaseController()->switchCamera_ReplayToggle(camSubset[CurrentReplayCamIndex]);
    }
}
#endif

INCLUDE_ASM("replay/replay", setupReplayCameras__7cReplay);
#ifdef SKIP_ASM
void cReplay::setupReplayCameras()
{
    gCamTriggerMan.setReplayTriggers();
    setCurrentReplayCamera();
}
#endif

INCLUDE_ASM("replay/replay", setupGameCamerasOnExitReplay__7cReplay);
#ifdef SKIP_ASM
// Puts every player's view back on the chase camera.
void cReplay::setupGameCamerasOnExitReplay()
{
    gCamTriggerMan.setInGameTriggers();
    cGameViewMan* viewMan = SSXApp->getGame()->getViewMan();
    int numPlayers = viewMan->getNumPlayers();
    for (int i = 0; i < numPlayers; i++) {
        cCamera* camera = viewMan->getView(i);
        cChaseCameraController* chase = camera->getChaseController();
        camera->setCurrentController(CAMERA_CONTROLLER_CHASE);
        chase->switchCamera_EndReplay();
    }
    CurrentReplayCamIndex = 0;
}
#endif

INCLUDE_ASM("replay/replay", setupInstantReplayCameras__7cReplay);
#ifdef SKIP_ASM
void cReplay::setupInstantReplayCameras()
{
    gCamTriggerMan.setReplayTriggers();
    CurrentInstantReplayCamIndex = (CurrentInstantReplayCamIndex + 1) % 9;
}
#endif

INCLUDE_ASM("replay/replay", setupGameCamerasOnExitInstantReplay__7cReplay);
#ifdef SKIP_ASM
void cReplay::setupGameCamerasOnExitInstantReplay()
{
    gCamTriggerMan.setInGameTriggers();
    SSXApp->getGame()->getGameView(0)->setCurrentController(CAMERA_CONTROLLER_CHASE);
}
#endif

INCLUDE_ASM("replay/replay", __7cReplay);
#ifdef SKIP_ASM
cReplay::cReplay()
{
    setReplayState(kReplayInit);
    for (int i = 0; i < 2; i++) {
        InputCache[i] = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", _$_7cReplay);
#ifdef SKIP_ASM
cReplay::~cReplay()
{
    if (isPlayback()) {
        stopReplay();
    }
    frameSync();
    purge();
}
#endif

INCLUDE_ASM("replay/replay", init__7cReplay);
#ifdef SKIP_ASM
// Allocates the frame blocks (as many as fit in 0xC9800 bytes) and starts in the pre-race state.
void cReplay::init()
{
    FrameBlockSize = 0x14000;
    MaxFrames = 0xC9800 / FrameBlockSize;
    SaveFrameTicks = 0;
    for (int i = 0; i < MaxFrames; i++) {
        Frames[i].initBlock(FrameBlockSize);
    }
    setReplayState(kPreRace);
    reset();
}
#endif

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

INCLUDE_ASM("replay/replay", pushReplaySaveFrame__7cReplay);
#ifdef SKIP_ASM
void cReplay::pushReplaySaveFrame()
{
    if (!SaveFrame) {
        SaveFrame = saveReplayFrame(tReplayFrameType(1));
        addReplayFrame(SaveFrame);
    }
}
#endif

INCLUDE_ASM("replay/replay", popReplaySaveFrame__7cReplay);
#ifdef SKIP_ASM
void cReplay::popReplaySaveFrame()
{
    if (SaveFrame) {
        restoreReplayFrame(SaveFrame);
        freeReplayFrame(SaveFrame);
        SaveFrame = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", setReplayPadNum__7cReplayi);
#ifdef SKIP_ASM
void cReplay::setReplayPadNum(int padNum)
{
    PadNum = padNum;
}
#endif

INCLUDE_ASM("replay/replay", startReplay__7cReplayP12cReplayFramebT2);
#ifdef SKIP_ASM
void cReplay::startReplay(cReplayFrame* frame, bool instant, bool silent)
{
    if (!isActive()) {
        return;
    }
    if (!Loaded) {
        pushReplaySaveFrame();
    }
    setReplayState(kPlaybackStart);
    Cmd = 0;
    AutoReplay = false;
    InstantReplay = instant;
    rewind(frame);
    stepFrame(true);
    if (instant) {
        setupInstantReplayCameras();
    } else {
        setupReplayCameras();
    }
    if (!instant && !silent) {
        cAudioInterface::bxAudio()->func_0028F200();
    }
}
#endif

INCLUDE_ASM("replay/replay", stopReplay__7cReplay);
#ifdef SKIP_ASM
// Ends playback; a loaded replay stays where it is.
void cReplay::stopReplay()
{
    if (!isActive()) {
        return;
    }
    cancelMarkInstantReplay();
    if (!AutoReplay && !InstantReplay) {
        cAudioInterface::bxAudio()->func_0028F2C0();
    }
    AutoReplay = false;
    InstantReplay = false;
    StartInstantReplay = false;
    if (Loaded) {
        return;
    }
    popReplaySaveFrame();
    if (InstantReplay) {
        setupGameCamerasOnExitInstantReplay();
    } else {
        setupGameCamerasOnExitReplay();
    }
    if (EndReplay) {
        setReplayState(kReplayEnd);
    } else {
        setReplayState(kGameRecording);
    }
}
#endif

INCLUDE_ASM("replay/replay", endReplay__7cReplay);
#ifdef SKIP_ASM
void cReplay::endReplay()
{
    bool active = State != kReplayInit && State != kReplayPaused;
    if (active) {
        EndReplay = true;
    }
}
#endif

INCLUDE_ASM("replay/replay", updateCameraSelect__7cReplay);

INCLUDE_ASM("replay/replay", updateInput__7cReplayb);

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

INCLUDE_ASM("replay/replay", removeCache__7cReplayP12cReplayCache);
#ifdef SKIP_ASM
void cReplay::removeCache(cReplayCache* cache)
{
    if (cache) {
        for (int i = 0; i < 2; i++) {
            if (InputCache[i] == cache) {
                delete InputCache[i];
                InputCache[i] = 0;
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", allocReplayFrame__7cReplay);
#ifdef SKIP_ASM
// 90.50% (same behaviour): see docs/problematic_functions.md.
cReplayFrame* cReplay::allocReplayFrame()
{
    if (FreeFrameList.getNumFrames() <= 0) {
        freeOneReplayFrame();
    }
    cReplayFrame* frame = FreeFrameList.remTail();
    frame->FrameType = tReplayFrameType(0);
    frame->Ranking[0] = -1;
    frame->Ranking[1] = -1;
    frame->FrameStartTick = 0;
    frame->FrameEndTick = -1;
    return frame;
}
#endif

INCLUDE_ASM("replay/replay", freeOneReplayFrame__7cReplay);
#ifdef SKIP_ASM
// Frees the next frame that is neither a chapter start nor part of a highlight, skipping the oldest and newest
// frames. The search resumes where it stopped last time and wraps to the oldest frame once.
void cReplay::freeOneReplayFrame()
{
    for (int i = 0; i < 2; i++) {
        while (NextCandidate != 0 && NextCandidate->Next != 0 && NextCandidate->Next->Next != 0) {
            cReplayFrame* frame = NextCandidate->Next;
            if (!frame->isChapter() && !frame->isHighlight()) {
                NextCandidate = frame->Next;
                freeReplayFrame(frame);
                return;
            }
            NextCandidate = NextCandidate->Next;
        }
        NextCandidate = FrameList.getTail();
    }
}
#endif

INCLUDE_ASM("replay/replay", freeReplayFrame__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
void cReplay::freeReplayFrame(cReplayFrame* frame)
{
    FrameList.remFrame(frame);
    frame->clearFrame();
    FreeFrameList.addFrame(frame);
}
#endif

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

INCLUDE_ASM("replay/replay", rewind__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
void cReplay::rewind(cReplayFrame* frame)
{
    NextFrame = false;
    if (frame) {
        PlaybackFrame = frame;
    } else {
        PlaybackFrame = FrameList.getTail();
    }
    PlaybackTick = PlaybackFrame->getFrameStartTick();
    for (int i = 0; i < 2; i++) {
        if (InputCache[i]) {
            InputCache[i]->moveTo(PlaybackTick);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00270378);

INCLUDE_ASM("replay/replay", stepFrame__7cReplayb);

INCLUDE_ASM("replay/replay", func_00270538);

INCLUDE_ASM("replay/replay", beginMarkInstantReplay__7cReplayPC11tRiderStats);
#ifdef SKIP_ASM
// Empty on both PSP and PS2.
void cReplay::beginMarkInstantReplay(const tRiderStats* stats)
{
}
#endif

INCLUDE_ASM("replay/replay", endMarkInstantReplay__7cReplayPC11tRiderStatsb);
#ifdef SKIP_ASM
// In single player only: starts the marked instant replay if the points gained (keep) or lost to
// wipeouts since the mark reach 1000, and otherwise drops it.
void cReplay::endMarkInstantReplay(const tRiderStats* stats, bool keep)
{
    if (InstantReplayFrame == 0) {
        return;
    }
    if (SSXApp->getGame()->getAI()->getNumPlayers() != 1) {
        return;
    }
    if (keep) {
        if (stats->TotalPoints - InstantReplayStats.TotalPoints >= 1000) {
            startInstantReplay();
            return;
        }
    } else {
        if (stats->TotalPointsLostToWipeouts - InstantReplayStats.TotalPointsLostToWipeouts >= 1000) {
            startInstantReplay();
            return;
        }
    }
    InstantReplayFrame->resetInstantReplay();
    InstantReplayFrame = 0;
}
#endif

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

INCLUDE_ASM("replay/replay", startInstantReplay__7cReplay);
#ifdef SKIP_ASM
// Asks for an instant replay, unless one is already showing.
void cReplay::startInstantReplay()
{
    if (!InstantReplay) {
        StartInstantReplay = true;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00270670);

INCLUDE_ASM("replay/replay", startAutoReplay__7cReplay);
#ifdef SKIP_ASM
void cReplay::startAutoReplay()
{
    if (!AutoReplay && State != kStartAutoReplay) {
        setReplayState(kStartAutoReplay);
    }
}
#endif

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
#ifdef SKIP_ASM
// The slot of the player whose rider has the AI index, or -1.
int findPlayerId(int index)
{
    for (int i = 0; i < SSXApp->getGame()->getAI()->getNumPlayers(); i++) {
        if (SSXApp->getGame()->getAI()->getPlayer(i)->getAIIndex() == index) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("replay/replay", eventJump__7cReplayiRC11tRiderStats);
#ifdef SKIP_ASM
// A jump starts marking a highlight and an instant replay.
void cReplay::eventJump(int index, const tRiderStats& stats)
{
    if (!AutoReplay && !InstantReplay && !ReplayError && !EndReplay && isRecording()) {
        int player = findPlayerId(index);
        if (player >= 0) {
            beginMarkHighlight(player, &stats);
            beginMarkInstantReplay(&stats);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", eventLand__7cReplayiRC11tRiderStats);
#ifdef SKIP_ASM
void cReplay::eventLand(int index, const tRiderStats& stats)
{
    if (!AutoReplay && !InstantReplay && State == kGameRecording) {
        int player = findPlayerId(index);
        if (player >= 0) {
            endMarkHighlight(player, &stats, true);
            endMarkInstantReplay(&stats, true);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", eventWipeout__7cReplayiRC11tRiderStats);
#ifdef SKIP_ASM
void cReplay::eventWipeout(int index, const tRiderStats& stats)
{
    if (!AutoReplay && !InstantReplay && State == kGameRecording) {
        int player = findPlayerId(index);
        if (player >= 0) {
            endMarkHighlight(player, &stats, false);
            endMarkInstantReplay(&stats, false);
        }
    }
}
#endif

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

INCLUDE_ASM("replay/replay", eventWScript__7cReplayii);
#ifdef SKIP_ASM
// A world script marks a highlight: type 0 for the instant replay, type 1 for the player's highlight.
void cReplay::eventWScript(int index, int type)
{
    if (!AutoReplay && !InstantReplay && !ReplayError && !EndReplay && isRecording()) {
        int player = findPlayerId(index);
        if (player >= 0) {
            cRider* rider = SSXApp->getGame()->getAI()->getRider(index);
            switch (type) {
            case 0:
                beginMarkInstantReplay(&rider->getMetrix()->getTotals());
                break;
            case 1:
                beginMarkHighlight(player, &rider->getMetrix()->getTotals());
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", eventChapter__7cReplayii);
#ifdef SKIP_ASM
// Marks a chapter of the player's replay, once per chapter, on the newest frame.
void cReplay::eventChapter(int index, int chapter)
{
    if (!AutoReplay && !InstantReplay && !ReplayError && !EndReplay && isRecording()) {
        int player = findPlayerId(index);
        if (player >= 0 && chapter >= 0 && chapter < MaxChapters) {
            if (!((Chapters[player] >> chapter) & 1)) {
                FrameList.getHead()->setChapter(player);
                Chapters[player] |= 1 << chapter;
            }
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", beginMarkHighlight__7cReplayiPC11tRiderStats);
#ifdef SKIP_ASM
void cReplay::beginMarkHighlight(int player, const tRiderStats* stats)
{
    if (isRecording() && !Highlight[player].isActive()) {
        Highlight[player].begin(FrameList.getHead(), stats);
    }
}
#endif

INCLUDE_ASM("replay/replay", countHighlights__C7cReplayib);
#ifdef SKIP_ASM
// Counts the frames that hold one of the player's highlights: with ranked, those with a ranking above 0,
// otherwise those with no ranking (below 0).
int cReplay::countHighlights(int player, bool ranked) const
{
    int count = 0;
    for (cReplayFrame* frame = FrameList.getTail(); frame; frame = frame->Next) {
        if ((frame->FrameType.Highlights >> player) & 1) {
            if (ranked) {
                if (frame->Ranking[player] > 0) {
                    count++;
                }
            } else if (frame->Ranking[player] < 0) {
                count++;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", maxHighlights__C7cReplayb);
#ifdef SKIP_ASM
int cReplay::maxHighlights(bool allPlayers) const
{
    if (allPlayers) {
        return MaxPlayerHighlights;
    }
    return 1;
}
#endif

INCLUDE_ASM("replay/replay", compareHighlights__C7cReplayiP12cReplayFrameb);
#ifdef SKIP_ASM
// Finds the player's best highlight that isn't a chapter start, starting from best. With positive set, positive
// rankings count and lower is better; otherwise negative rankings count and higher is better.
cReplayFrame* cReplay::compareHighlights(int player, cReplayFrame* best, bool positive) const
{
    cReplayFrame* result = best;
    for (cReplayFrame* frame = FrameList.getTail(); frame != 0; frame = frame->Next) {
        if (frame->isPlayerHighlight(player) && !frame->isChapter()) {
            if (positive) {
                if (frame->getRanking(player) > 0 && frame->getRanking(player) <= best->getRanking(player)) {
                    result = frame;
                    best = result;
                }
            } else {
                if (frame->getRanking(player) < 0 && frame->getRanking(player) >= best->getRanking(player)) {
                    result = frame;
                    best = result;
                }
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("replay/replay", endMarkHighlight__7cReplayiPC11tRiderStatsb);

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

