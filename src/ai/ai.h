#ifndef AI_AI_H
#define AI_AI_H

// Inline methods have out-of-line copies in src/inline units (#pragma implementation).
#pragma interface

#include "common.h"
#include "be/be.h"
#include "ai/focusbox.h"
#include "ai/dangerman.h"

// The AI manager. Only the members used by decompiled code are declared.
class cRider;
class cMissionRider;
class cAIPath;

// From the PSP debug build's DWARF.
enum tAIState {
    AIS_Null = 0,
    AIS_GameInit = 1,
    AIS_Freeride = 2,
    AIS_PreRace = 3,
    AIS_Countdown = 4,
    AIS_Race = 5,
    AIS_EndRace = 6,
    AIS_Shutdown = 7,
};

class cAI;

// The AI state handlers (PSP names): each is just a vtable pointer, apart from cPreRaceHandler.
class cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cGameInitHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cFreerideHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cPreRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);

    /* 0x4 */ int mState; // tPreRaceState
};

class cCountdownHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cEndRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cShutdownHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

// How riders are ranked during a race (PSP values).
enum tRaceRankType {
    AI_RR_None = 0,
    AI_RR_DistToFinish = 1,
    AI_RR_TotalPoints = 2,
};

class cPlayer;
class cComputer;

int AITick(); // the AI tick count

class cReplayFramePtr;

class cAI {
public:
    cAI();
    void UpdateRankingPlacement(); // PSP name
    int ridersOnPath(cAIPath* path);   // PSP name
    int aiRidersOnPath(cAIPath* path); // PSP name
    void UpdateGroupAI(); // PSP name
    void UpdateAggression(); // PSP name
    void AIStateUpdate(); // PSP name
    tAIState getAIState() const { return CurrentAIState; }
    int getEndOfRaceTimer() const { return EndOfRaceTimer; }
    int getEventTimerTick() const { return EventTimerTick; }
    void incrementEventTimerTick();
    int getRaceTimeElapsed() { return (int)(EventTimerTick * (1.0f / 60.0f)); }
    int getCountdownTicksLeft() const { return CountdownTicksLeft; }

private:
public:
    void updateAnimation();
    // Unnamed (see docs/unnamed_symbols.md).
    bool isRiderStillNeeded(int aiIndex);
    bool hasRaceStarted();
    void swaploadPathFile(const char* filename); // reloads the paths
    bool isPathFileLoaded();                     // whether a path file is loaded
    void reloadPathFile();                     // restarts the riders on the paths
    void teleportRiderToEnd(int index);             // PSP name
    void teleportRiderToEndInPosition(int position); // PSP name
    void prepareToPurgeExpiredRiders(); // hides the computer riders that isRiderStillNeeded picks
    bool isReadyToPurgeExpiredRiders(); // whether those are safe to delete
    void prepareToPurgeMissionRiders(); // hides the mission riders
    bool isReadyToPurgeMissionRiders(); // whether the mission riders are safe to delete
    void cleanupAfterFreeride(); // purges the mission riders
    void finishRemotePlayer();
    bool isReadyToPurgeComputerActors();
    bool isAILoadedAndReady();
    bool isReadyToPurgeComputerRiders();
    void prepareToPurgeComputerRiders();
    void prepareToPurgeComputerActors();
    virtual ~cAI();
    virtual void init();
    virtual void update();
    virtual void render();
    virtual void restart(tAIState mode);
    virtual void InitPlayers();
    virtual void writeToReplayFrame(cReplayFramePtr* frame);
    virtual void readFromReplayFrame(cReplayFramePtr* frame);
    void shutdown();
    bool isRaceFinished();
    unsigned int syncCheckSum();
    int getNumPlayers() { return NumberOfPlayersAllocated; }
    void applyComputerRulesCustom(cComputer* computer);
    void applyPlayerRulesCustom(cPlayer* player, int playerIndex);
    cPlayer* getPlayer(int index) { return Players[index]; }
    int getAITick() { return AITick; }
    void setAITick(int tick) { AITick = tick; }
    void setEventTimerTick(int tick) { EventTimerTick = tick; }
    void setCountdownTicksLeft(int ticks) { CountdownTicksLeft = ticks; }
    int getNumComputers() { return NumberOfComputersAllocated; }
    int getNumActors() { return NumberOfActorsAllocated; }
    int getNumMissionRiders() { return NumberOfMissionRidersLoaded; }
    cComputer* getComputer(int index) { return Computers[index]; }
    cComputer* getActor(int index) { return Actors[index]; } // descriptive
    void setComputerRidersActive(bool active) { ComputerRidersActive = active; }
    void setComputerActorsActive(bool active) { ComputerActorsActive = active; }
    bool getComputerActorsActive() { return ComputerActorsActive; } // descriptive
    void setPodiumActor(int index, eBECharacters character) { PodiumActorList[index] = character; } // descriptive
    eBECharacters getPodiumActor(int index) { return PodiumActorList[index]; } // descriptive
    cDangerMan* getDangerMan() const { return DangerMan; }
    cRider* getRider(int index) { return Riders[index]; }
    int getNumRiders() const { return NumberOfRidersAllocated; }
    cFocusMan* getFocusMan() { return FocusMan; }
    void initAIActors(int numberOfActors);
    void initComputerActors();
    void setAIState(tAIState state);
    void forceAIState(tAIState state);
    void commonInit(bool shouldInitHuman);
    void removeInjectedFile(unsigned int worldSectionID);
    // Replaces the paths with a section's injected path file, if it is the right one for the race.
    bool swaploadInjectedPathFile(unsigned int worldSectionID, unsigned int fileType, char* data);
    void initFreeride();
    void setRaceRankType(tRaceRankType type);
    void initAIRiders();
    void cleanupActors();
    void purgeComputerActors();
    void purgeComputerRiders();
    void cleanupAfterRace();
    void InitGroupAI();
    void RefreshGroupAI();
    void resolveRace();
    void initComputerRiders();
    void initMissionRiders();
    void reinitMissionRiders();
    cMissionRider* getMissionRider(int index) { return MissionRiders[index]; }
    void purgeMissionRiders();
    void loadRiders();
    void loadAnims();
    void purgeAnims();
    void updateOverlapList();
    void onlineAICheck();
    void resetRidersStatTotals();
    void setPodiumActorList(eBECharacters* list);
    void getPodiumActorList(eBECharacters* list);

