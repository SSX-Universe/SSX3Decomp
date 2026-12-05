#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D70B0", func_003D70B0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003D70B0(void) {
    int result = -1;
    int i;

    for (i = 0; i < D_004A4828; i++) {
        if (D_004A4824[i] == 0) {
            result = i;
            break;
        }
    }
    return result;
}
#endif
