#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00253070", _MEM_allocsize);
#ifdef SKIP_ASM
void* _MEM_allocsize(int size)
{
    return _MEM_allocaligna(0, size, 0, 0, 0, true);
}
#endif
