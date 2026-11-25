#ifndef MAIN_SSXAPP_H
#define MAIN_SSXAPP_H

#include "common.h"

class cAppModule;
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

    /* 0x00 */ cAppModule* ActiveModule; // cAppMan base
    /* 0x04 */ cAppModule* LoadingModule;
    /* 0x08 */ char Unknown08[0x7C];
    /* 0x84 */ cGame* Game;
    /* 0x88 */ char Unknown88[0x4];
    /* 0x8C */ cFELocale* FELocale; // PSP 0x90
};

// The running application (small data, PSP name).
extern cSSXApp* SSXApp;

#endif /* MAIN_SSXAPP_H */
