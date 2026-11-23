#ifndef BE_BEINTNEWRACE_H
#define BE_BEINTNEWRACE_H

#include "common.h"
#include "be/belibrary.h"

// The race being set up. The PS2 build has six riders (the PSP build four), so everything after the arrays is
// 0x10 further on. Only the members used by decompiled code are declared.
class cBERaceDB {
public:
    /* 0x00 */ int playerID[6];
    /* 0x18 */ int riderID[6];
    /* 0x30 */ int iNumberRiders;
    /* 0x34 */ int iNumberHumans;
    /* 0x38 */ int iNumberMissionRiders;
    /* 0x3C */ int iNumberAI;
    /* 0x40 */ int iLocationIdx;
};

// Back-end interface for setting up a new race. Only the members decompiled so far are declared.
class cBENewRaceInterface {
public:
    void assignPlayer(int player, int rider);
    void setNumberHumans(int number);
    void setNumberMission(int number);
    const tBELocationDB* getLocation() const;
    int getLocationID() const;
    const char* getLocationFile(int location) const;
    const char* getLocationName(int location) const;
    const char* getLocationName() const;
    eBEPeakID getLocationPeak(int location) const;
    eBEPeakID getLocationPeak() const;
    eBELocationType getLocationType(int location) const;
    eBELocationID getLocationIDFromScript(int script) const;
    const char* getSectionFile(int section) const;
    eBESectionType getSectionType(int section) const;

    static cBERaceDB newRace;
};

#endif /* BE_BEINTNEWRACE_H */
