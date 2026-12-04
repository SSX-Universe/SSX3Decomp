#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD1A8", func_003CD1A8);
#ifdef SKIP_ASM
extern int (*D_00517604[])(void* handle);

int func_003CD1A8(void* handle) {
    return D_00517604[0](handle);
}
#endif
