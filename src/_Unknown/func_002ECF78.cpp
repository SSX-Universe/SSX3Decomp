#include "common.h"

INCLUDE_ASM("_Unknown/func_002ECF78", func_002ECF78__FPv);
#ifdef SKIP_ASM
void func_002ECCB8(void* object);

// Calls func_002ECCB8 on the object when its first word is set.
void func_002ECF78(void* object)
{
    if (*(int*)object) {
        func_002ECCB8(object);
    }
}
#endif
