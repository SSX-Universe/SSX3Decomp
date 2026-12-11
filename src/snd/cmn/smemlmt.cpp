#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/smemlmt", SNDmemlimits);
#ifdef SKIP_ASM
int SNDmemlimits(int low, int high)
{
    SNDSYS_entercritical();
    int result = SNDPLATFORM_memlimits(low, high);
    SNDSYS_leavecritical();
    return result;
}
#endif
