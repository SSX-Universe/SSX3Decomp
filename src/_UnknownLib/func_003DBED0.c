#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DBED0", func_003DBED0);
#ifdef SKIP_ASM
extern int func_003DBEF0(void* a, void* b, void* c, int d);

int func_003DBED0(void* a, void* b, void* c) {
    return func_003DBEF0(a, b, c, 0);
}
#endif
