#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_0028FC38", StopMusic__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::StopMusic()
{
    GetMusicSys()->MUSIC_Stop();
}
#endif
