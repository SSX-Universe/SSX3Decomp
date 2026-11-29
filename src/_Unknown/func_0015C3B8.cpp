#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C3B8", getPassword__C19cBENetworkInterface);
#ifdef SKIP_ASM
const char* cBENetworkInterface::getPassword() const
{
    return networkOpt.strPassword;
}
#endif
