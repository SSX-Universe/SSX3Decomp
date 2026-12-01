#include "common.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("_Unknown/func_003613F0", getFocalLength__C13cCamAnimFrameRf);
#ifdef SKIP_ASM
void cCamAnimFrame::getFocalLength(float& focalLength) const
{
    focalLength = Vals[11];
}
#endif
