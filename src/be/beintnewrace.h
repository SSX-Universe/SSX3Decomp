#ifndef BE_BEINTNEWRACE_H
#define BE_BEINTNEWRACE_H

// Inline methods have out-of-line copies in src/inline units (#pragma implementation).
#pragma interface

#include "common.h"
#include "be/belibrary.h"
#include "be/beintplayer.h"
#include "bx/bxstring.h"

// One heat's time limit at a location (no source name). Size 0x10.


// [peak race game event - 6][difficulty]

// Back-end interface for setting up a new race. Only the members decompiled so far are declared.
class cBENewRaceInterface : public cBEInterface {
public:
    virtual void submit();
    virtual void discard();
    cBENewRaceInterface() : cBEInterface(kNoInit) {}
    static cBENewRaceInterface* getThis();
    eBEGameMode getGameMode() const { return static_cast<eBEGameMode>(newRace.cGameMode); }
    int getGameEvent() const { return newRace.cGameEvent; }
    eBEGamePath getGamePath() const { return static_cast<eBEGamePath>(newRace.cGamePath); }
    bool setGameMode(eBEGameMode var);
    void setGamePath(eBEGamePath var);
    // Returns whether the event belongs to the current game mode.
    bool setGameEvent(eBEGameEvent var);
    cBXString getCmdLineTrack() const;
    int getLocationPeak(int iLocation); // jump table over 17 values (unnamed)
    int getLocationPeakSlot(int gameEvent); // jump table over 17 values (unnamed)
    int getAIRiders_Num() const { return newRace.iNumberAI; }
    void setLocationID(int location) { newRace.iLocationIdx = location; bIsBamLocation = true; }
    void assignPlayer(int iGate, int iPlayer);
    void setNumberHumans(int var);
    bool setNumberAI(unsigned int var);
    void setNumberMission(int var);
    // Points for the given split of a peak race.
    int getPeakSplitTimePoints(eBEGameEvent eventMode, int round, int checkpointID) const;
    // The score to beat and the time limit (seconds) of a peak event.
    int getPeakGoal(eBEGameEvent eventMode, int round) const;
    eBEGameMode getDefaultGameMode(eBEGameEvent gameEvent) const; // PSP name
    int getPlatinumGoal(eBELocationID location, eBEEventGoal goal) const;
    int getPeakTimeLimit(eBEGameEvent eventMode, int round) const;
    // The cash for a peak event's last split, times 100 (see docs/unnamed_symbols.md).
    int getPeakRewardAmount(int gameEvent, int difficulty);
    // The posted freestyle score of a heat (column 0/1/2 of the heat table), scaled by difficulty level and
    // jittered by +-5%, rounded down to a multiple of 20.
    int getSimThreshold(int round, int iRider, int difficulty);
    // The time limit of a heat, in seconds.
    int getTimeLimit(int round) const;
    int getRival() const;
    const tBELocationDB* getLocation() const;
    int getLocationID() const;
    void setDebugLocationFile(const char* fileName);
    const char* getLocationFile(int iLocation) const;
    const char* getLocationName(int iLocation) const;
    const char* getLocationName() const;
    const char* getPathName() const;
    eBEPeakID getLocationPeak(int iLocation) const;
    eBEPeakID getLocationPeak() const;
    eBELocationType getLocationType(int iLocation) const;
    eBELocationID getLocationIDFromScript(int iScriptID) const;
    const char* getSectionFile(int iSection) const;
    eBESectionType getSectionType(int iSection) const;

    static cBENewRaceInterface* instance;
    static cBERaceDB newRace;
    static bool bIsBamLocation;
    static int mNextLocation;
    static cBXString commandLineTrack;
    static void purgeInterface();
    static void setNewRaceActive(bool value);
    int getNumberRiders() const;
    int getNumberHumans() const;
    int getNumberMission() const;
    void setRaceTime(int time);
    int getRaceTime() const;
    void setNextLocationID(int value);
    int getNextLocationID();
    bool isDebugBAMLocation();
    void setDebugNonBAMLocation();
    void setCmdLineTrack(const char* track);
    const char* getLocationShortName() const;
    const char* getLocationBigFile(int location) const;
    int getLocationDifficulty(int location) const;
    const char* getEventName() const;
    const char* getEventName(int gameEvent) const;
    const char* getModeName() const;
    const char* getModeName(int mode) const;
};


// Out-of-line copies in inline/beintnewrace_15BB20 (#pragma implementation).

inline void cBENewRaceInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}

inline int cBENewRaceInterface::getNumberRiders() const
{
    return newRace.iNumberRiders;
}

inline int cBENewRaceInterface::getNumberHumans() const
{
    return newRace.iNumberHumans;
}

inline int cBENewRaceInterface::getNumberMission() const
{
    return newRace.iNumberMissionRiders;
}

inline void cBENewRaceInterface::setRaceTime(int time)
{
    newRace.iRaceTime = time;
}

inline int cBENewRaceInterface::getRaceTime() const
{
    return newRace.iRaceTime;
}

inline void cBENewRaceInterface::setNextLocationID(int value)
{
    mNextLocation = value;
}

inline int cBENewRaceInterface::getNextLocationID()
{
    return mNextLocation;
}

inline bool cBENewRaceInterface::isDebugBAMLocation()
{
    return bIsBamLocation;
}

inline void cBENewRaceInterface::setDebugNonBAMLocation()
{
    bIsBamLocation = false;
}

inline void cBENewRaceInterface::setCmdLineTrack(const char* track)
{
    commandLineTrack = track;
}

inline cBXString cBENewRaceInterface::getCmdLineTrack() const
{
    return commandLineTrack;
}

inline void cBENewRaceInterface::setNewRaceActive(bool value)
{
    instance->bIsActive = value;
}

#endif /* BE_BEINTNEWRACE_H */
