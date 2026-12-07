#include "common.h"
#include "object/instancenode.h"
#include "render/graphicsman.h"

INCLUDE_ASM("_Unknown/func_00369CB0", RenderModel__12cGraphicsManPC15tInstanceRecordPC8t4MatrixT2i);
#ifdef SKIP_ASM
// Draws the instance with its own material block and transform, fully opaque.
void cGraphicsMan::RenderModel(const tInstanceRecord* instance, const t4Matrix* animMats, const t4Matrix* textureMat,
                               int flags)
{
    RenderModel(instance, reinterpret_cast<tMaterialBlockRecord*>(instance->m_MaterialBlock), instance->m_fmTransform,
                1.0f, animMats, textureMat, flags);
}
#endif
