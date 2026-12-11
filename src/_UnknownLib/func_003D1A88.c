#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D1A88", PATH_numevents);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30;
    int Unknown34;
    char Unknown38[0x8F0];
} tUnknown00517610;

typedef struct {
    char Unknown00[0xDC];
    void* UnknownDC[0x10];
} tUnknown0044F420;

extern tUnknown00517610 D_00517610[];
extern unsigned char D_0044F42C[];
extern int D_0044F430[];
extern tUnknown0044F420* D_0044F420[];

int PATHI_switchproject(int value);

int PATH_numevents(unsigned int handle)
{
    int count = 0;
    int i;
    int j;
    if (!D_0044F42C[0] || D_0044F430[0] || !PATHI_switchproject(-1)) {
        return -0x12;
    }
    handle &= 0x0F000000;
    for (i = 0; i < 4; i++) {
        if (D_00517610[i].Unknown34 && (D_00517610[i].Unknown30 & handle)) {
            if (PATHI_switchproject((unsigned char)i)) {
                for (j = 0; j < 0x10; j++) {
                    if (D_0044F420[0]->UnknownDC[j]) {
                        count++;
                    }
                }
                break;
            }
        }
    }
    D_0044F430[0] = 0;
    D_0044F420[0] = 0;
    return count;
}
#endif
