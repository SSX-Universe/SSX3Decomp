#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/bankmanager.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cSSXAudio_EndUberSpin", EndUberSpin__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Stops the uber spin loop (for the local human rider, or unconditionally without one).
void cSSXAudio::EndUberSpin(cRider* rider)
{
    if (rider == 0 || rider->isLocalHuman()) {
        if (mUberSpinHandle != -1) {
            GetStreamSys()->BANKMONITOR_StopHandle(mUberSpinHandle, 0.0f, MONITOR_BANK);
            mUberSpinHandle = -1;
        }
    }
}
#endif
