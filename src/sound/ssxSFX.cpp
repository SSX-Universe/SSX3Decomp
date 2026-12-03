#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("sound/ssxSFX", PlayPauseSound__9cSSXAudio);
#ifdef SKIP_ASM
// Plays the pause sound: the one cBankSys virtual (slot 1), with both arguments 0.
void cSSXAudio::PlayPauseSound()
{
    func_002BA6B0(0, 0);
}
#endif

