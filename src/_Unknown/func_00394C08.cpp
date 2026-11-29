#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/func_00394C08", IsLightMapsEnabled__13cPS2BezierMan);
#ifdef SKIP_ASM
bool cPS2BezierMan::IsLightMapsEnabled()
{
    return mLightMapsEnabled;
}
#endif
