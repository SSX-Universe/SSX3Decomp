#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/func_00394BF0", EnableLightMaps__13cPS2BezierManb);
#ifdef SKIP_ASM
void cPS2BezierMan::EnableLightMaps(bool enable)
{
    mLightMapsEnabled = enable;
}
#endif
