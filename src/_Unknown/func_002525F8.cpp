#include "common.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002525F8", MEM_blocksize__FPCv);
#ifdef SKIP_ASM
unsigned int MEM_blocksize(const void* ptr)
{
    return cMemMan::blockSize(ptr);
}
#endif
