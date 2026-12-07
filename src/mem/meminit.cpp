#include "common.h"
#include "realmem.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2E48[] = "RAM";
#endif

INCLUDE_ASM("mem/meminit", MEM_initadr);
#ifdef SKIP_ASM
int MEM_initadr(char* mem, int size)
{
    return MEMCLASS_create(0, "RAM", (MEMCLASS*)mem, size, 0x40, 0x80, 0, 0, 0, 1);
}
#endif

