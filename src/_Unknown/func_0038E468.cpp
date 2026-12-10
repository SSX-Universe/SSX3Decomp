#include "common.h"
#include "render/graphicsman.h"
#include "ui/uivector.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_0038E468", func_0038E468);
#ifdef SKIP_ASM
// Transforms a 2D point by a matrix (func_0038E0A8; it returns the vector through a hidden pointer).
t4Vector transformPoint2D(const float* point, const float* matrix) __asm__("func_0038E0A8");

void func_0038E468_(void* self, tBxVertex* verts, const float* rect, const float* mat) __asm__("func_0038E468");

// Fills the four vertex positions of a quad from rect (x, y, w, h), transforms each by mat and draws it as a strip
// (c2DRender_drawRotRect1 in the DevvyDont decomp; name kept func_). Same corner order as c2DRender::drawRotRect.
void func_0038E468_(void* self, tBxVertex* verts, const float* rect, const float* mat)
{
    t4Vector* corner0 = &verts[0].p;
    t4Vector* corner1 = &verts[1].p;
    t4Vector* corner2 = &verts[2].p;
    t4Vector* corner3 = &verts[3].p;
    *corner1 = t4Vector(rect[0], rect[1], 0.0f, 1.0f);
    *corner3 = t4Vector(rect[0] + rect[2], rect[1], 0.0f, 1.0f);
    *corner0 = t4Vector(rect[0], rect[1] + rect[3], 0.0f, 1.0f);
    *corner2 = t4Vector(rect[0] + rect[2], rect[1] + rect[3], 0.0f, 1.0f);
    *corner0 = transformPoint2D(&corner0->x, mat);
    *corner1 = transformPoint2D(&corner1->x, mat);
    *corner2 = transformPoint2D(&corner2->x, mat);
    *corner3 = transformPoint2D(&corner3->x, mat);
    cGraphicsMan* graphics = D_004A5B80;
    graphics->UnknownVirtual71(4, reinterpret_cast<const tUnknownMenuVertex*>(verts), 0);
}
#endif
