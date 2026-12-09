#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003ADE08", __Q24RCMP11PspAvPlayerPCciT1iii);
#ifdef SKIP_ASM
// The constructor for a movie with its own audio file.
RCMP::PspAvPlayer::PspAvPlayer(const char* videoFile, int videoBufferSize, const char* audioFile, int audioBufferSize,
                               int preload, int noSound)
{
    Unknown60 = 0;
    func_003ADEC8(videoFile, 0, videoBufferSize, audioFile, 0, audioBufferSize, preload, noSound);
}
#endif
