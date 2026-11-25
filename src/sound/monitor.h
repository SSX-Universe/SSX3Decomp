#ifndef SOUND_MONITOR_H
#define SOUND_MONITOR_H

#include "common.h"
#include "sound/sndplayopts.h"

// Tracks the sounds started through it. 0x8DC bytes before its virtual cSoundSys base, as in the PSP
// build. Only the members used by decompiled code are declared.
class cMonitor : public cSndPlayOpts {
public:
    /* 0x88 */ char Unknown88[0x4];
    /* 0x8C */ volatile int mCounter;
    /* 0x90 */ volatile int mLastCounter;
    /* 0x94 */ volatile int mReEntryCheck;
    /* 0x98 */ int mPaused;
    /* 0x9C */ char Unknown9C[0x840]; // cMonitorInstance mMonitorInstance[48]
};

#endif /* SOUND_MONITOR_H */
