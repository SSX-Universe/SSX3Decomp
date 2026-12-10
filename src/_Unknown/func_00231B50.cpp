#include "common.h"
#include "render/graphicsman.h"
#include "vector.h"

// A vertex of the unit quad (the layout of tBxVertex, with an empty constructor: retail runs a constructor loop
// over the four of them). Size 0x30.
struct tUnknownQuadVertex {
    tUnknownQuadVertex() {}

    /* 0x00 */ float u;
    /* 0x04 */ float v;
    /* 0x08 */ float one;
    /* 0x0C */ float pad;
    /* 0x10 */ int r;
    /* 0x14 */ int g;
    /* 0x18 */ int b;
    /* 0x1C */ int a;
    /* 0x20 */ t4Vector p;
};

void func_00231B50(void* unused, int texture);

INCLUDE_ASM("_Unknown/func_00231B50", func_00231B50__FPvi);
#ifdef SKIP_ASM
// Draws the unit square with texture texture (cLoadScreen::drawSplash in DevvyDont's decomp; name kept func_): four
// neutral-coloured vertices from (0, 0) to (1, 1) through the triangle-strip slot. The first argument is unused.
void func_00231B50(void*, int texture)
{
    tUnknownQuadVertex verts[4];
    t4Vector corner;

    for (int i = 0; i < 4; i++) {
        verts[i].a = 0x80;
        verts[i].r = 0x80;
        verts[i].g = 0x80;
        verts[i].b = 0x80;
        verts[i].one = 1.0f;
    }
    corner.x = 0.0f;
    corner.y = 0.0f;
    corner.z = 0.0f;
    corner.w = 1.0f;
    verts[0].p = corner;
    corner.x = 1.0f;
    corner.y = 0.0f;
    corner.z = 0.0f;
    verts[1].p = corner;
    corner.x = 0.0f;
    corner.y = 1.0f;
    corner.z = 0.0f;
    verts[2].p = corner;
    corner.x = 1.0f;
    corner.y = 1.0f;
    corner.z = 0.0f;
    verts[3].p = corner;
    verts[0].u = 0.0f;
    verts[0].v = 0.0f;
    verts[1].u = 1.0f;
    verts[1].v = 0.0f;
    verts[2].u = 0.0f;
    verts[2].v = 1.0f;
    verts[3].u = 1.0f;
    verts[3].v = 1.0f;
    cGraphicsMan::TheGraphicsMan->SetTexture(texture, 0);
    cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, reinterpret_cast<const tUnknownMenuVertex*>(verts), 0);
}
#endif
