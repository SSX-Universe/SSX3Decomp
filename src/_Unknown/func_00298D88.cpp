#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00298D88", TurboUseCheck__9cSSXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
// The turbo monitor's callback: always keeps the instance.
int cSSXAudio::TurboUseCheck(cMonitorInstance* instance)
{
    return 1;
}
#endif
