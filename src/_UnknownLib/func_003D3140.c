#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D3140", PATH_unloadsubbank);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x54];
    int Unknown54;
} tUnknown003D5290;

extern unsigned char D_0044F42C[];
extern int pflock[];
extern int pfstate[];

int PATHI_switchproject(int value);
tUnknown003D5290* PATHI_gettrackptr(int id);
int pathxSND_unloadbank(int handle, int value);

int PATH_unloadsubbank(int id, int value)
{
    int result = 0;
    tUnknown003D5290* entry;
    if (!D_0044F42C[0] || pflock[0] || !PATHI_switchproject(-1)) {
        return -0x12;
    }
    entry = PATHI_gettrackptr(id);
    if (entry) {
        result = pathxSND_unloadbank(entry->Unknown54, value);
    }
    pflock[0] = 0;
    pfstate[0] = 0;
    return result;
}
#endif
