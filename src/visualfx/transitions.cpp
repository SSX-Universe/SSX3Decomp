#include "common.h"
#include "ui/uivector.h"
#include "eamath.h"
#include "render/graphicsman.h"
#include "visualfx/transitions.h"
#include "bx/bxutil.h"
#include "util/menu.h"

INCLUDE_ASM("visualfx/transitions", FigureOutTransitionUVs__Fv);
#ifdef SKIP_ASM
// The transition texture's vertical UV range from the TV display format: its start, its end (start + scale) and
// its height.
void FigureOutTransitionUVs()
{
    const tTVDisplayFormat& format = GrMan->GetTVDisplayFormat();
    gVStart = format.mfTVYOffset;
    gVEnd = format.mfTVYScale + format.mfTVYOffset;
    gVHeight = gVEnd - format.mfTVYOffset;
}
#endif

INCLUDE_ASM("visualfx/transitions", drawRect__FRC5tRectT0RC5tARGBf);
#ifdef SKIP_ASM
void drawRect(const tRect& pos, const tRect& uv, const tARGB& colour, float z)
{
    tBxVertex verts[4];
    if (GrMan->m_pCurrentDrawState->m_textureState.m_texid[0] != -1) {
        verts[0].r = static_cast<int>(colour.R * 128.0f);
        verts[0].g = static_cast<int>(colour.G * 128.0f);
        verts[0].b = static_cast<int>(colour.B * 128.0f);
        verts[0].a = static_cast<int>(colour.A * 128.0f);
    } else {
        verts[0].r = static_cast<int>(colour.R * 255.0f);
        verts[0].g = static_cast<int>(colour.G * 255.0f);
        verts[0].b = static_cast<int>(colour.B * 255.0f);
        verts[0].a = static_cast<int>(colour.A * 128.0f);
    }
    verts[0].one = 1.0f;
    // The other corners start as copies of the first, for its colour.
    verts[1] = verts[2] = verts[3] = verts[0];
    verts[0].p = t4Vector(pos.X, pos.Y, z, 1.0f);
    verts[1].p = t4Vector(pos.X + pos.W, pos.Y, z, 1.0f);
    verts[2].p = t4Vector(pos.X, pos.Y + pos.H, z, 1.0f);
    verts[3].p = t4Vector(pos.X + pos.W, pos.Y + pos.H, z, 1.0f);
    verts[0].u = uv.X;
    verts[0].v = uv.Y;
    verts[1].u = uv.X + uv.W;
    verts[1].v = uv.Y;
    verts[2].u = uv.X;
    verts[2].v = uv.Y + uv.H;
    verts[3].u = uv.X + uv.W;
    verts[3].v = uv.Y + uv.H;
    GrMan->UnknownVirtual71(4, reinterpret_cast<tBxVertex*>(verts), 0);
}
#endif

INCLUDE_ASM("visualfx/transitions", Draw__10cFade_TObjf);
#ifdef SKIP_ASM
// The whole 640x480 screen in the fade colour, its alpha scaled.
void cFade_TObj::Draw(float alpha)
{
    tARGB colour = mColour;
    colour.A = mColour.A * alpha;
    tRect pos(0.0f, 0.0f, 640.0f, 480.0f);
    tRect uv(gUStart, gVStart, gUWidth, gVHeight);
    drawRect(pos, uv, colour, pos.X);
}
#endif

INCLUDE_ASM("visualfx/transitions", __10cWipe_TObjG5tARGB21eTransitionHorizontal19eTransitionVertical);
#ifdef SKIP_ASM
cWipe_TObj::cWipe_TObj(tARGB colour, eTransitionHorizontal hDir, eTransitionVertical vDir)
    : mColour(colour)
    , mHDir(hDir)
    , mVDir(vDir)
{
}
#endif

