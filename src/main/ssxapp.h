#ifndef MAIN_SSXAPP_H
#define MAIN_SSXAPP_H

#include "common.h"

class cGame;
class cMCOverlayManager;

// The application. The PSP build has Game at 0x88; on PS2 it's at 0x84. Only the members used by
// decompiled code are declared.
class cSSXApp {
public:
    cGame* getGame() { return Game; }
    cMCOverlayManager* getMCManager();

    /* 0x00 */ char Unknown00[0x84];
    /* 0x84 */ cGame* Game;
};

// The running application (small data). The real name isn't known yet.
extern cSSXApp* D_004A28A8;

#endif /* MAIN_SSXAPP_H */
