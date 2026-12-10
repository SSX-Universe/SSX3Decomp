#include "common.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_0038E118", func_0038E118__9c2DRenderP18tUnknownMenuVertexPCf);
#ifdef SKIP_ASM
// Sets the four vertex positions of a quad from rect {x, y, w, h}, in strip order, at z 0 and w 1, and draws it
// (devvy: c2DRender::drawRect(verts, rect)).
void c2DRender::func_0038E118(tUnknownMenuVertex* verts, const float* rect)
{
    verts[0].Position = t4Vector(rect[0], rect[1], 0.0f, 1.0f);
    verts[1].Position = t4Vector(rect[0] + rect[2], rect[1], 0.0f, 1.0f);
    verts[2].Position = t4Vector(rect[0], rect[1] + rect[3], 0.0f, 1.0f);
    verts[3].Position = t4Vector(rect[0] + rect[2], rect[1] + rect[3], 0.0f, 1.0f);
    cGraphicsMan* graphics = D_004A5B80;
    graphics->UnknownVirtual71(4, verts, 0);
}
#endif
