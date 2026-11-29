#include "common.h"
#include "be/beintplayer.h"

INCLUDE_ASM("_Unknown/func_0015BC88", purgeInterface__21cBENewPlayerInterface);
#ifdef SKIP_ASM
void cBENewPlayerInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif
