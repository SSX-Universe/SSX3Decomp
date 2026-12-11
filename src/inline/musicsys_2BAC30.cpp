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
