#include "common.h"
#include "movie/movieplayer.h"

// The decoder's frame rate scale is func_003B05C0 (declared in movie/movieplayer.h).

INCLUDE_ASM("_UnknownLib/IsTimeForDecode", IsTimeForDecode__Q24RCMP11PspAvPlayer);
#ifdef SKIP_ASM
// Works out the frame the movie should be showing now (mGoalFrame) and says whether that is a whole frame past the one
// shown.
bool RCMP::PspAvPlayer::IsTimeForDecode()
{
    unsigned int count = SyncedAudioTime();
    float scale = func_003B05C0(mDecoder);
    float goal = static_cast<float>(count + Unknown40) * 0.001f * scale;
    mGoalFrame = goal;
    float frame = static_cast<float>(mCurrentFrame);
    if (mGoalFrame < frame + 1.0f) {
        return false;
    }
    return true;
}
#endif
