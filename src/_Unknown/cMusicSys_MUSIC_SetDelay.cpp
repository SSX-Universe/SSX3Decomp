#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/cMusicSys_MUSIC_SetDelay", MUSIC_SetDelay__9cMusicSys);

#ifdef SKIP_ASM
void cMusicSys::MUSIC_SetDelay()
{
    Unknown408->func_002B2850(this);
}
#endif
