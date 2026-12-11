#include "common.h"

void SNDDRV_initfx(); // signature not known yet

INCLUDE_ASM("_UnknownLib/func_003C36A8", SNDDRV_resetfx);
#ifdef SKIP_ASM
int SNDDRV_resetfx(int unused, int value)
{
    SNDDRV_initfx(value);
    return 0;
}
#endif
