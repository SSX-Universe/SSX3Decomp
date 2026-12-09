#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/UnPause", UnPause__Q24RCMP11PspAvPlayer);
#ifdef SKIP_ASM
int RCMP::PspAvPlayer::UnPause()
{
    return SetSpeed(0x1000);
}
#endif
