#include "common.h"
#include "fe/fereal.h"

INCLUDE_ASM("apt/aptfe", __7cRealFE);
#ifdef SKIP_ASM
cRealFE::cRealFE()
{
    mpMoviePlayer = 0;
    mMovieSkippable = false;
    mWaitRenderNum = 0;
}
#endif
