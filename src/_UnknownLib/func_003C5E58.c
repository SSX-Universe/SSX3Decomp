#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5E58", func_003C5E58);
#ifdef SKIP_ASM
int func_003C5DF0(void);

extern int D_0044E1C0[];
extern int D_005157B0[];

int func_003C5E58(int kind, int* first, int* second)
{
    *first = 0;
    *second = 0;
    if (kind == 0) {
        if (!func_003C5DF0()) {
            return -4;
        }
        *first = D_0044E1C0[0];
        *second = D_005157B0[0];
    } else {
        return -5;
    }
    return 0;
}
#endif
