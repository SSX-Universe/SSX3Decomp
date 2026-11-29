#ifndef BX_APPMAN_H
#define BX_APPMAN_H

#include "common.h"

class cAppModule;

// Runs the timer and sync threads and halts the main thread on request (PSP name). Size 0xC; only the
// members used so far are declared.
class cExecutionMan {
public:
    cExecutionMan();
    virtual ~cExecutionMan();
    virtual void init();
    virtual void purge();
    // Slots 4-14 of the retail vtable (0x0048DC30). PSP names; the PS2 build has fewer slots than the PSP
    // build. 4-6 follow cAppMan's wait, wakeup and getCurrentThreadId; which names fill 7-9 is not certain.
    virtual void wait();
    virtual void wakeup();
    virtual unsigned int getCurrentThreadId();
    virtual void sync();
    virtual void syncWait();
    virtual void syncGo();
    virtual void setTimerHz(int hz);
    virtual void prepause();
    virtual void postpause();
    virtual void halt();
    virtual void signalHalt();
    void checkHalt(bool signal);
    static cExecutionMan* getTheExecutionMan();

    /* 0x0 */ void (*HaltCallback)(void* data);
    /* 0x4 */ void* HaltData;
    // vtable pointer at 0x8
};

// Runs the game's modules and switches between them. Size 0x60; only the members used so far are declared.
class cAppMan {
public:
    cAppMan();
    virtual ~cAppMan();
    virtual void loadexecpurge();
    // The game's side of the application (PSP names; cSSXApp's vtable gives the order).
    virtual void init(int argc, char** argv) = 0;
    virtual void purge() = 0;
    virtual int flush() const = 0;
    virtual bool preUpdate() = 0;
    virtual void timerCallback() = 0;
    // Runs the timer callbacks that are due, then wakes the main thread.
    void timerFunction();
    int run(cExecutionMan* execMan, int argc, char** argv);
    void setNextModule(cAppModule* module);
    void checkHalt();
    void wakeup();
    unsigned int getCurrentThreadId();
    void wait();
    static cAppMan* getAppMan();
    int getTick() { return Tick; }
    int getTimerHz() { return TimerHz; }
    bool isLoading() { return LoadingModule != 0; }

    /* 0x000 */ cAppModule* ActiveModule;
    /* 0x004 */ cAppModule* LoadingModule;
    /* 0x008 */ cExecutionMan* ExecutionMan;
    /* 0x00C */ int AIUpdatesPerRender;
    /* 0x010 */ int TimerHz;
    /* 0x014 */ float TimerPeriod;
    /* 0x018 */ int TimerTick;
    /* 0x01C */ int Tick;
    /* 0x020 */ int MaxUpdateSteps;
    /* 0x024 */ float GameRate;
    /* 0x028 */ float FracTick;
    /* 0x02C */ float FrameRate;
    /* 0x030 */ float FrameRateDamp;
    /* 0x034 */ bool mLock30Fps;
    /* 0x038 */ float Unknown038; // the load screens leave once this is 100 (probably the load progress)
    /* 0x03C */ char Unknown03C[0x20];
    // vtable pointer at 0x5C
};

// The application manager (small data, PSP name).
extern cAppMan* TheAppMan;
inline cAppMan* cAppMan::getAppMan() { return TheAppMan; }

#endif /* BX_APPMAN_H */
