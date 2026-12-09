#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003ADE58", __Q24RCMP11PspAvPlayerPCciiT1iiii);
#ifdef SKIP_ASM
// The constructor that takes every argument of func_003ADEC8.
RCMP::PspAvPlayer::PspAvPlayer(const char* videoFile, int unknown1, int videoBufferSize, const char* audioFile,
                               int unknown2, int audioBufferSize, int preload, int noSound)
{
    Unknown60 = 0;
    func_003ADEC8(videoFile, unknown1, videoBufferSize, audioFile, unknown2, audioBufferSize, preload, noSound);
}
#endif
