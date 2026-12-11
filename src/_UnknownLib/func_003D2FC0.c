#include "common.h"

int PATHI_getdebugchannels(); // signature not known yet

INCLUDE_ASM("_UnknownLib/func_003D2FC0", PATH_getdebugchannels);
#ifdef SKIP_ASM
int PATH_getdebugchannels(void)
{
    return PATHI_getdebugchannels();
}
#endif
