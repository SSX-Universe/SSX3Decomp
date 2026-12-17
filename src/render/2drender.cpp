#include "common.h"
#include "vector.h"
#include "ui/uivector.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "util/menu.h"

INCLUDE_ASM("render/2drender", transformPoint__FPC8t2VectorPC8t3Matrix);
#ifdef SKIP_ASM
// Transforms a 2D point by the matrix, rows 0 and 1 for the axes and row 2 for the offset; z is 0, w is 1
// (unnamed; returns the vector through a hidden pointer).
t4Vector transformPoint(const t2Vector* point, const t3Matrix* m)
{
    float x = point->Vector.X;
    float y = point->Vector.Y;
    t4Vector result;
    result.Vector.X = (*m)[0][0] * x + (*m)[1][0] * y + (*m)[2][0];
    result.Vector.Y = (*m)[0][1] * x + (*m)[1][1] * y + (*m)[2][1];
    result.Vector.Z = 0.0f;
    result.Vector.W = 1.0f;
    return result;
}
#endif

INCLUDE_ASM("render/2drender", drawRect__9c2DRenderP9tBxVertexPCf);
#ifdef SKIP_ASM
// Sets the four vertex positions of a quad from rect {x, y, w, h}, in strip order, at z 0 and w 1, and draws it
// (devvy: c2DRender::drawRect(verts, rect)).
void c2DRender::drawRect(tBxVertex* verts, const float* rect)
{
    verts[0].p = t4Vector(rect[0], rect[1], 0.0f, 1.0f);
    verts[1].p = t4Vector(rect[0] + rect[2], rect[1], 0.0f, 1.0f);
    verts[2].p = t4Vector(rect[0], rect[1] + rect[3], 0.0f, 1.0f);
    verts[3].p = t4Vector(rect[0] + rect[2], rect[1] + rect[3], 0.0f, 1.0f);
    cGraphicsMan* graphics = GrMan;
    graphics->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRotRect__9c2DRenderP9tBxVertexPCf);
#ifdef SKIP_ASM
// Sets the four vertex positions of a quad from rect {x, y, w, h} with the corners turned a quarter turn (vertex 0
// bottom left, 1 top left, 2 bottom right, 3 top right), and draws it (devvy: c2DRender::drawRotRect(verts, rect)).
void c2DRender::drawRotRect(tBxVertex* verts, const float* rect)
{
    verts[1].p = t4Vector(rect[0], rect[1], 0.0f, 1.0f);
    verts[3].p = t4Vector(rect[0] + rect[2], rect[1], 0.0f, 1.0f);
    verts[0].p = t4Vector(rect[0], rect[1] + rect[3], 0.0f, 1.0f);
    verts[2].p = t4Vector(rect[0] + rect[2], rect[1] + rect[3], 0.0f, 1.0f);
    GrMan->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRect__9c2DRenderP9tBxVertexPCfPC8t3Matrix);
#ifdef SKIP_ASM
// Unnamed: transforms a 2D point by the matrix (returns the vector through a hidden pointer).
t4Vector transformPoint(const t2Vector* point, const t3Matrix* m);

// Sets the four vertex positions of a quad from rect {x, y, w, h} like drawRect, transforms each corner by the
// 3x3 matrix and draws it (devvy: c2DRender::drawRect1).
void c2DRender::drawRect(tBxVertex* verts, const float* rect, const t3Matrix* mat)
{
    t4Vector* corner0 = &verts[0].p;
    t4Vector* corner1 = &verts[1].p;
    t4Vector* corner2 = &verts[2].p;
    t4Vector* corner3 = &verts[3].p;
    *corner0 = t4Vector(rect[0], rect[1], 0.0f, 1.0f);
    *corner1 = t4Vector(rect[0] + rect[2], rect[1], 0.0f, 1.0f);
    *corner2 = t4Vector(rect[0], rect[1] + rect[3], 0.0f, 1.0f);
    *corner3 = t4Vector(rect[0] + rect[2], rect[1] + rect[3], 0.0f, 1.0f);
    *corner0 = transformPoint(reinterpret_cast<const t2Vector*>(&corner0->Vector.X), mat);
    *corner1 = transformPoint(reinterpret_cast<const t2Vector*>(&corner1->Vector.X), mat);
    *corner2 = transformPoint(reinterpret_cast<const t2Vector*>(&corner2->Vector.X), mat);
    *corner3 = transformPoint(reinterpret_cast<const t2Vector*>(&corner3->Vector.X), mat);
    cGraphicsMan* graphics = GrMan;
    graphics->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRotRect__9c2DRenderP9tBxVertexPCfPC8t3Matrix);
