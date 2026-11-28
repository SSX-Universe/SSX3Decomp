#include "common.h"
#include "be/beintreward.h"
#include "be/beintecon.h"

INCLUDE_ASM("_Unknown/cBERewardInterface_getEarningsMedal", getEarningsMedal__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
extern unsigned int gEarningsMedalLevel[];

// 1 once the character has earned the peak's target, otherwise -1.
int cBERewardInterface::getEarningsMedal(int profile, int character, int peak) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    unsigned int earned = econ->getTotalMoneyEarned(profile, static_cast<eBECharacters>(character));
    return earned < gEarningsMedalLevel[peak] ? -1 : 1;
}
#endif
