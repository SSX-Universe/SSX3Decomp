#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D15C8", func_003D15C8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x24];
    int Unknown24;
} tUnknown003D5290;

tUnknown003D5290* func_003D5290(int id);

int func_003D15C8(int id, int value)
{
    tUnknown003D5290* entry = func_003D5290(id);
    if (!entry) {
        return -8;
    }
    entry->Unknown24 = value & 0xFFFF;
    return 0;
}
#endif
