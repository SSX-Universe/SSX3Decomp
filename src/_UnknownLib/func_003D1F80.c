#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D1F80", PATHI_addevent);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    int Unknown04;
    int Unknown08;
} tUnknown003D1F80Entry;

typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30;
    int Unknown34;
    char Unknown38[0xA4];
    tUnknown003D1F80Entry* UnknownDC[0x10];
    char Unknown11C[0x800];
    int Unknown91C;
    char Unknown920[8];
} tUnknown00517610;

extern tUnknown00517610 D_00517610[];

int PATH_milliseconds__Fv(void);

int PATHI_addevent(unsigned int handle, tUnknown003D1F80Entry* entry)
{
    unsigned int group = handle & 0xFF000000;
    int result = -8;
    int i;
    for (i = 0; i < 4; i++) {
        if (D_00517610[i].Unknown34 && (D_00517610[i].Unknown30 & group) == group) {
            int count = D_00517610[i].Unknown91C;
            int time;
            if (count >= 0x10) {
                return -0xD;
            }
            result = 0;
            time = PATH_milliseconds__Fv();
            entry->Unknown08 = time;
            entry->Unknown00 = time;
            D_00517610[i].UnknownDC[count++] = entry;
            D_00517610[i].Unknown91C = count;
        }
    }
    return result;
}
#endif
