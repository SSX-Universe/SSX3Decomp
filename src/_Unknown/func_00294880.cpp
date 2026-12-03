#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00294880", SetNeedLift__9cSSXAudioib);
#ifdef SKIP_ASM
void cSSXAudio::SetNeedLift(int index, bool needLift)
{
    if (index < 6) {
        mNeedLift[index] = needLift;
    }
}
#endif
