#include "common.h"
#include "movie/movieplayer.h"

// Unnamed: a time of the player in ms (func_003AE9A0) and the decoder's frame rate scale (func_003B05C0, declared in movie/movieplayer.h).
unsigned int func_003AE9A0(RCMP::PspAvPlayer* player);

INCLUDE_ASM("_UnknownLib/IsTimeForDecode", IsTimeForDecode__Q24RCMP11PspAvPlayer);
#ifdef SKIP_ASM
// Works out the frame the movie should be showing now (mGoalFrame) and says whether that is a whole frame past the one
// shown.
bool RCMP::PspAvPlayer::IsTimeForDecode()
{
    unsigned int count = func_003AE9A0(this);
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
