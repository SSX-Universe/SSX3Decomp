#include "common.h"
#include "be/beintbagt.h"

INCLUDE_ASM("_Unknown/func_0015C6E8", purgeInterface__16cBEBAGTInterface);
#ifdef SKIP_ASM
void cBEBAGTInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif
