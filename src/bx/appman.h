#ifndef BX_APPMAN_H
#define BX_APPMAN_H

// Inline methods have out-of-line copies in inline/appman_320920 (#pragma implementation).
#pragma interface

#include "common.h"

class cAppModule;

// Runs the timer and sync threads and halts the main thread on request (PSP name). Size 0xC; only the
// members used so far are declared.
class cExecutionMan {
public:
    cExecutionMan();
    virtual ~cExecutionMan() {}
    virtual void init(int hz) = 0; // PSP: cAppMan::run passes its TimerHz
    virtual void purge() = 0;
    // Slots 4-14 of the retail vtable (0x0048DC30). PSP names; the PS2 build has fewer slots than the PSP
    // build. cPS2ExecutionMan's overrides confirm them.
    virtual void wait() = 0;
    virtual void wakeup() = 0;
    virtual unsigned int getCurrentThreadId() = 0;
    virtual void setTimerHz(int hz) = 0;
    virtual int getTimerHz() = 0;
    virtual void load(cAppModule* module) = 0;
    virtual bool isLoadDone() = 0;
    virtual void prepause() {} // inline in appman.h (PSP)
    virtual void postpause() {}
    virtual void halt() = 0; // PSP name (cPSPExecutionMan::halt overrides it, ssxa map)
    virtual void signalHalt() = 0;
    void checkHalt(bool signal);
    static cExecutionMan* getTheExecutionMan();
    void halt(void (*callback)(void* data), void* data); // PSP name (ssxa map)
    // Runs cAppMan's timer function (PSP name).
    void timerFunction();

    /* 0x0 */ void (*HaltCallback)(void* data);
    /* 0x4 */ void* HaltData;
    // vtable pointer at 0x8
};

// Eases the load screens' progress value towards each new target (PSP name and layout). Size 0x20.
class cLoadTimer {
public:
    void startload(float estimate);
    void setnextpercent(float percent);
    void update();
    void endload();

    /* 0x00 */ float loadpercent;
    /* 0x04 */ float lasttarget;
    /* 0x08 */ float target;
    /* 0x0C */ float loadtime;
    /* 0x10 */ int targettick;
    /* 0x14 */ float offset;
    /* 0x18 */ float scale;
    /* 0x1C */ float decay;
};

// Runs the game's modules and switches between them. Size 0x60; only the members used so far are declared.
class cAppMan {
public:
    // PSP names.
    enum eLoadState {
        kLoadIdle = 0,
        kLoadActive = 1,
        kLoadFinished = 2,
        kLoadEnd = 3,
    };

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
    int run(cExecutionMan* ex, int ac, char** av);
    void setNextModule(cAppModule* next);
    void checkHalt();
    void mainLoop();
    void wakeup();
    unsigned int getCurrentThreadId();
    void wait();
    static cAppMan* getAppMan();
    void prepause() { ExecutionMan->prepause(); } // PSP names
    void postpause() { ExecutionMan->postpause(); }
    // The application manager (small data, PSP name).
    static cAppMan* TheAppMan;
    void halt(void (*callback)(void* data), void* data); // PSP name (ssxa map)
    int getTick() { return Tick; }
    int getTimerHz() { return TimerHz; }
    bool isLoading() { return LoadingModule != 0; }
    // Names from the PS2 demo's linkonce sections, except getLoadTimer and lockThirtyFps (PSP).
    void setGameRate(float rate) { GameRate = rate; }
    float getTimerPeriod() { return TimerPeriod; }
    float getGameRate() { return GameRate; }
    float getFrameRate() { return FrameRate; }
    int getTimerTick() { return TimerTick; }
    int getAIUpdatesPerRender() { return AIUpdatesPerRender; } // the PSP build calls 0xC AIUpdatesPerRender
    void setAIUpdatesPerRender(int aiupdatesperrender) { AIUpdatesPerRender = aiupdatesperrender; }
    cAppModule* getActiveModule() { return ActiveModule; }
    cLoadTimer* getLoadTimer() { return &LoadTimer; }
    void lockThirtyFps(bool lock) { mLock30Fps = lock; }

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
    /* 0x038 */ cLoadTimer LoadTimer;
    /* 0x058 */ volatile int LoadState; // eLoadState in the PSP build
    // vtable pointer at 0x5C
};

inline cAppMan* cAppMan::getAppMan() { return TheAppMan; }

// Inline bodies (their out-of-line copies are in inline/appman_320920).
inline void cAppMan::wakeup()
{
    ExecutionMan->wakeup();
}

inline void cAppMan::wait()
{
    ExecutionMan->wait();
}

// 0xFFFFFFFF without an execution manager.
inline unsigned int cAppMan::getCurrentThreadId()
{
    return ExecutionMan == 0 ? 0xFFFFFFFF : ExecutionMan->getCurrentThreadId();
}

#endif /* BX_APPMAN_H */
