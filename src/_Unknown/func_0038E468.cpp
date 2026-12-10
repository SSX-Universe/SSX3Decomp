#include "common.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "vector.h"

INCLUDE_ASM("_Unknown/func_0038E468", func_0038E468__9c2DRenderP18tUnknownMenuVertexPCfPC8t3Matrix);
#ifdef SKIP_ASM
// Transforms a 2D point by a matrix (_Unknown/func_0038E0A8).
t4Vector func_0038E0A8(const t2Vector* point, const t3Matrix* matrix);

// Fills the four vertex positions of a quad from rect {x, y, w, h}, transforms each by mat and draws it as a strip
// (c2DRender_drawRotRect1 in the DevvyDont decomp). Same corner order as c2DRender::drawRotRect.
void c2DRender::func_0038E468(tUnknownMenuVertex* verts, const float* rect, const t3Matrix* mat)
{
    t4Vector* corner0 = &verts[0].Position;
    t4Vector* corner1 = &verts[1].Position;
    t4Vector* corner2 = &verts[2].Position;
    t4Vector* corner3 = &verts[3].Position;
    *corner1 = t4Vector(rect[0], rect[1], 0.0f, 1.0f);
    *corner3 = t4Vector(rect[0] + rect[2], rect[1], 0.0f, 1.0f);
    *corner0 = t4Vector(rect[0], rect[1] + rect[3], 0.0f, 1.0f);
    *corner2 = t4Vector(rect[0] + rect[2], rect[1] + rect[3], 0.0f, 1.0f);
    *corner0 = func_0038E0A8(reinterpret_cast<const t2Vector*>(corner0), mat);
    *corner1 = func_0038E0A8(reinterpret_cast<const t2Vector*>(corner1), mat);
    *corner2 = func_0038E0A8(reinterpret_cast<const t2Vector*>(corner2), mat);
    *corner3 = func_0038E0A8(reinterpret_cast<const t2Vector*>(corner3), mat);
    cGraphicsMan* graphics = D_004A5B80;
    graphics->UnknownVirtual71(4, verts, 0);
}
#endif
