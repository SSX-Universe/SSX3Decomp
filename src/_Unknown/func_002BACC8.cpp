#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002BACC8", MUSIC_StoreDefaultActiveMap__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_StoreDefaultActiveMap() {
    Unknown400 = PlayedSongMask;
}
#endif
