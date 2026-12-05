#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA3F0", func_003DA3F0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003DA3F0(int a) {
    int result = 0;

    if (D_00450700[0] == a) {
        result = D_00450700[1] > 0;
    }
    return result;
}
#endif
