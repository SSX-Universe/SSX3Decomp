#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D69A8", func_003D69A8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003D69A8(void) {
    long i;

    for (i = 0; i < 8; i++) {
        D_00450660[(int)i].id = 0xFFFF;
        D_00450660[(int)i].value = 0;
    }
}
#endif
