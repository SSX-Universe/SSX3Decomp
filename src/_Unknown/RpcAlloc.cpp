#include "common.h"
#include "realmem.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/RpcAlloc", RpcAlloc);
#ifdef SKIP_ASM
void* RpcAlloc(int size)
{
    return new ("RpcAlloc", 0x20000000, 0) char[size];
}
#endif