    /* 0x00 */ tAIState CurrentAIState; // cAIState base
    /* 0x04 */ tAIState PreviousAIState;
    /* 0x08 */ int AITick;
    /* 0x0C */ int EventTimerTick;
    /* 0x10 */ bool IsAIReadyToRace;
    /* 0x14 */ bool ComputerRidersActive;
    /* 0x18 */ int EndOfRaceTimer;
    /* 0x1C */ int CountdownTicksLeft;
    /* 0x20 */ eBECharacters PodiumActorList[2]; // PS2 only
    // The PS2 build has 3 more pointers than the PSP build between 0x28 and 0x70 (PSP: Riders[4],
    // Players[4], Computers[3], Actors[3], MissionRiders[1]). Players starts at 0x40 (InitPlayers,
    // isRaceFinished).
    /* 0x28 */ cRider* Riders[6];
    /* 0x40 */ cPlayer* Players[2]; // PSP 0x34
    /* 0x48 */ cComputer* Computers[5]; // 3 in the PSP build
    /* 0x5C */ cComputer* Actors[5];
    /* 0x70 */ cMissionRider* MissionRiders[1];
    /* 0x74 */ int RaceRankType;
    /* 0x78 */ int NumberOfRidersAllocated;
    /* 0x7C */ int NumberOfPlayersAllocated;
    /* 0x80 */ int NumberOfComputersAllocated;
    /* 0x84 */ int NumberOfActorsAllocated;
    /* 0x88 */ int NumberOfMissionRidersLoaded;
    /* 0x8C */ bool ComputerActorsActive;
    /* 0x90 */ bool MissionRidersActive;
    /* 0x94 */ int NumberOfActorsRequired;
    /* 0x98 */ cAIStateHandler* CurrentAIStateHandler;
    /* 0x9C */ cAIStateHandler* PreviousAIStateHandler;
    /* 0xA0 */ const char* AIStateName;
    /* 0xA4 */ cFocusMan* FocusMan;
    /* 0xA8 */ cDangerMan* DangerMan;
    /* 0xAC */ cGameInitHandler GameInitHandler;
    /* 0xB0 */ cFreerideHandler FreerideHandler;
    /* 0xB4 */ cPreRaceHandler PreRaceHandler;
    /* 0xBC */ cCountdownHandler CountdownHandler;
    /* 0xC0 */ cRaceHandler RaceHandler;
    /* 0xC4 */ cEndRaceHandler EndRaceHandler;
    /* 0xC8 */ cShutdownHandler ShutdownHandler;
    // vtable pointer at 0xCC
};


// Out-of-line copies in inline/ai_144068 (#pragma implementation).

inline void cAI::incrementEventTimerTick()
{
    EventTimerTick++;
}

// Inline bodies; their out-of-line copies are in inline/ai_144068.cpp.

inline void cAIStateHandler::OnLoseState(cAI& ai) {}

#endif /* AI_AI_H */
