#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5E30", func_003C5E30);
#ifdef SKIP_ASM
extern int D_0044E1C0[];
extern int D_005157B0[];

int func_003C5E30(int busy, int value1, int value2)
{
    if (busy == 0) {
        D_0044E1C0[0] = value1;
        D_005157B0[0] = value2;
        return 0;
    }
    return -5;
}
#endif
