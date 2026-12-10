#include "common.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_0038E2E8", func_0038E2E8__9c2DRenderP18tUnknownMenuVertexPCfPC8t3Matrix);
#ifdef SKIP_ASM
// Unnamed: transforms a 2D point by the matrix (returns the vector through a hidden pointer).
t4Vector func_0038E0A8(const t2Vector* point, const t3Matrix* m);

// Sets the four vertex positions of a quad from rect {x, y, w, h} like func_0038E118, transforms each corner by the
// 3x3 matrix and draws it (devvy: c2DRender::drawRect1).
void c2DRender::func_0038E2E8(tUnknownMenuVertex* verts, const float* rect, const t3Matrix* mat)
{
    t4Vector* corner0 = &verts[0].Position;
    t4Vector* corner1 = &verts[1].Position;
    t4Vector* corner2 = &verts[2].Position;
    t4Vector* corner3 = &verts[3].Position;
    *corner0 = t4Vector(rect[0], rect[1], 0.0f, 1.0f);
    *corner1 = t4Vector(rect[0] + rect[2], rect[1], 0.0f, 1.0f);
    *corner2 = t4Vector(rect[0], rect[1] + rect[3], 0.0f, 1.0f);
    *corner3 = t4Vector(rect[0] + rect[2], rect[1] + rect[3], 0.0f, 1.0f);
    *corner0 = func_0038E0A8(reinterpret_cast<const t2Vector*>(&corner0->x), mat);
    *corner1 = func_0038E0A8(reinterpret_cast<const t2Vector*>(&corner1->x), mat);
    *corner2 = func_0038E0A8(reinterpret_cast<const t2Vector*>(&corner2->x), mat);
    *corner3 = func_0038E0A8(reinterpret_cast<const t2Vector*>(&corner3->x), mat);
    cGraphicsMan* graphics = D_004A5B80;
    graphics->UnknownVirtual71(4, verts, 0);
}
#endif
