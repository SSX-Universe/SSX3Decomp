#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D70B0", func_003D70B0);
#ifdef SKIP_ASM
extern void** D_004A4824; /* gp+0x1734: slot table */
extern int D_004A4828;     /* gp+0x1738: slot count */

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
