#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/func_00394BF8", EnableShadows__13cPS2BezierManb);
#ifdef SKIP_ASM
void cPS2BezierMan::EnableShadows(bool enable)
{
    mShadowsEnabled = enable;
}
#endif
