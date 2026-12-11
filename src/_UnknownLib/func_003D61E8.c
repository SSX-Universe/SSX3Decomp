#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D61E8", PATH_setfadetype);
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

extern tUnknown00517610 pfstates[];
extern unsigned char D_0044F42C[];
extern int pflock[];
extern tUnknown0044F420* pfstate[];

int PATHI_switchproject(int value);

void PATH_setfadetype(unsigned int handle, int value)
{
    int i;
    if (!D_0044F42C[0] || pflock[0] || !PATHI_switchproject(-1)) {
        return;
    }
    handle &= 0x0F000000;
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Unknown34 && (pfstates[i].Unknown30 & handle)) {
            if (PATHI_switchproject((unsigned char)i)) {
                pfstate[0]->Unknown18 = value;
            }
        }
    }
    pflock[0] = 0;
    pfstate[0] = 0;
}
#endif
