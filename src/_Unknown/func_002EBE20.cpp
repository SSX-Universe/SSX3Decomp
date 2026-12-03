#include "common.h"
#include "visualfx/transitions.h"
#include "bx/bxutil.h"

INCLUDE_ASM("_Unknown/func_002EBE20", __12cCircle_TObjG5tARGB);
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
