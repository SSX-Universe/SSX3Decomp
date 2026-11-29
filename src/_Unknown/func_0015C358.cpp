#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C358", getHostName__C19cBENetworkInterface);
#ifdef SKIP_ASM
const char* cBENetworkInterface::getHostName() const
{
    return networkOpt.strHostName;
}
#endif
