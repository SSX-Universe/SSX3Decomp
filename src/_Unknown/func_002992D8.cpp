#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "sound/musicsys.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"
#include "ai/ai.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/func_002992D8", TurboOff__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Stops the turbo sound once the last local human's turbo ends.
void cSSXAudio::TurboOff(cRider* rider)
{
    if (ReplayMode()) {
        return;
    }
    if (!rider->isLocalHuman()) {
        return;
    }
    if (--Unknown59E4 > 0) {
        return;
    }
    if (Unknown59E4 == 0) {
        GetStreamSys()->BANKMONITOR_StopHandle(Unknown59E0, 0.0f, MONITOR_BANK);
    }
    Unknown59E4 = 0;
}
#endif
