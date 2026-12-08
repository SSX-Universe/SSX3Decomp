// Out-of-line copies of the inlines in ps2gridmesh.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cPS2GraphicsMan_395288.
#include "common.h"
#include "render/ps2gridmesh.h"

INCLUDE_ASM("inline/ps2gridmesh_396108", IsOk__12cPS2GridMesh);
#ifdef SKIP_ASM
bool cPS2GridMesh::IsOk()
{
    return mbOK;
}
#endif

INCLUDE_ASM("inline/ps2gridmesh_396108", SetScale__12cPS2GridMeshf);
#ifdef SKIP_ASM
void cPS2GridMesh::SetScale(float scale)
{
    Scale = scale;
    PackScale = 32767.0f / scale;
}
#endif
