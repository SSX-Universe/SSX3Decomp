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
#include "input/input.h"
#include "ui/uiengine.h"
#include "ui/uisound.h"

// The chase camera algorithms a replay cycles through.
eCamAlgoType camSubset[9] = {
    CAMERA_ALGORITHM_WEBCAM,
    CAMERA_ALGORITHM_CHASE_MANUAL,
    CAMERA_ALGORITHM_CHASE_DEFAULT_2,
    CAMERA_ALGORITHM_CHASE_DEFAULT_3,
    CAMERA_ALGORITHM_CHASE_DEFAULT_4,
    CAMERA_ALGORITHM_REPLAY_FRONT_RIGHT,
    CAMERA_ALGORITHM_REPLAY_FRONT_LEFT,
    CAMERA_ALGORITHM_REPLAY_REAR_RIGHT,
    CAMERA_ALGORITHM_REPLAY_REAR_LEFT,
};
// The instant replay cameras (PSP name); nothing reads them in this build.
eCamAlgoType instantReplayCams[9] = {
    CAMERA_ALGORITHM_CHASE_RELATIVE_FRONT,
    CAMERA_ALGORITHM_CHASE_RELATIVE_FRONT_LEFT,
    CAMERA_ALGORITHM_CHASE_RELATIVE_LEFT,
    CAMERA_ALGORITHM_CHASE_RELATIVE_REAR_LEFT,
    CAMERA_ALGORITHM_CHASE_RELATIVE_REAR,
    CAMERA_ALGORITHM_CHASE_RELATIVE_REAR_RIGHT,
    CAMERA_ALGORITHM_CHASE_RELATIVE_RIGHT,
    CAMERA_ALGORITHM_CHASE_RELATIVE_FRONT_RIGHT,
    CAMERA_ALGORITHM_CHASE_MATRIX,
};
#ifdef SKIP_ASM
// The pad of the last front-end input (PSP name; after the two tables above there too). Retail has it in small data
// at 0x004A3484, after replay/frame's.
int gReplayPadNum = 0;
#endif
// The default (silent) UI sounds, used when the UI engine has none.
extern cUISoundInterface gUISoundNull;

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
#ifdef SKIP_ASM
// Clears the recording and gets ready for a new race. One player keeps three highlights and three
// chapters; with more, one highlight and no chapters.
void cReplay::reset()
{
    if (!isActive()) {
        return;
    }
    frameSync();
    int i = 0;
    cReplayFrameList* frameList = &FrameList;
    cReplayFrameList* freeList = &FreeFrameList;
    int none = -1;
    SaveState = kReplayInit;
    setReplayState(kPreRace);
    EndReplay = false;
    ReplayError = false;
    ShowError = 0;
    PauseRecord = false;
    PauseRecordTick = 0;
    PadNum = 0;
    Loaded = false;
    PlaybackTick = 0;
    RecordTick = 0;
    EndRecordTick = 0;
    PlaybackFrame = 0;
    InstantReplayFrame = 0;
    NextCandidate = 0;
    SaveFrame = 0;
    SkipFrameTicks = 0;
    SkipFrame = 0;
    Cmd = 0;
    AutoReplay = false;
    InstantReplay = false;
    StartInstantReplay = false;
    WriteBlock = 0;
    WriteData = 0;
    WriteTmp = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState = 0;
    WriteSize = 0;
    WriteIndex = 0;
    WriteIndexMax = 0;
    WriteFrame = 0;
    WriteBlockData = 0;
    WriteBlockDataSize = 0;
    WriteCmdFrame = 0;
    WriteCacheSave = 0;
    WriteSaveSize = 0;
    WriteRemaining = 0;
    WriteFrameCount = 0;
    // retail expands cReplayHighlight::reset() here, with Frame cleared first
    cReplayHighlight* highlight = Highlight;
    char* stats = reinterpret_cast<char*>(&Highlight[0].Stats);
    cReplayCache** cache = InputCache;
    do {
        if (*cache) {
            (*cache)->reset();
        }
        highlight->Frame = 0;
        highlight->PlayerId = none;
        MEM_fill(stats, 0, sizeof(highlight->Stats));
        stats += sizeof(cReplayHighlight);
        cache++;
        highlight->PlayerId = i;
        i++;
        highlight++;
    } while (i < 2);
    frameList->reset();
    freeList->reset();
    for (i = 0; i < MaxFrames; i++) {
        freeList->addFrame(&Frames[i]);
    }
    // single player keeps three highlights and three chapters
    int markCount = 3;
    CurrentReplayCamIndex = 0;
    CurrentInstantReplayCamIndex = 0;
    if (SSXApp->getGame()->getAI()->getNumPlayers() == 1) {
        MaxPlayerHighlights = markCount;
        MaxChapters = markCount;
    } else {
        MaxPlayerHighlights = 1;
        MaxChapters = 0;
    }
}
#endif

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

