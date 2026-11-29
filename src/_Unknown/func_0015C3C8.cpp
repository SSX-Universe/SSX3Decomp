#include "common.h"
#include "be/beintnetwork.h"

INCLUDE_ASM("_Unknown/func_0015C3C8", setNetworkActive__19cBENetworkInterfaceb);
#ifdef SKIP_ASM
void cBENetworkInterface::setNetworkActive(bool value)
{
    instance->bIsActive = value;
}
#endif
