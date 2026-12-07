#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8A40", func_003C8A40);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x44];
    int (*Unknown44)(int value);
    int Unknown48;
    char Unknown4C[0x14];
} tUnknown515B40Entry;

extern tUnknown515B40Entry* D_00515D1C[];

int func_003C8A40(int entry)
{
    tUnknown515B40Entry* item = D_00515D1C[0] + entry;
    if (item->Unknown44) {
        return item->Unknown44(item->Unknown48);
    }
    return -1;
}
#endif
