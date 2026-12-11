#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D3018", PATH_setcallbacks);
#ifdef SKIP_ASM
extern int D_0044F424[];
extern int D_0044F428[];

void PATH_setcallbacks(int value0, int value1) {
    D_0044F424[0] = value0;
    D_0044F428[0] = value1;
}
#endif
