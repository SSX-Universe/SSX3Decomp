#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C250", purgeInterface__19cBENetworkInterface);
#ifdef SKIP_ASM
void cBENetworkInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif
