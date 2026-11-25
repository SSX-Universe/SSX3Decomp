#ifndef BE_BEINTMISSION_H
#define BE_BEINTMISSION_H

#include "common.h"
#include "be/belibrary.h"

// The location missions are looked up for (unnamed global; the PSP build reads it as a field of a larger
// structure, which isn't identified yet). Reached by absolute address, so it's declared without a size.
extern eBELocationID D_005305F0[];

// One mission of the back-end library: 0x24 bytes on the PS2 (the PSP build's tBEMissionInfoDB is 0x4C and
// holds strings where the PS2 has hashes). Only the members used by decompiled code are declared.
struct tBEMissionInfoDB {
    /* 0x00 */ unsigned int uiMissionID;
    /* 0x04 */ char Unknown04[0x20];
};

// The library's missions (unnamed global, 88 entries).
extern tBEMissionInfoDB D_0043EE10[];

// Back-end interface to the mission lists. Only the members decompiled so far are declared.
class cBEMissionInterface {
public:
    int getNumberSessionsOnTrack(eBELocationID location) const;
    int getMissionIdx(unsigned int missionID) const;
    unsigned int getMissionID(int mission) const;
    unsigned int getMissionIDOnTrack(int mission, eBELocationID location) const;
};

#endif /* BE_BEINTMISSION_H */
