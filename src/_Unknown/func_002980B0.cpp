#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"

INCLUDE_ASM("_Unknown/func_002980B0", ResetAttachedSounds__9cSSXAudio);
#ifdef SKIP_ASM
// 84.2%: same behaviour; GCC counts the loop down here, retail steps a byte offset (docs/problematic_functions.md).
void cSSXAudio::ResetAttachedSounds()
{
    for (int i = 0; i <= 29; i++) {
        if (AttachedSounds[i].used == true) {
            GetStreamSys()->BANKMONITOR_StopHandle(AttachedSounds[i].handle, 0.0f, MONITOR_BANK);
            AttachedSounds[i].used = false;
        }
    }
}
#endif