#ifdef SKIP_ASM
// Transforms a 2D point by a matrix (render/2drender).
t4Vector transformPoint(const t2Vector* point, const t3Matrix* matrix);

// Fills the four vertex positions of a quad from rect {x, y, w, h}, transforms each by mat and draws it as a strip
// (c2DRender_drawRotRect1 in the DevvyDont decomp). Same corner order as c2DRender::drawRotRect.
void c2DRender::drawRotRect(tBxVertex* verts, const float* rect, const t3Matrix* mat)
{
    t4Vector* corner0 = &verts[0].p;
    t4Vector* corner1 = &verts[1].p;
    t4Vector* corner2 = &verts[2].p;
    t4Vector* corner3 = &verts[3].p;
    *corner1 = t4Vector(rect[0], rect[1], 0.0f, 1.0f);
    *corner3 = t4Vector(rect[0] + rect[2], rect[1], 0.0f, 1.0f);
    *corner0 = t4Vector(rect[0], rect[1] + rect[3], 0.0f, 1.0f);
    *corner2 = t4Vector(rect[0] + rect[2], rect[1] + rect[3], 0.0f, 1.0f);
    *corner0 = transformPoint(reinterpret_cast<const t2Vector*>(corner0), mat);
    *corner1 = transformPoint(reinterpret_cast<const t2Vector*>(corner1), mat);
    *corner2 = transformPoint(reinterpret_cast<const t2Vector*>(corner2), mat);
    *corner3 = transformPoint(reinterpret_cast<const t2Vector*>(corner3), mat);
    cGraphicsMan* graphics = GrMan;
    graphics->DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRect__9c2DRenderP9tBxVertexRC5tRectT2);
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
    cGraphicsMan* graphics = GrMan;
    graphics->DrawMenuStrip(4, reinterpret_cast<const tBxVertex*>(verts), 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRotRect__9c2DRenderP9tBxVertexRC5tRectT2);
#ifdef SKIP_ASM
// Fills the four vertices' positions from rect and their UVs from uv turned a quarter turn (so the texture appears
// rotated by 90 degrees), then draws them as a strip.
void c2DRender::drawRotRect(tBxVertex* verts, const tRect& rect, const tRect& uv)
{
    verts[0].p = t4Vector(rect.X, rect.Y, 0.0f, 1.0f);
    verts[0].u = uv.X + uv.W;
    verts[0].v = uv.Y;
    verts[1].p = t4Vector(rect.X + rect.W, rect.Y, 0.0f, 1.0f);
    verts[1].u = uv.X + uv.W;
    verts[1].v = uv.Y + uv.H;
    verts[2].p = t4Vector(rect.X, rect.Y + rect.H, 0.0f, 1.0f);
    verts[2].u = uv.X;
    verts[2].v = uv.Y;
    verts[3].p = t4Vector(rect.X + rect.W, rect.Y + rect.H, 0.0f, 1.0f);
    verts[3].u = uv.X;
    verts[3].v = uv.Y + uv.H;
    cGraphicsMan* graphics = GrMan;
    graphics->DrawMenuStrip(4, reinterpret_cast<const tBxVertex*>(verts), 0);
}
#endif

t4Vector transformPoint(const t2Vector* point, const t3Matrix* m);

