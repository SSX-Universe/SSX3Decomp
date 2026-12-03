#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/monitor.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"

INCLUDE_ASM("_Unknown/func_0029D678", StopTone__9cSSXAudiof);
#ifdef SKIP_ASM
void cSSXAudio::StopTone(float fadeTime)
{
    if (!mTonePlaying) {
        return;
    }
    if (mToneHandle >= 0) {
        GetStreamSys()->BANKMONITOR_StopHandle(mToneHandle, fadeTime, MONITOR_BANK);
        mToneHandle = -1;
    }
    mTonePlaying = 0;
}
#endif
