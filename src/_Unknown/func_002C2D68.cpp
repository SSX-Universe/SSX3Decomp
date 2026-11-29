#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_002C2D68", func_002C2D68__FPv);
#ifdef SKIP_ASM
bool func_002C2D68(void* block)
{
    return MEM_free(block) != 0;
}
#endif
