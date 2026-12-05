#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DB790", func_003DB790);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

extern unsigned short D_00450B88[32][2];
extern unsigned int D_00450B70[];
extern int D_004A4858; /* gp+0x1768 */

void func_003DB790(int seed) {
    unsigned int v;
    int i;

    for (i = 0; i < 32; i++) {
        D_00450B88[i][0] = 0xFFFF;
        D_00450B88[i][1] = 0xFFFF;
    }
    seed += seed << 16;
    v = seed + 0xF22D0E56;
    D_00450B70[0] = v;
    v += 0x96041893;
    D_00450B70[1] = v;
    v += 0x3DF3B646;
    D_00450B70[2] = v;
    v += 0x40DDE76D;
    D_00450B70[3] = v;
    v += 0x97327AE1;
    D_00450B70[4] = v;
    v += 0xD1A9FBE7;
    D_004A4858 = 0;
    D_00450B70[5] = v;
}
#endif
