#include "common.h"
#include "be/beintreward.h"

INCLUDE_ASM("_Unknown/cBERewardInterface_getChallengesMedalTarget", getChallengesMedalTarget__18cBERewardInterfacei10eBEMedalID);
#ifdef SKIP_ASM
// Per location, the target for each medal (see docs/unnamed_symbols.md).
extern int D_0045B018[][4];

int cBERewardInterface::getChallengesMedalTarget(int location, eBEMedalID medal)
{
    return D_0045B018[location][medal];
}
#endif
