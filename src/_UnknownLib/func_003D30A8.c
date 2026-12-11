#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D30A8", PATH_setstreamparms);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x54];
    int Unknown54;
} tUnknown003D5290;

extern unsigned char D_0044F42C[];
extern void* pfstate[];
extern int pflock[];

int PATHI_switchproject(int index);
tUnknown003D5290* PATHI_gettrackptr(int id);
void pathxSND_setstreammem(int handle, int arg1, int arg2);

void PATH_setstreamparms(int id, int arg1, int arg2)
{
    if (D_0044F42C[0] && !pflock[0] && PATHI_switchproject(-1)) {
        tUnknown003D5290* entry = PATHI_gettrackptr(id);
        pathxSND_setstreammem(entry ? entry->Unknown54 : -8, arg1, arg2);
        pflock[0] = 0;
        pfstate[0] = 0;
    }
}
#endif
