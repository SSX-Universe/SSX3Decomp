#include "common.h"
#include "be/beintreward.h"

INCLUDE_ASM("_Unknown/func_00158D58", calculateNextBigChallengesLevel__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// The lowest count needed for any medal better than the one already won; 0 when there is none.
int cBERewardInterface::calculateNextBigChallengesLevel(int profile, int character, int peak) const
{
    int medal = getBigChallengesMedal(profile, character, peak);
    int level = 0;
    for (int i = 0; i < 4; i++) {
        if (isBetterMedal(static_cast<eBEMedalID>(medal), static_cast<eBEMedalID>(i))) {
            if (level == 0 || D_0045B018[peak][i] < level) {
                level = D_0045B018[peak][i];
            }
        }
    }
    return level;
}
#endif
