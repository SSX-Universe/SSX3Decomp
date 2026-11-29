#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("render/bezierman", SetPatchDist__10cBezierManf);
#ifdef SKIP_ASM
void cBezierMan::SetPatchDist(float dist)
{
    m_currPatchDist = dist;
}
#endif

INCLUDE_ASM("render/bezierman", GetPatchDist__10cBezierMan);
#ifdef SKIP_ASM
float cBezierMan::GetPatchDist()
{
    return m_currPatchDist;
}
#endif

INCLUDE_ASM("render/bezierman", AddPatch__10cBezierManP12tPatchRecordPCUcPCibP10tLightMats);

