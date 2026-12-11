#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D61E8", func_003D61E8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30;
    int Unknown34;
    char Unknown38[0x8F0];
} tUnknown00517610;

typedef struct {
    char Unknown00[0x18];
    int Unknown18;
} tUnknown0044F420;

extern tUnknown00517610 D_00517610[];
extern unsigned char D_0044F42C[];
extern int D_0044F430[];
extern tUnknown0044F420* D_0044F420[];

int PATHI_switchproject(int value);

void func_003D61E8(unsigned int handle, int value)
{
    int i;
    if (!D_0044F42C[0] || D_0044F430[0] || !PATHI_switchproject(-1)) {
        return;
    }
    handle &= 0x0F000000;
    for (i = 0; i < 4; i++) {
        if (D_00517610[i].Unknown34 && (D_00517610[i].Unknown30 & handle)) {
            if (PATHI_switchproject((unsigned char)i)) {
                D_0044F420[0]->Unknown18 = value;
            }
        }
    }
    D_0044F430[0] = 0;
    D_0044F420[0] = 0;
}
#endif
