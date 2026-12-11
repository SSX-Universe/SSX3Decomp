#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_002A4B68", StopTrackStartSpeech__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::StopTrackStartSpeech()
{
    if (GetMusicSys()->MUSIC_GetState() == 0x191) {
        SPEECH_Purge(GetSpeechSys(), 0);
    }
}
#endif
