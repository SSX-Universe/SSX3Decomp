#include "common.h"
#include "main/bxloadindicator.h"

INCLUDE_ASM("_Unknown/func_001F36D8", Hide__16cBXLoadIndicatorQ216cBXLoadIndicator14eLoadIndicator);
#ifdef SKIP_ASM
// Clears the indicator's bit; the animation restarts when none is left.
void cBXLoadIndicator::Hide(eLoadIndicator indicator)
{
    mLoadIndicators &= ~(1 << indicator);
    if (mLoadIndicators == 0) {
        mAnimFrame = 0.0f;
    }
}
#endif
