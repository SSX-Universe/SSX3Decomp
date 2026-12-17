#ifndef SOUND_MONITOR_H
#define SOUND_MONITOR_H

#pragma interface

#include "common.h"
#include "sound/sndplayopts.h"

// One periodic callback slot of cMonitor (PSP layout). Size 0x2C.
class cMonitorInstance {
public:
    cMonitorInstance();
    ~cMonitorInstance();
    // Sets the slot up to run the callback after delayMs (PSP names from here).
    void Create(int delayMs, int (cController::*callback)(cController&, cMonitorInstance*), void* ptr, int data1,
                int data2, int data3, int data4);
    bool IsFree();
    void Reset();
    void CountReset(int ms);
    void Enable();
    void Disable();
    // Counts the slot down and runs its callback on controller when it reaches zero (PSP name and signature).
    void Update(cController* ControlPtr);

    /* 0x00 */ int mEnabled;
    /* 0x04 */ int mCountReset;
    /* 0x08 */ int mCountdown;
    /* 0x0C */ int (cController::*mCallback)(cController&, cMonitorInstance*);
    /* 0x14 */ int mCounter;
    /* 0x18 */ void* mPtr;
    /* 0x1C */ int mData1;
    /* 0x20 */ int mData2;
    /* 0x24 */ int mData3;
    /* 0x28 */ int mData4;
};

// Tracks the sounds started through it. 0x8DC bytes before its virtual cSoundSys base, as in the PSP
// build. Only the members used by decompiled code are declared.
class cMonitor : public cSndPlayOpts {
public:
    cMonitor(eSOUNDDEF_MODE audioMode);
    ~cMonitor();
    virtual void MONITOR_Update(); // the vtable's one new slot (0x483BA8)
    void MONITOR_BeginMonitoring();
    // PSP names; July 17 linkonces, so inline.
    void MONITOR_Pause() { mPaused = 1; }
    void MONITOR_Resume() { mPaused = 0; }
    int MONITOR_Paused() { return mPaused; }
    int MONITOR_Counter() { return mCounter; }
    // Seconds since the last call (the counter runs at 100 Hz).
    float MONITOR_Delta()
    {
        int counter = mCounter;
        int last = mLastCounter;
        mLastCounter = counter;
        return (counter - last) * 0.01f;
    }
    // The index of the nth free callback slot, or -1.
    int MONITOR_GetFreeInstance(int Count);
    void MONITOR_Destroy(int slot); // resets one instance (unnamed)
    // Frees every slot that would call callback.
    void MONITOR_DestroyAll(int (cController::*callback)(cController&, cMonitorInstance*));
    void MONITOR_DestroyAll(); // resets every instance (PSP name; GetStreamSys()->MONITOR_DestroyAll() on the PS2)
    // Posts a callback to run after delayMs (a delayed sound).
    int MONITOR_Create(int delayMs, int (cController::*callback)(cController&, cMonitorInstance*), void* ptr,
                       int data1, int data2, int data3, int data4);

    // The PS2 vtable pointer sits at 0x8D8, after the instances, so the counters start 4 bytes earlier than in
    // the PSP build.
    /* 0x88 */ volatile int mCounter;
    /* 0x8C */ volatile int mLastCounter;
    /* 0x90 */ volatile int mReEntryCheck;
    /* 0x94 */ int mPaused;
    /* 0x98 */ cMonitorInstance mMonitorInstance[48];
    // vtable pointer at 0x8D8
};

// The monitor the 100 Hz callback drives; set by the constructor, cleared by the destructor.
extern cMonitor* gMonitor;

// The 100 Hz callback that drives gMonitor.
void MONITOR_Callback();

#endif /* SOUND_MONITOR_H */
