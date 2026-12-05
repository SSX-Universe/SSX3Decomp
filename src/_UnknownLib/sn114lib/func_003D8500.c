#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D8500", func_003D8500);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003D8500(int index) {
    int ok = (unsigned int)D_0044FFF8.a[index] < 16;

    if ((unsigned int)D_0044FFF8.b[index] >= 16) {
        ok = 0;
    }
    return ok;
}
#endif
