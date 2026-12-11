#include "common.h"
#include "realmem.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C28F8", gameLinkFree__FPv);
#ifdef SKIP_ASM
bool gameLinkFree(void* block)
{
    return MEM_free(block) != 0;
}
#endif
