#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6940", func_003D6940);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003D6940(int a, int b) {
    if (D_004A4820 == SN114LIB_INIT_MAGIC) {
        D_0044FF90[1] = a;
        D_0044FF90[2] = b;
    }
}
#endif
