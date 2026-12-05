#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6968", func_003D6968);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003D6968(int a) {
    if (D_004A4820 == SN114LIB_INIT_MAGIC) {
        D_0044FFA0[0] = a;
    }
}
#endif
