#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/bankmanager.h"

INCLUDE_ASM("_Unknown/cSSXAudio_PauseSFX", PauseSFX__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PauseSFX()
{
    if (!mSFXPaused) {
        mSFXPaused = true;
        GetStreamSys()->cMonitor::mPaused = 1;
        GetStreamSys()->BANKMONITOR_Pause();
    }
}
#endif
