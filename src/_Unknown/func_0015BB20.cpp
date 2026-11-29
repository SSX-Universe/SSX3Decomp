#include "common.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/func_0015BB20", purgeInterface__19cBENewRaceInterface);
#ifdef SKIP_ASM
void cBENewRaceInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif
