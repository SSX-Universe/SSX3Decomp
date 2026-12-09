#include "common.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002525F8", func_002525F8__FPCv);
#ifdef SKIP_ASM
unsigned int func_002525F8(const void* ptr)
{
    return cMemMan::blockSize(ptr);
}
#endif
