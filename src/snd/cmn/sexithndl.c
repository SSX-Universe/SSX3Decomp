#include "common.h"

int SNDSYS_shutdown(); // signature not known yet

INCLUDE_ASM("snd/cmn/sexithndl", SNDREAL_exithandler__Fv);
#ifdef SKIP_ASM
int SNDREAL_exithandler__Fv(void)
{
    return SNDSYS_shutdown();
}
#endif
