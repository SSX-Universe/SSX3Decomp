#include "common.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "ui/uivector.h"
#include "util/menu.h"

t4Vector func_0038E0A8(const t2Vector* point, const t3Matrix* m);

INCLUDE_ASM("_Unknown/func_0038E880", drawRect__9c2DRenderP9tBxVertexRC5tRectT2RC8t3Matrix);
#ifdef SKIP_ASM
// Like the plain textured quad, but every corner is moved by the matrix (func_0038E0A8) before the strip is drawn.
void c2DRender::drawRect(tBxVertex* verts, const tRect& rect, const tRect& uv, const t3Matrix& matrix)
{
    verts[0].p = t4Vector(rect.X, rect.Y, 0.0f, 1.0f);
    verts[0].u = uv.X;
    verts[0].v = uv.Y;
    verts[1].p = t4Vector(rect.X + rect.W, rect.Y, 0.0f, 1.0f);
    verts[1].u = uv.X + uv.W;
    verts[1].v = uv.Y;
    verts[2].p = t4Vector(rect.X, rect.Y + rect.H, 0.0f, 1.0f);
    verts[2].u = uv.X;
    verts[2].v = uv.Y + uv.H;
    verts[3].p = t4Vector(rect.X + rect.W, rect.Y + rect.H, 0.0f, 1.0f);
    verts[3].u = uv.X + uv.W;
    verts[3].v = uv.Y + uv.H;
    verts[0].p = func_0038E0A8(reinterpret_cast<t2Vector*>(&verts[0].p), &matrix);
    verts[1].p = func_0038E0A8(reinterpret_cast<t2Vector*>(&verts[1].p), &matrix);
    verts[2].p = func_0038E0A8(reinterpret_cast<t2Vector*>(&verts[2].p), &matrix);
    verts[3].p = func_0038E0A8(reinterpret_cast<t2Vector*>(&verts[3].p), &matrix);
    cGraphicsMan* graphics = D_004A5B80;
    graphics->UnknownVirtual71(4, reinterpret_cast<const tUnknownMenuVertex*>(verts), 0);
}
#endif
