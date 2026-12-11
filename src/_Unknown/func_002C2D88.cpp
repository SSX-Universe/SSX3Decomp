#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_002C2D88", istrMemcpy__FPvPCvi);
#ifdef SKIP_ASM
void* istrMemcpy(void* dest, const void* source, int count)
{
    MEM_copy(dest, source, count);
    return dest;
}
#endif
