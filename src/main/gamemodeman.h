#ifndef MAIN_GAMEMODEMAN_H
#define MAIN_GAMEMODEMAN_H
// The inlines are emitted by main/gamerender's #pragma implementation (retail 0x2444D8, 0x2444F0).
#pragma interface

#include "common.h"

class cReplayFramePtr;

class cGameModeMan;

// The rules of one game mode. Only the virtuals used by decompiled code are declared; the vtable pointer is
// at 0x0 on the PS2.
class cGameModeHandler {
public:
    static cGameModeMan* pManager; // the game mode manager, set by cGameModeMan::getGM
    static void setManager(cGameModeMan* manager) { pManager = manager; } // July 17 name
    cGameModeHandler() {}
    virtual ~cGameModeHandler() {}
    virtual void init();
    virtual void purge();
    virtual void cleanRiderRanksPoints(); // PSP name, from the call in cGMFreerideHandler::init
    virtual void cleanRiderRanksTime(); // PSP name
    virtual bool riderCheckpointHit(int iRider, int iSecsAdded); // slot 6
    // Slots 7-11 (PSP names and order; the PS2 has no getEventGoal and later slots).
    virtual void riderGateHit(int iRider, int iGateID);
    virtual void raceFinish(int iRider);
    virtual int getHeatScore(int iRider, int iHeat);
    virtual void writeToReplayFrame(cReplayFramePtr* data);
    virtual void readFromReplayFrame(cReplayFramePtr* data);
};

// Freestyle events (slopestyle, big air, superpipe). Size 0x7C.
class cGMFreestyleHandler : public cGameModeHandler {
public:
    virtual ~cGMFreestyleHandler();
    virtual bool riderCheckpointHit(int iRider, int iSecsAdded);
    virtual void writeToReplayFrame(cReplayFramePtr* data);
    virtual void readFromReplayFrame(cReplayFramePtr* data);

    virtual int getHeatScore(int iRider, int iHeat);
    virtual void init();
    virtual void raceFinish(int aiIndex);
    // Unnamed: called by init for a new event (see docs/unnamed_symbols.md).
    void pickEventRiders();
    void fillScoreTable();

    // [heat][rider] (PSP name, there [3][62]). The replay block saved is 0xA0 bytes from here, past the object.
    /* 0x04 */ int uiScore[3][10];
};

// Race events. Size 0xD0.
class cGMRaceHandler : public cGameModeHandler {
public:
    virtual ~cGMRaceHandler();
    virtual void raceFinish(int aiIndex);
    virtual void riderGateHit(int aiIndex, int gate);
    virtual void writeToReplayFrame(cReplayFramePtr* data);
    virtual void readFromReplayFrame(cReplayFramePtr* frame);

    // Builds the computer riders' heat rosters: the player's character, two of the characters 10 to 16 and the
    // others from 0 to 9, shuffled.
    void buildHeatRosters();
    // Puts the current heat's roster into the game mode manager's character slots.
    void setHeatRoster();

    virtual void init();

    // Puts the first three of the last heat's order, other than the human rider, into the roster slots.
    void addQualifiers(int* slots, int human);

    /* 0x04 */ char Unknown04[4];
    /* 0x08 */ int bHeat2Ready;
    /* 0x0C */ int bHeat3Ready;
    /* 0x10 */ int iHeatRoster[3][6];
    /* 0x58 */ unsigned int uiTime[3][10]; // [heat][rider] (PSP [62][3])
};

// The base of the timed race modes (PSP name). Only what decompiled code uses is declared.
class cGMCommonBase : public cGameModeHandler {
public:
    virtual void raceFinish(int iRider);

    /* 0x4 */ unsigned int uiTime[10]; // PSP keeps it in the derived classes
};

// The multiplayer race rules (PSP name; identified by its overrides and size, 0x2C with ten times where the
// PSP build has 62). Only what decompiled code uses is declared.
class cGMMPRaceHandler : public cGMCommonBase {
public:
    virtual ~cGMMPRaceHandler();
    virtual void init();
    virtual void writeToReplayFrame(cReplayFramePtr* frame);
    virtual void readFromReplayFrame(cReplayFramePtr* frame);
    // Fills the computer riders' character slots with a shuffle of the characters the players don't use.
    void generateAIRiders();
};

// The multiplayer slopestyle rules (PSP name; identified by its overrides and size, 8).
class cGMMPSlopeHandler : public cGameModeHandler {
public:
    virtual ~cGMMPSlopeHandler();
    virtual void init();
    virtual bool riderCheckpointHit(int aiIndex, int checkpoint);
    virtual void raceFinish(int aiIndex);
    virtual void writeToReplayFrame(cReplayFramePtr* frame);
    virtual void readFromReplayFrame(cReplayFramePtr* frame);

    /* 0x4 */ short LastCheckpointHit[2];
};

// The debug game mode (PSP name; it only overrides init).
class cGMDebugHandler : public cGameModeHandler {
public:
    virtual ~cGMDebugHandler();
    virtual void init();
};

// The mode that scores rides against a target score (PSP name). Only the members used by decompiled code
// are declared.
class cGMPointHandler : public cGameModeHandler {
public:
    virtual ~cGMPointHandler();
    virtual void init();
    virtual bool riderCheckpointHit(int iRider, int iSecsAdded);
    virtual void raceFinish(int iRider);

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
    virtual void raceFinish(int iRider);
};

