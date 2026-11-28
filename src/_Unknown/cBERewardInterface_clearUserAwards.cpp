#include "common.h"
#include "be/beintreward.h"
#include "be/belibrary.h"

INCLUDE_ASM("_Unknown/cBERewardInterface_clearUserAwards", clearUserAwards__C18cBERewardInterface);
#ifdef SKIP_ASM
// Clears the awards, finds the next medal levels for player one's rider and forgets the last event's result.
void cBERewardInterface::clearUserAwards() const
{
    D_004C3EF0.clear();

    int profile = 0;
    int character = cBELibrary::getCharacterID(cBELibrary::getRiderIndex(profile));

    D_004A1260 = calculateNextEarningsLevel(profile, character);
    for (int peak = 0; peak < 3; peak++) {
        D_00440F48[peak] = calculateNextCollectiblesLevel(profile, character, peak);
    }
    for (int i = 0; i < 3; i++) {
        D_00440F58[i] = calculateNextBigChallengesLevel(profile, character, i);
    }

    instance->mLastEventCashReward = 0;
    instance->mLastEventMedal = kMEDAL_NONE;
}
#endif
