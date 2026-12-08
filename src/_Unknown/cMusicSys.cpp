#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/cMusicSys", MUSIC_GetStreamHandle__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetStreamHandle()
{
    if (Unknown408) {
        return Unknown408->func_002B2488();
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/cMusicSys", MUSIC_GetNumSongs__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetNumSongs()
{
    return mNumSongs;
}
#endif

INCLUDE_ASM("_Unknown/cMusicSys", MUSIC_GetNumActiveSongs__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetNumActiveSongs()
{
    return mNumActiveSongs;
}
#endif

INCLUDE_ASM("_Unknown/cMusicSys", MUSIC_GetNumFESongs__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetNumFESongs()
{
    return mNumFESongs;
}
#endif

INCLUDE_ASM("_Unknown/cMusicSys", MUSIC_SongName__9cMusicSys);
#ifdef SKIP_ASM
char* cMusicSys::MUSIC_SongName()
{
    return SongNames[CurrentSong];
}
#endif

INCLUDE_ASM("_Unknown/cMusicSys", MUSIC_GetCurrentSongNum__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetCurrentSongNum()
{
    return CurrentSong;
}
#endif

INCLUDE_ASM("_Unknown/cMusicSys", MUSIC_SetDelay__9cMusicSys);

#ifdef SKIP_ASM
void cMusicSys::MUSIC_SetDelay()
{
    Unknown408->func_002B2850(this);
}
#endif

INCLUDE_ASM("_Unknown/cMusicSys", IsSongPlaying__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::IsSongPlaying()
{
    return Unknown418;
}
#endif

INCLUDE_ASM("_Unknown/cMusicSys", func_002BACC0);

INCLUDE_ASM("_Unknown/cMusicSys", MUSIC_StoreDefaultActiveMap__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_StoreDefaultActiveMap() {
    Unknown400 = PlayedSongMask;
}
#endif
