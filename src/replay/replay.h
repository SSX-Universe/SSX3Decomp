#ifndef REPLAY_REPLAY_H
#define REPLAY_REPLAY_H

#include "common.h"

enum tReplayState {
    kGameRecording = 0,
    kGamePlayback = 1,
    kInstantPlayback = 2,
    kPlaybackInput = 3,
    kPlaybackStep = 4,
    kPlaybackUpdate = 5,
    kPlaybackStepUpdate = 6,
    kPlaybackStart = 7,
    kPlaybackLoad = 8,
    kStartAutoReplay = 9,
    kPreRace = 10,
    kStartRace = 11,
    kStartRace1 = 12,
    kReplayEnd = 13,
    kReplayPaused = 14,
    kReplayInit = 15,
};

// Records and plays back races. Only the members used by decompiled code are declared.
class cReplayFrame;
class cReplayFramePtr;

class cReplay {
public:
    void restoreFrame(cReplayFrame* frame);
    void restoreFrame(cReplayFramePtr* frame);
    bool isActive() const
    {
        bool active = false;
        if (State != kReplayInit && State != kReplayPaused)
        {
            active = true;
        }
        return active;
    }
    void startRace();
    void frameSync();
    void setReplayState(tReplayState state);

    /* 0x0 */ tReplayState State;
    /* 0x4 */ tReplayState SaveState;
};

#endif /* REPLAY_REPLAY_H */
