#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CBC10", MIX_getwetbuffer);
#ifdef SKIP_ASM
extern char sndfxsend[];

void* MIX_getwetbuffer(void) {
    return sndfxsend;
}
#endif
