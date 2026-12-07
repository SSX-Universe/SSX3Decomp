#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B2440", func_003B2440);
#ifdef SKIP_ASM
extern char D_00509648[];
extern char* D_0050A088[];
extern int D_00509554[];
extern int D_00509558[];
extern int D_0044C378[];
extern int D_0044C37C[];
extern int D_0044C380[];
extern int D_0044C3C8[];
extern int D_0044C3CC[];
extern int D_0050A098[];

void func_003B2440(void)
{
    if (D_0050A088[0] != D_00509648) {
        return;
    }
    if (D_00509558[0] != 3) {
        int previous = D_0044C3CC[0];
        if (D_00509554[0] != previous) {
            if (D_0044C3C8[0]) {
                D_0044C3C8[0] = 0;
                D_0044C378[0] += 0x400;
            }
            if (D_00509554[0] < previous && !D_0044C380[0]) {
                D_0044C3C8[0] = 1;
            }
            D_0044C380[0] = 0;
            D_0044C3CC[0] = D_00509554[0];
        }
    }
    D_0050A098[0] = D_0044C378[0] + D_00509554[0];
    if (D_0044C3C8[0] && D_0044C3CC[0] >= D_00509554[0]) {
        D_0050A098[0] += 0x400;
    }
    D_0044C37C[0] = D_0044C37C[0] < D_0050A098[0] ? D_0050A098[0] : D_0044C37C[0];
}
#endif
