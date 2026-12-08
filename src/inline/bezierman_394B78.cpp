// Out-of-line copies of the inlines in bezierman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00394B70.
#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("inline/bezierman_394B78", Reset__10cBezierMan);
#ifdef SKIP_ASM
void cBezierMan::Reset() {}
#endif

INCLUDE_ASM("inline/bezierman_394B78", UpdatePatchesCache__10cBezierMan);
#ifdef SKIP_ASM
void cBezierMan::UpdatePatchesCache() {}
#endif

INCLUDE_ASM("inline/bezierman_394B78", SetPatchDist__10cBezierManf);
#ifdef SKIP_ASM
void cBezierMan::SetPatchDist(float dist)
{
    m_currPatchDist = dist;
}
#endif

INCLUDE_ASM("inline/bezierman_394B78", GetPatchDist__10cBezierMan);
#ifdef SKIP_ASM
float cBezierMan::GetPatchDist()
{
    return m_currPatchDist;
}
#endif

INCLUDE_ASM("inline/bezierman_394B78", AddPatch__10cBezierManP12tPatchRecordPCUcPCibP10tLightMats);
#ifdef SKIP_ASM
void cBezierMan::AddPatch(tPatchRecord* patch, const unsigned char* lod, const int* indices, bool flag,
                          tLightMats* lights)
{
    // Retail calls this same virtual again through the vtable (slot 22); cPS2BezierMan overrides it.
    AddPatch(patch, lod, indices, flag, lights);
}
#endif
