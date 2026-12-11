#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD1A8", func_003CD1A8);
#ifdef SKIP_ASM
extern int (*codanewhook[])(void* handle);

int func_003CD1A8(void* handle) {
    return codanewhook[0](handle);
}
#endif
