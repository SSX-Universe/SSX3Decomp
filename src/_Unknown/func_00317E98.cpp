#include "common.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00317E98", __builtin_vec_delete);
#ifdef SKIP_ASM
void operator delete[](void* ptr)
{
    cMemMan::free(ptr);
}
#endif
