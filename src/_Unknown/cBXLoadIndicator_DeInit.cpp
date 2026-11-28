#include "common.h"
#include "main/bxloadindicator.h"

INCLUDE_ASM("_Unknown/cBXLoadIndicator_DeInit", DeInit__16cBXLoadIndicator);
#ifdef SKIP_ASM
void cBXLoadIndicator::DeInit()
{
    mpLoadText = 0;
    mpFont = 0;
    mLoadIndicators = 0;
    mAnimFrame = 0.0f;
}
#endif
