#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D3030", func_003D3030);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x54];
    int Unknown54;
} tUnknown003D5290;

tUnknown003D5290* func_003D5290(int id);

int func_003D3030(int id)
{
    tUnknown003D5290* entry = func_003D5290(id);
    if (entry == 0) {
        return -8;
    }
    return entry->Unknown54;
}
#endif
