#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_002C2D68", istrFree__FPv);
#ifdef SKIP_ASM
bool istrFree(void* block)
{
    return MEM_free(block) != 0;
}
#endif
