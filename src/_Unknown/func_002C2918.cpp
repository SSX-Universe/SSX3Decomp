#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_002C2918", gameLinkMemcpy__FPvPCvi);
#ifdef SKIP_ASM
void* gameLinkMemcpy(void* dest, const void* source, int count)
{
    MEM_copy(dest, source, count);
    return dest;
}
#endif
