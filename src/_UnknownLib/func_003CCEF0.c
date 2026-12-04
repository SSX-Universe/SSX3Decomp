#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CCEF0", func_003CCEF0);
#ifdef SKIP_ASM
extern int (*D_00517604[])(void* handle);

int func_003CCEF0(void* handle) {
    return D_00517604[0](handle);
}
#endif
