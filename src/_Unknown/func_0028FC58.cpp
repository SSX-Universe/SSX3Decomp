#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_0028FC58", RestartFrontEndMusic__9cSSXAudio);
#ifdef SKIP_ASM
// Starts the character select music again and puts back the music state (unnamed).
void cSSXAudio::RestartFrontEndMusic()
{
    GetMusicSys()->unknownSlot2("charsel", 12, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 1);
    GetMusicSys()->SetStreamVolume(301);
    GetMusicSys()->unknownSlot4(Unknown6290);
}
#endif
