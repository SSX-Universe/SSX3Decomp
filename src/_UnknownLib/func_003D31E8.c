#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D31E8", PATH_setprojectparms);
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

extern tUnknown00517610 pfstates[];
extern unsigned char D_0044F42C[];
extern int pflock[];
extern int pfstate[];

int PATHI_switchproject(int value);

void PATH_setprojectparms(unsigned int handle, int first, int second)
{
    int i;
    if (!D_0044F42C[0] || pflock[0] || !PATHI_switchproject(-1)) {
        return;
    }
    handle &= 0x0F000000;
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Unknown34 && (pfstates[i].Unknown30 & handle)) {
            pfstates[i].Unknown0C = first;
            pfstates[i].Unknown10 = second;
        }
    }
    pflock[0] = 0;
    pfstate[0] = 0;
}
#endif
