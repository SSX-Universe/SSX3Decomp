#ifndef REPLAY_PLAYBACKMAN_H
#define REPLAY_PLAYBACKMAN_H

#include "common.h"

// Plays back and records replays. State: 0 idle, 1 previewing, 2 performing (the PSP build also has 3 =
// recording, which the PS2 build lacks). Only the members used by decompiled code are declared (PS2 offsets).
class cPlaybackMan {
public:
    void stop();
    void stopPreview();
    void stopPerform();
    void restoreFrame();

    /* 0x00 */ char Unknown00[0x70];
    /* 0x70 */ int State;
};

#endif /* REPLAY_PLAYBACKMAN_H */
