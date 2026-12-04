#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D8158", func_003D8158);
#ifdef SKIP_ASM
extern int D_004506A0[];

void func_003D8158(int value, int index) {
    D_004506A0[index] = value;
}
#endif
