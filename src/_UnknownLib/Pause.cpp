#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/Pause", Pause__Q24RCMP11PspAvPlayer);
#ifdef SKIP_ASM
int RCMP::PspAvPlayer::Pause()
{
    return SetSpeed(0);
}
#endif
