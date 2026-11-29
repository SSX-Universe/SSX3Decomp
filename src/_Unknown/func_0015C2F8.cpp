#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C2F8", setLatency__19cBENetworkInterfacef);
#ifdef SKIP_ASM
void cBENetworkInterface::setLatency(float latency)
{
    networkOpt.fLatency = latency;
}
#endif
