#include "common.h"

int func_003C5E08(); // signature not known yet

INCLUDE_ASM("snd/cmn/sexithndl", SNDREAL_exithandler__Fv);
#ifdef SKIP_ASM
int SNDREAL_exithandler__Fv(void)
{
    return func_003C5E08();
}
#endif
