#ifndef BE_BEINTREWARD_H
#define BE_BEINTREWARD_H

#include "common.h"

// The reward queries and purchases. Only the members used by decompiled code are declared.
class cBERewardInterface {
public:
    void markRewardOwned(int index, char* pOwnedBits) const;
    int countOwnedRewards(int count, const char* pOwnedBits) const;
    int getNumOwnedCheatChars(int profile, int character) const;
};

#endif /* BE_BEINTREWARD_H */