INCLUDE_ASM("replay/replay", update__7cReplay);
#ifdef SKIP_ASM
void cReplay::update()
{
    if (!isActive()) {
        return;
    }
    if (ShowError > 0) {
        ShowError--;
    }
    NextFrame = false;
    if (Cmd == 7) {
        setReplayState(kPlaybackInput);
    }
    if (State != kPlaybackInput && State != kPlaybackStep) {
        SkipFrame = 0;
    }
    switch (State) {
    case kStartRace:
        setReplayState(kStartRace1);
        break;
    case kInstantPlayback:
        if (PlaybackTick < RecordTick - 1) {
            updateInput(false);
            processInput();
            break;
        }
        stopInstantReplay();
        // fall through
    case kGameRecording:
    case kStartRace1:
        setReplayState(kGameRecording);
        SaveFrame = 0;
        if (EndReplay) {
            if (!Loaded) {
                cancelMarkInstantReplay();
                cancelMarkHighlights();
                purgeIdleFrames();
                addReplayFrame(saveReplayFrame(tReplayFrameType(1)));
                setReplayState(kReplayEnd);
            }
            break;
        }
        if (StartInstantReplay) {
            startReplay(InstantReplayFrame, true, false);
            setReplayState(kInstantPlayback);
            StartInstantReplay = false;
            InstantReplay = true;
            break;
        }
        if (!ReplayError) {
            if (RecordTick % 60 == 0) {
                purgeIdleFrames();
                if (RecordTick == 0 || (SaveFrameTicks && RecordTick % SaveFrameTicks == 0)) {
                    addReplayFrame(saveReplayFrame(tReplayFrameType(1)));
                } else {
                    addReplayFrame(saveReplayFrame(tReplayFrameType(0)));
                }
            }
            if (!ReplayError) {
                EndRecordTick++;
            }
        }
        RecordTick++;
        break;
    case kPlaybackInput: {
        cInput* input = SSXApp->getInput(PadNum);
        if (input && input->getState(kIS_ReplayStepSlow)) {
            updateInput(false);
        }
        processInput();
        break;
    }
    case kStartAutoReplay:
        startReplay(0, false, true);
        setReplayState(kGamePlayback);
        AutoReplay = true;
        break;
    case kPlaybackLoad:
        startReplay(0, false, false);
        // fall through
    case kPlaybackStep:
    case kPlaybackUpdate:
    case kPlaybackStepUpdate:
    case kPlaybackStart:
        setReplayState(kPlaybackInput);
        break;
    default:
        processInput();
        break;
    case kPreRace:
    case kReplayEnd:
        break;
    }
}
#endif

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
void cReplay::startReplay(cReplayFrame* frame, bool instantReplay, bool autoReplay)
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
    InstantReplay = instantReplay;
    rewind(frame);
    stepFrame(true);
    if (instantReplay) {
        setupInstantReplayCameras();
    } else {
        setupReplayCameras();
    }
    if (!instantReplay && !autoReplay) {
        cAudioInterface::bxAudio()->ReplayMusicStart();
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
        cAudioInterface::bxAudio()->ReplayMusicStop();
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
#ifdef SKIP_ASM
// While waiting for playback input, lets the pad refresh the views: the cycle camera button, or any camera
// axis when the current replay camera is the manual one.
void cReplay::updateCameraSelect()
{
    if (!isPlaybackInput()) {
        return;
    }
    cInput* input = SSXApp->getInput(PadNum);
    if (input->getState(kIS_ReplayCycleCamera)) {
        SSXApp->getGame()->getViewMan()->updateAll();
    }
    if (camSubset[CurrentReplayCamIndex] != CAMERA_ALGORITHM_CHASE_MANUAL) {
        return;
    }
    if (input->getValue(kIS_CameraPitch) != 0.0f || input->getValue(kIS_CameraTurn) != 0.0f ||
        input->getValue(kIS_CameraMove) != 0.0f || input->getValue(kIS_CameraStrafe) != 0.0f) {
        SSXApp->getGame()->getViewMan()->updateAll();
    }
}
#endif

INCLUDE_ASM("replay/replay", updateInput__7cReplayb);
#ifdef SKIP_ASM
// Turns the replay pad into the next command (Cmd); returns whether there is one. Does nothing while a command
// is pending, and clears it during auto and instant replays. Exit stops the replay at once when stop is set.
bool cReplay::updateInput(bool debug)
{
    // cUIEngine::getSoundInterface() in the PSP build: the UI's sounds, or a silent default
    cUIEngine* ui = SSXApp->getGame()->getUI();
    cUISoundInterface* sound = &gUISoundNull;
    if (ui->mpSound) {
        sound = ui->mpSound;
    }
    if (Cmd != 0) {
        return false;
    }
    cInput* input = SSXApp->getInput(PadNum);
    int cmd = 0;
    if (!AutoReplay && !InstantReplay) {
        if (input->getState(kIS_ReplayStepForward)) {
            SkipFrameTicks = 10;
            SkipFrame = 0;
            if (!isPlaybackInput()) {
                cmd = 7;
            } else if (!isEndOfPlayback()) {
                cmd = 5;
            }
        } else if (input->getState(kIS_ReplayStepSlow)) {
            if (SkipFrameTicks > 0) {
                SkipFrameTicks--;
            }
            SkipFrame ^= 1;
            if (SkipFrameTicks <= 0 && !SkipFrame) {
                if (!isPlaybackInput()) {
                    cmd = 7;
                } else if (!isEndOfPlayback()) {
                    cmd = 5;
                }
            }
        } else if (input->getState(kIS_ReplayPlay)) {
            if (!isPlaybackInput()) {
                cmd = 7;
            } else if (!isEndOfPlayback()) {
                cmd = 6;
            }
        } else if (input->getState(kIS_ReplayExit)) {
            if (debug) {
                SSXApp->getGame()->stopReplay();
                Cmd = 8;
            } else if (!isPlaybackInput()) {
                Cmd = 7;
            }
            return false;
        } else if (input->getState(kIS_ReplayFForward)) {
            if (!isPlaybackInput()) {
                cmd = 7;
            } else if (!isEndOfPlayback()) {
                sound->playSound(2);
                cmd = 4;
            } else {
                sound->playSound(4);
            }
        } else if (input->getState(kIS_ReplayFBackward)) {
            if (isPlaybackInput()) {
                if (!isStartOfPlayback()) {
                    sound->playSound(2);
                    cmd = 3;
                } else {
                    sound->playSound(4);
                }
            } else {
                cmd = 7;
            }
        } else if (input->getState(kIS_ReplayCycleCamera)) {
            sound->playSound(2);
            cycleReplayCameraAlgorithm();
        }
    }
    Cmd = cmd;
    return cmd != 0;
}
#endif

INCLUDE_ASM("replay/replay", processInput__7cReplay);
#ifdef SKIP_ASM
void cReplay::processInput()
{
    bool moved = false;
    switch (Cmd) {
    case 1:
        rewind(0);
        moved = true;
        stepFrame(true);
        if (PlaybackTick == 0) {
            setReplayState(kPlaybackStepUpdate);
        } else {
            setReplayState(kPlaybackUpdate);
        }
        break;
    case 2:
        lastFrame();
        moved = true;
        stepFrame(true);
        if (PlaybackTick == 0) {
            setReplayState(kPlaybackStepUpdate);
        } else {
            setReplayState(kPlaybackUpdate);
        }
        break;
    case 3:
        PlaybackFrame = findFrame(PlaybackTick);
        moved = true;
        if (PlaybackTick == PlaybackFrame->getFrameStartTick()) {
            prevFrame();
        } else if (PlaybackFrame->Next && PlaybackFrame->Next->getFrameStartTick() == PlaybackTick) {
            prevFrame();
        }
        stepFrame(true);
        if (PlaybackTick != 0) {
            setReplayState(kPlaybackUpdate);
        } else {
            setReplayState(kPlaybackStepUpdate);
        }
        break;
    case 4:
        moved = true;
        if (PlaybackFrame->Next) {
            nextFrame();
            stepFrame(true);
            setReplayState(kPlaybackUpdate);
        }
        break;
    case 5:
        stepFrame(false);
        setReplayState(kPlaybackStep);
        break;
    case 6:
        if (State == kPlaybackInput) {
            setReplayState(kGamePlayback);
        } else {
            setReplayState(kPlaybackInput);
        }
        break;
    case 7:
        setReplayState(kPlaybackInput);
        break;
    case 8:
        break;
    default:
        if (State != kPlaybackInput) {
            NextFrame = true;
            stepFrame(false);
        }
        break;
    }
    Cmd = 0;
    if (moved) {
        cGameViewMan* viewMan = SSXApp->getGame()->getViewMan();
        cChaseCameraController* controller = viewMan->getView(0)->getChaseController();
        controller->switchCamera_Chapter();
        controller->snapCurrent();
        viewMan->updateAll();
    }
}
#endif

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
void cReplay::removeCache(cReplayCache* pCache)
{
    if (pCache) {
        for (int i = 0; i < 2; i++) {
            if (InputCache[i] == pCache) {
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

INCLUDE_RODATA("replay/replay", D_004817B0);

INCLUDE_ASM("replay/replay", isPauseAI__C7cReplay);
#ifdef SKIP_ASM
// Whether the AI should hold still for the current replay state.
bool cReplay::isPauseAI() const
{
    bool ret = false;
    switch (State) {
    case kGamePlayback:
    case kPlaybackStart:
        if (!NextFrame) {
            ret = true;
        }
        if (!(PlaybackTick < EndRecordTick)) {
            ret = true;
        }
        break;
    case kPlaybackStep:
        if (!(PlaybackTick < EndRecordTick)) {
            ret = true;
        }
        break;
    case kPlaybackInput:
    case kPlaybackUpdate:
    case kPlaybackStepUpdate:
    case kPlaybackLoad:
    case kStartAutoReplay:
        ret = true;
        break;
    case kGameRecording:
    case kReplayInit:
        break;
    }
    return ret;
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

INCLUDE_ASM("replay/replay", lastFrame__7cReplay);
#ifdef SKIP_ASM
// Jumps playback to the newest frame.
void cReplay::lastFrame()
{
    NextFrame = false;
    PlaybackFrame = findFrame(100000000);
    PlaybackTick = PlaybackFrame->getFrameStartTick();
    for (int i = 0; i < 2; i++) {
        if (InputCache[i]) {
            InputCache[i]->moveTo(PlaybackTick);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", stepFrame__7cReplayb);
#ifdef SKIP_ASM
// Advances playback by one tick. With restore set, first jumps to the frame at the playback tick and
// restores it. At the end an auto replay starts over; otherwise playback waits for input.
void cReplay::stepFrame(bool setframe)
{
    if (setframe) {
        PlaybackFrame = findFrame(PlaybackTick);
    }
    if (PlaybackFrame && PlaybackFrame == SaveFrame) {
        PlaybackFrame = PlaybackFrame->Prev;
    }
    if (setframe) {
        PlaybackTick = PlaybackFrame->getFrameStartTick();
        for (int i = 0; i < 2; i++) {
            if (InputCache[i]) {
                InputCache[i]->moveTo(PlaybackTick);
            }
        }
        restoreReplayFrame(PlaybackFrame);
    } else if (PlaybackTick >= EndRecordTick) {
        if (AutoReplay) {
            rewind(0);
            stepFrame(true);
            cGameViewMan* viewMan = SSXApp->getGame()->getViewMan();
            cChaseCameraController* controller = viewMan->getView(0)->getChaseController();
            controller->switchCamera_Chapter();
            controller->snapCurrent();
            viewMan->updateAll();
        } else {
            PlaybackTick = EndRecordTick;
            setReplayState(kPlaybackInput);
        }
    } else {
        PlaybackTick++;
    }
}
#endif

INCLUDE_ASM("replay/replay", purgeIdleFrames__7cReplay);
#ifdef SKIP_ASM
void cReplay::purgeIdleFrames()
{
    cReplayFrame* frame = FrameList.getTail();
    while (frame) {
        cReplayFrame* next = frame->Next;
        if (frame->FrameType.Type == 0 && !frame->isChapter() && !frame->isHighlight()) {
            freeReplayFrame(frame);
        }
        frame = next;
    }
}
#endif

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
void cReplay::endMarkInstantReplay(const tRiderStats* stats, bool land)
{
    if (InstantReplayFrame == 0) {
        return;
    }
    if (SSXApp->getGame()->getAI()->getNumPlayers() != 1) {
        return;
    }
    if (land) {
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

INCLUDE_ASM("replay/replay", stopInstantReplay__7cReplay);
#ifdef SKIP_ASM
// Stops a showing instant replay and clears the first player's HUD effects.
void cReplay::stopInstantReplay()
{
    if (InstantReplay) {
        stopReplay();
        SSXApp->getGame()->getAI()->getPlayer(0)->getMetrix()->resetHUDfx();
    }
}
#endif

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
int findPlayerId(int rider)
{
    for (int i = 0; i < SSXApp->getGame()->getAI()->getNumPlayers(); i++) {
        if (SSXApp->getGame()->getAI()->getPlayer(i)->getAIIndex() == rider) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("replay/replay", eventJump__7cReplayiRC11tRiderStats);
#ifdef SKIP_ASM
// A jump starts marking a highlight and an instant replay.
void cReplay::eventJump(int rider, const tRiderStats& stats)
{
    if (!AutoReplay && !InstantReplay && !ReplayError && !EndReplay && isRecording()) {
        int player = findPlayerId(rider);
        if (player >= 0) {
            beginMarkHighlight(player, &stats);
            beginMarkInstantReplay(&stats);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", eventLand__7cReplayiRC11tRiderStats);
#ifdef SKIP_ASM
void cReplay::eventLand(int rider, const tRiderStats& stats)
{
    if (!AutoReplay && !InstantReplay && State == kGameRecording) {
        int player = findPlayerId(rider);
        if (player >= 0) {
            endMarkHighlight(player, &stats, true);
            endMarkInstantReplay(&stats, true);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", eventWipeout__7cReplayiRC11tRiderStats);
#ifdef SKIP_ASM
void cReplay::eventWipeout(int rider, const tRiderStats& stats)
{
    if (!AutoReplay && !InstantReplay && State == kGameRecording) {
        int player = findPlayerId(rider);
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
void cReplay::eventReset(int rider)
{
    if (!AutoReplay && !InstantReplay && isRecording()) {
        int playerId = findPlayerId(rider);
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
void cReplay::eventWScript(int index, int cmd)
{
    if (!AutoReplay && !InstantReplay && !ReplayError && !EndReplay && isRecording()) {
        int player = findPlayerId(index);
        if (player >= 0) {
            cRider* rider = SSXApp->getGame()->getAI()->getRider(index);
            switch (cmd) {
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
void cReplay::eventChapter(int rider, int pos)
{
    if (!AutoReplay && !InstantReplay && !ReplayError && !EndReplay && isRecording()) {
        int player = findPlayerId(rider);
        if (player >= 0 && pos >= 0 && pos < MaxChapters) {
            if (!((Chapters[player] >> pos) & 1)) {
                FrameList.getHead()->setChapter(player);
                Chapters[player] |= 1 << pos;
            }
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", beginMarkHighlight__7cReplayiPC11tRiderStats);
#ifdef SKIP_ASM
void cReplay::beginMarkHighlight(int playerId, const tRiderStats* stats)
{
    if (isRecording() && !Highlight[playerId].isActive()) {
        Highlight[playerId].begin(FrameList.getHead(), stats);
    }
}
#endif

INCLUDE_ASM("replay/replay", countHighlights__C7cReplayib);
#ifdef SKIP_ASM
// Counts the frames that hold one of the player's highlights: with ranked, those with a ranking above 0,
// otherwise those with no ranking (below 0).
int cReplay::countHighlights(int playerId, bool land) const
{
    int count = 0;
    for (cReplayFrame* frame = FrameList.getTail(); frame; frame = frame->Next) {
        if ((frame->FrameType.Highlights >> playerId) & 1) {
            if (land) {
                if (frame->Ranking[playerId] > 0) {
                    count++;
                }
            } else if (frame->Ranking[playerId] < 0) {
                count++;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", maxHighlights__C7cReplayb);
#ifdef SKIP_ASM
int cReplay::maxHighlights(bool land) const
{
    if (land) {
        return MaxPlayerHighlights;
    }
    return 1;
}
#endif

INCLUDE_ASM("replay/replay", compareHighlights__C7cReplayiP12cReplayFrameb);
#ifdef SKIP_ASM
// Finds the player's best highlight that isn't a chapter start, starting from best. With positive set, positive
// rankings count and lower is better; otherwise negative rankings count and higher is better.
cReplayFrame* cReplay::compareHighlights(int playerId, cReplayFrame* frame1, bool land) const
{
    cReplayFrame* result = frame1;
    for (cReplayFrame* frame = FrameList.getTail(); frame != 0; frame = frame->Next) {
        if (frame->isPlayerHighlight(playerId) && !frame->isChapter()) {
            if (land) {
                if (frame->getRanking(playerId) > 0 && frame->getRanking(playerId) <= frame1->getRanking(playerId)) {
                    result = frame;
                    frame1 = result;
                }
            } else {
                if (frame->getRanking(playerId) < 0 && frame->getRanking(playerId) >= frame1->getRanking(playerId)) {
                    result = frame;
                    frame1 = result;
                }
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("replay/replay", endMarkHighlight__7cReplayiPC11tRiderStatsb);
#ifdef SKIP_ASM
// Ends the player's pending highlight: keeps it if the stats gained rank it, dropping the weakest highlight
// of its kind when the player already has the maximum.
void cReplay::endMarkHighlight(int playerId, const tRiderStats* stats, bool land)
{
    if (Highlight[playerId].isActive()) {
        if (Highlight[playerId].setRanking(stats, land)) {
            if (countHighlights(playerId, land) >= maxHighlights(land)) {
                compareHighlights(playerId, Highlight[playerId].getFrame(), land)->resetHighlight(playerId);
            }
        } else {
            Highlight[playerId].cancel();
        }
        Highlight[playerId].end();
    }
}
#endif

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

INCLUDE_ASM("replay/replay", cancelMarkHighlights__7cReplay);
#ifdef SKIP_ASM
// Only while recording a game.
void cReplay::cancelMarkHighlights()
{
    if (isRecording()) {
        for (int i = 0; i < 2; i++) {
            Highlight[i].cancel();
        }
    }
}
#endif

