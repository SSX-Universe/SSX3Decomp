#ifndef BE_BEINTNEWRACE_H
#define BE_BEINTNEWRACE_H

#include "common.h"
#include "be/belibrary.h"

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
