#include "common.h"

INCLUDE_ASM("_Unknown/func_002AE020", func_002AE020);
#ifdef SKIP_ASM
extern "C" int (*D_004A3798)();

// Calls an optional callback; always returns 0. C: part of the sound server's C code (func_002AE048 adds it as a sync task).
extern "C" int func_002AE020()
{
    if (D_004A3798) {
        D_004A3798();
    }
    return 0;
}
#endif
