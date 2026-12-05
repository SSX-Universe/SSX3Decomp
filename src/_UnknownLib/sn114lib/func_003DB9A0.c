#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DB9A0", func_003DB9A0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

unsigned int func_003DB9A0(void) {
    unsigned int result = 0;

    if (D_0044FFB0[0] != 0) {
        result = D_0044FFB0[0]();
    }
    return result;
}
#endif
