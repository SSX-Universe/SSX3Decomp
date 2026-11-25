#ifndef REPLAY_REPLAYCACHE_H
#define REPLAY_REPLAYCACHE_H

#include "common.h"

struct tControlCmd;

// The recorded control commands of a replay. Size 0x10; only what decompiled code uses is declared.
class cReplayCache {
public:
    cReplayCache();
    ~cReplayCache();
    void reset();
    void purge();

    // cReplayCacheState
    /* 0x0 */ int RecordCursor;
    /* 0x4 */ int PlaybackCursor;
    /* 0x8 */ int PlaybackLeft;
    /* 0xC */ tControlCmd* CmdFrame;
};

#endif /* REPLAY_REPLAYCACHE_H */
