#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD1D0", func_003CD1D0);
#ifdef SKIP_ASM
extern int (*codadeletehook[])(void* handle);

int func_003CD1D0(void* handle) {
    return codadeletehook[0](handle);
}
#endif
