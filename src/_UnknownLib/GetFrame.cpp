#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/GetFrame", GetFrame__Q24RCMP11PspAvPlayerf);
#ifdef SKIP_ASM
// Decodes the frame at the goal frame number and remembers it with the decoder's current frame number.
RCMP::FRAME* RCMP::PspAvPlayer::GetFrame(float frame)
{
    mGoalFrame = frame;
    mFrame = mDecoder->GetFrame(static_cast<unsigned int>(frame));
    mCurrentFrame = mDecoder->GetCurrentFrameNumber();
    return mFrame;
}
#endif
