#include "common.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("_Unknown/func_002A9988", OPTS_Radius__12cSndPlayOptsff);
#ifdef SKIP_ASM
void cSndPlayOpts::OPTS_Radius(float radius, float vanish)
{
    mRadius[mInst] = radius;
    if (vanish < 0.0f) {
        mVanish[mInst] = radius;
    } else {
        mVanish[mInst] = vanish;
    }
}
#endif
