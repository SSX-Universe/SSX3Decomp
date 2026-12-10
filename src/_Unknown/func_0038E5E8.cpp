#include "common.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "ui/uivector.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_0038E5E8", drawRect__9c2DRenderP9tBxVertexRC5tRectT2);
#ifdef SKIP_ASM
// Sets the four vertices' positions from rect and their texture coordinates from uv, in strip order, and draws the
// quad through the triangle strip slot.
void c2DRender::drawRect(tBxVertex* verts, const tRect& rect, const tRect& uv)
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
    cGraphicsMan* graphics = D_004A5B80;
    graphics->UnknownVirtual71(4, reinterpret_cast<const tUnknownMenuVertex*>(verts), 0);
}
#endif
