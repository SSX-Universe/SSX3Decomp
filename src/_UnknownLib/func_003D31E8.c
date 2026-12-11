#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D31E8", func_003D31E8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0xC];
    int Unknown0C;
    int Unknown10;
    char Unknown14[0x1C];
    unsigned int Unknown30;
    int Unknown34;
    char Unknown38[0x8F0];
} tUnknown00517610;

extern tUnknown00517610 D_00517610[];
extern unsigned char D_0044F42C[];
extern int D_0044F430[];
extern int D_0044F420[];

int PATHI_switchproject(int value);

void func_003D31E8(unsigned int handle, int first, int second)
{
    int i;
    if (!D_0044F42C[0] || D_0044F430[0] || !PATHI_switchproject(-1)) {
        return;
    }
    handle &= 0x0F000000;
    for (i = 0; i < 4; i++) {
        if (D_00517610[i].Unknown34 && (D_00517610[i].Unknown30 & handle)) {
            D_00517610[i].Unknown0C = first;
            D_00517610[i].Unknown10 = second;
        }
    }
    D_0044F430[0] = 0;
    D_0044F420[0] = 0;
}
#endif
