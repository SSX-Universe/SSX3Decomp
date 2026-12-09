#include "common.h"
#include "ui/uiengine.h"
#include "ui/uivector.h"
#include "render/2drender.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "argb.h"
#include "vector.h"

INCLUDE_ASM("_Unknown/func_003A2BC8", renderRotTiled__15cTextureElementG5tRectG8t3MatrixG5tARGBiff);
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
