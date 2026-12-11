#include "common.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C2AA8", gameLinkDestroyThread__FPPv);
#ifdef SKIP_ASM
// Frees the block a handle holds, then the handle.
void gameLinkDestroyThread(void** handle)
{
    if (*handle) {
        gameLinkFree(*handle);
        *handle = 0;
    }
    if (handle) {
        if (*handle) {
            gameLinkFree(*handle);
        }
        gameLinkFree(handle);
    }
}
#endif
