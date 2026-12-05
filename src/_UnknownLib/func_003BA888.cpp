#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003BA888", iSNDdetunetolinear__Fi);
#ifdef SKIP_ASM
int iSNDdetunetolinear(int detune)
{
    int pitch = 0x1000;
    int step;

    while (detune >= 1200) {
        detune -= 1200;
        pitch <<= 1;
    }
    while (detune <= -1200) {
        detune += 1200;
        pitch >>= 1;
    }
    step = (detune * 0x369D) >> 16;
    if (step <= -0x100) {
        step = -0xFF;
    }
    if (step < 0) {
        pitch = (pitch * (D_0044C480[step + 0x100] + 0x100)) >> 9;
    } else {
        pitch = (pitch * (D_0044C480[step] + 0x100)) >> 8;
    }
    return pitch;
}
#endif
