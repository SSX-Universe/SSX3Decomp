#include "common.h"
#include "ui/uiengine.h"
#include "ui/uivector.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "argb.h"
#include "vector.h"

INCLUDE_ASM("ui/textureelement", render__15cTextureElementG5tRectG5tARGBi);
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
        G2D->drawRotRect(reinterpret_cast<tBxVertex*>(quadVerts), &rect.X);
    } else {
        G2D->drawRect(reinterpret_cast<tBxVertex*>(quadVerts), &rect.X);
    }
}
#endif

INCLUDE_ASM("ui/textureelement", render2__15cTextureElementG5tRectG5tARGBif);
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
        G2D->drawRotRect(reinterpret_cast<tBxVertex*>(quadVerts), &rect.X);
    } else {
        G2D->drawRect(reinterpret_cast<tBxVertex*>(quadVerts), &rect.X);
    }
}
#endif

INCLUDE_ASM("ui/textureelement", renderTiled__15cTextureElementG5tRectG5tARGBiff);
#ifdef SKIP_ASM
// Ported from DevvyDont's cTextureElement_renderTiled. The vertex colour is c * 255 (alpha * 128); no retail caller
// references it.
void cTextureElement::renderTiled(tRect rect, tARGB colour, int flags, float tx, float ty)
{
    cGraphicsMan::TheGraphicsMan->SetTexture(mSourceShape, 0);
    float x0 = rect.X;
    float y0 = rect.Y;
    float top = mTop;
    float bottom = mBottom;
    float left = mLeft;
    float right = mRight;
    if (tx <= 0.0f) {
        return;
    }
    if (ty <= 0.0f) {
        return;
    }
    float tileW = rect.W / tx;
    float tileH = rect.H / ty;
    if (flags & 1) {
        left = right;
        right = mLeft;
    }
    if (flags & 2) {
        top = bottom;
        bottom = mTop;
    }
    int nx = (int)tx;
    float y = y0;
    int ny = (int)ty;
    tBxVertex verts[4];
    float fny = (float)ny;
    for (int i = 0; i < 4; i++) {
        tBxVertex* vert = &verts[i];
        vert->a = (int)(colour.A * 128.0f);
        vert->r = (int)(colour.R * 255.0f);
        vert->g = (int)(colour.G * 255.0f);
        vert->b = (int)(colour.B * 255.0f);
        vert->one = 1.0f;
    }
    int j;
    float x;
    if (ny != 0) {
        for (y = y0, j = 0; j < ny; j++) {
            x = x0;
            if (flags & 4) {
                for (int i = 0; i < nx; i++) {
                    tRect dst(x, y, tileW, tileH);
                    tRect uv(left, top, right - left, bottom - top);
                    G2D->drawRotRect(verts, dst, uv);
                    x += tileW;
                }
                if ((float)nx != tx) {
                    tRect dst(x, y, (x0 + rect.W) - x, tileH);
                    tRect uv(left, top, right - left, (top + (bottom - top) * (tx - (float)nx)) - top);
                    G2D->drawRotRect(verts, dst, uv);
                }
            } else {
                for (int i = 0; i < nx; i++) {
                    tRect dst(x, y, tileW, tileH);
                    tRect uv(left, top, right - left, bottom - top);
                    G2D->drawRect(verts, dst, uv);
                    x += tileW;
                }
                if ((float)nx != tx) {
                    tRect dst(x, y, (x0 + rect.W) - x, tileH);
                    tRect uv(left, top, (left + (right - left) * (tx - (float)nx)) - left, bottom - top);
                    G2D->drawRect(verts, dst, uv);
                }
            }
            y += tileH;
        }
    }
    if (fny != ty) {
        x = x0;
        if (flags & 4) {
            float cutLeft = left + (right - left) * (1.0f - (ty - fny));
            float lastH = (y0 + rect.H) - y;
            for (int i = 0; i < nx; i++) {
                tRect dst(x, y, tileW, lastH);
                tRect uv(cutLeft, top, right - cutLeft, bottom - top);
                G2D->drawRotRect(verts, dst, uv);
                x += tileW;
            }
            if ((float)nx != tx) {
                tRect dst(x, y, (x0 + rect.W) - x, lastH);
                tRect uv(cutLeft, top, right - cutLeft, (top + (bottom - top) * (tx - (float)nx)) - top);
                G2D->drawRotRect(verts, dst, uv);
            }
        } else {
            float cutBottom = top + (bottom - top) * (ty - fny);
            float lastH = (y0 + rect.H) - y;
            for (int i = 0; i < nx; i++) {
                tRect dst(x, y, tileW, lastH);
                tRect uv(left, top, right - left, cutBottom - top);
                G2D->drawRect(verts, dst, uv);
                x += tileW;
            }
            if ((float)nx != tx) {
                tRect dst(x, y, (x0 + rect.W) - x, lastH);
                tRect uv(left, top, (left + (right - left) * (tx - (float)nx)) - left, cutBottom - top);
                G2D->drawRect(verts, dst, uv);
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/textureelement", renderRot__15cTextureElementG5tRectG8t3MatrixG5tARGBi);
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
        G2D->drawRotRect(reinterpret_cast<tBxVertex*>(quadVerts), &destRect.X, &transform);
    } else {
        G2D->drawRect(reinterpret_cast<tBxVertex*>(quadVerts), &destRect.X, &transform);
    }
}
#endif

INCLUDE_ASM("ui/textureelement", renderRotTiled__15cTextureElementG5tRectG8t3MatrixG5tARGBiff);
#ifdef SKIP_ASM
// Ported from DevvyDont's cTextureElement_renderRotTiled: renderTiled with every tile's corners transformed by
// transform. No retail caller references it.
void cTextureElement::renderRotTiled(tRect rect, t3Matrix transform, tARGB colour, int flags, float tx, float ty)
{
    int j;
    float x;
    cGraphicsMan::TheGraphicsMan->SetTexture(mSourceShape, 0);
    float x0 = rect.X;
    float y0 = rect.Y;
    float top = mTop;
    float bottom = mBottom;
    float left = mLeft;
    float right = mRight;
    if (tx <= 0.0f) {
        return;
    }
    if (ty <= 0.0f) {
        return;
    }
    float tileW = rect.W / tx;
    float tileH = rect.H / ty;
    if (flags & 1) {
        left = right;
        right = mLeft;
    }
    if (flags & 2) {
        top = bottom;
        bottom = mTop;
    }
    int nx = (int)tx;
    float y = y0;
    int ny = (int)ty;
    tBxVertex verts[4];
    for (int i = 0; i < 4; i++) {
        tBxVertex* vert = &verts[i];
        vert->a = (int)(colour.A * 128.0f);
        vert->r = (int)(colour.R * 255.0f);
        vert->g = (int)(colour.G * 255.0f);
        vert->b = (int)(colour.B * 255.0f);
        vert->one = 1.0f;
    }
    if (ny != 0) {
        for (y = y0, j = 0; j < ny; j++) {
            x = x0;
            if (flags & 4) {
                for (int i = 0; i < nx; i++) {
                    tRect dst(x, y, tileW, tileH);
                    tRect uv(left, top, right - left, bottom - top);
                    G2D->drawRotRect(verts, dst, uv, transform);
                    x += tileW;
                }
                if ((float)nx != tx) {
                    tRect dst(x, y, (x0 + rect.W) - x, tileH);
                    tRect uv(left, top, right - left, (top + (bottom - top) * (tx - (float)nx)) - top);
                    G2D->drawRotRect(verts, dst, uv, transform);
                }
            } else {
                for (int i = 0; i < nx; i++) {
                    tRect dst(x, y, tileW, tileH);
                    tRect uv(left, top, right - left, bottom - top);
                    G2D->drawRect(verts, dst, uv, transform);
                    x += tileW;
                }
                if ((float)nx != tx) {
                    tRect dst(x, y, (x0 + rect.W) - x, tileH);
                    tRect uv(left, top, (left + (right - left) * (tx - (float)nx)) - left, bottom - top);
                    G2D->drawRect(verts, dst, uv, transform);
                }
            }
            y += tileH;
        }
    }
    if ((float)ny != ty) {
        x = x0;
        if (flags & 4) {
            float cutLeft = left + (right - left) * (1.0f - (ty - (float)ny));
            float lastH = (y0 + rect.H) - y;
            for (int i = 0; i < nx; i++) {
                tRect dst(x, y, tileW, lastH);
                tRect uv(cutLeft, top, right - cutLeft, bottom - top);
                G2D->drawRotRect(verts, dst, uv, transform);
                x += tileW;
            }
            if ((float)nx != tx) {
                tRect dst(x, y, (x0 + rect.W) - x, lastH);
                tRect uv(cutLeft, top, right - cutLeft, (top + (bottom - top) * (tx - (float)nx)) - top);
                G2D->drawRotRect(verts, dst, uv, transform);
            }
        } else {
            float cutBottom = top + (bottom - top) * (ty - (float)ny);
            float lastH = (y0 + rect.H) - y;
            for (int i = 0; i < nx; i++) {
                tRect dst(x, y, tileW, lastH);
                tRect uv(left, top, right - left, cutBottom - top);
                G2D->drawRect(verts, dst, uv, transform);
                x += tileW;
            }
            if ((float)nx != tx) {
                tRect dst(x, y, (x0 + rect.W) - x, lastH);
                tRect uv(left, top, (left + (right - left) * (tx - (float)nx)) - left, cutBottom - top);
                G2D->drawRect(verts, dst, uv, transform);
            }
        }
    }
}
#endif
