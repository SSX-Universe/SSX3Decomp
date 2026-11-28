#include "common.h"
#include "be/beintreward.h"
#include "be/beintmission.h"

INCLUDE_ASM("_Unknown/cBERewardInterface_getBigChallengesMedal", getBigChallengesMedal__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
extern int D_0045B018[][4]; // [peak][eBEMedalID] mission counts needed

// The best medal whose target the number of completed missions reaches, or -1.
int cBERewardInterface::getBigChallengesMedal(int profile, int character, int peak) const
{
    cBEMissionInterface* missions = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    int completed = missions->getNumberCompletedMissionsOnPeakByChar(profile, static_cast<eBECharacters>(character),
                                                                    static_cast<eBEPeakID>(peak));
    for (int medal = 0; medal < 4; medal++) {
        if (completed >= D_0045B018[peak][medal]) {
            return medal;
        }
    }
    return -1;
}
#endif
