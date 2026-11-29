#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C318", setPlayerID__19cBENetworkInterfacei);
#ifdef SKIP_ASM
void cBENetworkInterface::setPlayerID(int id)
{
    networkOpt.nPlayerID = id;
}
#endif
