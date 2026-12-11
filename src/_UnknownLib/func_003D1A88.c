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

extern tUnknown00517610 pfstates[];
extern unsigned char D_0044F42C[];
extern int pflock[];
extern tUnknown0044F420* pfstate[];

int PATHI_switchproject(int value);

int PATH_numevents(unsigned int handle)
{
    int count = 0;
    int i;
    int j;
    if (!D_0044F42C[0] || pflock[0] || !PATHI_switchproject(-1)) {
        return -0x12;
    }
    handle &= 0x0F000000;
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Unknown34 && (pfstates[i].Unknown30 & handle)) {
            if (PATHI_switchproject((unsigned char)i)) {
                for (j = 0; j < 0x10; j++) {
                    if (pfstate[0]->UnknownDC[j]) {
                        count++;
                    }
                }
                break;
            }
        }
    }
    pflock[0] = 0;
    pfstate[0] = 0;
    return count;
}
#endif
