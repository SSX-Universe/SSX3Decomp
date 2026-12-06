#include "common.h"
#include "main/bxloadindicator.h"

INCLUDE_ASM("_Unknown/func_001F3188", Update__16cBXLoadIndicator);
#ifdef SKIP_ASM
// While something is loading, the indicator animates over two seconds, wrapping round.
void cBXLoadIndicator::Update()
{
    if (mLoadIndicators != 0) {
        float* frame = &mAnimFrame;
        float period = 2.0f;
        float t = *frame + 1.0f / 60.0f;
        *frame = t;
        if (t > period) {
            do {
                t -= period;
            } while (t > period);
            *frame = t;
        }
    }
}
#endif
