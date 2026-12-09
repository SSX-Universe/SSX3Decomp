#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00253040", func_00253040);
#ifdef SKIP_ASM
void* func_00253040(int size)
{
    return MEM_allocaligna(0, size, 0, 0, 0, true);
}
#endif
