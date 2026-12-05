#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA8E0", func_003DA8E0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003DA8E0(int a) {
    int result = 0;

    if (D_004A4838 != 0) {
        result = a * 100 / D_004A4838;
    }
    return result;
}
#endif
