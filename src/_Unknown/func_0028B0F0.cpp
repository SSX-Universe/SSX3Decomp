#include "common.h"
#include "sound/asyncsys.h"

INCLUDE_ASM("_Unknown/func_0028B0F0", func_0028B0F0);
#ifdef SKIP_ASM
// Allocates main memory for the current load through the user callback, with its user handle and memory flags
// (unnamed).
extern "C" void* func_0028B0F0(cAsyncSys* sys, int size)
{
    return sys->ASYNCSYS_OnAsyncMainMemAlloc(sys->mUserHandle.Peek(), size, sys->mMainMemFlags.Peek());
}
#endif
