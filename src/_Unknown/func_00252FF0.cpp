#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00252FF0", func_00252FF0);
#ifdef SKIP_ASM
void* func_00252FF0(const char* name, int size, int flags)
{
    return MEM_allocaligna(name, size, 0, 0, flags, false);
}
#endif
