#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/cSSXAudio_289D60", func_00289D60__9cSSXAudioi);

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
