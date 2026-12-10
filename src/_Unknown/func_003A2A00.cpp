#include "common.h"
#include "ui/uiengine.h"
#include "ui/uivector.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "argb.h"
#include "vector.h"

INCLUDE_ASM("_Unknown/func_003A2A00", renderRot__15cTextureElementG5tRectG8t3MatrixG5tARGBi);
#ifdef SKIP_ASM
// Draws a texture element once over destRect with the corners transformed by a 3x3 matrix (cTextureElement_renderRot
// in the DevvyDont decomp; PSP name renderRot): like render, with the colour scaled by 255 (alpha by 128) and no
// check for a missing texture. Flag 4 draws the turned quad. Nothing in retail references it.
void cTextureElement::renderRot(tRect destRect, t3Matrix transform, tARGB colour, int flags)
{
    int tex = mSourceShape;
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
        tBxVertex* vert = &quadVerts[i];
        vert->a = (int)(colour.A * 128.0f);
        vert->r = (int)(colour.R * 255.0f);
        vert->g = (int)(colour.G * 255.0f);
        vert->b = (int)(colour.B * 255.0f);
        vert->one = 1.0f;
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
        G2D->func_0038E468(reinterpret_cast<tUnknownMenuVertex*>(quadVerts), &destRect.X, &transform);
    } else {
        G2D->func_0038E2E8(reinterpret_cast<tUnknownMenuVertex*>(quadVerts), &destRect.X, &transform);
    }
}
#endif
