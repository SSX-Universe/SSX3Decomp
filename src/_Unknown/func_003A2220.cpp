#include "common.h"
#include "ui/uiengine.h"
#include "ui/uivector.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "argb.h"

INCLUDE_ASM("_Unknown/func_003A2220", render2__15cTextureElementG5tRectG5tARGBif);
#ifdef SKIP_ASM
// Draws the bottom part of a texture element as a screen quad, like a fill gauge (cTextureElement_render2 in the
// DevvyDont decomp; PSP name): the rectangle and the top v move down by (1 - fillFraction) of their height.
// Unlike render it draws even a negative texture, ignores the flip flags and scales r, g, b by 255. Flag 4
// selects the turned quad. Nothing in retail references it.
void cTextureElement::render2(tRect rect, tARGB colour, int flags, float fillFraction)
{
    float k = 1.0f - fillFraction;
    int tex = mSourceShape;
    cGraphicsMan::TheGraphicsMan->m_pCurrentDrawState->m_textureState.m_texid[0] = tex;
    float topV = mTop;
    float bottomV = mBottom;
    float leftU = mLeft;
    float rightU = mRight;
    rect.Y += k * rect.H;
    rect.H *= 1.0f - k;
    topV += k * (bottomV - topV);
    tBxVertex quadVerts[4];
    for (int i = 0; i < 4; i++) {
        tBxVertex* vertPtr = &quadVerts[i];
        vertPtr->a = (int)(colour.A * 128.0f);
        vertPtr->r = (int)(colour.R * 255.0f);
        vertPtr->g = (int)(colour.G * 255.0f);
        vertPtr->b = (int)(colour.B * 255.0f);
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
