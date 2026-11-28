#include "common.h"
#include "render/ps2gridmesh.h"

INCLUDE_ASM("_Unknown/cPS2GridMesh_SetScale", SetScale__12cPS2GridMeshf);
#ifdef SKIP_ASM
void cPS2GridMesh::SetScale(float scale)
{
    Scale = scale;
    PackScale = 32767.0f / scale;
}
#endif
