#include "common.h"
#include "be/beintaggression.h"

INCLUDE_ASM("_Unknown/func_0015C7E0", purgeInterface__22cBEAggressionInterface);
#ifdef SKIP_ASM
void cBEAggressionInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif
