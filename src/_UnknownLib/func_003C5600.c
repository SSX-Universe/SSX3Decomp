#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5600", func_003C5600);
#ifdef SKIP_ASM
int func_003C54C0(int value, int* result);
extern int D_0044E1C4[];

int func_003C5600(int value)
{
    int valid;
    func_003C54C0(value, &valid);
    if (valid == 0) {
        return -5;
    }
    D_0044E1C4[0] = value;
    return 0;
}
#endif
