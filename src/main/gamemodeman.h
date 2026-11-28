#ifndef MAIN_GAMEMODEMAN_H
#define MAIN_GAMEMODEMAN_H

#include "common.h"

class cReplayFramePtr;

// The rules of one game mode. Only the virtuals used by decompiled code are declared; the vtable pointer is
// at 0x0 on the PS2.
class cGameModeHandler {
public:
    virtual ~cGameModeHandler();
    virtual void init();
    virtual void purge();
    virtual void unknownSlot4();
    virtual void unknownSlot5();
    virtual bool riderCheckpointHit(int aiIndex, int checkpoint); // slot 6
    // Slots 7-11 (PSP names and order; the PS2 has no getEventGoal and later slots).
    virtual void riderGateHit(int aiIndex, int gate);
    virtual void raceFinish(int aiIndex);
    virtual int getHeatScore(int aiIndex, int heat);
    virtual void writeToReplayFrame(cReplayFramePtr* frame);
    virtual void readFromReplayFrame(cReplayFramePtr* frame);
};

// Runs the current game mode. Only the members used by decompiled code are declared.
class cGameModeMan {
public:
    ~cGameModeMan() {}
    static cGameModeMan* getGM();
    // Deletes the mode handlers and the manager.
    void purgeGM();
    void restartHeat();
    // Switches to the mode handler for a game event.
    void initGameMode(int gameEvent);
    bool riderCheckpointHit(int aiIndex, int checkpoint);
    void restorePreviousHeat();

    static cGameModeMan* instance;
    static cGameModeHandler* aHandler[10];
    static bool bGiveUp[6]; // 4 in the PSP build

    /* 0x00 */ char Unknown00[0x4];
    /* 0x04 */ int iCurrModeHandler; // PSP 0x0
    /* 0x08 */ int iCurrentGameEvent;
    /* 0x0C */ int iCurrentGamePath;
    /* 0x10 */ char Unknown10[0x60];
    /* 0x70 */ int iNextHeat; // PSP 0x21C
    /* 0x74 */ int iRestoreHeat;
    /* 0x78 */ char Unknown78[0xC];
    /* 0x84 */ int Unknown84; // set to 1 by initGameMode
};

#endif /* MAIN_GAMEMODEMAN_H */
