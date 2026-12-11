#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CCEF0", func_003CCEF0);
#ifdef SKIP_ASM
extern int (*codanewhook[])(void* handle);

int func_003CCEF0(void* handle) {
    return codanewhook[0](handle);
}
#endif
