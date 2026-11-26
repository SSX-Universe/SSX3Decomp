#ifndef BE_BEINTREWARD_H
#define BE_BEINTREWARD_H

#include "common.h"
#include "be/beintplayer.h"

// The reward queries and purchases. Only the members used by decompiled code are declared.
class cBERewardInterface : public cBEInterface {
public:
    void markRewardOwned(int index, char* pOwnedBits) const;
    int countOwnedRewards(int count, const char* pOwnedBits) const;
    int getNumOwnedCheatChars(int profile, int character) const;
    void clearUserAwards() const;
};

#endif /* BE_BEINTREWARD_H */
