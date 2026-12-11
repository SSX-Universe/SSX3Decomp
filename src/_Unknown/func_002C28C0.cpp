#include "common.h"
#include "bx/memman.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C28C0", gameLinkAlloc__FPCcii);
#ifdef SKIP_ASM
// The allocator in GameLinkSetFuncs's function table. The caller's name isn't used.
void* gameLinkAlloc(const char* name, int size, int temporary)
{
    return new ("GAMELINK data", temporary ? 0x100 : 0, 0) char[size];
}
#endif
