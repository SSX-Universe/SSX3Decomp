#include "common.h"
#include "be/be.h"
#include "be/beintmission.h"
#include "be/beintreward.h"

INCLUDE_ASM("_Unknown/cBERewardInterface_getCollectiblesMedal", getCollectiblesMedal__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// Collectible medal targets, one row per peak, one column per eBEMedalID (see docs/unnamed_symbols.md).
extern int D_0045AFE8[3][4];

// The best medal whose target the character's collectible count on the peak reaches; -1 when none.
int cBERewardInterface::getCollectiblesMedal(int profile, int character, int peak) const
{
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    int count = mission->getCurrentCollectForPeakByChar(profile, static_cast<eBECharacters>(character),
                                                        static_cast<eBEPeakID>(peak));
    for (int medal = 0; medal < 4; medal++) {
        if (count >= D_0045AFE8[peak][medal]) {
            return medal;
        }
    }
    return -1;
}
#endif
