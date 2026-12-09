#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003ADDC0", __Q24RCMP11PspAvPlayerPCciii);
#ifdef SKIP_ASM
RCMP::PspAvPlayer::PspAvPlayer(const char* videoFile, int videoBufferSize, int preload, int noSound)
{
    Unknown60 = 0;
    func_003ADEC8(videoFile, 0, videoBufferSize, 0, 0, 0, preload, noSound);
}
#endif
