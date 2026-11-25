#ifndef MAIN_SSXAPP_H
#define MAIN_SSXAPP_H

#include "common.h"

class cGame;
class cMCOverlayManager;
class cFELocale;

// The application. The PSP build has Game at 0x88; on PS2 it's at 0x84. Only the members used by
// decompiled code are declared.
class cSSXApp {
public:
    cGame* getGame() { return Game; }
    cMCOverlayManager* getMCManager();
    cFELocale* getFELocale() { return FELocale; }
    int flush() const;

    /* 0x00 */ char Unknown00[0x84];
    /* 0x84 */ cGame* Game;
    /* 0x88 */ char Unknown88[0x4];
    /* 0x8C */ cFELocale* FELocale; // PSP 0x90
};

// The running application (small data, PSP name).
extern cSSXApp* SSXApp;

#endif /* MAIN_SSXAPP_H */
