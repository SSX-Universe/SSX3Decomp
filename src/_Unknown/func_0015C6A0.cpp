#include "common.h"
#include "be/beintstat.h"

INCLUDE_ASM("_Unknown/func_0015C6A0", setStatActive__16cBEStatInterfaceb);
#ifdef SKIP_ASM
void cBEStatInterface::setStatActive(bool value)
{
    instance->bIsActive = value;
}
#endif
