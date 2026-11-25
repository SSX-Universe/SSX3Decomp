#ifndef BX_APPMAN_H
#define BX_APPMAN_H

#include "common.h"

class cAppModule;

// Runs the timer and sync threads and halts the main thread on request (PSP name). Size 0xC; only the
// methods used so far are declared.
class cExecutionMan {
public:
    void checkHalt(bool wait);
};

// Runs the game's modules and switches between them. Size 0x60; only the members used so far are declared.
class cAppMan {
public:
    virtual ~cAppMan();
    void setNextModule(cAppModule* module);
    void checkHalt();

    /* 0x000 */ cAppModule* ActiveModule;
    /* 0x004 */ cAppModule* LoadingModule;
    /* 0x008 */ cExecutionMan* ExecutionMan;
    /* 0x00C */ int AIUpdatesPerRender;
    /* 0x010 */ int TimerHz;
    /* 0x014 */ char Unknown014[0x48];
    // vtable pointer at 0x5C
};

// The application manager (small data, PSP name).
extern cAppMan* TheAppMan;

#endif /* BX_APPMAN_H */
