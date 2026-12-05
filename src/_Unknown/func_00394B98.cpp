#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/func_00394B98", AddPatch__10cBezierManP12tPatchRecordPCUcPCibP10tLightMats);
#ifdef SKIP_ASM
void cBezierMan::AddPatch(tPatchRecord* patch, const unsigned char* lod, const int* indices, bool flag,
                          tLightMats* lights)
{
    // Retail calls this same virtual again through the vtable (slot 22); cPS2BezierMan overrides it.
    AddPatch(patch, lod, indices, flag, lights);
}
#endif
