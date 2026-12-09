#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_002530A0", func_002530A0);
#ifdef SKIP_ASM
void* func_002530A0(int size)
{
    return MEM_allocaligna(0, size, 0, 0, 0, false);
}
#endif
