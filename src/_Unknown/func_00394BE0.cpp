#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/func_00394BE0", SetLmapStart__13cPS2BezierMani);
#ifdef SKIP_ASM
void cPS2BezierMan::SetLmapStart(int start)
{
    mLmapStart = start;
}
#endif
