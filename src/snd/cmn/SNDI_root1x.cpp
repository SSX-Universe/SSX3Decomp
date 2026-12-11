#include "common.h"
#include "snd.h"
#include <string.h>

INCLUDE_ASM("snd/cmn/SNDI_root1x", SNDI_rootof1plusx__Ff);
#ifdef SKIP_ASM
// A series in x: 1 + x / 2 plus six terms, each the one before times x and a factor
// (-1/4, -1/2, -5/8, -0.7, -3/4, -0.7857) (FIFA 2005 sndi_root1x.o).
float SNDI_rootof1plusx(float x)
{
    float term0 = x * 0.5f;
    float term1 = term0 * -0.25f * x;
    float term2 = term1 * -0.5f * x;
    float term3 = term2 * -0.625f * x;
    float term4 = term3 * -0.7f * x;
    float term5 = term4 * -0.75f * x;
    float term6 = term5 * -0.7857f * x;
    return term0 + 1.0f + term1 + term2 + term3 + term4 + term5 + term6;
}
#endif
