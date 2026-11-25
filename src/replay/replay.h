#ifndef REPLAY_REPLAY_H
#define REPLAY_REPLAY_H

#include "common.h"
#include "replay/frame.h"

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
    void stopReplay();
    void stopAutoReplay();
    void cancelMarkInstantReplay();
    void cancelMarkHighlight(int playerId);
    void purge();

    /* 0x000 */ tReplayState State;
    /* 0x004 */ tReplayState SaveState;
    // PSP names; the PS2 bools are 4 bytes and cReplayFrame is 0x38, so from Frames on the offsets differ.
    /* 0x008 */ int MaxFrames;
    /* 0x00C */ char Unknown00C[0x20];
    /* 0x02C */ cReplayFrame Frames[16];
    /* 0x3AC */ cReplayFrame* NextCandidate;
    /* 0x3B0 */ cReplayFrameList FrameList;
    /* 0x3BC */ cReplayFrameList FreeFrameList;
    /* 0x3C8 */ char Unknown3C8[0xC];
    /* 0x3D4 */ cReplayFrame* InstantReplayFrame;
    /* 0x3D8 */ char Unknown3D8[0xBC]; // InstantReplayStats (tRiderStats, 0xAC) ...
    /* 0x494 */ cReplayHighlight Highlight[2]; // PSP 0x59C, which has 4
    /* 0x5FC */ int Chapters[2];
    /* 0x604 */ bool NextFrame;
    /* 0x608 */ bool Loaded;
    /* 0x60C */ bool EndReplay;
    /* 0x610 */ bool ReplayError;
    /* 0x614 */ int ShowError;
    /* 0x618 */ int Cmd;
    /* 0x61C */ bool AutoReplay;
};

#endif /* REPLAY_REPLAY_H */
