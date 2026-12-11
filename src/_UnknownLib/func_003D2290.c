#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D2290", PATHI_init);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x34];
    int Unknown34;
    char Unknown38[0x20];
    int Unknown58[0x18];
    char UnknownB8[0x86C];
    int* Unknown924;
} tUnknown00517610;

extern tUnknown00517610 pfstates[];
extern int pflock[];
extern unsigned char D_0044F42C[];
extern unsigned char D_0044F42D[];
extern int debugchannels[];
extern int pfstate[];

int PATHI_init(void)
{
    int i;
    int j;
    if (pflock[0]) {
        return -0x12;
    }
    for (i = 0; i < 4; i++) {
        pfstates[i].Unknown34 = 0;
        pfstates[i].Unknown924 = 0;
        for (j = 0; j < 0x18; j++) {
            pfstates[i].Unknown58[j] = 0;
        }
    }
    D_0044F42C[0] = 1;
    debugchannels[0] = 0x100;
    pfstate[0] = 0;
    D_0044F42D[0] = 0;
    return 0;
}
#endif
