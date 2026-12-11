#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D0CA0", PATH_trackstatus);
#ifdef SKIP_ASM
extern void* PATHI_gettrackptr();
extern int PATHI_trackstatus(void* p);

int PATH_trackstatus() {
    return PATHI_trackstatus(PATHI_gettrackptr());
}
#endif
