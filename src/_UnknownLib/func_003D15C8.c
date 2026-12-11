#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D15C8", PATH_latency);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x24];
    int Unknown24;
} tUnknown003D5290;

tUnknown003D5290* PATHI_gettrackptr(int id);

int PATH_latency(int id, int value)
{
    tUnknown003D5290* entry = PATHI_gettrackptr(id);
    if (!entry) {
        return -8;
    }
    entry->Unknown24 = value & 0xFFFF;
    return 0;
}
#endif
