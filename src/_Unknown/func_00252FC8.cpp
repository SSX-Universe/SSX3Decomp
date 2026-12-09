#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00252FC8", func_00252FC8);
#ifdef SKIP_ASM
void* func_00252FC8(const char* name, int size, int flags)
{
    return _MEM_allocaligna(name, size, 0x80, 0, flags, true);
}
#endif
