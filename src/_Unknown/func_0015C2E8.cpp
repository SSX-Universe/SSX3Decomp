#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C2E8", getPort__C19cBENetworkInterface);
#ifdef SKIP_ASM
int cBENetworkInterface::getPort() const
{
    return networkOpt.iPort;
}
#endif
