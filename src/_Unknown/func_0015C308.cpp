#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C308", getLatency__C19cBENetworkInterface);
#ifdef SKIP_ASM
float cBENetworkInterface::getLatency() const
{
    return networkOpt.fLatency;
}
#endif
