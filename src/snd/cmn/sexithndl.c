#include "common.h"

int Restore__Q23Snd6System(void); // Snd::System::Restore()

INCLUDE_ASM("snd/cmn/sexithndl", SNDREAL_exithandler__Fv);
#ifdef SKIP_ASM
int SNDREAL_exithandler__Fv(void)
{
    return Restore__Q23Snd6System();
}
#endif
