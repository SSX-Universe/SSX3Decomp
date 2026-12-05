#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DB4D0", func_003DB4D0);
#ifdef SKIP_ASM
extern unsigned int D_00450B70[];

unsigned int func_003DB4D0(void) {
    unsigned int x = D_00450B70[5] + D_00450B70[4];
    unsigned int c = 0;

    if (x < D_00450B70[5] || x < D_00450B70[4]) {
        c = 1;
    }
    D_00450B70[4] = x;
    x = x + D_00450B70[3] + c;
    c = x < D_00450B70[3];
    D_00450B70[3] = x;
    x = x + D_00450B70[2] + c;
    c = x < D_00450B70[2];
    D_00450B70[2] = x;
    x = x + D_00450B70[1] + c;
    c = x < D_00450B70[1];
    D_00450B70[1] = x;
    x = x + D_00450B70[0] + c;
    D_00450B70[0] = x;
    if (++D_00450B70[5] == 0 && ++D_00450B70[4] == 0 && ++D_00450B70[3] == 0 && ++D_00450B70[2] == 0 &&
        ++D_00450B70[1] == 0) {
        D_00450B70[0] = x + 1;
        x = D_00450B70[0];
    }
    return x;
}
#endif
