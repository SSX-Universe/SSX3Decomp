#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/func_0029ED18", func_0029ED18__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_0029ED18()
{
    WipeoutSlideEnd(cAudioInterface::getAI()->getRider(0));
    WipeoutTumbleEnd(cAudioInterface::getAI()->getRider(0));
    EndUberSpin(0);
    if (mTurboRef > 0) {
        GetStreamSys()->BANKMONITOR_StopHandle(mTurboHandle, 0.0f, MONITOR_BANK);
        mTurboRef = 0;
    }
}
#endif
