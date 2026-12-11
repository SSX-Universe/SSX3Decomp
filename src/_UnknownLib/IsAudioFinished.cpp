#include "common.h"
#include "movie/movieplayer.h"

// Whether the audio stream has finished (EA movie library); a movie without audio counts as finished.
INCLUDE_ASM("_UnknownLib/IsAudioFinished", IsAudioFinished__Q24RCMP11Ps2AvPlayer);
#ifdef SKIP_ASM
bool RCMP::Ps2AvPlayer::IsAudioFinished()
{
    bool finished = true;
    if (Unknown00) {
        finished = static_cast<Ps2AudioPlayer*>(Unknown00)->IsAudioFinished();
    }
    return finished;
}
#endif
