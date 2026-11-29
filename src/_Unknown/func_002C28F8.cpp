#include "common.h"
#include "realmem.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C28F8", func_002C28F8__FPv);
#ifdef SKIP_ASM
bool func_002C28F8(void* block)
{
    return MEM_free(block) != 0;
}
#endif