// The rival time event rules. Only the destructor is declared.
class cGMRivalTimeHandler : public cGameModeHandler {
public:
    virtual ~cGMRivalTimeHandler();
    virtual void init();
    virtual void raceFinish(int iRider);
};

class cGameModeMan;

// A second pointer to the game mode manager, which getGM sets (see docs/unnamed_symbols.md).
// Time challenge events. Only the members used by decompiled code are declared.
class cGMTimeHandler : public cGameModeHandler {
public:
    virtual ~cGMTimeHandler();
    virtual void init();
    virtual bool riderCheckpointHit(int iRider, int iSecsAdded);
    virtual void raceFinish(int iRider);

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
    int getCurrentHeat() const { return iHeatNum; } // PSP name
    // Deletes the mode handlers and the manager.
    void purgeGM();
    // Clears the rider's iRanking entry to -1 (unnamed; perhaps the PSP riderDNF, which has no PS2 match yet).
    void riderDNF(int rider);
    void restartHeat();
    // Switches to the mode handler for a game event.
    void initGameMode(int iBEGameEvent);
    bool riderCheckpointHit(int iRider, int iSecsAdded);
    void restorePreviousHeat();
    void riderGateHit(int iRider, int iGateID);
    void raceFinish(int iRider, const tRiderStats* pRiderStats);
    int getHeatScore(int iRider, int iHeat);
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
    void sortScores(int NumberOfRiders);
    void sortTimes(int NumberOfRiders);
    // Higher final score first.
    static int cmpScores(const void* a, const void* b)
    {
        unsigned int scoreA = uiFinalScores[*(const int*)a];
        unsigned int scoreB = uiFinalScores[*(const int*)b];
        if (scoreA > scoreB) {
            return -1;
        }
        return scoreA != scoreB;
    }
    // Lower final time first.
    static int cmpTimes(const void* a, const void* b)
    {
        unsigned int timeA = uiFinalScores[*(const int*)a];
        unsigned int timeB = uiFinalScores[*(const int*)b];
        if (timeA < timeB) {
            return -1;
        }
        return timeA != timeB;
    }
    // Orders by the ranks sortScores/sortTimes put in iCharRank.
    static int cmpRanks(const void* a, const void* b)
    {
        int rankA = cGameModeMan::iCharRank[*(const int*)a];
        int rankB = cGameModeMan::iCharRank[*(const int*)b];
        if (rankA > rankB) {
            return 1;
        }
        return -1;
    }

    bool isTimed() const { return bIsTimedEvent; } // PSP name
    bool getDidNotFinish(int iRider) const { return bDidNotFinish[iRider]; } // PSP name
    int getRankedChar(int rank) const { return iCharRank[rank]; } // PSP name
    int getMedalRank(int rider) const { return iRanking[rider]; } // PSP name
    unsigned int getScore(int rider) const { return uiFinalScores[rider]; } // PSP name
    int getAIRiderChar(int rider) const { return iCharacters[rider]; } // PSP name
    int getAIRiderCheatChar(int iRider) const { return iCheatCharacters[iRider]; } // PSP name
    int getTimeLimitSec() const { return (unsigned int)(uiTimeLimit * (1.0f / 60.0f)); } // PSP name

    static cGameModeMan* instance;
    static unsigned int uiFinalScores[10];
    // PSP names (62 entries each there).
    static int iCharRank[10]; // sortScores/sortTimes order it by score or time
    static int iRanking[10]; // ordered by iCharRank (cmpRanks); the results screens read a medal 0-2 from it
    static bool bDidNotFinish[10];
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

// Shuffles an array of ints with GMrand.
void mixArray(int* iArray, int iSize);


// Out-of-line copies in inline/game_244240 (#pragma implementation).

inline void cGameModeHandler::init()
{
}

inline bool cGameModeHandler::riderCheckpointHit(int iRider, int iSecsAdded)
{
    return true;
}

inline void cGameModeHandler::riderGateHit(int iRider, int iGateID)
{
}

inline void cGameModeHandler::raceFinish(int iRider)
{
}

inline int cGameModeHandler::getHeatScore(int iRider, int iHeat)
{
    return 0;
}

inline void cGameModeHandler::writeToReplayFrame(cReplayFramePtr* data)
{
}

inline void cGameModeHandler::readFromReplayFrame(cReplayFramePtr* data)
{
}


inline cGMFreestyleHandler::~cGMFreestyleHandler() {}

inline cGMRaceHandler::~cGMRaceHandler() {}

inline cGMMPRaceHandler::~cGMMPRaceHandler() {}


inline cGMMPSlopeHandler::~cGMMPSlopeHandler() {}

inline void cGMMPSlopeHandler::writeToReplayFrame(cReplayFramePtr* frame)
{
}

inline void cGMMPSlopeHandler::readFromReplayFrame(cReplayFramePtr* frame)
{
}


inline cGMFreerideHandler::~cGMFreerideHandler() {}


inline cGMTimeHandler::~cGMTimeHandler()
{
}


inline cGMRivalTimeHandler::~cGMRivalTimeHandler() {}

inline cGMRivalPointHandler::~cGMRivalPointHandler() {}

inline cGMPointHandler::~cGMPointHandler() {}

inline cGMDebugHandler::~cGMDebugHandler() {}

#endif /* MAIN_GAMEMODEMAN_H */
