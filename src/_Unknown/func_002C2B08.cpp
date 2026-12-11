#include "common.h"
#include "thread.h"

INCLUDE_ASM("_Unknown/func_002C2B08", gameLinkYield__Fi);
#ifdef SKIP_ASM
void gameLinkYield(int unknown)
{
    THREAD_yield(unknown);
}
#endif
