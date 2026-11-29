#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/func_00394BD0", GetNearLOD__13cPS2BezierMan);
#ifdef SKIP_ASM
float cPS2BezierMan::GetNearLOD()
{
    return mNearLODcm;
}
#endif
