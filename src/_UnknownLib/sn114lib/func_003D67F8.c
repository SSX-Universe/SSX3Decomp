#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D67F8", func_003D67F8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003D67F8(void) {
    if (D_004A4820 == SN114LIB_INIT_MAGIC) {
        D_004A4820 = 0;
        D_0044FF90[0] = 0;
        D_0044FF90[1] = 0;
        D_0044FF90[2] = 0;
        func_003D6D30();
        func_003D8278();
    }
}
#endif
