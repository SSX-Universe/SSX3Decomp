#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00253070", func_00253070);
#ifdef SKIP_ASM
void* func_00253070(int size)
{
    return _MEM_allocaligna(0, size, 0, 0, 0, true);
}
#endif
