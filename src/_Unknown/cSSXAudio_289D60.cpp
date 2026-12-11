#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/cSSXAudio_289D60", AudioModeToBEAudioMode__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::AudioModeToBEAudioMode(int mode)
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

INCLUDE_ASM("_Unknown/cSSXAudio_289D60", GetCurrentSoundMode__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::GetCurrentSoundMode()
{
    return AudioModeToBEAudioMode(mAudioMode);
}
#endif

INCLUDE_ASM("_Unknown/cSSXAudio_289D60", TakeFEMovieRequest__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::TakeFEMovieRequest()
{
    int value = Unknown6C88;
    Unknown6C88 = 0;
    return value;
}
#endif
