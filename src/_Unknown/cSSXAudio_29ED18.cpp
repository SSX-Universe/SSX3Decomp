#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/cSSXAudio_29ED18", func_0029ED18__9cSSXAudio);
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

INCLUDE_ASM("_Unknown/cSSXAudio_29ED18", func_0029ED90__9cSSXAudioi);

INCLUDE_ASM("_Unknown/cSSXAudio_29ED18", func_0029EEE0);

INCLUDE_ASM("_Unknown/cSSXAudio_29ED18", func_0029F000);

INCLUDE_ASM("_Unknown/cSSXAudio_29ED18", func_0029F088__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::func_0029F088(int unknown)
{
    if (unknown == 0) {
        return Unknown5738;
    }
    return -1;
}
#endif
