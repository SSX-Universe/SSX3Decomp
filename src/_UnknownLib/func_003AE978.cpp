#include "common.h"
#include "movie/movieplayer.h"

// Sets the audio stream's volume (SNDSTRM_vol under the sound critical section); 0 for a movie without audio.
int func_003AEF48(void* audio, int volume);

INCLUDE_ASM("_UnknownLib/func_003AE978", func_003AE978__Q24RCMP11PspAvPlayeri);
#ifdef SKIP_ASM
int RCMP::PspAvPlayer::func_003AE978(int volume)
{
    int result = 0;
    if (Unknown00) {
        result = func_003AEF48(Unknown00, volume);
    }
    return result;
}
#endif
