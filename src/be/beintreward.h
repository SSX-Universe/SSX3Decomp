#ifndef BE_BEINTREWARD_H
#define BE_BEINTREWARD_H

#include "common.h"
#include "be/beintplayer.h"
#include "be/bedbreward.h"

// The reward queries and purchases. Only the members used by decompiled code are declared.
class cBERewardInterface : public cBEInterface {
public:
    static cBERewardDB* getDB();
    int getNumOwnedRewards(int profile, int character, int kind) const;
    int getNumOwnedPosters(int profile, int character) const;
    bool isPeakCompleted(int profile, int character, int peak) const;
    bool isPeakConquered(int profile, int character, int peak) const;
    bool isMountainConquered(int profile, int character) const;
    bool isTrophyOwned(int profile, int character, int peak, int trophy) const;
    bool isMountainCompleted(int profile, int character) const;
    int getNumOwnedTradingCards(int profile, int character) const;
    int getNumOwnedConceptArts(int profile, int character) const;
    int getNumOwnedToys(int profile, int character) const;
    int getNumOwnedVideos(int profile, int character) const;
    void markRewardOwned(int index, char* pOwnedBits) const;
    int countOwnedRewards(int count, const char* pOwnedBits) const;
    int getNumOwnedCheatChars(int profile, int character) const;
    void clearUserAwards() const;
    // Marks the song bought, charging for it if charge is set; returns the money left.
    int buySong(int profile, int character, int song, bool charge) const;
    void func_001597B0(int aiIndex, int cash); // see docs/unnamed_symbols.md
};

#endif /* BE_BEINTREWARD_H */
