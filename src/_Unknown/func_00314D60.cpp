#include "common.h"
#include "animation/gameanimmap.h"

INCLUDE_ASM("_Unknown/func_00314D60", func_00314D60__FPCvT0);
#ifdef SKIP_ASM
int func_00314D60(const void* a, const void* b)
{
    int slotA = *static_cast<const int*>(a);
    int slotB = *static_cast<const int*>(b);
    return D_004A3E78[slotA] < D_004A3E78[slotB] ? -1 : 1;
}
#endif
