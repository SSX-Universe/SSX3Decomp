#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C2D8", setPort__19cBENetworkInterfacei);
#ifdef SKIP_ASM
void cBENetworkInterface::setPort(int port)
{
    networkOpt.iPort = port;
}
#endif
