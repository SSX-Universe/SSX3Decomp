#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/Pause", Pause__Q24RCMP11Ps2AvPlayer);
#ifdef SKIP_ASM
int RCMP::Ps2AvPlayer::Pause()
{
    return SetSpeed(0);
}
#endif
