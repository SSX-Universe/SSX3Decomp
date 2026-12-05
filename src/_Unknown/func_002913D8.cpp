#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/monitor.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"

INCLUDE_ASM("_Unknown/func_002913D8", EndWind__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::EndWind()
{
    GetStreamSys()->BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&cSSXAudio::HandleWind));
    Unknown5830 = 0;
    Unknown5834 = 0;
}
#endif
