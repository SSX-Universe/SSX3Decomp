#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D8500", func_003D8500);
#ifdef SKIP_ASM
extern unsigned int D_0044FFF8[][8];

int func_003D8500(int index) {
    int ok = D_0044FFF8[1][index] < 16;

    if (D_0044FFF8[2][index] >= 16) {
        ok = 0;
    }
    return ok;
}
#endif
