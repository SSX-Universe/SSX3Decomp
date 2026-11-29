#include "common.h"
#include "be/beintreward.h"

// The collectibles needed for each medal, per peak (see docs/unnamed_symbols.md).
extern int D_0045AFE8[3][4];

INCLUDE_ASM("_Unknown/func_00158C80", calculateNextCollectiblesLevel__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// The smallest target among the medals better than the one already won, or 0.
int cBERewardInterface::calculateNextCollectiblesLevel(int profile, int character, int peak) const
{
    eBEMedalID medal = static_cast<eBEMedalID>(getCollectiblesMedal(profile, character, peak));
    int target = 0;
    for (int level = 0; level < 4; level++) {
        if (isBetterMedal(medal, static_cast<eBEMedalID>(level))) {
            if (target == 0 || D_0045AFE8[peak][level] < target) {
                target = D_0045AFE8[peak][level];
            }
        }
    }
    return target;
}
#endif
