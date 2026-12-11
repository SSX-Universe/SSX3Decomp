#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D4950", PATHI_queuedrequests);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x20];
    unsigned int Unknown20_00 : 14;
    unsigned int Unknown20_14 : 5; // the part count
    unsigned int Unknown20_19 : 13;
    char Unknown24[0x30];
    int Unknown54;
} tUnknown003D4950;

int func_002AEAA8(int handle, int index);

// The sum of the parts' sizes.
int PATHI_queuedrequests(const tUnknown003D4950* object)
{
    int total = 0;
    unsigned int i;
    for (i = 0; i < object->Unknown20_14; i++) {
        int size = func_002AEAA8(object->Unknown54, i);
        if (size >= 0) {
            total += size;
        }
    }
    return total;
}
#endif
