// Out-of-line copies of the inlines in musicsys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_002BA920.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "musicsys.h"
#endif
#include "sound/musicsys.h"

INCLUDE_ASM("inline/musicsys_2BAC30", MUSIC_Current__9cMusicSys);

INCLUDE_ASM("inline/musicsys_2BAC30", MUSIC_GetStreamHandle__9cMusicSys);

INCLUDE_ASM("inline/musicsys_2BAC30", MUSIC_GetNumSongs__9cMusicSys);

INCLUDE_ASM("inline/musicsys_2BAC30", MUSIC_GetNumActiveSongs__9cMusicSys);

INCLUDE_ASM("inline/musicsys_2BAC30", MUSIC_GetNumFESongs__9cMusicSys);

INCLUDE_ASM("inline/musicsys_2BAC30", MUSIC_SongName__9cMusicSys);

INCLUDE_ASM("inline/musicsys_2BAC30", MUSIC_GetCurrentSongNum__9cMusicSys);

INCLUDE_ASM("inline/musicsys_2BAC30", MUSIC_SetDelay__9cMusicSys);

INCLUDE_ASM("inline/musicsys_2BAC30", IsSongPlaying__9cMusicSys);

INCLUDE_ASM("inline/musicsys_2BAC30", ClearSongPlaying__9cMusicSys);

INCLUDE_ASM("inline/musicsys_2BAC30", MUSIC_StoreDefaultActiveMap__9cMusicSys);

INCLUDE_ASM("inline/musicsys_2BAC30", MUSIC_GetDefaultActiveMap__9cMusicSys);

INCLUDE_ASM("inline/musicsys_2BAC30", func_002BACE0__FPci);
#ifdef SKIP_ASM
// Stores its second argument at +0x3f0 of the first (a member setter; the class is not known).
void func_002BACE0(char* self, int value)
{
    *reinterpret_cast<int*>(self + 0x3f0) = value;
}
#endif

INCLUDE_ASM("inline/musicsys_2BAC30", func_002BACE8__FPc);
#ifdef SKIP_ASM
// Returns the word at +0x41c of its argument (a member getter; the class is not known).
int func_002BACE8(char* self)
{
    return *reinterpret_cast<int*>(self + 0x41c);
}
#endif
