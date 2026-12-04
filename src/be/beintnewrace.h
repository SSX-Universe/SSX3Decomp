#ifndef BE_BEINTNEWRACE_H
#define BE_BEINTNEWRACE_H

// Inline methods have out-of-line copies in _Unknown units (#pragma implementation).
#pragma interface

#include "common.h"
#include "be/belibrary.h"
#include "be/beintplayer.h"
#include "bx/bxstring.h"

// The points of one peak race's splits (no source name). Size 0x14.
struct tUnknownPeakSplitPoints {
    /* 0x00 */ char Unknown00[0x4];
    /* 0x04 */ unsigned short Goal;      // getPeakGoal
    /* 0x06 */ unsigned short TimeLimit; // getPeakTimeLimit, in seconds
    /* 0x08 */ unsigned short SplitPoints[6];
};

// One heat's time limit at a location (no source name). Size 0x10.
struct tUnknownHeatTimeLimit {
    /* 0x00 */ short Location;
    /* 0x02 */ short Heat;
    /* 0x04 */ short Score[5]; // score / 100 for heat 1, heat 2 and the solo final (func_001453D0)
    /* 0x0E */ short TimeLimit; // seconds
};

extern tUnknownHeatTimeLimit D_00440B38[30];

// The event and game mode names, one per row (the tables they are part of aren't laid out; see
// docs/unnamed_symbols.md).
extern char D_0043E97C[][0x54];
extern char D_0043E7D0[][0x3C];

// [peak race game event - 6][difficulty]
extern tUnknownPeakSplitPoints D_00440D18[];

// The platinum thresholds, four bytes per location (see getPlatinumGoal).
struct tUnknownPlatinumGoal {
    /* 0x00 */ short Unknown00;
    /* 0x02 */ short Value[1]; // indexed past its end for the later columns
};
extern tUnknownPlatinumGoal D_00440E80[];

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
    bool setGameMode(eBEGameMode mode);
    void setGamePath(eBEGamePath path);
    // Returns whether the event belongs to the current game mode.
    bool setGameEvent(eBEGameEvent gameEvent);
    cBXString getCmdLineTrack() const;
    int func_00145818(int gameEvent); // jump table over 17 values (unnamed)
    int func_00145870(int gameEvent); // jump table over 17 values (unnamed)
    int getAIRiders_Num() const { return newRace.iNumberAI; }
    void setLocationID(int location) { newRace.iLocationIdx = location; bIsBamLocation = true; }
    void assignPlayer(int player, int rider);
    void setNumberHumans(int number);
    bool setNumberAI(unsigned int number);
    void setNumberMission(int number);
    // Points for the given split of a peak race.
    int getPeakSplitTimePoints(eBEGameEvent gameEvent, int difficulty, int split) const;
    // The score to beat and the time limit (seconds) of a peak event.
    int getPeakGoal(eBEGameEvent gameEvent, int difficulty) const;
    int getPlatinumGoal(eBELocationID location, eBEEventGoal goal) const;
    int getPeakTimeLimit(eBEGameEvent gameEvent, int difficulty) const;
    // The cash for a peak event's last split, times 100 (see docs/unnamed_symbols.md).
    int func_00145630(int gameEvent, int difficulty);
    // The posted freestyle score of a heat (column 0/1/2 of the heat table), scaled by difficulty level and
    // jittered by +-5%, rounded down to a multiple of 20.
    int func_001453D0(int heat, int column, int level);
    // The time limit of a heat, in seconds.
    int getTimeLimit(int heat) const;
    int getRival() const;
    const tBELocationDB* getLocation() const;
    int getLocationID() const;
    void setDebugLocationFile(const char* file);
    const char* getLocationFile(int location) const;
    const char* getLocationName(int location) const;
    const char* getLocationName() const;
    const char* getPathName() const;
    eBEPeakID getLocationPeak(int location) const;
    eBEPeakID getLocationPeak() const;
    eBELocationType getLocationType(int location) const;
    eBELocationID getLocationIDFromScript(int script) const;
    const char* getSectionFile(int section) const;
    eBESectionType getSectionType(int section) const;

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
    void setNextLocationID(int location);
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

#endif /* BE_BEINTNEWRACE_H */
