#include "common.h"
#include "render/graphicsman.h"

INCLUDE_ASM("_Unknown/func_002EB8F0", FigureOutTransitionUVs__Fv);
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
