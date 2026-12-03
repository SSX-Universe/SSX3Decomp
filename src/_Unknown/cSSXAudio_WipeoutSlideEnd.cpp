#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "sound/bankmanager.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cSSXAudio_WipeoutSlideEnd", WipeoutSlideEnd__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Fades out the rider's wipeout slide sound.
void cSSXAudio::WipeoutSlideEnd(cRider* rider)
{
    if (rider->mWipeoutSlideHandle >= 0) {
        cAudioInterface::bxAudio()->GetStreamSys()->BANKMONITOR_StopHandle(rider->mWipeoutSlideHandle, 0.75f, MONITOR_BANK);
        rider->mWipeoutSlideHandle = -1;
    }
}
#endif
