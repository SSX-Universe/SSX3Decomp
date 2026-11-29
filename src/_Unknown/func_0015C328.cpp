#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C328", getPlayerID__C19cBENetworkInterface);
#ifdef SKIP_ASM
int cBENetworkInterface::getPlayerID() const
{
    return networkOpt.nPlayerID;
}
#endif
