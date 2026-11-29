#include "common.h"
#include "ai/rider.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_0029AB08", BoostBar__9cSSXAudioP6cRiderff);
#ifdef SKIP_ASM
void cSSXAudio::BoostBar(cRider* rider, float bar, float amount)
{
    bool localHuman = rider->Human && rider->Local;
    if (localHuman) {
        mBoostBarFlash[rider->ViewIndex] = 0x1000;
    }
}
#endif
