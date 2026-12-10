#ifndef BE_BEDBPROFILE_H
#define BE_BEDBPROFILE_H

#include "common.h"
#include "be/belibrary.h"

// Per peak: how many times its race and its score events got a first medal (no source name). Size 0x8.
struct tUnknownPeakCounts {
    /* 0x0 */ int raceCount;
    /* 0x4 */ int scoreCount;
};

// One character's saved profile. Only the members used by decompiled code are declared.
class cBECharProfileDB {
public:
    tBETrackScore* getScoreStats(eBELocationID location, eBEGameEvent event);
    // Keeps the event's score if it beats the saved one. Returns whether it did.
    bool updateScoreStats(eBELocationID location, eBEGameEvent event, unsigned int score);
    bool updateMedalStats(eBELocationID location, eBEGameEvent event, int medal); // records a result's medal, by its use

    /* 0x000 */ char Unknown000[0xAD0];
    /* 0xAD0 */ tBETrackScore mScoreStats[26];
    /* 0xBA0 */ tUnknownPeakCounts UnknownBA0[3];
    /* 0xBB8 */ char mCareerHighlights[8];
};

#endif /* BE_BEDBPROFILE_H */
