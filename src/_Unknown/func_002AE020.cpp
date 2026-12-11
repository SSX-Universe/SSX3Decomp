#include "common.h"

INCLUDE_ASM("_Unknown/func_002AE020", SND_update);
#ifdef SKIP_ASM
extern "C" int (*gpSndUpdateHook)();

// Calls an optional callback; always returns 0. C: part of the sound server's C code (pathxSND_create adds it as a sync task).
extern "C" int SND_update()
{
    if (gpSndUpdateHook) {
        gpSndUpdateHook();
    }
    return 0;
}
#endif
