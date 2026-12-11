#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D4A50", PATHI_gettrackdata);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30;
    int Unknown34;
    char Unknown38[0x20];
    int Unknown58[0x18];
    char UnknownB8[0x86C];
    int* Unknown924;
} tUnknown00517610;

extern tUnknown00517610 D_00517610[];

int PATHI_gettrackdata(unsigned int handle)
{
    unsigned int type = handle & 0xF0000000;
    unsigned int group = handle & 0x0F000000;
    unsigned int bits = handle & 0x00FFFFFF;
    unsigned int i;
    unsigned int j;
    for (i = 0; i < 4; i++) {
        unsigned int flags = D_00517610[i].Unknown30;
        if (D_00517610[i].Unknown924 && D_00517610[i].Unknown34 && (flags & type) && (flags & group)) {
            for (j = 0; j < 0x18; j++) {
                if ((bits >> j) & 1) {
                    return D_00517610[i].Unknown924[j];
                }
            }
        }
    }
    return 0;
}
#endif
