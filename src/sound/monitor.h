#ifndef SOUND_MONITOR_H
#define SOUND_MONITOR_H

#include "common.h"
#include "sound/sndplayopts.h"

// Tracks the sounds started through it. 0x8DC bytes before its virtual cSoundSys base, as in the PSP
// build. Only the members used by decompiled code are declared.
class cMonitor : public cSndPlayOpts {
public:
    ~cMonitor();
    virtual void MONITOR_Update(); // the vtable's one slot (0x483BA8)
    void MONITOR_BeginMonitoring();

    // The PS2 vtable pointer sits at 0x8D8, after the instances, so the counters start 4 bytes earlier than in
    // the PSP build.
    /* 0x88 */ volatile int mCounter;
    /* 0x8C */ volatile int mLastCounter;
    /* 0x90 */ volatile int mReEntryCheck;
    /* 0x94 */ int mPaused;
    /* 0x98 */ char Unknown98[0x840]; // cMonitorInstance mMonitorInstance[48], 0x2C each
    // vtable pointer at 0x8D8
};

// The monitor the 100 Hz callback drives; set by the constructor, cleared by the destructor.
extern cMonitor* gMonitor;

// The 100 Hz callback that drives gMonitor.
void MONITOR_Callback();

#endif /* SOUND_MONITOR_H */
