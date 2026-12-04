#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6968", func_003D6968);
#ifdef SKIP_ASM
extern int D_004A4820; /* gp+0x1730; set to 0x1789A34 once the library is initialised */
extern int D_0044FFA0[];

void func_003D6968(int a) {
    if (D_004A4820 == 0x1789A34) {
        D_0044FFA0[0] = a;
    }
}
#endif
