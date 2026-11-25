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

// One player's replay highlight. Size 0xB4 on PS2. Only what decompiled code uses is declared.
class cReplayHighlight {
public:
    void cancel();

    /* 0x00 */ char Unknown00[0xB4];
};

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
    void cancelMarkInstantReplay();
    void cancelMarkHighlight(int playerId);

    /* 0x000 */ tReplayState State;
    /* 0x004 */ tReplayState SaveState;
    /* 0x008 */ char Unknown008[0x3CC];
    /* 0x3D4 */ cReplayFrame* InstantReplayFrame;
    /* 0x3D8 */ char Unknown3D8[0xBC]; // InstantReplayStats (tRiderStats, 0xAC) ...
    /* 0x494 */ cReplayHighlight Highlight[4]; // PSP 0x59C
};

#endif /* REPLAY_REPLAY_H */
