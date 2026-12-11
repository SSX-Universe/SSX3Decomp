#include "common.h"

INCLUDE_ASM("_Unknown/func_002ADFC8", pathxSND_alloc);
#ifdef SKIP_ASM
// The music system's allocation hook, MEM_alloc once pathxSND_create has run (unnamed gp data).
extern "C" void* (*gpSndAllocHook)(const char* name, int size, int flags);

// Allocates through the hook, or returns 0 when none is set. C: part of the sound server's C code, like
// SND_free (the matching free).
extern "C" void* pathxSND_alloc(int size)
{
    void* block = 0;
    if (gpSndAllocHook) {
        block = gpSndAllocHook("pathxSND", size, 0);
    }
    return block;
}
#endif
