#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_002C2D88", func_002C2D88__FPvPCvi);
#ifdef SKIP_ASM
void* func_002C2D88(void* dest, const void* source, int count)
{
    MEM_copy(dest, source, count);
    return dest;
}
#endif
