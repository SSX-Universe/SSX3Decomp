#include "common.h"
#include "eekernel.h"

INCLUDE_ASM("_UnknownLib/func_003E3AD8", CDVD_readcallback);
#ifdef SKIP_ASM
extern int cdreadstate[];

int CDVD_readcallback(void) {
    return iSignalSema(cdreadstate[0]);
}
#endif
