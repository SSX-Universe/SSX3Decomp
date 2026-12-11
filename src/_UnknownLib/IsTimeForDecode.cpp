#include "common.h"
#include "movie/movieplayer.h"

// The decoder's frame rate scale is GetFrameRate (declared in movie/movieplayer.h).

INCLUDE_ASM("_UnknownLib/IsTimeForDecode", IsTimeForDecode__Q24RCMP11Ps2AvPlayer);
#ifdef SKIP_ASM
// Works out the frame the movie should be showing now (mGoalFrame) and says whether that is a whole frame past the one
// shown.
bool RCMP::Ps2AvPlayer::IsTimeForDecode()
{
    unsigned int count = SyncedAudioTime();
    float scale = GetFrameRate(mDecoder);
    float goal = static_cast<float>(count + Unknown40) * 0.001f * scale;
    mGoalFrame = goal;
    float frame = static_cast<float>(mCurrentFrame);
    if (mGoalFrame < frame + 1.0f) {
        return false;
    }
    return true;
}
#endif
