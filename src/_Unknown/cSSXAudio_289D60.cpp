#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/cSSXAudio_289D60", func_00289D60__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::func_00289D60(int mode)
{
    int entry = 0;
    switch (mode) {
    case 1:
        entry = 0;
        break;
    case 2:
        entry = 1;
        break;
    case 0:
        entry = 2;
        break;
    case 3:
        entry = 3;
        break;
    }
    return entry;
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_289D60", func_00289DC0__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_00289DC0()
{
    return func_00289D60(mAudioMode);
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_289D60", func_00289DE0__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_00289DE0()
{
    int value = Unknown6C88;
    Unknown6C88 = 0;
    return value;
}
#endif
