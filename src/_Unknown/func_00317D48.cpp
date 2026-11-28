#include "common.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00317D48", __builtin_vec_new);
#ifdef SKIP_ASM
void* operator new[](unsigned int size)
{
    return operator new(size, D_004A3E88, D_004A3E84, 0);
}
#endif
