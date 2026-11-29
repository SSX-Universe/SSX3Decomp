#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C388", getGameName__C19cBENetworkInterface);
#ifdef SKIP_ASM
const char* cBENetworkInterface::getGameName() const
{
    return networkOpt.strGameName;
}
#endif
