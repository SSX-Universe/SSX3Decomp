#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D2290", func_003D2290);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x34];
    int Unknown34;
    char Unknown38[0x20];
    int Unknown58[0x18];
    char UnknownB8[0x86C];
    int* Unknown924;
} tUnknown00517610;

extern tUnknown00517610 D_00517610[];
extern int D_0044F430[];
extern unsigned char D_0044F42C[];
extern unsigned char D_0044F42D[];
extern int D_0044F43C[];
extern int D_0044F420[];

int func_003D2290(void)
{
    int i;
    int j;
    if (D_0044F430[0]) {
        return -0x12;
    }
    for (i = 0; i < 4; i++) {
        D_00517610[i].Unknown34 = 0;
        D_00517610[i].Unknown924 = 0;
        for (j = 0; j < 0x18; j++) {
            D_00517610[i].Unknown58[j] = 0;
        }
    }
    D_0044F42C[0] = 1;
    D_0044F43C[0] = 0x100;
    D_0044F420[0] = 0;
    D_0044F42D[0] = 0;
    return 0;
}
#endif
