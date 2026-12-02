#include "common.h"
#include "main/bxloadindicator.h"

INCLUDE_ASM("_Unknown/func_001F3188", Update__16cBXLoadIndicator);
#ifdef SKIP_ASM
// 85.64%: same result; retail keeps 2.0f in one register for the wrap loop. See docs/problematic_functions.md.
// While something is loading, the indicator animates over two seconds, wrapping round.
void cBXLoadIndicator::Update()
{
    if (mLoadIndicators != 0) {
        float* frame = &mAnimFrame;
        float t = *frame + 1.0f / 60.0f;
        *frame = t;
        if (t > 2.0f) {
            do {
                t -= 2.0f;
            } while (t > 2.0f);
            *frame = t;
        }
    }
}
#endif
