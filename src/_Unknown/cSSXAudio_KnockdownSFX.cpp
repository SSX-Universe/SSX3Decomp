#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/bankmanager.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cSSXAudio_KnockdownSFX", KnockdownSFX__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// The delayed callback (a cController member; not identified). Eight bytes of constant data.
extern int (cController::*D_004A3678[])(cController&, cMonitorInstance*);

void cSSXAudio::KnockdownSFX(cRider* rider)
{
    if (rider->isLocalHuman()) {
        GetStreamSys()->MONITOR_Create(250, D_004A3678[0], GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0), 0,
                                      0x72, 0x7F, 0);
    }
}
#endif
