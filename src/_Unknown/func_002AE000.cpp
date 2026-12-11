#include "common.h"

INCLUDE_ASM("_Unknown/func_002AE000", SND_free);
#ifdef SKIP_ASM
#include "realmem.h"

// Frees a block (a wrapper around MEM_free). C: part of the sound server's C code (func_002AE048 stores it as a callback).
extern "C" void SND_free(void* ptr)
{
    MEM_free(ptr);
}
#endif
