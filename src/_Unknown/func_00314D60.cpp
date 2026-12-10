#include "common.h"
#include "animation/gameanimmap.h"

INCLUDE_ASM("_Unknown/func_00314D60", compareAnimSlots__FPCvT0);
#ifdef SKIP_ASM
int compareAnimSlots(const void* a, const void* b)
{
    int slotA = *static_cast<const int*>(a);
    int slotB = *static_cast<const int*>(b);
    return gameanimcmphack[slotA] < gameanimcmphack[slotB] ? -1 : 1;
}
#endif
