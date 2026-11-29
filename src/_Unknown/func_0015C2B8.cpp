#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C2B8", setIsHost__19cBENetworkInterfaceb);
#ifdef SKIP_ASM
void cBENetworkInterface::setIsHost(bool value)
{
    networkOpt.bIsHost = value;
}
#endif
