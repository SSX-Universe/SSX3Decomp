#include "common.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "ui/uivector.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_0038EA60", drawRotRect__9c2DRenderP9tBxVertexRC5tRectT2RC8t3Matrix);
#ifdef SKIP_ASM
t4Vector func_0038E0A8(const t2Vector* point, const t3Matrix* matrix); // transforms a 2D point

// Fills the four vertex positions from rect and their UVs from uv turned a quarter turn, transforms the positions by
// the matrix and draws the quad (c2DRender_drawRotRect3 in the DevvyDont decomp). Like drawRotRect, with each corner
// going through func_0038E0A8.
void c2DRender::drawRotRect(tBxVertex* verts, const tRect& rect, const tRect& uv, const t3Matrix& transform)
{
    t4Vector* corner0 = &verts[0].p;
    t4Vector* corner1 = &verts[1].p;
    t4Vector* corner2 = &verts[2].p;
    t4Vector* corner3 = &verts[3].p;
    *corner0 = t4Vector(rect.X, rect.Y, 0.0f, 1.0f);
    verts[0].u = uv.X + uv.W;
    verts[0].v = uv.Y;
    *corner1 = t4Vector(rect.X + rect.W, rect.Y, 0.0f, 1.0f);
    verts[1].u = uv.X + uv.W;
    verts[1].v = uv.Y + uv.H;
    *corner2 = t4Vector(rect.X, rect.Y + rect.H, 0.0f, 1.0f);
    verts[2].u = uv.X;
    verts[2].v = uv.Y;
    *corner3 = t4Vector(rect.X + rect.W, rect.Y + rect.H, 0.0f, 1.0f);
    verts[3].u = uv.X;
    verts[3].v = uv.Y + uv.H;
    *corner0 = func_0038E0A8(reinterpret_cast<const t2Vector*>(&corner0->x), &transform);
    *corner1 = func_0038E0A8(reinterpret_cast<const t2Vector*>(&corner1->x), &transform);
    *corner2 = func_0038E0A8(reinterpret_cast<const t2Vector*>(&corner2->x), &transform);
    *corner3 = func_0038E0A8(reinterpret_cast<const t2Vector*>(&corner3->x), &transform);
    cGraphicsMan* graphics = D_004A5B80;
    graphics->UnknownVirtual71(4, reinterpret_cast<const tUnknownMenuVertex*>(verts), 0);
}
#endif
