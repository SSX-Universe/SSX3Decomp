#include "common.h"
#include "render/graphicsman.h"
#include "object/flagnode.h"

INCLUDE_ASM("_Unknown/func_0036A190", DeleteGridMesh__12cGraphicsManP9cGridMesh);
#ifdef SKIP_ASM
void cGraphicsMan::DeleteGridMesh(cGridMesh* mesh)
{
    mesh->Trash();
}
#endif