INCLUDE_ASM("visualfx/transitions", Draw__10cWipe_TObjf);
#ifdef SKIP_ASM
// The wipe rect slides in from the side given by the directions; the part off the screen is cut from both the rect
// and its texture rect.
void cWipe_TObj::Draw(float alpha)
{
    float x = mHDir * (1.0f - alpha) * 640.0f;
    float y = mVDir * (1.0f - alpha) * -480.0f;
    float w = 640.0f;
    float h;
    float u0, v0, u1, v1;
    if (x < 0.0f) {
        u0 = gUStart + gUWidth * (1.0f / 640.0f) * x;
        u1 = gUEnd;
        w += x;
        x = 0.0f;
    } else {
        w -= x;
        u0 = gUStart;
        u1 = gUStart + gUWidth * (1.0f / 640.0f) * w;
    }
    if (y < 0.0f) {
        v0 = gVStart + gVHeight * (1.0f / 480.0f) * y;
        v1 = gVEnd;
        h = y + 480.0f;
        y = 0.0f;
    } else {
        h = 480.0f - y;
        v0 = gVStart;
        v1 = gVStart + gVHeight * (1.0f / 480.0f) * h;
    }
    tRect pos(x, y, w, h);
    tRect uv(u0, v0, u1 - u0, v1 - v0);
    drawRect(pos, uv, mColour, 0.0f);
}
#endif

INCLUDE_ASM("visualfx/transitions", __12cCircle_TObjG5tARGBff);
#ifdef SKIP_ASM
cCircle_TObj::cCircle_TObj(tARGB screenColour, float originX, float originY)
    : mScreenColour(screenColour)
    , mOriginX(originX)
    , mOriginY(originY)
{
}
#endif

INCLUDE_ASM("visualfx/transitions", __12cCircle_TObjG5tARGB);
#ifdef SKIP_ASM
// The circle grows from a random point on the 640x480 screen. The scales are one bit above 0.64f and 0.48f
// in retail (likely computed rather than written), so the exact values are spelled out.
cCircle_TObj::cCircle_TObj(tARGB screenColour)
    : mScreenColour(screenColour)
{
    mOriginX = (float)(BXrand() % 1000) * 0.6400000453f;
    mOriginY = (float)(BXrand() % 1000) * 0.4800000191f;
}
#endif

INCLUDE_ASM("visualfx/transitions", InitVertex__FR9tBxVertexffRC5tARGB);
#ifdef SKIP_ASM
void InitVertex(tBxVertex& vertex, float x, float y, const tARGB& colour)
{
    if (GrMan->m_pCurrentDrawState->m_textureState.m_texid[0] != -1) {
        vertex.r = static_cast<int>(colour.R * 128.0f);
        vertex.g = static_cast<int>(colour.G * 128.0f);
        vertex.b = static_cast<int>(colour.B * 128.0f);
        vertex.a = static_cast<int>(colour.A * 128.0f);
    } else {
        vertex.r = static_cast<int>(colour.R * 255.0f);
        vertex.g = static_cast<int>(colour.G * 255.0f);
        vertex.b = static_cast<int>(colour.B * 255.0f);
        vertex.a = static_cast<int>(colour.A * 128.0f);
    }
    vertex.one = 1.0f;
    vertex.p = t4Vector(x, y, 0.0f, 1.0f);
    vertex.u = gUStart + gUWidth * (1.0f / 640.0f) * x;
    vertex.v = gVStart + gVHeight * (1.0f / 480.0f) * y;
}
#endif

INCLUDE_ASM("visualfx/transitions", Draw__12cCircle_TObjf);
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
    GrMan->UnknownVirtual71(80, reinterpret_cast<tBxVertex*>(top), 0);
    GrMan->UnknownVirtual71(80, reinterpret_cast<tBxVertex*>(bottom), 0);
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
float gBoardTrailTime = 0.0f;
float kBoardTrailRate = 5.0f;
#endif
float gUStart = 0.0f;
float gUEnd = 1.0f;
float gUWidth = 1.0f;
float gVStart = 0.0f;
float gVEnd = 1.0f;
float gVHeight = 1.0f;
#endif
