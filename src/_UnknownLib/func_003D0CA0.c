#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D0CA0", func_003D0CA0);
#ifdef SKIP_ASM
extern void* func_003D5290();
extern int func_003D0CC8(void* p);

int func_003D0CA0() {
    return func_003D0CC8(func_003D5290());
}
#endif
