#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D49D0", PATHI_pickclosestbranch);
#ifdef SKIP_ASM
typedef struct {
    signed char Unknown00;
    signed char Unknown01;
    unsigned short Unknown02;
} tUnknown003D49D0;

int PATHI_pickclosestbranch(int count, int key, tUnknown003D49D0* list)
{
    tUnknown003D49D0* found;
    int best;
    int i;
    found = list;
    if (count <= 0) {
        return -1;
    }
    best = 0x7F;
    for (i = 0; i < count; i++) {
        int low = list[i].Unknown00 - key;
        int high = list[i].Unknown01 - key;
        int distance;
        if (low < 0) {
            low = -low;
        }
        if (high < 0) {
            high = -high;
        }
        distance = low < high ? low : high;
        if (distance < best) {
            best = distance;
            found = &list[i];
        }
    }
    return found->Unknown02;
}
#endif
