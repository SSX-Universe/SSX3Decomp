#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/func_00394B90", GetPatchDist__10cBezierMan);
#ifdef SKIP_ASM
float cBezierMan::GetPatchDist()
{
    return m_currPatchDist;
}
#endif