INCLUDE_ASM("render/2drender", drawRect__9c2DRenderP9tBxVertexRC5tRectT2RC8t3Matrix);
#ifdef SKIP_ASM
// Like the plain textured quad, but every corner is moved by the matrix (transformPoint) before the strip is drawn.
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
    verts[0].p = transformPoint(reinterpret_cast<t2Vector*>(&verts[0].p), &matrix);
    verts[1].p = transformPoint(reinterpret_cast<t2Vector*>(&verts[1].p), &matrix);
    verts[2].p = transformPoint(reinterpret_cast<t2Vector*>(&verts[2].p), &matrix);
    verts[3].p = transformPoint(reinterpret_cast<t2Vector*>(&verts[3].p), &matrix);
    cGraphicsMan* graphics = GrMan;
    graphics->DrawMenuStrip(4, reinterpret_cast<const tBxVertex*>(verts), 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRotRect__9c2DRenderP9tBxVertexRC5tRectT2RC8t3Matrix);
#ifdef SKIP_ASM
t4Vector transformPoint(const t2Vector* point, const t3Matrix* matrix); // transforms a 2D point

// Fills the four vertex positions from rect and their UVs from uv turned a quarter turn, transforms the positions by
// the matrix and draws the quad (c2DRender_drawRotRect3 in the DevvyDont decomp). Like drawRotRect, with each corner
// going through transformPoint.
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
    *corner0 = transformPoint(reinterpret_cast<const t2Vector*>(&corner0->Vector.X), &transform);
    *corner1 = transformPoint(reinterpret_cast<const t2Vector*>(&corner1->Vector.X), &transform);
    *corner2 = transformPoint(reinterpret_cast<const t2Vector*>(&corner2->Vector.X), &transform);
    *corner3 = transformPoint(reinterpret_cast<const t2Vector*>(&corner3->Vector.X), &transform);
    cGraphicsMan* graphics = GrMan;
    graphics->DrawMenuStrip(4, reinterpret_cast<const tBxVertex*>(verts), 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRect__9c2DRenderRC8t2VectorT1RC5tARGBf);
#ifdef SKIP_ASM
// A quad of four copies of one vertex: the colour scaled to 0-255 (alpha to 0-128), the corners and UVs per copy.
void c2DRender::drawRect(const t2Vector& topleft, const t2Vector& bottomright, const tARGB& clr, float depth)
{
    tBxVertex vertices[4];
    vertices[0].one = 1.0f;
    vertices[0].r = (int)(clr.R * 255.0f);
    vertices[0].g = (int)(clr.G * 255.0f);
    vertices[0].b = (int)(clr.B * 255.0f);
    vertices[0].a = (int)(clr.A * 128.0f);
    vertices[0].p = t4Vector(topleft, depth, 1.0f);
    vertices[3] = vertices[0];
    vertices[2] = vertices[0];
    vertices[1] = vertices[0];
    vertices[3].p.Vector.X = bottomright.Vector.X;
    vertices[1].p.Vector.X = bottomright.Vector.X;
    vertices[3].p.Vector.Y = bottomright.Vector.Y;
    vertices[2].p.Vector.Y = bottomright.Vector.Y;
    float u0 = 0.0f;
    float u1 = 1.0f;
    vertices[0].v = u0;
    vertices[0].u = u0;
    vertices[1].u = u1;
    vertices[1].v = u0;
    vertices[2].u = u0;
    vertices[2].v = u1;
    vertices[3].u = u1;
    vertices[3].v = u1;
    GrMan->DrawMenuStrip(4, vertices, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawLine__9c2DRenderP8t4VectorT1Pf);
#ifdef SKIP_ASM
// Draws a line from start to end in the colour {a, r, g, b} (0 to 1): both vertices get the colour scaled to 0-255
// (alpha to 0-128) and go to the line strip slot with a count of 2 (devvy: c2DRender::drawLine).
void c2DRender::drawLine(t4Vector* start, t4Vector* end, float* colour)
{
    tBxVertex verts[2];
    int red = (int)(colour[1] * 255.0f);
    int green = (int)(colour[2] * 255.0f);
    int blue = (int)(colour[3] * 255.0f);
    int alpha = (int)(colour[0] * 128.0f);
    verts[0].p = *start;
    verts[1].p = *end;
    verts[1].r = red;
    verts[1].g = green;
    verts[1].b = blue;
    verts[1].a = alpha;
    verts[0].r = red;
    verts[0].g = green;
    verts[0].b = blue;
    verts[0].a = alpha;
    GrMan->RenderLineStrip(2, verts, 0);
}
#endif
