#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/MEM_alloc", MEM_alloc);
#ifdef SKIP_ASM
void* MEM_alloc(const char* name, int size, int flags)
{
    return MEM_allocaligna(name, size, 0x80, 0, flags, true);
}
#endif
