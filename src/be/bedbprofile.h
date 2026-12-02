#ifndef BE_BEDBPROFILE_H
#define BE_BEDBPROFILE_H

#include "common.h"
#include "be/belibrary.h"

// The best result on one score table slot (PSP debug layout). Size 0x8.
struct tBETrackScore {
    /* 0x0 */ char hasPlayed;
    /* 0x1 */ char BestMedal;
    /* 0x2 */ unsigned short iNumGoldOrPlat;
    /* 0x4 */ unsigned int uiHighScore;
};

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
    bool func_00152460(eBELocationID location, eBEGameEvent event, unsigned int score);
    bool func_00152528(eBELocationID location, eBEGameEvent event, int medal); // records a result's medal, by its use

    /* 0x000 */ char Unknown000[0xAD0];
    /* 0xAD0 */ tBETrackScore mScoreStats[26];
    /* 0xBA0 */ tUnknownPeakCounts UnknownBA0[3];
    /* 0xBB8 */ char mCareerHighlights[8];
};

#endif /* BE_BEDBPROFILE_H */
