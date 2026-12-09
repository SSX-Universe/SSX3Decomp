#include "common.h"

INCLUDE_ASM("_Unknown/func_002AE020", func_002AE020__Fv);
#ifdef SKIP_ASM
extern int (*D_004A3798)();

// Calls an optional callback; always returns 0.
int func_002AE020()
{
    if (D_004A3798) {
        D_004A3798();
    }
    return 0;
}
#endif
