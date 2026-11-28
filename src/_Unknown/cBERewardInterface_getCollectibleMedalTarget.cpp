#include "common.h"
#include "be/beintreward.h"

INCLUDE_ASM("_Unknown/cBERewardInterface_getCollectibleMedalTarget", getCollectibleMedalTarget__18cBERewardInterfacei10eBEMedalID);
#ifdef SKIP_ASM
// Per location, the target for each medal (see docs/unnamed_symbols.md).
extern int D_0045AFE8[][4];

int cBERewardInterface::getCollectibleMedalTarget(int location, eBEMedalID medal)
{
    return D_0045AFE8[location][medal];
}
#endif
