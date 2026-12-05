#include "common.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("sound/sndplayopts", __12cSndPlayOptsi14eSOUNDDEF_MODE);

INCLUDE_ASM("sound/sndplayopts", _$_12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_Radius__12cSndPlayOptsff);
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
