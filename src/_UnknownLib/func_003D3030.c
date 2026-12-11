#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D3030", PATH_getplayer);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x54];
    int Unknown54;
} tUnknown003D5290;

tUnknown003D5290* PATHI_gettrackptr(int id);

int PATH_getplayer(int id)
{
    tUnknown003D5290* entry = PATHI_gettrackptr(id);
    if (entry == 0) {
        return -8;
    }
    return entry->Unknown54;
}
#endif
