#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C278", setIsNetworkGame__19cBENetworkInterfaceb);
#ifdef SKIP_ASM
void cBENetworkInterface::setIsNetworkGame(bool value)
{
    networkOpt.bIsNetworkGame = value;
}
#endif
