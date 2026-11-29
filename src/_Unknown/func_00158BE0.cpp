#include "common.h"
#include "be/beintreward.h"

INCLUDE_ASM("_Unknown/func_00158BE0", calculateNextEarningsLevel__C18cBERewardInterfaceii);

#ifdef SKIP_ASM
extern int gEarningsMedalLevel[];

int cBERewardInterface::calculateNextEarningsLevel(int profile, int character) const
{
    for (int level = 0; level < 3; level++) {
        eBEMedalID medal = static_cast<eBEMedalID>(getEarningsMedal(profile, character, level));
        if (!isBetterMedal(kMEDAL_NONE, medal)) {
            return gEarningsMedalLevel[level];
        }
    }
    return 0;
}
#endif
