#ifndef MAIN_GAMEMODEMAN_H
#define MAIN_GAMEMODEMAN_H

#include "common.h"

class cReplayFramePtr;

// The rules of one game mode. Only the virtuals used by decompiled code are declared; the vtable pointer is
// at 0x0 on the PS2.
class cGameModeHandler {
public:
    virtual ~cGameModeHandler() {}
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

// Freestyle events (slopestyle, big air, superpipe). Size 0x7C.
class cGMFreestyleHandler : public cGameModeHandler {
public:
    virtual ~cGMFreestyleHandler();
    virtual void writeToReplayFrame(cReplayFramePtr* frame);
    virtual void readFromReplayFrame(cReplayFramePtr* frame);

    virtual int getHeatScore(int aiIndex, int heat);

    // [heat][rider] (PSP name, there [3][62]). The replay block saved is 0xA0 bytes from here, past the object.
    /* 0x04 */ int uiScore[3][10];
};

// Race events. Size 0xD0.
class cGMRaceHandler : public cGameModeHandler {
public:
    virtual ~cGMRaceHandler();
    virtual void riderGateHit(int aiIndex, int gate);
    virtual void writeToReplayFrame(cReplayFramePtr* frame);
    virtual void readFromReplayFrame(cReplayFramePtr* frame);

    /* 0x04 */ char Unknown04[0xCC];
};

// The mode that scores rides against a target score (PSP name). Only the members used by decompiled code
// are declared.
class cGMPointHandler : public cGameModeHandler {
public:
    virtual bool riderCheckpointHit(int aiIndex, int checkpoint);

    /* 0x4 */ int uiScoreToBeat;               // PSP 0x2F4
    /* 0x8 */ unsigned short uiTrackProgress;  // checkpoints passed (PSP 0x2F8)
    /* 0xA */ short mCurrentDifficulty;        // PSP 0x2FA
};

class cGameModeMan;

// A second pointer to the game mode manager, which getGM sets (see docs/unnamed_symbols.md).
extern cGameModeMan* D_004A2C70;
// Time challenge events. Members aren't needed yet.
class cGMTimeHandler : public cGameModeHandler {
public:
    virtual ~cGMTimeHandler();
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
    void riderGateHit(int aiIndex, int gate);
    int getHeatScore(int aiIndex, int heat);
    void sortScores(int count);
    void sortTimes(int count);
    static int cmpScores(const void* a, const void* b);
    static int cmpTimes(const void* a, const void* b);
    static int cmpRanks(const void* a, const void* b);

    static cGameModeMan* instance;
    static unsigned int uiFinalScores[10];
    static cGameModeHandler* aHandler[10];
    static bool bGiveUp[6]; // 4 in the PSP build

    /* 0x00 */ int iHeatNum; // PSP 0x218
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
