#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA3C8", func_003DA3C8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003DA3C8(unsigned char a) {
    return (a & 0x1F) * D_004506E0[a >> 5];
}
#endif
