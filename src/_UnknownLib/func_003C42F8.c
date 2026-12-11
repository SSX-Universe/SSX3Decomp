#include "common.h"

int SNDDRV_waittransfer(); // signature not known yet

INCLUDE_ASM("_UnknownLib/func_003C42F8", SNDPLATFORM_downloadcomplete);
#ifdef SKIP_ASM
int SNDPLATFORM_downloadcomplete(void)
{
    return SNDDRV_waittransfer();
}
#endif
