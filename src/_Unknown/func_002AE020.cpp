#include "common.h"

INCLUDE_ASM("_Unknown/func_002AE020", func_002AE020);
#ifdef SKIP_ASM
extern "C" int (*gpSndUpdateHook)();

// Calls an optional callback; always returns 0. C: part of the sound server's C code (func_002AE048 adds it as a sync task).
extern "C" int func_002AE020()
{
    if (gpSndUpdateHook) {
        gpSndUpdateHook();
    }
    return 0;
}
#endif
