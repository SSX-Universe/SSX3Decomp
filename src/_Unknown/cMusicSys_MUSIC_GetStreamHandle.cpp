#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/cMusicSys_MUSIC_GetStreamHandle", MUSIC_GetStreamHandle__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetStreamHandle()
{
    if (Unknown408) {
        return Unknown408->func_002B2488();
    }
    return -1;
}
#endif
