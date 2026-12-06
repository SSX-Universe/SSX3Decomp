#include "common.h"
#include "render/graphicsman.h"
#include "visualfx/transitions.h"
#include "bx/bxutil.h"

INCLUDE_ASM("visualfx/transitions", FigureOutTransitionUVs__Fv);
#ifdef SKIP_ASM
// The transition texture's vertical UV range from the TV display format: its top, its bottom (top + scale) and
// their difference (small data, see docs/unnamed_symbols.md).
extern float D_004A3B3C;
extern float D_004A3B40;
extern float D_004A3B44;

void FigureOutTransitionUVs()
{
    const tTVDisplayFormat& format = D_004A5B80->GetTVDisplayFormat();
    D_004A3B3C = format.mfTVYOffset;
    D_004A3B40 = format.mfTVYScale + format.mfTVYOffset;
    D_004A3B44 = D_004A3B40 - format.mfTVYOffset;
}
#endif

INCLUDE_ASM("visualfx/transitions", func_002EB938);

INCLUDE_ASM("visualfx/transitions", Draw__10cFade_TObjf);

INCLUDE_ASM("visualfx/transitions", __10cWipe_TObjG5tARGB21eTransitionHorizontal19eTransitionVertical);
#ifdef SKIP_ASM
cWipe_TObj::cWipe_TObj(tARGB colour, eTransitionHorizontal hDir, eTransitionVertical vDir)
    : mColour(colour)
    , mHDir(hDir)
    , mVDir(vDir)
{
}
#endif

INCLUDE_ASM("visualfx/transitions", func_002EBC40);

INCLUDE_ASM("visualfx/transitions", func_002EBD88);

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
