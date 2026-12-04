#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CCF18", func_003CCF18);
#ifdef SKIP_ASM
extern int (*D_00517608[])(void* handle);

int func_003CCF18(void* handle) {
    return D_00517608[0](handle);
}
#endif
