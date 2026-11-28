#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/cMusicSys_MUSIC_SongName", MUSIC_SongName__9cMusicSys);
#ifdef SKIP_ASM
char* cMusicSys::MUSIC_SongName()
{
    return SongNames[CurrentSong];
}
#endif
