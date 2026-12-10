#include "common.h"
#include "ui/uiengine.h"
#include "ui/uivector.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "argb.h"

INCLUDE_ASM("_Unknown/func_003A20A0", render__15cTextureElementG5tRectG5tARGBi);
#ifdef SKIP_ASM
// Draws a texture element as a screen quad in rect with a colour (cTextureElement_render in the DevvyDont decomp;
// PSP name render): sets the current draw state texture, builds four vertices with the element UVs (flag 1 swaps u, flag
// 2 swaps v) and the colour scaled by 128, and submits them as a turned quad when flag 4 is set, else as a plain one.
// Nothing in retail references it.
void cTextureElement::render(tRect rect, tARGB colour, int flags)
{
    int tex = mSourceShape;
    if (tex < 0) {
        return;
    }
    cGraphicsMan::TheGraphicsMan->m_pCurrentDrawState->m_textureState.m_texid[0] = tex;
    float topV = mTop;
    float bottomV = mBottom;
    float leftU = mLeft;
    float rightU = mRight;
    if (flags & 1) {
        leftU = rightU;
        rightU = mLeft;
    }
    if (flags & 2) {
        topV = bottomV;
        bottomV = mTop;
    }
    tBxVertex quadVerts[4];
    for (int i = 0; i < 4; i++) {
        tBxVertex* vertPtr = &quadVerts[i];
        vertPtr->a = (int)(colour.A * 128.0f);
        vertPtr->r = (int)(colour.R * 128.0f);
        vertPtr->g = (int)(colour.G * 128.0f);
        vertPtr->b = (int)(colour.B * 128.0f);
        vertPtr->one = 1.0f;
    }
    quadVerts[0].u = leftU;
    quadVerts[0].v = topV;
    quadVerts[1].u = rightU;
    quadVerts[1].v = topV;
    quadVerts[2].u = leftU;
    quadVerts[2].v = bottomV;
    quadVerts[3].u = rightU;
    quadVerts[3].v = bottomV;
    if (flags & 4) {
        G2D->func_0038E200(reinterpret_cast<tUnknownMenuVertex*>(quadVerts), &rect.X);
    } else {
        G2D->func_0038E118(reinterpret_cast<tUnknownMenuVertex*>(quadVerts), &rect.X);
    }
}
#endif
