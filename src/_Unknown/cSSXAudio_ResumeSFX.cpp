#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/bankmanager.h"
#include "sound/icepick/worldtriggermanager.h"

INCLUDE_ASM("_Unknown/cSSXAudio_ResumeSFX", ResumeSFX__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::ResumeSFX()
{
    if (mSFXPaused) {
        mSFXPaused = false;
        GetStreamSys()->BANKMONITOR_Resume();
        GetStreamSys()->cMonitor::mPaused = 0;
        GetStreamSys()->BANKMONITOR_CameraChange();
        gWorldTriggerManager->TouchAllUsed();
    }
}
#endif
