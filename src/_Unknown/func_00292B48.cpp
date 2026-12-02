#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/monitor.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"

INCLUDE_ASM("_Unknown/func_00292B48", StopAllRiderSounds__9cSSXAudio);
#ifdef SKIP_ASM
#define BANK_CALLBACK(method) reinterpret_cast<tSndPlayCallback>(&cSSXAudio::method)

// Stops the wind and every sound a rider's monitors drive, and the turbo sound.
void cSSXAudio::StopAllRiderSounds()
{
    EndWind();
    (*Unknown118)->UnknownSlot3(BANK_CALLBACK(HandleChatter));
    (*Unknown118)->UnknownSlot3(BANK_CALLBACK(HandleGlide));
    (*Unknown118)->UnknownSlot3(BANK_CALLBACK(HandleAIGlide));
    (*Unknown118)->UnknownSlot3(BANK_CALLBACK(HandleCarve));
    (*Unknown118)->MONITOR_DestroyAll(
        reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::TurboUseCheck));
    if (Unknown59E4 > 0) {
        (*Unknown118)->BANKMONITOR_StopHandle(Unknown59E0, 0.0f, MONITOR_BANK);
        Unknown59E4 = 0;
    }
    (*Unknown118)->UnknownSlot3(BANK_CALLBACK(HandleWipeoutSlide));
    (*Unknown118)->UnknownSlot3(BANK_CALLBACK(HandleWipeoutTumble));
}
#endif
