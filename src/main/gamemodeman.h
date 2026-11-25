#ifndef MAIN_GAMEMODEMAN_H
#define MAIN_GAMEMODEMAN_H

#include "common.h"

// The rules of one game mode. Only the virtuals used by decompiled code are declared; the vtable pointer is
// at 0x0 on the PS2.
class cGameModeHandler {
public:
    virtual ~cGameModeHandler();
    virtual void init();
};

// Runs the current game mode. Only the members used by decompiled code are declared.
class cGameModeMan {
public:
    static cGameModeMan* getGM();
    void restartHeat();
    void restorePreviousHeat();

    static cGameModeHandler* aHandler[10];
    static bool bGiveUp[6]; // 4 in the PSP build

    /* 0x00 */ char Unknown00[0x4];
    /* 0x04 */ int iCurrModeHandler; // PSP 0x0
    /* 0x08 */ char Unknown08[0x68];
    /* 0x70 */ int iNextHeat; // PSP 0x21C
    /* 0x74 */ int iRestoreHeat;
};

#endif /* MAIN_GAMEMODEMAN_H */
