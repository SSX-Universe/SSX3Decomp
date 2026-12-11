#include "common.h"
#include "movie/movieplayer.h"

// Sets the audio stream's volume (SNDSTRM_vol under the sound critical section); 0 for a movie without audio.
int SetAudioVolume(void* audio, int volume);

INCLUDE_ASM("_UnknownLib/func_003AE978", SetVolume__Q24RCMP11Ps2AvPlayeri);
#ifdef SKIP_ASM
int RCMP::Ps2AvPlayer::SetVolume(int volume)
{
    int result = 0;
    if (Unknown00) {
        result = SetAudioVolume(Unknown00, volume);
    }
    return result;
}
#endif
