#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6988", func_003D6988);
#ifdef SKIP_ASM
extern int D_004A4820; /* gp+0x1730; set to 0x1789A34 once the library is initialised */
extern int D_0044FF9C[];

void func_003D6988(int a) {
    if (D_004A4820 == 0x1789A34) {
        D_0044FF9C[0] = a;
    }
}
#endif
