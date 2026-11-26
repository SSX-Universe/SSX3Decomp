#ifndef MAIN_LOADSCREENS_H
#define MAIN_LOADSCREENS_H

#include "common.h"
#include "_Unknown/cAppModule.h"

// The loading screen shown before a game (retail vtable D_0047D8A8). Only the members used by decompiled code
// are declared.
class cPreGameLoadScreen : public cAppModule {
public:
    cPreGameLoadScreen();
    virtual ~cPreGameLoadScreen();

    // vtable pointer at 0x0
    /* 0x4 */ bool ending;
};

#endif /* MAIN_LOADSCREENS_H */
