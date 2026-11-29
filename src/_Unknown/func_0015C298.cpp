#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C298", setIsRankedGame__19cBENetworkInterfaceb);
#ifdef SKIP_ASM
void cBENetworkInterface::setIsRankedGame(bool value)
{
    networkOpt.bIsRankedGame = value;
}
#endif
