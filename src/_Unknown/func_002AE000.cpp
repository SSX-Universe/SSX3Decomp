#include "common.h"

INCLUDE_ASM("_Unknown/func_002AE000", func_002AE000__FPv);
#ifdef SKIP_ASM
#include "realmem.h"

// Frees a block (a wrapper around MEM_free).
void func_002AE000(void* ptr)
{
    MEM_free(ptr);
}
#endif
