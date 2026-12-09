#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003ADE90", __Q24RCMP11PspAvPlayerPCciiT1iii);
#ifdef SKIP_ASM
// The same without the preload argument (it is 2).
RCMP::PspAvPlayer::PspAvPlayer(const char* videoFile, int unknown1, int videoBufferSize, const char* audioFile,
                               int unknown2, int audioBufferSize, int noSound)
{
    Unknown60 = 0;
    func_003ADEC8(videoFile, unknown1, videoBufferSize, audioFile, unknown2, audioBufferSize, 2, noSound);
}
#endif
