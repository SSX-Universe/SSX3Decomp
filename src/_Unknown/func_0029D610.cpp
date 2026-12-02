#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/monitor.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_0029D610", UpdateTone__9cSSXAudio);
#ifdef SKIP_ASM
// Stops the tone once its sound has finished.
void cSSXAudio::UpdateTone()
{
    if (!mTonePlaying) {
        return;
    }
    SNDSYS_entercritical();
    bool over = SNDover(mToneHandle) != 0;
    SNDSYS_leavecritical();
    if (over) {
        StopTone(0.0f);
        func_0029D370();
    }
}
#endif
