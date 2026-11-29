#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/func_00394B88", SetPatchDist__10cBezierManf);
#ifdef SKIP_ASM
void cBezierMan::SetPatchDist(float dist)
{
    m_currPatchDist = dist;
}
#endif
