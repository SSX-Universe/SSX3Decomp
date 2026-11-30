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
    virtual void cleanRiderRanksPoints(); // PSP name, from the call in cGMFreerideHandler::init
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

// The multiplayer race rules (PSP name; identified by its overrides and size, 0x2C with ten times where the
// PSP build has 62). Only what decompiled code uses is declared.
class cGMMPRaceHandler : public cGameModeHandler {
public:
    virtual ~cGMMPRaceHandler();

    /* 0x4 */ unsigned int uiTime[10];
};

// The multiplayer slopestyle rules (PSP name; identified by its overrides and size, 8).
class cGMMPSlopeHandler : public cGameModeHandler {
public:
    virtual ~cGMMPSlopeHandler();
    virtual void writeToReplayFrame(cReplayFramePtr* frame);
    virtual void readFromReplayFrame(cReplayFramePtr* frame);

    /* 0x4 */ short LastCheckpointHit[2];
};

// The debug game mode (PSP name; it only overrides init).
class cGMDebugHandler : public cGameModeHandler {
public:
    virtual ~cGMDebugHandler();
};

// The mode that scores rides against a target score (PSP name). Only the members used by decompiled code
// are declared.
class cGMPointHandler : public cGameModeHandler {
public:
    virtual ~cGMPointHandler();
    virtual void init();
    virtual bool riderCheckpointHit(int aiIndex, int checkpoint);
    virtual void raceFinish(int aiIndex);

    /* 0x4 */ int uiScoreToBeat;               // PSP 0x2F4
    /* 0x8 */ unsigned short uiTrackProgress;  // checkpoints passed (PSP 0x2F8)
    /* 0xA */ short mCurrentDifficulty;        // PSP 0x2FA
};

// Free ride. Only the members used by decompiled code are declared.
class cGMFreerideHandler : public cGameModeHandler {
public:
    virtual ~cGMFreerideHandler();
    virtual void init();
};

// The rival version of a points event. Only the members used by decompiled code are declared.
class cGMRivalPointHandler : public cGameModeHandler {
public:
    virtual ~cGMRivalPointHandler();
    virtual void init();
    virtual void raceFinish(int aiIndex);
};

// The rival time event rules. Only the destructor is declared.
class cGMRivalTimeHandler : public cGameModeHandler {
public:
    virtual ~cGMRivalTimeHandler();
};

class cGameModeMan;

// A second pointer to the game mode manager, which getGM sets (see docs/unnamed_symbols.md).
extern cGameModeMan* D_004A2C70;
// Time challenge events. Only the members used by decompiled code are declared.
class cGMTimeHandler : public cGameModeHandler {
public:
    virtual ~cGMTimeHandler();
    virtual void init();
    virtual bool riderCheckpointHit(int aiIndex, int checkpoint);
    virtual void raceFinish(int aiIndex);

    /* 0x4 */ unsigned int uiTimeToBeat;       // PSP 0x2F4
    /* 0x8 */ unsigned short uiTrackProgress;  // checkpoints passed (PSP 0x2F8)
    /* 0xA */ short mCurrentDifficulty;        // PSP 0x2FA
};

// Runs the current game mode. Only the members used by decompiled code are declared.
struct tRiderStats;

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
    void raceFinish(int aiIndex, const tRiderStats* stats);
    int getHeatScore(int aiIndex, int heat);
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
    void sortScores(int count);
    void sortTimes(int count);
    static int cmpScores(const void* a, const void* b);
    static int cmpTimes(const void* a, const void* b);
    static int cmpRanks(const void* a, const void* b);

    bool isTimed() const { return bIsTimedEvent; } // PSP name
    int getTimeLimitSec() const { return (unsigned int)(uiTimeLimit * (1.0f / 60.0f)); } // PSP name

    static cGameModeMan* instance;
    static unsigned int uiFinalScores[10];
    static cGameModeHandler* aHandler[10];
    static bool bGiveUp[6]; // 4 in the PSP build

    /* 0x00 */ int iHeatNum; // PSP 0x218
    /* 0x04 */ int iCurrModeHandler; // PSP 0x0
    /* 0x08 */ int iCurrentGameEvent;
    /* 0x0C */ int iCurrentGamePath;
    /* 0x10 */ int iNumberAI;
    /* 0x14 */ int iSimAI;
    /* 0x18 */ int iCharacters[10]; // 62 in the PSP build
    /* 0x40 */ int iCheatCharacters[10]; // 62 in the PSP build
    /* 0x68 */ int iLocation; // PSP 0x224
    /* 0x6C */ int iNextLocation; // PSP 0x228
    /* 0x70 */ int iNextHeat; // PSP 0x21C
    /* 0x74 */ int iRestoreHeat;
    /* 0x78 */ unsigned int uiTimeLimit; // PSP 0x208
    /* 0x7C */ unsigned int uiPointTarget;
    /* 0x80 */ bool bIsEventDone; // PSP 0x210
    /* 0x84 */ int Unknown84; // set to 1 by initGameMode (PS2 only, by the PSP store order)
    /* 0x88 */ bool bIsTimedEvent;
    /* 0x8C */ bool bHasPointTarget;
    /* 0x90 */ int Unknown90;
    /* 0x94 */ int Unknown94;
    /* 0x98 */ bool bIsLastHeat; // PSP 0x213
    /* 0x9C */ bool bAreResultsLocked;
};

// The AI order filled by sortScores/sortTimes.
extern int D_00536708[10];

#endif /* MAIN_GAMEMODEMAN_H */
