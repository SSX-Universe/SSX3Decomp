#include "common.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00317D20", __builtin_new);
#ifdef SKIP_ASM
void* operator new(unsigned int size)
{
    return operator new(size, "default", D_004A3E84, 0);
}
#endif
