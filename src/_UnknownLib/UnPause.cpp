#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/UnPause", UnPause__Q24RCMP11Ps2AvPlayer);
#ifdef SKIP_ASM
int RCMP::Ps2AvPlayer::UnPause()
{
    return SetSpeed(0x1000);
}
#endif
