#include "common.h"
#include "snd.h"

// Whether SNDSYS_getopts has set the defaults yet, and the output capabilities it got then.
extern int D_0044C45C;
extern int D_0044C460;

INCLUDE_ASM("_UnknownLib/func_003B4DD8", SNDSYS_getopts);
#ifdef SKIP_ASM
int SNDSYS_getopts(SNDSYSOPTS* options)
{
    if (D_0044C45C == 0) {
        D_0044C460 = SNDPLATFORM_outputcaps();
        D_0044C45C = 1;
        D_0050A8E8.sso.set.maxbanks = 16;
        D_0050A8E8.sso.set.sndheapthreshold = 90;
        D_0050A8E8.sso.set.stealequalpriorityvoices = 1;
        D_0050A8E8.sso.set.updateperiod = -1.0f;
        D_0050A8E8.prevset = D_0050A8E8.sso.set;
    }
    *options = D_0050A8E8.sso;
    return D_0044C460;
}
#endif
