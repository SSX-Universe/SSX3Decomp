#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00253040", MEM_allocsize);
#ifdef SKIP_ASM
void* MEM_allocsize(int size)
{
    return MEM_allocaligna(0, size, 0, 0, 0, true);
}
#endif
