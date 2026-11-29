#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C618", getOverallOpponentLevel__C19cBENetworkInterface);
#ifdef SKIP_ASM
int cBENetworkInterface::getOverallOpponentLevel() const
{
    int total = 0;
    for (int i = 0; i < 7; i++) {
        total += networkOpt.oppCharacterAttributes[i];
    }
    return total / 35;
}
#endif
