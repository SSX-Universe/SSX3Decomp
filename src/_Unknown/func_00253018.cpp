#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00253018", func_00253018);
#ifdef SKIP_ASM
void* func_00253018(const char* name, int size, int flags)
{
    return _MEM_allocaligna(name, size, 0, 0, flags, false);
}
#endif
