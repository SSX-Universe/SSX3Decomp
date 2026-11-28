#include "common.h"
#include "be/beintreward.h"

INCLUDE_ASM("_Unknown/cBERewardInterface_getEarningsTarget", getEarningsTarget__18cBERewardInterfacei);
#ifdef SKIP_ASM
extern int gEarningsMedalLevel[];

int cBERewardInterface::getEarningsTarget(int level)
{
    return gEarningsMedalLevel[level];
}
#endif
