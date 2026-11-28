#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/cSSXAudio_ResetLift", ResetLift__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::ResetLift()
{
    for (int i = 5; i >= 0; i--) {
        mNeedLift[i] = false;
    }
}
#endif
