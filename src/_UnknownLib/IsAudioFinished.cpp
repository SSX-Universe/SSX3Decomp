#include "common.h"
#include "movie/movieplayer.h"

// Whether the audio stream has finished (EA movie library); a movie without audio counts as finished.
INCLUDE_ASM("_UnknownLib/IsAudioFinished", IsAudioFinished__Q24RCMP11PspAvPlayer);
#ifdef SKIP_ASM
bool RCMP::PspAvPlayer::IsAudioFinished()
{
    bool finished = true;
    if (Unknown00) {
        finished = static_cast<PspAudioPlayer*>(Unknown00)->IsAudioFinished();
    }
    return finished;
}
#endif
