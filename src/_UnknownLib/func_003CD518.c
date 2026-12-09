#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CD518", func_003CD518);
#ifdef SKIP_ASM
// A symmetric six-tap smoothing filter run in place over every other float of a buffer (54 outputs).
void func_003CD518(float* p)
{
    int i;
    for (i = 0x6A; i >= 0; i -= 2) {
        p[0] = (p[-1] + p[1]) * 0.597385943f + (p[-3] + p[3]) * -0.114591561f + (p[-5] + p[5]) * 0.0180326793f;
        p += 2;
    }
}
#endif
