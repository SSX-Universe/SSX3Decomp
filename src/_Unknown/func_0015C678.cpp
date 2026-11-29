#include "common.h"
#include "be/beintstat.h"

INCLUDE_ASM("_Unknown/func_0015C678", purgeInterface__16cBEStatInterface);
#ifdef SKIP_ASM
void cBEStatInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif
