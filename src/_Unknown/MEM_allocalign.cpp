#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/MEM_allocalign", MEM_allocalign);
#ifdef SKIP_ASM
void* MEM_allocalign(const char* name, int size, int align, int offset, int flags)
{
    return MEM_allocaligna(name, size, align, offset, flags, true);
}
#endif
