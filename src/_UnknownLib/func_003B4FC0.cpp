#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003B4FC0", SNDSYS_setopts);
#ifdef SKIP_ASM
// Applies the caller's settings and callbacks, sets the output up from them, and keeps a copy of the settings.
int SNDSYS_setopts(SNDSYSOPTS* options)
{
    D_0050A8E8.sso.set = options->set;
    D_0050A8E8.sso.vec = options->vec;
    SNDPLATFORM_outputset();
    D_0050A8E8.prevset = D_0050A8E8.sso.set;
    return 0;
}
#endif
