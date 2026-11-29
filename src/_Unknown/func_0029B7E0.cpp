#include "common.h"
#include "ai/rider.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_0029B7E0", func_0029B7E0__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Passes a local human rider on to func_002A3DE0 with 8.
void cSSXAudio::func_0029B7E0(cRider* rider)
{
    if (rider->isLocalHuman()) {
        func_002A3DE0(rider, 8);
    }
}
#endif
