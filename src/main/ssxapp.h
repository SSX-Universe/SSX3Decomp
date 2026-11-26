#ifndef MAIN_SSXAPP_H
#define MAIN_SSXAPP_H

#include "common.h"
#include "bx/appman.h"

class cGame;
class cGameModeMan;
class cMCOverlayManager;
class cFELocale;

// The application. The PSP build has Game at 0x88; on PS2 it's at 0x84. Only the members used by
// decompiled code are declared.
class cSSXApp : public cAppMan {
public:
    virtual ~cSSXApp();
    void startGameLoad();
    void initload();
    cGame* getGame() { return Game; }
    cMCOverlayManager* getMCManager();
    cFELocale* getFELocale() { return FELocale; }
    int flush() const;

    /* 0x60 */ char Unknown60[0x24];
    /* 0x84 */ cGame* Game;
    /* 0x88 */ char Unknown88[0x4];
    /* 0x8C */ cFELocale* FELocale; // PSP 0x90
    /* 0x90 */ char Unknown90[0x30];
    /* 0xC0 */ cGameModeMan* GameModeMan; // PSP 0xBC
};

// The running application (small data, PSP name).
extern cSSXApp* SSXApp;

#endif /* MAIN_SSXAPP_H */
