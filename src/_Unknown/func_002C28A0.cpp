#include "common.h"
#include "realtimer.h"

INCLUDE_ASM("_Unknown/func_002C28A0", gameLinkGetTick__Fv);
#ifdef SKIP_ASM
int gameLinkGetTick()
{
    return TIMER_gettick();
}
#endif
