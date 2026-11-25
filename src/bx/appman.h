#ifndef BX_APPMAN_H
#define BX_APPMAN_H

#include "common.h"

class cAppModule;

// Runs the game's modules and switches between them. Size 0x60; only the members used so far are declared.
class cAppMan {
public:
    virtual ~cAppMan();
    void setNextModule(cAppModule* module);

    /* 0x000 */ cAppModule* ActiveModule;
    /* 0x004 */ cAppModule* LoadingModule;
    /* 0x008 */ char Unknown008[0x54];
    // vtable pointer at 0x5C
};

// The application manager (small data, PSP name).
extern cAppMan* TheAppMan;

#endif /* BX_APPMAN_H */
