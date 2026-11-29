#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/func_00394BC8", SetFarLOD__13cPS2BezierManf);
#ifdef SKIP_ASM
void cPS2BezierMan::SetFarLOD(float lod)
{
    mFarLODcm = lod;
}
#endif
