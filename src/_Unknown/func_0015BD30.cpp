#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015BD30", purgeInterface__18cBEOptionInterface);
#ifdef SKIP_ASM
void cBEOptionInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif
