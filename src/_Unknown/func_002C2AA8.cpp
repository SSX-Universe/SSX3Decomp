#include "common.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C2AA8", func_002C2AA8__FPPv);
#ifdef SKIP_ASM
// Frees the block a handle holds, then the handle.
void func_002C2AA8(void** handle)
{
    if (*handle) {
        func_002C28F8(*handle);
        *handle = 0;
    }
    if (handle) {
        if (*handle) {
            func_002C28F8(*handle);
        }
        func_002C28F8(handle);
    }
}
#endif
