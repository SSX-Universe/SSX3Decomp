#include "common.h"
#include "render/graphicsman.h"

INCLUDE_ASM("_Unknown/func_002EB8F0", FigureOutTransitionUVs__Fv);
#ifdef SKIP_ASM
// The transition texture's vertical UV range from the TV display format: its top, its bottom (top + scale) and
// their difference (small data, see docs/unnamed_symbols.md).
extern float D_004A0858;
extern float D_004A085C;
extern float D_004A0860;

void FigureOutTransitionUVs()
{
    const tTVDisplayFormat& format = cGraphicsMan::TheGraphicsMan->GetTVDisplayFormat();
    D_004A0858 = format.mfTVYOffset;
    D_004A085C = format.mfTVYScale + format.mfTVYOffset;
    D_004A0860 = D_004A085C - format.mfTVYOffset;
}
#endif
