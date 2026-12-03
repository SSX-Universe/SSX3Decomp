#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "sound/bankmanager.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cSSXAudio_WipeoutTumbleEnd", WipeoutTumbleEnd__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Fades out the rider's wipeout tumble sound.
void cSSXAudio::WipeoutTumbleEnd(cRider* rider)
{
    if (rider->mWipeoutTumbleHandle >= 0) {
        cAudioInterface::bxAudio()->GetStreamSys()->BANKMONITOR_StopHandle(rider->mWipeoutTumbleHandle, 0.75f, MONITOR_BANK);
        rider->mWipeoutTumbleHandle = -1;
    }
}
#endif
