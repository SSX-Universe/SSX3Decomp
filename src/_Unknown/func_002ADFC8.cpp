#include "common.h"

INCLUDE_ASM("_Unknown/func_002ADFC8", func_002ADFC8);
#ifdef SKIP_ASM
// The music system's allocation hook, MEM_alloc once func_002AE048 has run (unnamed gp data).
extern "C" void* (*gpSndAllocHook)(const char* name, int size, int flags);

// Allocates through the hook, or returns 0 when none is set. C: part of the sound server's C code, like
// func_002AE000 (the matching free).
extern "C" void* func_002ADFC8(int size)
{
    void* block = 0;
    if (gpSndAllocHook) {
        block = gpSndAllocHook("pathxSND", size, 0);
    }
    return block;
}
#endif
