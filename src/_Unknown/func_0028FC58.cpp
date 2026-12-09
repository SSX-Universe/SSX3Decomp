#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_0028FC58", func_0028FC58__9cSSXAudio);
#ifdef SKIP_ASM
// Starts the character select music again and puts back the music state (unnamed).
void cSSXAudio::func_0028FC58()
{
    GetMusicSys()->unknownSlot2("charsel", 12, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 1);
    GetMusicSys()->func_002B49C0(301);
    GetMusicSys()->unknownSlot4(Unknown6290);
}
#endif
