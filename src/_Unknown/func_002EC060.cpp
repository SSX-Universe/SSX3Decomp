#include "common.h"
#include "eamath.h"
#include "render/graphicsman.h"
#include "ui/uivector.h"
#include "util/menu.h"
#include "visualfx/transitions.h"

INCLUDE_ASM("_Unknown/func_002EC060", Draw__12cCircle_TObjf);
#ifdef SKIP_ASM
// PSP names (out of line there).
inline float clipX(float x) { return bracket(0.0f, x, 640.0f); }
inline float clipY(float y) { return bracket(0.0f, y, 480.0f); }

// Covers the screen outside a shrinking circle: a rect each side of it, then a strip above and one below.
void cCircle_TObj::Draw(float alpha)
{
    float radius = (1.0f - alpha) * 800.0f;
    float left = mOriginX - radius;
    float right = mOriginX + radius;
    drawRect(tRect(0.0f, 0.0f, left, 480.0f),
             tRect(gUStart, gVStart, gUStart + gUWidth * (1.0f / 640.0f) * left, gVHeight), mScreenColour, 0.0f);
    float rest = 640.0f - right;
    drawRect(tRect(right, 0.0f, rest, 480.0f),
             tRect(gUStart + gUWidth * (1.0f / 640.0f) * right, gVStart, gUStart + gUWidth * rest * (1.0f / 640.0f),
                   gVHeight),
             mScreenColour, 0.0f);

    float heights[40];
    float columns[40];
    float angle = 0.0f;
    float step = EA::Math::kPi / 39.0f;
    for (int i = 0; i < 40; i++, angle += step) {
        float s, c;
        cSinCosTable::sincos(angle, s, c);
        heights[i] = radius * s;
        columns[i] = clipX(mOriginX + radius * c);
    }
    tBxVertex top[80];
    tBxVertex bottom[80];
    for (int j = 0; j < 40; j++) {
        InitVertex(top[j * 2], columns[j], 0.0f, mScreenColour);
        InitVertex(top[j * 2 + 1], columns[j], clipY(mOriginY - heights[j]), mScreenColour);
        InitVertex(bottom[j * 2], columns[j], clipY(mOriginY + heights[j]), mScreenColour);
        InitVertex(bottom[j * 2 + 1], columns[j], 480.0f, mScreenColour);
    }
    D_004A5B80->UnknownVirtual71(80, reinterpret_cast<tUnknownMenuVertex*>(top), 0);
    D_004A5B80->UnknownVirtual71(80, reinterpret_cast<tUnknownMenuVertex*>(bottom), 0);
}
#endif
