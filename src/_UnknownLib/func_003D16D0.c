#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D16D0", PATHI_getdebugchannels);
#ifdef SKIP_ASM
extern int debugchannels[];

int PATHI_getdebugchannels(void) {
    return debugchannels[0];
}
#endif
