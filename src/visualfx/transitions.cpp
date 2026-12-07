#include "common.h"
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
    const tTVDisplayFormat& format = D_004A5B80->GetTVDisplayFormat();
    gVStart = format.mfTVYOffset;
    gVEnd = format.mfTVYScale + format.mfTVYOffset;
    gVHeight = gVEnd - format.mfTVYOffset;
}
#endif

INCLUDE_ASM("visualfx/transitions", drawRect__FRC5tRectT0RC5tARGBf);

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
