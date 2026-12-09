#include "common.h"
#include "movie/movieplayer.h"

// Whether the audio stream has finished (EA movie library); a movie without audio counts as finished.
struct tUnknownMovieSnd;
bool func_003AEFA8(tUnknownMovieSnd* audio);

INCLUDE_ASM("_UnknownLib/IsAudioFinished", IsAudioFinished__Q24RCMP11PspAvPlayer);
#ifdef SKIP_ASM
bool RCMP::PspAvPlayer::IsAudioFinished()
{
    bool finished = true;
    if (Unknown00) {
        finished = func_003AEFA8(static_cast<tUnknownMovieSnd*>(Unknown00));
    }
    return finished;
}
#endif
