#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CCF18", func_003CCF18);
#ifdef SKIP_ASM
extern int (*codadeletehook[])(void* handle);

int func_003CCF18(void* handle) {
    return codadeletehook[0](handle);
}
#endif
