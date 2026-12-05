#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/monitor.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"

INCLUDE_ASM("_Unknown/cSSXAudio_StopRiderSound", StopRiderSound__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::StopRiderSound(cRider* rider)
{
    GetStreamSys()->BANKMONITOR_DestroyAllWithPtr(rider);
    GetStreamSys()->MONITOR_DestroyAll(
        reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::TurboUseCheck));
}
#endif
